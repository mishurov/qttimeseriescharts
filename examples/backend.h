// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: BSD-3-Clause

#include <QtCore/QObject>
#include <QtQml/QQmlEngine>
#include <QtGui/QColor>
#include <datamodel/qsimpletablemodel.h>

class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool simulating READ simulating NOTIFY simulatingChanged)
    QML_SINGLETON
    QML_ELEMENT
signals:
    void simulatingChanged();
public:
    Backend(QObject *parent = nullptr);
    bool simulating() const;
    Q_INVOKABLE void toggleSimulation();
    Q_INVOKABLE void setOhlcModel(QSimpleTableModel* value);
    Q_INVOKABLE void setVolumeModel(QSimpleTableModel* value);
    Q_INVOKABLE void setVolumeUpColor(const QColor& value);
    Q_INVOKABLE void setVolumeDownColor(const QColor& value);
private:
    void simulateSync();
    void simulateAsync();
    qreal generatePositiveValue(qreal previous, qreal relDeviation);
    void addCandleAndVolume(
        qreal closeValue,
        int volumeValue,
        const QColor& barColor,
        const QDateTime& dateTime
    );
    bool m_simulating;
    QPointer<QSimpleTableModel> m_ohlcModel;
    QPointer<QSimpleTableModel> m_volumeModel;
    QPointer<QTimer> m_simulationTimer;
    QColor m_volumeUpColor;
    QColor m_volumeDownColor;
    qreal m_defaultStartPrice;
    int m_defaultStartVolume;
    int m_simulationCounter;
    std::mt19937 m_rng;
    std::uniform_real_distribution<double> m_dist;
};
