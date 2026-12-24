#include "UiLanguage.h"

#include "core/AppSettings.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QTranslator>

namespace AetherSDR::UiLanguage {

namespace {
const QString kSettingKey = QStringLiteral("UiLanguage");
const QString kEnglish = QStringLiteral("en");

QString appCatalog(const QString& code)
{
    return QStringLiteral(":/i18n/aethersdr_%1.qm").arg(code);
}
} // namespace

QList<Option> available()
{
    QList<Option> options{{kEnglish, QStringLiteral("English")}};
    const QList<Option> translated{
        {QStringLiteral("ru"), QString::fromUtf8("Русский")},
    };
    for (const Option& option : translated) {
        if (QFile::exists(appCatalog(option.code))) {
            options.append(option);
        }
    }
    return options;
}

QString current()
{
    const QString saved = AppSettings::instance().value(kSettingKey, kEnglish).toString();
    for (const Option& option : available()) {
        if (option.code == saved) {
            return saved;
        }
    }
    return kEnglish;
}

void setCurrent(const QString& code)
{
    auto& settings = AppSettings::instance();
    settings.setValue(kSettingKey, code);
    settings.save();
}

void installTranslators(QCoreApplication& app)
{
    const QString code = current();
    if (code == kEnglish) {
        return;
    }
    // Qt's own strings (OK, Cancel, file dialogs) first: the translator
    // installed last is searched first, so the application's catalogue wins.
    for (const QString& path : {QStringLiteral(":/i18n/qtbase_%1.qm").arg(code), appCatalog(code)}) {
        auto* translator = new QTranslator(&app);
        if (translator->load(path)) {
            app.installTranslator(translator);
        } else {
            qWarning() << "UiLanguage: could not load" << path;
            delete translator;
        }
    }
}

} // namespace AetherSDR::UiLanguage
