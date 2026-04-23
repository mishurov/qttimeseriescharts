// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QCOLORSERIES_H
#define QCOLORSERIES_H

#include "qabstractseries.h"

QT_BEGIN_NAMESPACE

class QColorModelMapper;

class QColorSeriesPrivate;

class QColorSeries : public QAbstractSeries
{
    Q_OBJECT
    Q_PROPERTY(QColorModelMapper* modelMapper READ colorModelMapper)
    Q_DECLARE_PRIVATE(QColorSeries)

    QML_NAMED_ELEMENT(ColorSeries)
public:
    QColorSeries(QQuickItem* parent = nullptr);

    QColorModelMapper* colorModelMapper();

private:
    Q_DISABLE_COPY(QColorSeries)
};

QT_END_NAMESPACE

#endif // QCOLORSERIES_H
