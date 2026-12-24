#pragma once

#include <QList>
#include <QString>

class QCoreApplication;

namespace AetherSDR::UiLanguage {

struct Option {
    QString code;    // stored in AppSettings["UiLanguage"]
    QString name;    // the language's own name, never translated
};

// English (the source strings) plus every translation built into this binary.
QList<Option> available();

// The saved choice, or "en" when none is saved or this build lacks it.
QString current();

void setCurrent(const QString& code);

// Installs the saved language's translators. Call once, after
// AppSettings::load() and before the first window. The default QLocale is left
// alone, so number formatting and parsing do not change with the language.
void installTranslators(QCoreApplication& app);

} // namespace AetherSDR::UiLanguage
