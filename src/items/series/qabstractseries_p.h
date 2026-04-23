// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTSERIES_P_H
#define QABSTRACTSERIES_P_H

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

#include "qabstractseries.h"
#include "appearances.h"
#include <items/qabstractrenderable_p.h>
#include <items/animations_p.h>
#include <rendering/qarearenderer_p.h>
#include <rendering/qhistogramrenderer_p.h>

QT_BEGIN_NAMESPACE

class QAbstractAxis;
class QAbstractModelMapper;

class QAbstractSeriesPrivate : public QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QAbstractSeries)

public:
    QAbstractSeriesPrivate(QAbstractSeries* q);
    static QAbstractSeriesPrivate* get(QAbstractSeries *item) { return item->d_func(); }

    QAbstractRenderer* renderer() override;

    void updateAxesSeries(
        QPointer<QAbstractAxis> oldAxis,
        QPointer<QAbstractAxis> newAxis
    );

    virtual std::array<qreal, 2> dataPointMinMaxValues(int index) const;
    std::array<qreal, 2> minMaxValues(int leftIndex, int rightIndex);
    void updateMinMaxValues();

    int indexToTimeIndex(int index) const;
    int timeIndexToIndex(int timeIndex) const;

    int firstVisibleIndex() const;
    qreal firstVisibleValue() const;

    int lastVisibleIndex() const;
    qreal lastVisibleValue() const;

    qreal valueToLogical(qreal value) const;

    void animateOnDataChanged(int leftIndex, int rightIndex, bool notRemoved);

    QAreaRenderer areaRenderer;
    QHistogramRenderer histogramRenderer;

    QPointer<QTimeAxis> timeAxis;
    QPointer<QValueAxis> valueAxis;

    QAbstractSeries::Representation representation;

    QLineAppearance lineAppearance;
    QAreaAppearance areaAppearance;
    QHistogramAppearance histogramAppearance;

    QChartsAnimation autoScaleAnimation;
    QChartsAnimation lastValueAnimation;
    QDataResizeAnimation dataResizeAnimation;
    int previousSize;

    QAbstractModelMapper* modelMapper;

    qreal minValue;
    qreal maxValue;
};

QT_END_NAMESPACE

#endif // QABSTRACTSERIES_P_H
