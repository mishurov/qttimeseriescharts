// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QVALUESERIES_H
#define QVALUESERIES_H

#include "qabstractseries.h"

QT_BEGIN_NAMESPACE

class QValueModelMapper;

class QValueSeriesPrivate;

class QValueSeries : public QAbstractSeries
{
    Q_OBJECT
    Q_PROPERTY(QValueModelMapper* modelMapper READ valueModelMapper)
    Q_DECLARE_PRIVATE(QValueSeries)

    QML_NAMED_ELEMENT(ValueSeries)
public:
    QValueSeries(QQuickItem* parent = nullptr);
    QValueModelMapper* valueModelMapper();

private:
    Q_DISABLE_COPY(QValueSeries)
};

QT_END_NAMESPACE

#endif // QVALUESERIES_H
