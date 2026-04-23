// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QVALUEAXIS_P_H
#define QVALUEAXIS_P_H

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

#include "qvalueaxis.h"
#include "qabstractaxis_p.h"
#include <items/animations.h>
#include <rendering/qvalueaxisrenderer_p.h>
#include <QtCore/QRegularExpression>

QT_BEGIN_NAMESPACE

constexpr qreal k_epsilon = 1e-15;
constexpr std::array<qreal, 3> k_fractionalDividers = { 2, 2.5, 2 };
constexpr qreal k_logicalOffset = 4;
constexpr qreal k_coordOffset = 0.0001;
constexpr qreal k_pixelRounding = 1000;


class QAutoScalePrivate
{
    Q_DECLARE_PUBLIC(QAutoScale)

public:
    QAutoScalePrivate(QAutoScale* q);
    virtual ~QAutoScalePrivate() = default;
    QAutoScale *q_ptr;

    bool enabled;
    qreal marginTop;
    qreal marginBottom;

    QChartsAnimation animation;

    void scale(bool animate);
};


class QTimeAxis;

class QValueAxisPrivate : public QAbstractAxisPrivate
{
    Q_DECLARE_PUBLIC(QValueAxis)

public:
    QValueAxisPrivate(QValueAxis* q);
    static QValueAxisPrivate* get(QValueAxis *item) { return item->d_func(); }

    QAbstractRenderer* renderer() override;

    void onSeriesChanged() override;
    void onSeriesDataChanged(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    ) override;

    qreal contentY() const;
    void setContentY(qreal value);

    qreal contentHeight() const;
    void setContentHeight(qreal value);

    QString logicalToLabel(qreal logical) const;

    void updateMinMax();
    std::array<qreal, 2> logicalMinMax() const;

    qreal visibleLogicalMin() const override;
    void setVisibleLogicalMin(qreal value) override;

    qreal visibleLogicalMax() const override;
    void setVisibleLogicalMax(qreal value) override;

    void setVisibleLogicalRange(qreal min, qreal max) override;

    qreal logicalToCoordinate(qreal logical) const;
    qreal coordinateToLogical(qreal coordinate) const;

    qreal logicalToValue(qreal logical, qreal baseValue) const;
    qreal valueToLogical(qreal value, qreal baseValue) const;

    qreal valueToCoordinate(qreal value, qreal baseValue) const;
    qreal valueToCoordinate(qreal value, qreal baseValue, qreal min, qreal max) const;
    qreal coordinateToValue(qreal coordinate, qreal baseValue) const;

    QList<QPointer<QTimeAxis>> timeAxes() const;

    QString formatValue(qreal value) const;
    void recomputeTickLogicals();
    qreal calculateTickSpanVariation(
        const QList<qreal>&integralDividers,
        qreal high,
        qreal low,
        qreal maxTickSpan
    ) const;
    qreal calculateTickSpan(qreal high, qreal low, qreal minTickHeight) const;
    // std::array<qreal, 2> DeclarativeValueAxis::logicalMinMax() const

    void pan(qreal offset) override;
    void zoom(qreal scale, qreal position) override;

    void updateImplicitWidth();
    qreal preferredWidth() const;

    QValueAxisRenderer valueAxisRenderer;

    QValueAxis::ScaleMode scaleMode;
    bool inverted;
    bool entireTextOnly;
    qreal minimumWidth;
    qreal maximumWidth;
    int labelDecimalPlaces;
    QAutoScale autoScale;

    qreal minValue;
    qreal maxValue;

    QList<qreal> tickLogicals;

private:
    QRegularExpression m_reNegativeZero;
    qreal m_prevPreferredWidth;
    qreal m_visibleLogicalMin; // defines pan and zoom
    qreal m_visibleLogicalMax; // defines pan and zoom

};

QT_END_NAMESPACE

#endif // QVALUEAXIS_P_H
