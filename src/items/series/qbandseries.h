// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QBANDSERIES_H
#define QBANDSERIES_H

#include "qabstractseries.h"

QT_BEGIN_NAMESPACE

class QBandModelMapper;

class QBandSeriesPrivate;

class QBandSeries : public QAbstractSeries
{
    Q_OBJECT
    Q_PROPERTY(QBandModelMapper* modelMapper READ bandModelMapper)
    Q_DECLARE_PRIVATE(QBandSeries)

    QML_NAMED_ELEMENT(BandSeries)
public:
    QBandSeries(QQuickItem* parent = nullptr);

    QBandModelMapper* bandModelMapper();

private:
    Q_DISABLE_COPY(QBandSeries)
};

QT_END_NAMESPACE

#endif // QBANDSERIES_H
