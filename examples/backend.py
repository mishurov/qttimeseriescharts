# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

import random
from PySide6.QtQml import QmlElement, QmlSingleton
from PySide6.QtCore import QObject, Property, Signal, Slot, QTimer, QDateTime
from PySide6.QtGui import QColor
from PySide6.QtCore import QAbstractTableModel

import platform
if platform.system() == "Windows":
    import PySide6.QtQuick
    import os
    os.add_dll_directory(os.getcwd())
from PyQtTimeSeriesCharts import QSimpleTableModel

QML_IMPORT_NAME = "QtTimeSeriesChartsExamples"
QML_IMPORT_MAJOR_VERSION = 1

random.seed(0)

@QmlElement
@QmlSingleton
class Backend(QObject):
    simulatingChanged = Signal()

    is_simulating = False
    ohlc_model = None
    volume_model = None
    volume_up_color = QColor("green")
    volume_down_color = QColor("red")
    default_start_price = 120.0
    default_start_volume = 2000
    simulation_counter = 0


    def __init__(self, parent=None):
        super().__init__(parent)
        self.simulation_timer = QTimer(self)
        self.simulation_timer.timeout.connect(self.simulateSync)

    @Property(bool, notify=simulatingChanged)
    def simulating(self):
        return self.is_simulating

    @Slot()
    def toggleSimulation(self):
        self.is_simulating = not self.is_simulating
        if self.is_simulating:
            self.simulation_timer.start(500)
        else:
            self.simulation_timer.stop()
        self.simulatingChanged.emit()

    @Slot(QSimpleTableModel)
    def setOhlcModel(self, model):
        self.ohlc_model = model

    @Slot(QSimpleTableModel)
    def setVolumeModel(self, model):
        self.volume_model = model

    @Slot(QColor)
    def setVolumeUpColor(self, color):
        self.volume_up_color = color

    @Slot(QColor)
    def setVolumeDownColor(self, color):
        self.volume_down_color = color

    def generate_positive_value(self, previous, rel_deviation):
        value = max(1.0, previous);
        abs_deviation = value * rel_deviation * 100;
        return value - abs_deviation * 0.005 + round(random.random() * abs_deviation) * 0.01;

    def add_candle_and_volume(self, close_value, volume_value, bar_color, datetime):
        candle = {
            "dateTime": datetime,
            "open": close_value,
            "high": close_value,
            "low": close_value,
            "close": close_value,
        }
        volume = {
            "dateTime": datetime,
            "value": volume_value,
            "color": bar_color,
        }
        self.ohlc_model.appendNamedRowData([candle])
        self.volume_model.appendNamedRowData([volume])

    def simulateSync(self):
        if (self.ohlc_model is None
            or self.volume_model is None
            or not self.volume_up_color.isValid()
            or not self.volume_down_color.isValid()):
            return
        self.simulateAsync()

    def simulateAsync(self):
        ohlc_row = self.ohlc_model.rowCount() - 1
        if ohlc_row < 0:
            self.ohlc_model.clearRows()
            self.volume_model.clearRows()
            self.add_candle_and_volume(
                self.default_start_price,
                self.default_start_volume,
                self.volume_up_color,
                QDateTime.currentDateTime()
            );
            ohlc_row = 0
        open = self.ohlc_model.data(ohlc_row, "open")
        high = self.ohlc_model.data(ohlc_row, "high")
        low = self.ohlc_model.data(ohlc_row, "low")
        close = self.ohlc_model.data(ohlc_row, "close")
        volume_row = self.volume_model.rowCount() - 1
        volume = self.volume_model.data(volume_row, "value")

        new_close = self.generate_positive_value(close, 0.05)
        new_volume = self.generate_positive_value(volume, 0.15)
        if new_close > high:
            self.ohlc_model.setData(ohlc_row, "high", new_close)
        if new_close < low:
            self.ohlc_model.setData(ohlc_row, "low", new_close)
        self.ohlc_model.setData(ohlc_row, "close", new_close)

        bar_color = self.volume_up_color if new_close > open else self.volume_down_color
        self.volume_model.setData(volume_row, "color", bar_color)
        self.volume_model.setData(volume_row, "value", new_volume)
        self.simulation_counter += 1
        if self.simulation_counter >= 7:
            datetime = self.ohlc_model.data(ohlc_row, "dateTime")
            self.add_candle_and_volume(
                new_close,
                new_volume,
                bar_color,
                datetime.addSecs(60),
            )
            self.simulation_counter = 0
