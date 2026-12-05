// SPDX-FileCopyrightText: Olivier Cléro <oclero@hotmail.com>
// SPDX-License-Identifier: MIT

#include <oclero/qlementine/utils/DropShadowUtils.hpp>
#include <oclero/qlementine/utils/BlurUtils.hpp>
#include <oclero/qlementine/utils/PrimitiveUtils.hpp>

#include <QImage>
#include <QPainter>
#include <QPixmapCache>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace oclero::qlementine {
namespace {
// Blurs only the alpha channel (1 byte per pixel instead of 4), with padding around (in logical pixels).
QImage makeBlurredAlphaMask(QPixmap const& input, double blurRadius, int padding) {
  if (input.isNull())
    return {};

  const auto pixelRatio = input.devicePixelRatioF();
  const auto actualPadding = static_cast<int>(std::ceil(std::max(padding, 0) * pixelRatio));
  const auto extendedSize = input.size() + QSize{ 2 * actualPadding, 2 * actualPadding };
  const auto width = extendedSize.width();
  const auto height = extendedSize.height();
  QImage extendedAlpha(extendedSize, QImage::Format_Alpha8);
  if (extendedAlpha.isNull())
    return {};
  extendedAlpha.fill(0);
  extendedAlpha.setDevicePixelRatio(pixelRatio);

  {
    const auto source = input.toImage().convertToFormat(QImage::Format_Alpha8);
    if (source.isNull())
      return {};

    // Copy the source alpha into the padded image. BlurUtils honors each image's row stride.
    for (auto y = 0; y < source.height(); ++y) {
      const auto* sourceRow = source.constScanLine(y);
      auto* targetRow = extendedAlpha.scanLine(y + actualPadding) + actualPadding;
      std::memcpy(targetRow, sourceRow, static_cast<size_t>(source.width()));
    }
  }

  QImage horizontalTemporary(extendedSize, QImage::Format_Alpha8);
  QImage transposedAlpha(QSize{ height, width }, QImage::Format_Alpha8);
  QImage transposedTemporary(QSize{ height, width }, QImage::Format_Alpha8);
  if (horizontalTemporary.isNull() || transposedAlpha.isNull() || transposedTemporary.isNull())
    return {};

  horizontalTemporary.setDevicePixelRatio(pixelRatio);
  transposedAlpha.setDevicePixelRatio(pixelRatio);
  transposedTemporary.setDevicePixelRatio(pixelRatio);

  const auto sigma = blurRadius * pixelRatio / pixelToSigma;
  std::array<int, 3> boxes{};
  sigma_to_box_radius(boxes.data(), sigma, static_cast<int>(boxes.size()));

  auto currentStride = extendedAlpha.bytesPerLine();
  auto nextStride = horizontalTemporary.bytesPerLine();
  auto* current = extendedAlpha.bits();
  auto* next = horizontalTemporary.bits();
  for (const auto radius : boxes) {
    horizontal_blur<uint8_t, 1>(current, next, width, height, radius, currentStride, nextStride);
    std::swap(current, next);
    std::swap(currentStride, nextStride);
  }

  auto transposedStride = transposedAlpha.bytesPerLine();
  auto transposedTemporaryStride = transposedTemporary.bytesPerLine();
  flip_block<uint8_t, 1>(current, transposedAlpha.bits(), width, height, currentStride, transposedStride);

  current = transposedAlpha.bits();
  next = transposedTemporary.bits();
  for (const auto radius : boxes) {
    horizontal_blur<uint8_t, 1>(current, next, height, width, radius, transposedStride, transposedTemporaryStride);
    std::swap(current, next);
    std::swap(transposedStride, transposedTemporaryStride);
  }

  flip_block<uint8_t, 1>(current, extendedAlpha.bits(), height, width, transposedStride, extendedAlpha.bytesPerLine());
  return extendedAlpha;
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
