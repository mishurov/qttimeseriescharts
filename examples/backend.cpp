// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

#include "backend.h"
#include <QtConcurrent/QtConcurrentRun>

Backend::Backend(QObject *parent)
    : QObject(parent)
    , m_simulating(false)
    , m_ohlcModel(nullptr)
    , m_volumeModel(nullptr)
    , m_volumeUpColor("green")
    , m_volumeDownColor("red")
    , m_defaultStartPrice(120)
    , m_defaultStartVolume(2000)
    , m_simulationCounter(0)
    , m_rng(100500)
    , m_dist(0.0, 1.0)
{
    m_simulationTimer = new QTimer(this);
    QObject::connect(
        m_simulationTimer, &QTimer::timeout,
        this, &Backend::simulateSync
    );
}

bool Backend::simulating() const
{
    return m_simulating;
}

void Backend::toggleSimulation()
{
    m_simulating = !m_simulating;
    if (m_simulating)
        m_simulationTimer->start(500);
    else
        m_simulationTimer->stop();
    emit simulatingChanged();
}

void Backend::setOhlcModel(QSimpleTableModel* value)
{
    m_ohlcModel = QPointer(value);
}

void Backend::setVolumeModel(QSimpleTableModel* value)
{
    m_volumeModel = QPointer(value);
}

void Backend::setVolumeUpColor(const QColor& value)
{
    m_volumeUpColor = value;
}

void Backend::setVolumeDownColor(const QColor& value)
{
    m_volumeDownColor = value;
}

void Backend::simulateSync() {
    if (!m_ohlcModel || !m_volumeModel
        || !m_volumeUpColor.isValid()
        || !m_volumeDownColor.isValid())
        return;
    //QFuture<void> future = QtConcurrent::run(&Backend::simulateAsync, this);
    simulateAsync();
}

qreal Backend::generatePositiveValue(qreal previous, qreal relDeviation)
{
    qreal value = qMax(1.0, previous);
    qreal absDeviation = value * relDeviation * 100;
    return value - absDeviation * 0.005 + qRound(m_dist(m_rng) * absDeviation) * 0.01;
}

void Backend::addCandleAndVolume(
    qreal closeValue,
    int volumeValue,
    const QColor& barColor,
    const QDateTime& dateTime
) {
    QVariantMap candle;
    candle["dateTime"] = dateTime;
    candle["open"] = closeValue;
    candle["high"] = closeValue;
    candle["low"] = closeValue;
    candle["close"] = closeValue;

    QVariantMap volume;
    volume["dateTime"] = dateTime;
    volume["value"] = volumeValue;
    volume["color"] = barColor;

    m_ohlcModel->appendNamedRowData({ candle });
    m_volumeModel->appendNamedRowData({ volume });
}

void Backend::simulateAsync()
{
    int ohlcRow = m_ohlcModel->rowCount() - 1;
    if (ohlcRow < 0) {
        m_ohlcModel->clearRows();
        m_volumeModel->clearRows();
        addCandleAndVolume(
            m_defaultStartPrice,
            m_defaultStartVolume,
            m_volumeUpColor,
            QDateTime::currentDateTime()
        );
        ohlcRow = 0;
    }
    qreal open = m_ohlcModel->data(ohlcRow, "open").value<qreal>();
    qreal high = m_ohlcModel->data(ohlcRow, "high").value<qreal>();
    qreal low = m_ohlcModel->data(ohlcRow, "low").value<qreal>();
    qreal close = m_ohlcModel->data(ohlcRow, "close").value<qreal>();
    int volumeRow = m_volumeModel->rowCount() - 1;
    int volume = m_volumeModel->data(volumeRow, "value").value<int>();

    qreal newClose = generatePositiveValue(close, 0.05);
    int newVolume = generatePositiveValue(volume, 0.15);
    if (newClose > high)
        m_ohlcModel->setData(ohlcRow, "high", newClose);
    if (newClose < low)
        m_ohlcModel->setData(ohlcRow, "low", newClose);
    m_ohlcModel->setData(ohlcRow, "close", newClose);
    QColor barColor = newClose > open ? m_volumeUpColor : m_volumeDownColor;
    m_volumeModel->setData(volumeRow, "color", barColor);
    m_volumeModel->setData(volumeRow, "value", newVolume);
    m_simulationCounter++;
    if (m_simulationCounter >= 7) {
        QDateTime dateTime = m_ohlcModel->data(ohlcRow, "dateTime").value<QDateTime>();
        addCandleAndVolume(newClose, newVolume, barColor, dateTime.addSecs(60));
        m_simulationCounter = 0;
    }
}
