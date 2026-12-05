// SPDX-FileCopyrightText: Olivier Cléro <oclero@hotmail.com>
// SPDX-License-Identifier: MIT

#pragma once

#include <oclero/qlementine/qlementine_export.h>

#include <QPixmap>
#include <QColor>
#include <QSize>

namespace oclero::qlementine {
/// Gets a drop shadow for the input pixmap (i.e. a blurred colorized version).
QLEMENTINE_EXPORT QPixmap getDropShadowPixmap(QPixmap const& input, double blurRadius, QColor const& color = Qt::black);

/// Gets a drop shadow for a rounded rectangle of the given size (in logical pixels).
/// The result is cached in QPixmapCache.
QLEMENTINE_EXPORT QPixmap getDropShadowPixmap(
  QSize const& size, double borderRadius, double blurRadius, QColor const& color = Qt::black, double pixelRatio = 1.);

/// Calculates the necessary space for a blurred image.
QLEMENTINE_EXPORT int blurRadiusNecessarySpace(const double blurRadius);
} // namespace oclero::qlementine
