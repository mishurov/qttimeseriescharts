// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTAXIS_P_H
#define QABSTRACTAXIS_P_H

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

#include "qabstractaxis.h"
#include <items/qabstractrenderable_p.h>
#include <items/animations_p.h>
#include <rendering/qabstractaxisrenderer_p.h>
#include <QtGui/QFontMetricsF>

QT_BEGIN_NAMESPACE

class QAbstractSeries;

class QAbstractAxisPrivate : public QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QAbstractAxis)

public:
    QAbstractAxisPrivate(QAbstractAxis* q);
    static QAbstractAxisPrivate* get(QAbstractAxis *item) { return item->d_func(); }

    void addSeries(QPointer<QAbstractSeries> series);
    void removeSeries(QPointer<QAbstractSeries> series);

    virtual void onSeriesChanged() = 0;
    virtual void onSeriesDataChanged(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    ) = 0;

    qreal mapRanges(
        qreal v,
        qreal outMin,
        qreal outMax,
        qreal inMin,
        qreal inMax
    ) const;

    virtual void pan(qreal offset) = 0;
    virtual void zoom(qreal scale, qreal position) = 0;

    virtual qreal visibleLogicalMin() const = 0;
    virtual void setVisibleLogicalMax(qreal value) = 0;

    virtual qreal visibleLogicalMax() const = 0;
    virtual void setVisibleLogicalMin(qreal value) = 0;

    virtual void setVisibleLogicalRange(qreal min, qreal max) = 0;

    QList<QPointer<QAbstractSeries>> seriesList;

    Qt::Alignment ticksAlignment;

    bool drawTicks;
    bool drawBorder;

    QColor tickLabelsColor;

    QColor ticksColor;
    qreal ticksWidth;
    qreal ticksLength;
    Qt::PenCapStyle ticksCapStyle;

    qreal padding;
    qreal tickSpacing;

    QColor borderColor;
    qreal borderWidth;
    Qt::PenCapStyle borderCapStyle;

    QFont font;
    QFontMetricsF fontMetrics;
    QJSValue tickLabelFormatter;
    QLocale locale;

    QColor gridLinesColor;
    qreal gridLinesWidth;
};

QT_END_NAMESPACE

#endif // QABSTRACTAXIS_P_H
