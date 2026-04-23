// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef APPEARANCES_P_H
#define APPEARANCES_P_H

//
//  W A R N I N G
//  -------------
//
// This file is not part of the Qt Time Series Charts API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// I mean it.
//

#include "appearances.h"
#include <items/qstrokeconfiguration.h>

QT_BEGIN_NAMESPACE

class QAbstractSeries;

class QAbstractStrokeAppearancePrivate
{
    Q_DECLARE_PUBLIC(QAbstractStrokeAppearance)

public:
    QAbstractStrokeAppearancePrivate(QAbstractStrokeAppearance *q);
    virtual ~QAbstractStrokeAppearancePrivate() = default;
    QAbstractStrokeAppearance *q_ptr;

    QAbstractSeries* series;
    QStrokeConfiguration strokeConfiguration;
};


class QLineAppearancePrivate : public QAbstractStrokeAppearancePrivate
{
    Q_DECLARE_PUBLIC(QLineAppearance)

public:
    QLineAppearancePrivate(QLineAppearance* q);

    bool drawStroke;
    bool stepped;
    bool smoothColors;
};


class QAreaAppearancePrivate : public QLineAppearancePrivate
{
    Q_DECLARE_PUBLIC(QAreaAppearance)

public:
    QAreaAppearancePrivate(QAreaAppearance* q);

    bool drawFill;
    QColor topColor;
    QColor baseColor;
    QColor bottomStrokeColor;
    QColor bottomBaseColor;
    QColor bottomColor;
    qreal baseValue;
};


class QHistogramAppearancePrivate : public QAbstractStrokeAppearancePrivate
{
    Q_DECLARE_PUBLIC(QHistogramAppearance)

public:
    QHistogramAppearancePrivate(QHistogramAppearance* q);

    QColor fillColor;
    qreal baseValue;
    qreal barWidth;
    qreal cornerRadius;
    bool drawStroke;
    bool drawFill;
};


class QCandlestickAppearancePrivate : public QAbstractStrokeAppearancePrivate
{
    Q_DECLARE_PUBLIC(QCandlestickAppearance)

public:
    QCandlestickAppearancePrivate(QCandlestickAppearance* q);

    QColor bodyUpColor;
    QColor bodyDownColor;
    QColor strokeUpColor;
    QColor strokeDownColor;
    QColor wickUpColor;
    QColor wickDownColor;
    QStrokeConfiguration wickStrokeConfiguration;
    qreal bodyWidth;
    qreal cornerRadius;
    bool drawStroke;
    bool drawBodies;
    //QOhlcSeries* series;
};

QT_END_NAMESPACE

#endif // APPEARANCES_P_H
