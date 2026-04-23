// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

#include <QtQml/QQmlApplicationEngine>
#include <QtGui/QGuiApplication>
#include <QtGui/QIcon>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("QtTimeSeriesChartsExamples");
    app.setWindowIcon(QIcon(":/icons/qtimeseriescharts.ico"));

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    // loads compiled qml files into binary, should be set in CMake too
    // engine.loadFromModule("QtTimeSeriesChartsExamples", "Main");
    engine.load("../examples/Main.qml");

    return app.exec();
}
