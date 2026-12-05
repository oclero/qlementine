// SPDX-FileCopyrightText: Olivier Cléro <oclero@hotmail.com>
// SPDX-License-Identifier: MIT

#include <oclero/qlementine/utils/DropShadowUtils.hpp>
#include <oclero/qlementine/utils/BlurUtils.hpp>
#include <oclero/qlementine/utils/PrimitiveUtils.hpp>

#include <QImage>
#include <QPainter>
#include <QPixmapCache>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace oclero::qlementine {
namespace {
// Blurs only the alpha channel (1 byte per pixel instead of 4), with padding around (in logical pixels).
QImage makeBlurredAlphaMask(QPixmap const& input, double blurRadius, int padding) {
  if (input.isNull())
    return {};

  const auto source = input.toImage().convertToFormat(QImage::Format_Alpha8);
  const auto pixelRatio = input.devicePixelRatioF();
  const auto actualPadding = static_cast<int>(std::ceil(std::max(padding, 0) * pixelRatio));
  const auto extendedSize = source.size() + QSize{ 2 * actualPadding, 2 * actualPadding };
  const auto width = extendedSize.width();
  const auto height = extendedSize.height();
  const auto bufferSize = static_cast<size_t>(width) * static_cast<size_t>(height);
  std::vector<uint8_t> inputBuffer(bufferSize, 0);
  std::vector<uint8_t> outputBuffer(bufferSize);

  // QImage scanlines are 4-byte aligned, so copy row by row.
  for (auto y = 0; y < source.height(); ++y) {
    const auto* sourceRow = source.constScanLine(y);
    auto* targetRow =
      inputBuffer.data() + static_cast<size_t>(y + actualPadding) * static_cast<size_t>(width) + actualPadding;
    std::memcpy(targetRow, sourceRow, static_cast<size_t>(source.width()));
  }

  auto* inputData = inputBuffer.data();
  auto* outputData = outputBuffer.data();
  const auto sigma = blurRadius * pixelRatio / pixelToSigma;
  // fast_gaussian_blur swaps the pointers, so outputData points to the result.
  fast_gaussian_blur(inputData, outputData, width, height, 1, sigma);

  QImage blurredAlpha(extendedSize, QImage::Format_Alpha8);
  for (auto y = 0; y < height; ++y) {
    const auto* sourceRow = outputData + static_cast<size_t>(y) * static_cast<size_t>(width);
    std::memcpy(blurredAlpha.scanLine(y), sourceRow, static_cast<size_t>(width));
  }
  blurredAlpha.setDevicePixelRatio(pixelRatio);
  return blurredAlpha;
}

QImage colorizeAlphaMask(QImage const& alphaMask, QColor const& color) {
  if (alphaMask.isNull())
    return {};

  const auto pixelRatio = alphaMask.devicePixelRatioF();
  QImage result(alphaMask.size(), QImage::Format_ARGB32_Premultiplied);
  result.setDevicePixelRatio(pixelRatio);
  result.fill(Qt::transparent);

  QPainter painter(&result);
  painter.drawImage(QPointF{}, alphaMask);
  painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
  painter.fillRect(QRectF(QPointF{}, QSizeF(alphaMask.size()) / pixelRatio), color);
  return result;
}

QPixmap computeDropShadowPixmap(QPixmap const& input, double blurRadius, QColor const& color, int padding) {
  const auto pixelRatio = input.devicePixelRatioF();
  if (blurRadius * pixelRatio < .5) {
    QPixmap result(input.size());
    result.fill(Qt::transparent);
    result.setDevicePixelRatio(pixelRatio);
    return result;
  }

  const auto alphaMask = makeBlurredAlphaMask(input, blurRadius, padding);
  auto shadow = QPixmap::fromImage(colorizeAlphaMask(alphaMask, color));
  shadow.setDevicePixelRatio(pixelRatio);
  return shadow;
}

QString rectDropShadowCacheKey(
  QSize const& size, double borderRadius, double blurRadius, QColor const& color, double pixelRatio) {
  return QStringLiteral("qlementine_rectDropShadow_%1_%2_%3_%4_%5_%6")
    .arg(size.width())
    .arg(size.height())
    .arg(QString::number(borderRadius, 'g', 17))
    .arg(QString::number(blurRadius, 'g', 17))
    .arg(QString::number(color.rgba()))
    .arg(QString::number(pixelRatio, 'g', 17));
}
} // namespace

QPixmap getDropShadowPixmap(QPixmap const& input, double blurRadius, QColor const& color) {
  if (input.isNull())
    return {};

  // Padding for one side, in logical pixels.
  return computeDropShadowPixmap(input, blurRadius, color, blurRadiusNecessarySpace(blurRadius));
}

QPixmap getDropShadowPixmap(
  QSize const& size, double borderRadius, double blurRadius, QColor const& color, double pixelRatio) {
  if (size.isEmpty() || !std::isfinite(pixelRatio) || pixelRatio <= 0.)
    return {};

  const auto cacheKey = rectDropShadowCacheKey(size, borderRadius, blurRadius, color, pixelRatio);
  QPixmap cachedShadow;
  if (QPixmapCache::find(cacheKey, &cachedShadow))
    return cachedShadow;

  // Opaque shape: the color is applied to the blurred alpha mask.
  QPixmap shapePixmap(QSize{ qRound(size.width() * pixelRatio), qRound(size.height() * pixelRatio) });
  shapePixmap.setDevicePixelRatio(pixelRatio);
  shapePixmap.fill(Qt::transparent);
  {
    QPainter p(&shapePixmap);
    drawRoundedRect(&p, QRectF(QPointF{}, QSizeF(size)), Qt::black, borderRadius);
  }

  const auto padding = blurRadiusNecessarySpace(blurRadius) * 2;
  auto shadow = computeDropShadowPixmap(shapePixmap, blurRadius, color, padding);
  if (!shadow.isNull()) {
    QPixmapCache::insert(cacheKey, shadow);
  }
  return shadow;
}

int blurRadiusNecessarySpace(const double blurRadius) {
  return static_cast<int>(std::ceil(blurRadius));
}
} // namespace oclero::qlementine
