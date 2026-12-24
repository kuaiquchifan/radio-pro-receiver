#include <QTranslator>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlEngine>
#include <QtQml>
#include "cpp/models/ChannelModel.h"
#include "cpp/controllers/RadioController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    app.setOrganizationName(QStringLiteral("RadioDemo.Backend"));
    app.setOrganizationDomain(QStringLiteral("local"));
    app.setApplicationName(QStringLiteral("ProfessionalRadioSimulator"));
    
    // 1. C++ 创建业务对象
    ChannelModel channelModel;
    RadioController radioController(&channelModel);
    // UI语言切换
    QTranslator translator;
    if (radioController.language() == QStringLiteral("en_US")) {
        const QString translationFile =
            QStringLiteral(":/translations/radiodemo_en.qm");

        if (translator.load(translationFile)) {
            app.installTranslator(&translator);
        } else {
            qWarning() << "Failed to load translation:" << translationFile;
        }
    }

    // 2. 创建 QML 引擎
    QQmlApplicationEngine engine;

    // 3. 将现有对象设置为 QML 单例
    if (!engine.setExternalSingletonInstance(
            "RadioDemo.Backend",
            "ChannelModel",
            &channelModel)) {
        qCritical() << "Failed to set ChannelModel singleton";
        return -1;
    }

    if (!engine.setExternalSingletonInstance(
            "RadioDemo.Backend",
            "Radio",
            &radioController)) {
        qCritical() << "Failed to set Radio singleton";
        return -1;
    }

    // 4. 处理 QML 加载失败
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        [] {
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection
    );
    
    // 5. 加载 QML 主界面
    engine.loadFromModule("RadioDemo.Backend", "Main");
    
    // 6. 运行程序
    const int result = app.exec();
    radioController.save();

    return result;
}