// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QTIMEAXIS_P_H
#define QTIMEAXIS_P_H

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

#include "qtimeaxis.h"
#include "qabstractaxis_p.h"
#include <rendering/qtimeaxisrenderer_p.h>
#include <QtCore/QTimeZone>


QT_BEGIN_NAMESPACE

typedef enum {
    LessThanSecond = 0,
    Second = 10,
    Minute1 = 20,
    Minute5 = 21,
    Minute30 = 22,
    Hour1 = 30,
    Hour3 = 31,
    Hour6 = 32,
    Hour12 = 33,
    Day = 50,
    Week = 55,
    Month = 60,
    Year = 70,
} TimePointWeight;

struct TimePoint {
    QDateTime dateTime;
    TimePointWeight weight;
};

struct WeightDivisor {
    qint64 divisor;
    TimePointWeight weight;
};

inline constexpr int hours(int count) { return count * 60 * 60 * 1000; }
inline constexpr int minutes(int count) { return count * 60 * 1000; }
inline constexpr int seconds(int count) { return count * 1000; }

inline constexpr std::array<WeightDivisor, 8> k_intradayWeightDivisors = {
    WeightDivisor({ seconds(1), TimePointWeight::Second }),
    WeightDivisor({ minutes(1), TimePointWeight::Minute1 }),
    WeightDivisor({ minutes(5), TimePointWeight::Minute5 }),
    WeightDivisor({ minutes(30), TimePointWeight::Minute30 }),
    WeightDivisor({ hours(1), TimePointWeight::Hour1 }),
    WeightDivisor({ hours(3), TimePointWeight::Hour3 }),
    WeightDivisor({ hours(6), TimePointWeight::Hour6 }),
    WeightDivisor({ hours(12), TimePointWeight::Hour12 }),
};

inline constexpr QTimeAxis::TickLabelType weightToType(TimePointWeight weight)
{
    switch (weight) {
        case TimePointWeight::LessThanSecond:
            return QTimeAxis::TimeWithMilliseconds;
        case TimePointWeight::Second:
            return QTimeAxis::TimeWithSeconds;
        case TimePointWeight::Minute1:
        case TimePointWeight::Minute5:
        case TimePointWeight::Minute30:
        case TimePointWeight::Hour1:
        case TimePointWeight::Hour3:
        case TimePointWeight::Hour6:
        case TimePointWeight::Hour12:
            return QTimeAxis::Time;
        case TimePointWeight::Day:
        case TimePointWeight::Week:
            return QTimeAxis::DayOfMonth;
        case TimePointWeight::Month:
            return QTimeAxis::Month;
        case TimePointWeight::Year:
            return QTimeAxis::Year;
        }
    return QTimeAxis::DateTime;
}

class QValueAxis;

class QTimeAxisPrivate : public QAbstractAxisPrivate
{
    Q_DECLARE_PUBLIC(QTimeAxis)

public:
    QTimeAxisPrivate(QTimeAxis* q);
    static QTimeAxisPrivate* get(QTimeAxis *item) { return item->d_func(); }

    QAbstractRenderer* renderer() override;

    QString logicalToLabel(qreal logical) const;

    qreal logicalToCoordinate(qreal logical) const;
    qreal coordinateToLogical(qreal coordinate) const;
    //qreal logicalToDateTime(qreal logical) const;

    void onSeriesChanged() override;
    void onSeriesDataChanged(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    ) override;

    void updateMinMax();

    QList<QPointer<QValueAxis>> valueAxes() const;

    qreal contentX() const;
    void setContentX(qreal value);

    qreal contentWidth() const;
    void setContentWidth(qreal value);

    qreal visibleLogicalMin() const override;
    void setVisibleLogicalMin(qreal value) override;

    qreal visibleLogicalMax() const override;
    void setVisibleLogicalMax(qreal value) override;

    void setVisibleLogicalRange(qreal min, qreal max) override;

    QDateTime visibleDateTimeMin() const;
    void setVisibleDateTimeMin(const QDateTime& value);

    QDateTime visibleDateTimeMax() const;
    void setVisibleDateTimeMax(const QDateTime& value);

    void setVisibleDateTimeRange(const QDateTime& from, const QDateTime& to);

    TimePointWeight weightByTimeDelta(
        const QDateTime& currentDate,
        const QDateTime& prevDate
    );
    void recomputeTimePoints(int timeIndex);
    int findCutTimeIndex(const QAbstractSeries *series, int leftIndex) const;
    int seekSeriesIndexFromTimeIndex(
        const QAbstractSeries* series,
        int timeIndex,
        bool seekForward
    ) const;
    int seekSeriesNonEmptyIndex(
        const QAbstractSeries* series,
        int seriesIndex,
        bool seekForward
    ) const;
    int seriesFirstNonEmptyItemIndex(const QAbstractSeries* series) const;
    int seriesLastNonEmptyItemIndex(const QAbstractSeries* series) const;
    std::array<int, 2> seriesVisibleRange(
        const QAbstractSeries* series,
        bool extended = true
    ) const;
    int seriesIndexToTimePointIndex(const QAbstractSeries* series, int index) const;
    qreal seriesIndexToCoordinate(const QAbstractSeries* series, int index) const;
    qreal timeIndexToSeriesIndex(const QAbstractSeries* series, int index) const;
    int dateTimeToTimeIndex(const QDateTime& dateTime) const;

    QString formatTimePoint(const TimePoint& timePoint) const;

    void recomputeTickIndices(bool force);

    void pan(qreal offset) override;
    void zoom(qreal scale, qreal position) override;

    qreal preferredHeight() const;

    QTimeAxisRenderer timeAxisRenderer;

    qreal barSpacing; // value in pixels, defines zoom
    qreal minBarSpacing;
    qreal rightOffset; // space in bars from the right side, defines pan
    QTimeZone timeZone;

    QList<int> tickIndices;

    QDateTime minDateTime;
    QDateTime maxDateTime;

    QList<TimePoint> timePoints;
    QMap<TimePointWeight, QList<int>> timeIndicesByWeight;
    QMap<const QAbstractSeries*, QList<int>> timeToDataIndices;
    QMap<const QAbstractSeries*, QList<int>> dataToTimeIndices;

private:
    int m_maxIndicesInTickSpan;
};

QT_END_NAMESPACE

#endif // QTIMEAXIS_P_H
