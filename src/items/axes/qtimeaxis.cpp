// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qtimeaxis_p.h"
#include "qvalueaxis_p.h"
#include <items/series/qabstractseries.h>
#include <datamodel/modelmappers.h>
#include <QtCore/QTimeZone>

QT_BEGIN_NAMESPACE

/*!
    \class QTimeAxis
    \inheaderfile items/axes/qtimeaxis.h
    \inmodule QtTimeSeriesCharts
    \brief Renders time axis.

    Renders time axis. Time axis is always horizontal.
*/

/*!
    \qmltype TimeAxis
    \nativetype QTimeAxis
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractAxis
    \brief Renders time axis.

    Renders time axis. Time axis is always horizontal.
*/

/*!
    \property QTimeAxis::barSpacing
    \brief The bar spacing of the axis.

    QTimeAxis consists of an array of discrete items spaced evenly across
    the whole length, this property defines the width in logical pixels
    of one bar, a unit on the QTimeAxis. It is a primary variable that defines
    the zoom of the axis, other scaling properties are derived from it and if modified,
    they're transformed and modify this variable in the end.

    The default value is 6.0.

    \sa minBarSpacing, rightOffset
*/
/*!
    \qmlproperty real TimeAxis::barSpacing
    The bar spacing of the axis.

    TimeAxis consists of an array of discrete items spaced evenly across
    the whole length, this property defines the width in logical pixels
    of one bar, a unit on the TimeAxis. It is a primary variable that defines
    the zoom of the axis, other scaling properties are derived from it and if modified,
    they're transformed and modify this variable in the end.

    The default value is 6.0.

    \sa minBarSpacing, rightOffset
*/

/*!
    \property QTimeAxis::minBarSpacing
    \brief The minimum bar spacing of the axis.

    Limits barSpacing to a minimum value to prevent zooming out too much with
    time bars being too thin to discern visually.

    The default value is 2.0.

    \sa barSpacing
*/
/*!
    \qmlproperty real TimeAxis::minBarSpacing
    The minimum bar spacing of the axis.

    Limits barSpacing to a minimum value to prevent zooming out too much with
    time bars being too thin to discern visually.

    The default value is 2.0.

    \sa barSpacing
*/

/*!
    \property QTimeAxis::rightOffset
    \brief The right offset of the axis.

    The distance in time bars from the right edge of the axis to the
    last time bar of all series connected to the axis. It is a primary variable
    that defines the pan of the axis, other scaling properties are derived
    from it and if modified, they're transformed and modify
    this variable in the end.

    The default value is 0.0.

    \sa barSpacing
*/
/*!
    \qmlproperty real TimeAxis::rightOffset
    The right offset of the axis.

    The distance in time bars from the right edge of the axis to the
    last time bar of all series connected to the axis. It is a primary variable
    that defines the pan of the axis, other scaling properties are derived
    from it and if modified, they're transformed and modify
    this variable in the end.

    The default value is 0.0.

    \sa barSpacing
*/

/*!
    \property QTimeAxis::timeZoneIANA
    \brief Time Zone IANA ID of the time axis.

    Specifies the time zone of the axis.

    \warning Because QML uses JavaScript engine, it always automatically
    converts dates to the time zone of the platform the application runs on.
    Handling time zones in QML needs special attention.

    The default value is \c "UTC".
*/
/*!
    \qmlproperty string TimeAxis::timeZoneIANA
    Time Zone IANA ID of the time axis.

    Specifies the time zone of the axis.

    \warning Because QML uses JavaScript engine, it always automatically
    converts dates to the time zone of the platform the application runs on.
    Handling time zones in QML needs special attention.

    The default value is \c "UTC".
*/

/*!
    \property QTimeAxis::contentX
    \brief The X coordinate of the first bar of all connected series.

    This value is transofrmed from the rightOffset property, barSpacing
    and the number of all time bars of the connected series. If modified
    it is transformed and modifes the rightOffset variable in the end.

    \sa rightOffset
*/
/*!
    \qmlproperty real TimeAxis::contentX
    The X coordinate of the first bar of all connected series.

    This value is transofrmed from the rightOffset property, barSpacing
    and the number of all time bars of the connected series. If modified
    it is transformed and modifes the rightOffset variable in the end.

    \sa rightOffset
*/

/*!
    \property QTimeAxis::contentWidth
    \brief The width of all connected series.

    This value is transofrmed from the barSpacing and the number of all time
    bars of the connected series. If modified it is transformed
    and modifes the barSpacing and rightOffset variables in the end.

    \sa barSpacing, rightOffset
*/
/*!
    \qmlproperty real TimeAxis::contentWidth
    The width of all connected series.

    This value is transofrmed from the barSpacing and the number of all time
    bars of the connected series. If modified it is transformed
    and modifes the barSpacing and rightOffset variables in the end.

    \sa barSpacing, rightOffset
*/

/*!
    \property QTimeAxis::visibleDateTimeMin
    \brief The minimum visible date time of the axis.

    This value specifies the visible range of the axis. It is transofrmed
    from the barSpacing, rightOffset and querying time data of the connected series.
    If modified it is transformed it is not interpolated or extrapolated and
    takes the closest time from the connected series. It modifes the barSpacing
    and rightOffset variables in the end.

    \sa barSpacing, rightOffset, visibleDateTimeMax
*/
/*!
    \qmlproperty date TimeAxis::visibleDateTimeMin
    The minimum visible date of the axis.

    This value specifies the visible range of the axis. It is transofrmed
    from the barSpacing, rightOffset and querying time data of the connected series.
    If modified it is transformed it is not interpolated or extrapolated and
    takes the closest time from the connected series. It modifes the barSpacing
    and rightOffset variables in the end.

    \sa barSpacing, rightOffset, visibleDateTimeMax
*/

/*!
    \property QTimeAxis::visibleDateTimeMax
    \brief The maximum visible date time of the axis.

    This value specifies the visible range of the axis. It is transofrmed
    from the barSpacing, rightOffset and querying time data of the connected series.
    If modified it is transformed it is not interpolated or extrapolated and
    takes the closest time from the connected series. It modifes the barSpacing
    and rightOffset variables in the end.

    \sa barSpacing, rightOffset, visibleDateTimeMin, setVisibleDateTimeRange()
*/
/*!
    \qmlproperty date TimeAxis::visibleDateTimeMax
    The maximum visible date of the axis.

    This value specifies the visible range of the axis. It is transofrmed
    from the barSpacing, rightOffset and querying time data of the connected series.
    If modified it is transformed it is not interpolated or extrapolated and
    takes the closest time from the connected series. It modifes the barSpacing
    and rightOffset variables in the end.

    \sa barSpacing, rightOffset, visibleDateTimeMin, setVisibleDateTimeRange()
*/

/*!
    \qmlsignal TimeAxis::barSpacingChanged()
    This signal is emitted when the bar spacing changes.
*/

/*!
    \qmlsignal TimeAxis::minBarSpacingChanged()
    This signal is emitted when the minimum bar spacing changes.
*/

/*!
    \qmlsignal TimeAxis::rightOffsetChanged()
    This signal is emitted when the right offset changes.
*/

/*!
    \qmlsignal TimeAxis::timeZoneIANAChanged()
    This signal is emitted when timeZoneIANA changes.
*/

/*!
    \qmlsignal TimeAxis::contentXChanged()
    This signal is emitted when content X changes.
*/

/*!
    \qmlsignal TimeAxis::contentWidthChanged()
    This signal is emitted when content width changes.
*/

/*!
    \qmlsignal TimeAxis::visibleDateTimeMinChanged()
    This signal is emitted when visible mimumum time changes.
*/

/*!
    \qmlsignal TimeAxis::visibleDateTimeMaxChanged()
    This signal is emitted when visible maximum time changes.
*/

QTimeAxis::QTimeAxis(QQuickItem* parent)
    : QAbstractAxis(*new QTimeAxisPrivate(this), parent)
{
    connect(
        this, &QAbstractAxis::fontChanged,
        this, &QTimeAxis::updateImplicitHeight
    );
    connect(
        this, &QAbstractAxis::ticksLengthChanged,
        this, &QTimeAxis::updateImplicitHeight
    );
    connect(
        this, &QAbstractAxis::paddingChanged,
        this, &QTimeAxis::updateImplicitHeight
    );
    connect(
        this, &QAbstractAxis::heightChanged,
        this, &QTimeAxis::markRendererDirty
    );
    connect(
        this, &QAbstractAxis::widthChanged,
        this, [this]() {
            markRendererDirty();
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QTimeAxis::contentXChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QTimeAxis::contentWidthChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QTimeAxis::visibleDateTimeMinChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QTimeAxis::visibleDateTimeMaxChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QAbstractAxis::visibleLogicalRangeChanged,
        this, [this]() {
            Q_D(QTimeAxis);
            d->recomputeTickIndices(false);
            for (auto a : d->valueAxes()) {
                auto ap = QValueAxisPrivate::get(a);
                if (ap->autoScale.enabled()
                    || ap->scaleMode == QValueAxis::Percentage
                    || ap->scaleMode == QValueAxis::IndexedTo100
                ) {
                    ap->autoScale.scale(
                        ap->autoScale.animation()->enabled()
                        && ap->scaleMode != QValueAxis::Percentage
                        && ap->scaleMode != QValueAxis::IndexedTo100
                    );
                } else {
                    emit a->visibleLogicalRangeChanged();
                }
            }
        }
    );
}

void QTimeAxis::componentComplete()
{
    QAbstractAxis::componentComplete();

    Q_D(const QTimeAxis);
    setImplicitHeight(d->preferredHeight());
}

qreal QTimeAxis::barSpacing() const
{
    Q_D(const QTimeAxis);
    return d->barSpacing;
}

void QTimeAxis::setBarSpacing(qreal value)
{
    Q_D(QTimeAxis);
    d->barSpacing = qMax(value, d->minBarSpacing);
    d->timeAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    emit barSpacingChanged();
    update();
}

qreal QTimeAxis::minBarSpacing() const
{
    Q_D(const QTimeAxis);
    return d->minBarSpacing;
}

void QTimeAxis::setMinBarSpacing(qreal value)
{
    Q_D(QTimeAxis);
    d->minBarSpacing = value;
    d->timeAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    if (d->barSpacing < d->minBarSpacing) {
        d->barSpacing = d->minBarSpacing;
        emit barSpacingChanged();
    }
    emit minBarSpacingChanged();
    update();
}

qreal QTimeAxis::rightOffset() const
{
    Q_D(const QTimeAxis);
    return d->rightOffset;
}

void QTimeAxis::setRightOffset(qreal value)
{
    Q_D(QTimeAxis);
    d->rightOffset = value;
    d->timeAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    emit rightOffsetChanged();
    update();
}

const QTimeZone& QTimeAxis::timeZone() const
{
    Q_D(const QTimeAxis);
    return d->timeZone;
}

QByteArray QTimeAxis::timeZoneIANA() const
{
    Q_D(const QTimeAxis);
    return d->timeZone.id();
}

void QTimeAxis::setTimeZoneIANA(QByteArray value)
{
    if (QTimeZone::availableTimeZoneIds().contains(value)) {
        Q_D(QTimeAxis);
        d->timeZone = QTimeZone(value);
        d->timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
        emit timeZoneIANAChanged();
        update();
    } else {
        qmlWarning(this) << "The provided IANA time zone ID " << value
            << " is not supported by QT, see QTimeZone::availableTimeZoneIds()";
    }
}

qreal QTimeAxis::contentX() const
{
    Q_D(const QTimeAxis);
    return d->contentX();
}

void QTimeAxis::setContentX(qreal value)
{
    Q_D(QTimeAxis);
    d->setContentX(value);
    emit contentXChanged();
}

qreal QTimeAxis::contentWidth() const
{
    Q_D(const QTimeAxis);
    return d->contentWidth();
}

void QTimeAxis::setContentWidth(qreal value)
{
    Q_D(QTimeAxis);
    d->setContentWidth(value);
    emit contentWidthChanged();
}

QDateTime QTimeAxis::visibleDateTimeMin() const
{
    Q_D(const QTimeAxis);
    return d->visibleDateTimeMin();
}

void QTimeAxis::setVisibleDateTimeMin(const QDateTime& value)
{
    Q_D(QTimeAxis);
    d->setVisibleDateTimeMin(value);
    emit visibleDateTimeMinChanged();
}

QDateTime QTimeAxis::visibleDateTimeMax() const
{
    Q_D(const QTimeAxis);
    return d->visibleDateTimeMax();
}

void QTimeAxis::setVisibleDateTimeMax(const QDateTime& value)
{
    Q_D(QTimeAxis);
    d->setVisibleDateTimeMax(value);
    emit visibleDateTimeMaxChanged();
}

/*!
    \qmlmethod void TimeAxis::setVisibleDateTimeRange(date from, date to)
    Scales the visible range to the range defined by \a from and \a to values,
    it doesn't interpolate or extrapolate time values, it picks the closest
    available from the connected series.

    \sa visibleDateTimeMin, visibleDateTimeMax, barSpacing, rightOffset
*/
/*!
    Scales the visible range to the range defined by \a from and \a to values,
    it doesn't interpolate or extrapolate time values, it picks the closest
    available from the connected series.

    \sa visibleDateTimeMin, visibleDateTimeMax, barSpacing, rightOffset
*/
void QTimeAxis::setVisibleDateTimeRange(const QDateTime& from, const QDateTime& to)
{
    Q_D(QTimeAxis);
    d->setVisibleDateTimeRange(from, to);
    emit visibleLogicalRangeChanged();
}

/*!
    \reimp
*/
QString QTimeAxis::logicalToLabel(qreal logical) const
{
    Q_D(const QTimeAxis);
    return d->logicalToLabel(logical);
}

/*!
    \reimp
*/
qreal QTimeAxis::logicalToCoordinate(qreal logical) const
{
    Q_D(const QTimeAxis);
    return d->logicalToCoordinate(logical);
}

/*!
    \reimp
*/
qreal QTimeAxis::coordinateToLogical(qreal coordinate) const
{
    Q_D(const QTimeAxis);
    return d->coordinateToLogical(coordinate);
}

void QTimeAxis::updateImplicitHeight()
{
    Q_D(const QTimeAxis);
    setImplicitHeight(d->preferredHeight());
}

void QTimeAxis::markRendererDirty()
{
    Q_D(QTimeAxis);
    d->timeAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    d->timeAxisRenderer.markBorderDirty(QSGNode::DirtyGeometry);
}

QTimeAxisPrivate::QTimeAxisPrivate(QTimeAxis* q)
    : QAbstractAxisPrivate(q)
    , barSpacing(6.0)
    , minBarSpacing(2.0)
    , rightOffset(0)
    , timeZone("UTC")
    , m_maxIndicesInTickSpan(1)
{
    tickSpacing = 30;
}

QAbstractRenderer* QTimeAxisPrivate::renderer()
{
    return &timeAxisRenderer;
}


qreal QTimeAxisPrivate::contentX() const
{
    Q_Q(const QTimeAxis);
    return q->width() - contentWidth() - rightOffset * barSpacing + barSpacing * 0.5;
}

void QTimeAxisPrivate::setContentX(qreal value)
{
    Q_Q(QTimeAxis);
    qreal scaledOffset = q->width() - contentWidth() + barSpacing * 0.5 - value;
    qreal offset = scaledOffset / barSpacing;
    q->setRightOffset(offset);
}

qreal QTimeAxisPrivate::contentWidth() const
{
    return barSpacing * timePoints.size();
}

void QTimeAxisPrivate::setContentWidth(qreal value)
{
    Q_Q(QTimeAxis);
    qreal spacing = qMax(value / timePoints.size(), minBarSpacing);
    qreal scaledOffset = q->width() - value + spacing * 0.5 - contentX();
    qreal offset = scaledOffset / spacing;
    q->setBarSpacing(spacing);
    q->setRightOffset(offset);
}

qreal QTimeAxisPrivate::visibleLogicalMin() const
{
    Q_Q(const QTimeAxis);
    qreal width = q->width();
    if (timePoints.empty() || !width)
        return qQNaN();
    qreal visibleBars = width / barSpacing;
    return visibleLogicalMax() - visibleBars;
}

void QTimeAxisPrivate::setVisibleLogicalMin(qreal value)
{
    Q_Q(QTimeAxis);
    qreal width = q->width();
    qreal max = visibleLogicalMax();
    if (timePoints.empty() || !width || value >= max)
        return;
    qreal visibleBars = max - value;
    qreal spacing = qMax(width / visibleBars, minBarSpacing);
    q->setBarSpacing(spacing);
}

qreal QTimeAxisPrivate::visibleLogicalMax() const
{
    Q_Q(const QTimeAxis);
    if (timePoints.empty() || !q->width())
        return qQNaN();
    return timePoints.size() - 1 + rightOffset;
}

void QTimeAxisPrivate::setVisibleLogicalMax(qreal value)
{
    Q_Q(QTimeAxis);
    qreal width = q->width();
    qreal min = visibleLogicalMin();
    if (timePoints.empty() || !width || value <= min)
        return;
    qreal visibleBars = value - min;
    qreal spacing = qMax(width / visibleBars, minBarSpacing);
    qreal offset = value - timePoints.size() + 1;
    q->setRightOffset(offset);
    q->setBarSpacing(spacing);
}

QDateTime QTimeAxisPrivate::visibleDateTimeMin() const
{
    int index = qRound(visibleLogicalMin());
    return index >= 0 && index < timePoints.size()
        ? timePoints[index].dateTime.toTimeZone(timeZone)
        : QDateTime();
}

void QTimeAxisPrivate::setVisibleLogicalRange(qreal min, qreal max)
{
    Q_Q(QTimeAxis);
    qreal width = q->width();
    if (timePoints.empty() || !width || min >= max)
        return;
    qreal visibleBars = max - min;
    qreal spacing = qMax(width / visibleBars, minBarSpacing);
    qreal offset = max - timePoints.size() + 1;
    q->setRightOffset(offset);
    q->setBarSpacing(spacing);
}

void QTimeAxisPrivate::setVisibleDateTimeMin(const QDateTime& value)
{
    setVisibleDateTimeRange(value, visibleDateTimeMax());
}

QDateTime QTimeAxisPrivate::visibleDateTimeMax() const
{
    int index = qRound(visibleLogicalMax());
    return index >= 0 && index < timePoints.size()
        ? timePoints[index].dateTime.toTimeZone(timeZone)
        : QDateTime();
}

void QTimeAxisPrivate::setVisibleDateTimeMax(const QDateTime& value)
{
    setVisibleDateTimeRange(visibleDateTimeMin(), value);
}

void QTimeAxisPrivate::setVisibleDateTimeRange(const QDateTime& from, const QDateTime& to)
{
    if (timePoints.size() < 2)
        return;
    QDateTime min = from.isValid() ? from : minDateTime;
    QDateTime max = to.isValid() ? to : maxDateTime;
    if (from >= to) {
        min = minDateTime;
        max = maxDateTime;
    }
    if (min < minDateTime)
        min = minDateTime;
    if (max > maxDateTime)
        max = maxDateTime;
    int minIndex = dateTimeToTimeIndex(min);
    if (qIsNaN(minIndex))
        return;
    int maxIndex = dateTimeToTimeIndex(max);
    if (qIsNaN(maxIndex))
        return;
    setVisibleLogicalRange(minIndex, maxIndex);
}

void QTimeAxisPrivate::pan(qreal offset)
{
    Q_Q(QTimeAxis);
    qreal barOffset = offset / barSpacing;
    q->setRightOffset(rightOffset - barOffset);
    emit q->contentXChanged();
}

void QTimeAxisPrivate::zoom(qreal scale, qreal position)
{
    Q_Q(QTimeAxis);
    qreal spacing = qMax(minBarSpacing, barSpacing * scale);
    qreal offset = rightOffset;
    if (qIsNaN(position)) {
        if (rightOffset > 0)
            offset *= barSpacing / spacing;
    } else {
        qreal coordOffset = q->width() - position;
        qreal scaledCoordOffset = coordOffset * scale;
        qreal delta = coordOffset - scaledCoordOffset;
        offset += delta / spacing;
    }
    q->setRightOffset(offset);
    q->setBarSpacing(spacing);
    emit q->contentXChanged();
    emit q->contentWidthChanged();
}

QString QTimeAxisPrivate::logicalToLabel(qreal logical) const
{
    int index = qRound(logical);
    if (index < 0 || index > timePoints.size() - 1)
        return "";
    auto tp = timePoints.at(index);
    return formatTimePoint(tp);
}

qreal QTimeAxisPrivate::logicalToCoordinate(qreal value) const
{
    Q_Q(const QTimeAxis);
    qreal width = q->width();
    if (timePoints.empty() || !width)
        return qQNaN();
    return mapRanges(value, 0, width, visibleLogicalMin(), visibleLogicalMax());
}

qreal QTimeAxisPrivate::coordinateToLogical(qreal value) const
{
    Q_Q(const QTimeAxis);
    qreal width = q->width();
    if (timePoints.empty() || !width)
        return qQNaN();
    return mapRanges(value, visibleLogicalMin(), visibleLogicalMax(), 0, width);
}

void QTimeAxisPrivate::onSeriesChanged() {
    updateMinMax();
    recomputeTimePoints(0);
    recomputeTickIndices(true);

    //Q_Q(QTimeAxis);
    //TODO: emitting signals causes segmentation fault
    //emit q->contentXChanged();
    //emit q->contentWidthChanged();
    //emit q->visibleLogicalRangeChanged();
    //q->update();
}

void QTimeAxisPrivate::onSeriesDataChanged(
    QAbstractSeries* series,
    int leftIndex,
    int rightIndex
) {
    updateMinMax();
    int timeIndex = findCutTimeIndex(series, leftIndex);
    recomputeTimePoints(timeIndex);
    recomputeTickIndices(true);

    Q_Q(QTimeAxis);
    emit q->contentXChanged();
    emit q->contentWidthChanged();
    emit q->visibleLogicalRangeChanged();
    //q->update();
}

void QTimeAxisPrivate::updateMinMax()
{
    if (timePoints.empty()) {
        minDateTime = maxDateTime = QDateTime();
    } else {
        minDateTime = timePoints.first().dateTime;
        maxDateTime = timePoints.last().dateTime;
    }
}

QList<QPointer<QValueAxis>> QTimeAxisPrivate::valueAxes() const
{
    QList<QPointer<QValueAxis>> axes;
    for (QPointer<QAbstractSeries> series : seriesList) {
        if (!series)
            continue;
        QPointer<QValueAxis> valueAxis = series->valueAxis();
        if (!axes.contains(valueAxis))
            axes.append(valueAxis);
    }
    return axes;
}

TimePointWeight QTimeAxisPrivate::weightByTimeDelta(
    const QDateTime& currentDate,
    const QDateTime& prevDate
) {
    if (currentDate.date().year() != prevDate.date().year()) {
        return TimePointWeight::Year;
    } else if (currentDate.date().month() != prevDate.date().month()) {
        return TimePointWeight::Month;
    } else if (currentDate.date().weekNumber() != prevDate.date().weekNumber()) {
        return TimePointWeight::Week;
    } else if (currentDate.date().day() != prevDate.date().day()) {
        return TimePointWeight::Day;
    }

    qint64 prevEpoch = prevDate.toMSecsSinceEpoch();
    qint64 currentEpoch = currentDate.toMSecsSinceEpoch();

    for (int i = k_intradayWeightDivisors.size() - 1; i >= 0; --i) {
        qint64 divisor = k_intradayWeightDivisors[i].divisor;
        if (qFloor(prevEpoch / divisor) != qFloor(currentEpoch / divisor))
            return k_intradayWeightDivisors[i].weight;
    }
    return TimePointWeight::LessThanSecond;
}

void QTimeAxisPrivate::recomputeTimePoints(int cutTimeIndex) {
    QMap<QPointer<QAbstractSeries>, int> currentIndices;

    if (cutTimeIndex < 1) {
        timePoints.clear();
        timeToDataIndices.clear();
        dataToTimeIndices.clear();
        timeIndicesByWeight.clear();
        for (QPointer<QAbstractSeries> series : seriesList) {
            if (!series)
                continue;
            currentIndices[series] = 0;
            timeToDataIndices[series] = QList<int>();
            dataToTimeIndices[series] = QList<int>();
        }
    } else {
        auto cutTime = timePoints[cutTimeIndex].dateTime;
        timePoints.erase(timePoints.begin() + cutTimeIndex + 1, timePoints.end());

        for (const TimePointWeight& weight : timeIndicesByWeight.keys()) {
            int size = timeIndicesByWeight[weight].size();
            if (size < 1)
                continue;
            int searchIndex = timeIndicesByWeight[weight].size() - 1;
            int currentTimeIndex;
            while (searchIndex > -1)
            {
                currentTimeIndex = timeIndicesByWeight[weight][searchIndex];
                searchIndex--;
                if (currentTimeIndex > cutTimeIndex)
                    timeIndicesByWeight[weight].pop_back();
                else
                    break;
            }
        }

        for (QPointer<QAbstractSeries> series : seriesList) {
            if (!series)
                continue;
            int numToKeep = -1;
            if (series->modelMapper()->empty()
                || cutTime < series->modelMapper()->dateTime(0))
                    numToKeep = 0;
            else {
                int searchIndex = cutTimeIndex;
                int dataIndex = -1;
                while (dataIndex < 1 && searchIndex > -1) {
                    dataIndex = timeToDataIndices[series][searchIndex];
                    searchIndex--;
                }
                numToKeep = dataIndex + 1;
            }
            currentIndices[series] = numToKeep;

            dataToTimeIndices[series].erase(
                dataToTimeIndices[series].begin() + numToKeep,
                dataToTimeIndices[series].end()
            );
            timeToDataIndices[series].erase(
                timeToDataIndices[series].begin() + cutTimeIndex + 1,
                timeToDataIndices[series].end()
            );
        }
    }

    QDateTime prevDateTime = cutTimeIndex
        ? timePoints[cutTimeIndex].dateTime
        : QDateTime();

    QDateTime latest(QDate(2049, 1, 1), QTime(12, 0, 0));
    QDateTime earliestDateTime;
    QDateTime seriesDateTime;
    QList<QPointer<QAbstractSeries>> earliestSeriesItems; // set?
    bool noMoreDataPoints;
    qint64 totalTimeDiff = 0;

    while (true) {
        // earliest dateTime for sorted timepoints
        earliestDateTime = latest;
        noMoreDataPoints = true;
        for (QPointer<QAbstractSeries> series : seriesList) {
            if (!series)
                continue;
            if (series->modelMapper()->empty())
                continue;
            if (currentIndices[series] < series->modelMapper()->size()) {
                noMoreDataPoints = false;
            } else {
                continue;
            }
            seriesDateTime = series->modelMapper()->dateTime(currentIndices[series]);
            if (seriesDateTime < earliestDateTime) {
                earliestDateTime = seriesDateTime;
                earliestSeriesItems.clear();
                earliestSeriesItems.append(series);
            } else if (seriesDateTime == earliestDateTime) {
                earliestSeriesItems.append(series);
            }
        }
        if (noMoreDataPoints)
                break;

        if (prevDateTime.isValid() && prevDateTime >= earliestDateTime) {
            Q_Q(QTimeAxis);
            // TODO emit a signal so it could be notified in ui
            qmlWarning(q) << "Input time data is not ordered in ascending order "
                    << prevDateTime
                    << " should be earlier than "
                    << earliestDateTime;
            break;
        }

        // create mappings
        int timeIndex = timePoints.size();
        int dataIndex;
        for (QPointer<QAbstractSeries> series : seriesList) {
            if (!series)
                continue;
            if (earliestSeriesItems.contains(series)) {
                dataIndex = currentIndices[series];
                currentIndices[series]++;
                dataToTimeIndices[series].push_back(timeIndex);
            } else {
                dataIndex = -1;
            }

            timeToDataIndices[series].push_back(dataIndex);
        }

        // assign weights
        TimePoint currentTimePoint({ .dateTime = earliestDateTime });
        if (timeIndex > 0) {
            auto weight = weightByTimeDelta(
                earliestDateTime,
                timePoints.back().dateTime
            );
            currentTimePoint.weight = weight;
            timeIndicesByWeight[weight].push_back(timeIndex);
            totalTimeDiff += earliestDateTime.toMSecsSinceEpoch()
                    - timePoints.back().dateTime.toMSecsSinceEpoch();
        }
        timePoints.push_back(currentTimePoint);

        prevDateTime = earliestDateTime;
    }

    if (cutTimeIndex < 1 && timePoints.size() > 1) {
        qint64 averageTimeDiff = qCeil(totalTimeDiff / (timePoints.size() - 1));
        QDateTime approxPrevDate = QDateTime::fromMSecsSinceEpoch(
            timePoints.at(0).dateTime.toMSecsSinceEpoch() - averageTimeDiff,
            timePoints.at(0).dateTime.timeZone()
        );
        auto weight = weightByTimeDelta(timePoints.at(0).dateTime, approxPrevDate);
        timePoints[0].weight = weight;
        timeIndicesByWeight[weight].push_front(0);
    }
}

int QTimeAxisPrivate::findCutTimeIndex(
    const QAbstractSeries *series,
    int leftIndex
) const {
    if (timePoints.empty()
        || (dataToTimeIndices[series].empty()
            && series->modelMapper()->empty())
        )
            return 0;

    if (leftIndex <= 0) {
        // Data is either cleared, prepended or added first time
        // if prepended, mapping will be pointing to the incorrect timePoint
        // do binary search
        QDateTime searchTime;
        if (!series->modelMapper()->empty()) {
            searchTime = series->modelMapper()->dateTime(0);
        } else {
            int timeIndex = dataToTimeIndices[series][0];
            if (timeIndex < 0 || timeIndex >= timePoints.size())
                return 0;
            searchTime = timePoints[timeIndex].dateTime;
        }

        int maxSearchIndex = !dataToTimeIndices[series].empty()
            ? dataToTimeIndices[series][0]
            : timePoints.size() - 1;

        auto timePointsIt = std::lower_bound(
            timePoints.begin(),
            timePoints.begin() + maxSearchIndex,
            searchTime,
            [](const TimePoint& timePoint, QDateTime value){
                return timePoint.dateTime < value;
            }
        );

        if (timePointsIt == timePoints.end())
            return 0;

        int cutTimeIndex = timePointsIt - timePoints.begin();
        return cutTimeIndex > 0 ? cutTimeIndex - 1 : 0;
    } else {
        if (dataToTimeIndices[series].empty())
            return 0;
        // if data is added to the existing data, the leftIndex
        // will point to the first item of not yet mapped data
        int dataIndex = qMin(
            leftIndex - 1,
            dataToTimeIndices[series].size() - 1
        );
        return dataToTimeIndices[series][dataIndex];
    }
    return 0;
}

int QTimeAxisPrivate::seekSeriesIndexFromTimeIndex(
    const QAbstractSeries* series,
    int timeIndex,
    bool seekForward
) const {
    if (!timeToDataIndices.contains(series)
        || timeIndex < 0
        || timeIndex >= timeToDataIndices[series].size()
    )
        return -1;
    int seriesIndex = -1;
    do {
        seriesIndex = timeToDataIndices[series][timeIndex];
        if (seriesIndex >= 0 && series->modelMapper()->isItemEmpty(seriesIndex))
                seriesIndex = -1;
        timeIndex = seekForward ? timeIndex + 1 : timeIndex - 1;
    } while (
        seriesIndex < 0
        && timeIndex > -1
        && timeIndex < timeToDataIndices[series].size()
    );
    return seriesIndex;
}

int QTimeAxisPrivate::seekSeriesNonEmptyIndex(
    const QAbstractSeries* series,
    int seriesIndex,
    bool seekForward
) const {
    int size = dataToTimeIndices[series].size();
    auto mapper = series->modelMapper();
    bool found = false;
    while (seekForward ? seriesIndex < size : seriesIndex > -1) {
        if (mapper->isItemEmpty(seriesIndex)) {
            seriesIndex = seekForward ? seriesIndex + 1 : seriesIndex - 1;
        } else {
            found = true;
            break;
        }
    }
    return found ? seriesIndex : -1;
}

int QTimeAxisPrivate::seriesFirstNonEmptyItemIndex(const QAbstractSeries* series) const
{
    return seekSeriesNonEmptyIndex(series, 0, true);
}

int QTimeAxisPrivate::seriesLastNonEmptyItemIndex(const QAbstractSeries* series) const
{
    int index = dataToTimeIndices[series].size() - 1;
    return seekSeriesNonEmptyIndex(series, index, false);
}

std::array<int, 2> QTimeAxisPrivate::seriesVisibleRange(
    const QAbstractSeries* series,
    bool extended
) const {
    int seriesSize = dataToTimeIndices[series].size();
    if (seriesSize <= 0 || !timeToDataIndices.contains(series))
        return { -1, -1 };

    int lastSeriesIndex = seriesLastNonEmptyItemIndex(series);
    if (lastSeriesIndex < 0)
        return { -1, -1 };

    int seriesLastTimeIndex = dataToTimeIndices[series][lastSeriesIndex];
    int leftTimeIndex = qMax(qCeil(visibleLogicalMin()), 0);
    if (seriesLastTimeIndex < leftTimeIndex)
        return { -1, lastSeriesIndex };

    int firstSeriesIndex = seriesFirstNonEmptyItemIndex(series);
    int seriesFirstTimeIndex = dataToTimeIndices[series][firstSeriesIndex];
    int rightTimeIndex = qMin(qFloor(visibleLogicalMax()), timePoints.size() - 1);
    if (seriesFirstTimeIndex > rightTimeIndex)
        return { firstSeriesIndex, -1 };

    leftTimeIndex = qMax(leftTimeIndex, seriesFirstTimeIndex);
    rightTimeIndex = qMin(rightTimeIndex, seriesLastTimeIndex);
    int leftSeriesIndex = seekSeriesIndexFromTimeIndex(series, leftTimeIndex, true);
    int rightSeriesIndex = seekSeriesIndexFromTimeIndex(series, rightTimeIndex, false);
    if (leftSeriesIndex > rightSeriesIndex)
        return { -1, -1 };

    if (extended) {
        if (leftSeriesIndex > 0)
            leftSeriesIndex -= 1;
        if (rightSeriesIndex < seriesSize - 1)
            rightSeriesIndex += 1;
    }
    return { leftSeriesIndex, rightSeriesIndex };
}

int QTimeAxisPrivate::seriesIndexToTimePointIndex(
    const QAbstractSeries* series,
    int index
) const {
    if (index < 0 || index >= dataToTimeIndices[series].size()) {
        Q_Q(const QTimeAxis);
        qmlWarning(q) << "series index " << index << " is out of range"
                << " seriesIndexToTimePointIndex()";
        return -1;
    }
    return dataToTimeIndices[series][index];
}

qreal QTimeAxisPrivate::seriesIndexToCoordinate(
    const QAbstractSeries* series,
    int index
) const {
    int timePointIndex = seriesIndexToTimePointIndex(series, index);
    return timePointIndex > -1 ? logicalToCoordinate(timePointIndex) : qQNaN();
}

qreal QTimeAxisPrivate::timeIndexToSeriesIndex(
    const QAbstractSeries* series,
    int index
) const {
    if (!timeToDataIndices.contains(series)
        || index < 0
        || index >= timeToDataIndices[series].size()
    )
        return -1;
    return timeToDataIndices[series][index];
}

int QTimeAxisPrivate::dateTimeToTimeIndex(const QDateTime& dateTime) const
{
    auto timePointsIt = std::upper_bound(
        timePoints.begin(), timePoints.end(), dateTime,
        [](QDateTime value, const TimePoint& timePoint){
            return value <= timePoint.dateTime;
        });
    if (timePointsIt == timePoints.end())
        return -1;
    return timePointsIt - timePoints.begin();
}

QString QTimeAxisPrivate::formatTimePoint(const TimePoint& timePoint) const
{
    auto type = weightToType(timePoint.weight);
    if (tickLabelFormatter.isCallable()) {
        int utcTimeStamp = (int)timePoint.dateTime.toUTC().toSecsSinceEpoch();
        QJSValue jsLabel = tickLabelFormatter.call({
            utcTimeStamp,
            type,
            locale.name()
        });
        if (!jsLabel.isString()) {
            Q_Q(const QTimeAxis);
            qmlWarning(q)
                << "The 'tickLabelFormatter' function doesn't return String";
            return "";
        }
        return jsLabel.toString();
    } else {
        QString format;
        switch (type)
        {
            case QTimeAxis::Year:
                format = "yyyy";
                break;
            case QTimeAxis::Month:
                format = "MMM";
                break;
            case QTimeAxis::DayOfMonth:
                format = "d";
                break;
            case QTimeAxis::Time:
                format = "hh:mm";
                break;
            case QTimeAxis::TimeWithSeconds:
                format = "hh:mm:ss";
                break;
            case QTimeAxis::TimeWithMilliseconds:
                format = "mm:ss.zzz";
                break;
            default:
                format = "d MMM `yy  hh:mm";
        }
        return locale.toString(timePoint.dateTime.toTimeZone(timeZone), format);
    }
}

void QTimeAxisPrivate::recomputeTickIndices(bool force)
{
    qreal min = visibleLogicalMin();
    if (!qIsFinite(min))
        return;
    qreal max = visibleLogicalMax();
    if (!qIsFinite(max))
        return;

    auto boldFont = font;
    boldFont.setBold(true);
    auto boldMetrics = QFontMetricsF(boldFont);
    qreal maxLabelWidth = 0;
    for (
        int i = qMax(0, qFloor(min));
        i <= qMin(timePoints.size() - 1, qCeil(max));
        i++
    ) {
        auto label = formatTimePoint(timePoints.at(i));
        auto bbox = boldMetrics.boundingRect(label);
        maxLabelWidth = qMax(maxLabelWidth, bbox.width());
    }

    maxLabelWidth += tickSpacing;
    int maxIndicesInTickSpan = qCeil(maxLabelWidth / barSpacing);

    if (!force
        && !tickIndices.empty()
        && m_maxIndicesInTickSpan == maxIndicesInTickSpan
    )
        return;

    m_maxIndicesInTickSpan = maxIndicesInTickSpan;
    tickIndices.clear();
    auto weights = timeIndicesByWeight.keys();
    std::sort(weights.begin(), weights.end(), std::greater<int>());

    for (const TimePointWeight& weight : weights) {
        QList<int> prevTickIndices = tickIndices;

        tickIndices.clear();

        int prevTickIndicesLength = prevTickIndices.size();
        int prevTickIndexPointer = 0;
        QList<int> currentWeight = timeIndicesByWeight[weight];
        int currentWeightLength = currentWeight.size();

        int rightIndex = INT_MAX / 2;
        int leftIndex = INT_MIN / 2;

        for (int i = 0; i < currentWeightLength; i++) {
            int currentIndex = currentWeight[i];

            while (prevTickIndexPointer < prevTickIndicesLength)
            {
                int lastIndex = prevTickIndices[prevTickIndexPointer];
                if (lastIndex < currentIndex) {
                    prevTickIndexPointer++;
                    tickIndices.push_back(lastIndex);
                    leftIndex = lastIndex;
                    rightIndex = INT_MAX / 2;
                } else {
                    rightIndex = lastIndex;
                    break;
                }
            }
            if (rightIndex - currentIndex >= maxIndicesInTickSpan
                && currentIndex - leftIndex >= maxIndicesInTickSpan) {
                    tickIndices.push_back(currentIndex);
                    leftIndex = currentIndex;
            }
        }
        for (; prevTickIndexPointer < prevTickIndicesLength; prevTickIndexPointer++) {
            tickIndices.push_back(prevTickIndices[prevTickIndexPointer]);
        }
    }
    timeAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    timeAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
}

qreal QTimeAxisPrivate::preferredHeight() const
{
    return fontMetrics.height() + ticksLength + padding;
}

QT_END_NAMESPACE
