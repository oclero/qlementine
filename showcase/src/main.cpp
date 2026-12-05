// SPDX-FileCopyrightText: Olivier Cléro <oclero@hotmail.com>
// SPDX-License-Identifier: MIT

#include <QApplication>

#include <oclero/qlementine/style/QlementineStyle.hpp>
#include <oclero/qlementine/style/ThemeManager.hpp>
#include <oclero/qlementine/icons/QlementineIcons.hpp>

#include "ShowcaseWindow.hpp"

#define USE_CUSTOM_STYLE 1

int main(int argc, char* argv[]) {
  // Must be set before creating a QApplication.
  QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

  QApplication qApplication(argc, argv);

  // Must be set after creating a QApplication.
  QGuiApplication::setApplicationDisplayName("Showcase");
  QCoreApplication::setApplicationName("Showcase");
  QGuiApplication::setDesktopFileName("Showcase");
  QCoreApplication::setOrganizationName("oclero");
  QCoreApplication::setOrganizationDomain("olivierclero.com");
  QCoreApplication::setApplicationVersion("1.0.0");
  QApplication::setWindowIcon(QIcon(QStringLiteral(":/showcase/qlementine_icon.ico")));

#if USE_CUSTOM_STYLE
  // Custom QStyle.
  auto* style = new oclero::qlementine::QlementineStyle(&qApplication);

  // Theme manager. Created before the style setters apply its palette, so it can capture the system accent color.
  auto* themeManager = new oclero::qlementine::ThemeManager(style);

  style->setAnimationsEnabled(true);
  style->setAutoIconColor(oclero::qlementine::AutoIconColor::TextColor);
  style->setToolTipMatchesTheme(true);
  style->setIconPathGetter(oclero::qlementine::icons::fromFreeDesktop);
  qApplication.setStyle(style);

  // Custom icon theme.
  oclero::qlementine::icons::initializeIconTheme();
  QIcon::setThemeName("qlementine");

  // Load themes.
  themeManager->loadDirectory(":/qlementine/resources/themes");

  // Define theme on QStyle.
  themeManager->setCurrentTheme("Light");
  themeManager->setUseSystemAccentColor(true);
#endif

  auto window = std::make_unique<oclero::qlementine::showcase::ShowcaseWindow>(themeManager);
  window->show();

  return qApplication.exec();
}
