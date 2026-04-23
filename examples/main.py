# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

import sys
from pathlib import Path
from PySide6.QtGui import QGuiApplication, QIcon
from PySide6.QtQml import QQmlApplicationEngine
from PySide6.QtCore import QUrl
import backend

if __name__ == "__main__":
    app = QGuiApplication(sys.argv)
    app.setApplicationName("QtTimeSeriesChartsExamples")
    app.setWindowIcon(QIcon("../examples/qtimeseriescharts.ico"));

    engine = QQmlApplicationEngine()
    engine.addImportPath(Path.cwd())
    engine.load(QUrl.fromLocalFile("../examples/Main.qml"))

    if not engine.rootObjects():
        sys.exit(-1)
    exit_code = app.exec()
    del engine
    sys.exit(exit_code)
