// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QOHLCSERIES_H
#define QOHLCSERIES_H

#include "qabstractseries.h"

QT_BEGIN_NAMESPACE

class QCandlestickAppearance;

class QOhlcModelMapper;

class QOhlcSeriesPrivate;

class QOhlcSeries : public QAbstractSeries
{
    Q_OBJECT
    Q_PROPERTY(QCandlestickAppearance* candlestickAppearance READ candlestickAppearance NOTIFY candlestickAppearanceChanged)
    Q_PROPERTY(QOhlcModelMapper* modelMapper READ ohlcModelMapper)
    Q_DECLARE_PRIVATE(QOhlcSeries)

    QML_NAMED_ELEMENT(OhlcSeries)
public:
    QOhlcSeries(QQuickItem* parent = nullptr);
    QCandlestickAppearance* candlestickAppearance();

    QOhlcModelMapper* ohlcModelMapper();

signals:
    void candlestickAppearanceChanged();

private:
    void markRenderersDirty() override;
    Q_DISABLE_COPY(QOhlcSeries)
};

QT_END_NAMESPACE

#endif // QOHLCSERIES_H
