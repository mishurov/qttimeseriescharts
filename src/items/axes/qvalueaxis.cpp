// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qvalueaxis_p.h"
#include "qtimeaxis_p.h"
#include <items/series/qabstractseries_p.h>
#include <datamodel/modelmappers.h>

QT_BEGIN_NAMESPACE

/*!
    \class QAutoScale
    \inheaderfile items/axes/qvalueaxis.h
    \inmodule QtTimeSeriesCharts
    \brief Configues autoscale properties of a value axis.

    If enabled scales the axis in order to fit vertically all connected series
    in the visible range according to the properties configured in this class.

    This class is used as a property of QValueAxis.
*/

/*!
    \qmltype AutoScale
    \nativetype QAutoScale
    \inqmlmodule QtTimeSeriesCharts
    \brief Configues autoscale properties of a value axis.

    If enabled scales the axis in order to fit vertically all connected series
    in the visible range according to the properties configured in this type.

    This type can not be instantiated directly, it is used as
    a property of ValueAxis.
*/

/*!
    \property QAutoScale::enabled
    \brief Enables or disables auto scale for the axis.

    If this property is set to \c false, the axis ticks are not scaled.

    The default value is \c false .
*/
/*!
    \qmlproperty bool AutoScale::enabled
    Enables or disables auto scale for the axis.

    If this property is set to \c false, the axis ticks are not scaled.

    The default value is \c false .
*/

/*!
    \property QAutoScale::marginTop
    \brief Top margin between the top edge of the axis and the highest series item.

    The value is defined as a proportion of the series height, it it is
    set to 0.2 then the margin will be 20% of the height.

    The default value is 0.0.
*/
/*!
    \qmlproperty real AutoScale::marginTop
    \brief Top margin between the top edge of the axis and the highest series item.

    The value is defined as a proportion of the series height, it it is
    set to 0.2 then the margin will be 20% of the height.

    The default value is 0.0.
*/

/*!
    \property QAutoScale::marginBottom
    \brief Top margin between the bottom edge of the axis and the lowest series item.

    The value is defined as a proportion of the series height, it it is
    set to 0.2 then the margin will be 20% of the height.

    The default value is 0.0.
*/
/*!
    \qmlproperty real AutoScale::marginBottom
    \brief Top margin between the top edge of the axis and the lowest series item.

    The value is defined as a proportion of the series height, it it is
    set to 0.2 then the margin will be 20% of the height.

    The default value is 0.0.
*/

/*!
    \property QAutoScale::animation
    \brief Configures auto scale animation of the series.

    Specifies the configuration of the axis auto scale animation.

    \sa QChartsAnimation
*/
/*!
    \qmlproperty ChartsAnimation AutoScale::animation
    Configures auto scale animation of the series.

    Specifies the configuration of the axis auto scale animation.

    \sa ChartsAnimation
*/

/*!
    \qmlsignal AutoScale::enabledChanged()
    This signal is emitted when the value of enabled changes.
*/

/*!
    \qmlsignal AutoScale::marginTopChanged()
    This signal is emitted when the top margin changes.
*/

/*!
    \qmlsignal AutoScale::marginBottomChanged()
    This signal is emitted when the bottom margin changes.
*/

/*!
    \qmlsignal AutoScale::animationChanged()
    This signal is emitted when animation changes.
*/

QAutoScale::QAutoScale(QObject* parent)
    : QAutoScale(*(new QAutoScalePrivate(this)), parent)
{
}

QAutoScale::QAutoScale(
    QAutoScalePrivate& d, QObject* parent
)
    : QObject(parent)
    , d_ptr(&d)
{
    d.animation.setParent(this);
    emit animationChanged();
}

QAutoScale::~QAutoScale() {}

bool QAutoScale::enabled() const
{
    Q_D(const QAutoScale);
    return d->enabled;
}

void QAutoScale::setEnabled(bool value)
{
    Q_D(QAutoScale);
    d->enabled = value;
    emit enabledChanged();
}

qreal QAutoScale::marginTop() const
{
    Q_D(const QAutoScale);
    return d->marginTop;
}

void QAutoScale::setMarginTop(qreal value)
{
    Q_D(QAutoScale);
    d->marginTop = value;
    emit marginTopChanged();
}

qreal QAutoScale::marginBottom() const
{
    Q_D(const QAutoScale);
    return d->marginBottom;
}

void QAutoScale::setMarginBottom(qreal value)
{
    Q_D(QAutoScale);
    d->marginBottom = value;
    emit marginBottomChanged();
}

QChartsAnimation* QAutoScale::animation()
{
    Q_D(QAutoScale);
    return &(d->animation);
}

/*!
    \qmlmethod void AutoScale::scale(bool animate)
    Performs the actual scaling of the axis. The \a animate argument
    can be used to disable animation when it is enabled in properties
    to scale series programmatically instantly, for example
    during initialisation.
*/
/*!
    Performs the actual scaling of the axis. The \a animate argument
    can be used to disable animation when it is enabled in properties
    to scale series programmatically instantly, for example
    during initialisation.
*/
void QAutoScale::scale(bool animate)
{
    Q_D(QAutoScale);
    d->scale(animate);
    auto a = qobject_cast<QValueAxis*>(parent());
    if (a) {
        emit a->contentHeightChanged();
        emit a->contentYChanged();
        emit a->visibleLogicalRangeChanged();
    }
}

QAutoScalePrivate::QAutoScalePrivate(QAutoScale* q)
    : q_ptr(q)
    , enabled(false)
    , marginTop(0)
    , marginBottom(0)
{
    animation.setEasingCurve(QEasingCurve::OutCubic);
}

void QAutoScalePrivate::scale(bool animate)
{
    Q_Q(QAutoScale);
    auto a = qobject_cast<QValueAxis*>(q->parent());
    auto ap = QValueAxisPrivate::get(a);
    qreal height = a->height();
    if (ap->seriesList.empty() || height <= 0)
        return;

    qreal min = qInf();
    qreal max = -qInf();

    bool isEmpty = true;
    bool isOutsideVisibleRange = true;
    QMap<QPointer<QAbstractSeries>, std::array<int, 2>> insideSeriesRanges;
    QMap<QPointer<QAbstractSeries>, std::array<int, 2>> leftOutsideSeriesRanges;
    QMap<QPointer<QAbstractSeries>, std::array<int, 2>> rightOutsideSeriesRanges;

    QMap<QPointer<QTimeAxis>, int> minRightTimeIndex;
    QMap<QPointer<QTimeAxis>, int> maxLeftTimeIndex;
    for (QPointer<QTimeAxis> timeAxis : ap->timeAxes()) {
        if (!timeAxis)
            continue;
        auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
        minRightTimeIndex[timeAxis] = timeAxisPrivate->timePoints.size();
        maxLeftTimeIndex[timeAxis] = -1;
    }
    for (QPointer<QAbstractSeries> series : ap->seriesList) {
        if (!series)
            continue;
        QPointer<QTimeAxis> timeAxis = series->timeAxis();
        if (!timeAxis || series->modelMapper()->empty())
            continue;
        isEmpty = false;
        auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
        auto seriesVisibleRange = timeAxisPrivate->seriesVisibleRange(
            series, false
        );
        int leftIndex = seriesVisibleRange.front();
        int rightIndex = seriesVisibleRange.back();
        if (leftIndex < 0 || rightIndex < 0) {
            if (leftIndex < 0 && rightIndex < 0)
                continue;
            bool isRightOutside = leftIndex >= 0;
            int minMaxIndex = leftIndex >= 0 ? leftIndex : rightIndex;
            int timeIndex = timeAxisPrivate->seriesIndexToTimePointIndex(
                series, minMaxIndex
            );
            if (isRightOutside
                ? timeIndex > minRightTimeIndex[timeAxis]
                : timeIndex < maxLeftTimeIndex[timeAxis]
            )
                continue;
            QMap<QPointer<QAbstractSeries>, std::array<int, 2>>&
                outsideSeriesRanges = isRightOutside
                    ? rightOutsideSeriesRanges : leftOutsideSeriesRanges;
            if (isRightOutside
                ? timeIndex < minRightTimeIndex[timeAxis]
                : timeIndex > maxLeftTimeIndex[timeAxis]
            ) {
                if (isRightOutside)
                    minRightTimeIndex[timeAxis] = timeIndex;
                else
                    maxLeftTimeIndex[timeAxis] = timeIndex;
                outsideSeriesRanges.clear();
            }
            outsideSeriesRanges.insert(series, {minMaxIndex, minMaxIndex});
            continue;
        }
        isOutsideVisibleRange = false;
        insideSeriesRanges.insert(series, seriesVisibleRange);
    }
    if (isEmpty)
        return;

    leftOutsideSeriesRanges.insert(rightOutsideSeriesRanges);
    QMap<QPointer<QAbstractSeries>, std::array<int, 2>>& seriesRanges
        = isOutsideVisibleRange
            ? leftOutsideSeriesRanges
            : insideSeriesRanges;
    for (QPointer<QAbstractSeries> series : seriesRanges.keys()) {
        if (!series)
            continue;
        int leftIndex = seriesRanges[series].front();
        int rightIndex = seriesRanges[series].back();
        auto seriesPrivate = QAbstractSeriesPrivate::get(series);
        auto minMax = seriesPrivate->minMaxValues(leftIndex, rightIndex);
        qreal baseValue = seriesPrivate->firstVisibleValue();
        qreal seriesMin = ap->valueToLogical(minMax.front(), baseValue);
        qreal seriesMax = ap->valueToLogical(minMax.back(), baseValue);
        min = qMin(min, seriesMin);
        max = qMax(max, seriesMax);
    }

    if (qIsInf(min) || qIsInf(max))
        return;

    qreal range = (max - min) / (1 - marginBottom - marginTop);
    min -= range * marginBottom;
    max += range * marginTop;

    if (min == ap->visibleLogicalMin() && max == ap->visibleLogicalMax())
        return;

    if (animate) {
        for (QPointer<QAbstractSeries> series : ap->seriesList) {
            if (!series)
                continue;
            auto seriesAnimation = series->autoScaleAnimation();
            if (!seriesAnimation->enabled())
                continue;
            auto seriesAnimationPrivate = QChartsAnimationPrivate::get(
                seriesAnimation
            );
            auto& va = seriesAnimationPrivate->variantAnimation;
            va.stop();
            auto p = va.currentValue().toPointF();
            qreal startMin = !p.isNull() ? p.x() : ap->visibleLogicalMin();
            qreal startMax = !p.isNull() ? p.y() : ap->visibleLogicalMax();
            va.setStartValue(QPointF(startMin, startMax));
            va.setEndValue(QPointF(min, max));
            va.start();
        }
    }

    if (animate && animation.enabled()) {
        auto animationPrivate = QChartsAnimationPrivate::get(&animation);
        auto& va = animationPrivate->variantAnimation;
        va.stop();
        va.setStartValue(QPointF(ap->visibleLogicalMin(), ap->visibleLogicalMax()));
        va.setEndValue(QPointF(min, max));
        va.start();
    } else {
        a->setVisibleLogicalMin(min);
        a->setVisibleLogicalMax(max);
    }
}

/*!
    \class QValueAxis
    \inheaderfile items/axes/qvalueaxis.h
    \inmodule QtTimeSeriesCharts
    \brief Renders value axis.

    Renders value axis. Value axis is always vertical.
*/

/*!
    \qmltype ValueAxis
    \nativetype QValueAxis
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractAxis
    \brief Renders value axis.

    Renders value axis. Value axis is always vertical.
*/

/*!
    \property QValueAxis::autoScale
    \brief Configures auto scale of the series.

    Specifies the configuration of the axis auto scale.

    \sa QAutoScale
*/
/*!
    \qmlproperty AutoScale ValueAxis::autoScale
    Configures auto scale of the series.

    Specifies the configuration of the axis auto scale.

    \sa AutoScale
*/

/*!
    \enum QValueAxis::ScaleMode
    Specifies the scale of the value axis.
    \value Normal The range changes linearly.
    \value Logarithmic The range changes logarithmically.
    \value Percentage Shows percentage values according the first visible value of the price scale. The first visible value is 0% in this mode. The axis is always auto scaled with animation turned off.
    \value IndexedTo100 The same as percentage mode, but the first value is moved to 100.
*/
/*!
    \property QValueAxis::scaleMode
    \brief Scale mode of the axis.

    Specifies the scale mode of the value axis.

    By default, the value is \c QValueAxis::Normal.
*/
/*!
    \qmlproperty QValueAxis::ScaleMode ValueAxis::scaleMode
    \qmlenumeratorsfrom QValueAxis::ScaleMode
    Scale mode of the axis.

    Specifies the scale mode of the value axis.

    By default, the value is \c ValueAxis.Normal.
*/


/*!
    \property QValueAxis::inverted
    \brief Inverts the value the axis.

    If this property is set to \c true , the axis renders values from lowest at
    the top of the axis to greatest at the bottom of the axis.

    The default value is \c false .
*/
/*!
    \qmlproperty bool ValueAxis::inverted
    Inverts the value the axis.

    If this property is set to \c true , the axis renders values from lowest at
    the top of the axis to greatest at the bottom of the axis.

    The default value is \c false .
*/

/*!
    \property QValueAxis::entireTextOnly
    \brief Renders a label only when the entire text is visible.

    If this property is set to \c true ,
    the labels with partially visible text are not rendered.

    The default value is \c false .
*/
/*!
    \qmlproperty bool ValueAxis::entireTextOnly
    Renders a label only when the entire text is visible.

    If this property is set to \c true ,
    the labels with partially visible text are not rendered.

    The default value is \c false .
*/

/*!
    \property QValueAxis::minimumWidth
    \brief The minimum with of the axis.

    The value limits the minimum width of the axis.

    \warning During the interaction with the axis, labels with long text
    may appear, the axis updates its actual minimum width and never decreases
    it when those labels disappear, it prevents the visual interface from
    "jumps" while zooming the axis.

    The default value is 0.0.
*/
/*!
    \qmlproperty real ValueAxis::minimumWidth
    \brief The minimum with of the axis.

    \warning During the interaction with the axis, labels with long text
    may appear, the axis updates its actual minimum width and never decreases
    it when those labels disappear, it prevents the visual interface from
    "jumps" while zooming the axis.

    The default value is 0.0.
*/

/*!
    \property QValueAxis::maximumWidth
    \brief The minimum with of the axis.

    The property limits the maximum width of the axis. With logarithmic
    scaling mode labels can have a very large width and will expand the axis
    width, this property prevents the axis from becoming too wide.

    The default value is 75.0.
*/
/*!
    \qmlproperty real ValueAxis::maximumWidth
    \brief The maximum with of the axis.

    The property limits the maximum width of the axis. With logarithmic
    scaling mode labels can have a very large width and will expand the axis
    width, this property prevents the axis from becoming too wide.

    The default value is 75.0.
*/

/*!
    \property QValueAxis::contentY
    \brief The Y coordinate of the highest value of all connected series.

    This value is transofrmed from the logical visible range, and
    maximum and minimum values of all the connected series. If modified
    it is transformed and modifes the visible logical range of the axis.

    \sa maxValue, minValue
*/
/*!
    \qmlproperty real ValueAxis::contentY
    The Y coordinate of the highest value of all connected series.

    This value is transofrmed from the logical visible range, and
    maximum and minimum values of all the connected series. If modified
    it is transformed and modifes the visible logical range of the axis.

    \sa maxValue, minValue
*/

/*!
    \property QValueAxis::contentHeight
    \brief The height of all connected series.

    This value is transofrmed from the logical visible range, and
    maximum and minimum values of all the connected series. If modified
    it is transformed and modifes the visible logical range of the axis.

    \sa maxValue, minValue
*/
/*!
    \qmlproperty real ValueAxis::contentHeight
    The height of all connected series.

    This value is transofrmed from the logical visible range, and
    maximum and minimum values of all the connected series. If modified
    it is transformed and modifes the visible logical range of the axis.

    \sa maxValue, minValue
*/

/*!
    \property QValueAxis::labelDecimalPlaces
    \brief The number of digits after the decimal point.

    Floating point numbers can be very long it limits the number of
    digits after the decimal point or if the value is set 0, it removes
    the decimal part entirely and shows numbers as integers.

    The default value is 2.
*/
/*!
    \qmlproperty int ValueAxis::labelDecimalPlaces
    The number of digits after the decimal point.

    Floating point numbers can be very long it limits the number of
    digits after the decimal point or if the value is set 0, it removes
    the decimal part entirely and shows numbers as integers.

    The default value is 2.
*/

/*!
    \property QValueAxis::minValue
    \brief The minimum value of all connected series.

    It is computed from the all the series connected to the axis.
*/
/*!
    \qmlproperty real ValueAxis::minValue
    The minimum value of all connected series.

    It is computed from the all the series connected to the axis.
*/

/*!
    \property QValueAxis::maxValue
    \brief The maximum value of all connected series.

    It is computed from the all the series connected to the axis.
*/
/*!
    \qmlproperty real ValueAxis::maxValue
    The maximum value of all connected series.

    It is computed from the all the series connected to the axis.
*/

/*!
    \qmlsignal ValueAxis::autoScaleChanged()
    This signal is emitted when animation changes.
*/

/*!
    \qmlsignal ValueAxis::scaleModeChanged()
    This signal is emitted when scale mode changes.
*/

/*!
    \qmlsignal ValueAxis::invertedChanged()
    This signal is emitted when inverted changes.
*/

/*!
    \qmlsignal ValueAxis::entireTextOnlyChanged()
    This signal is emitted when the value of entireTextOnly changes.
*/

/*!
    \qmlsignal ValueAxis::minimumWidthChanged()
    This signal is emitted when the minimum width changes.
*/

/*!
    \qmlsignal ValueAxis::maximumWidthChanged()
    This signal is emitted when the maximum width changes.
*/

/*!
    \qmlsignal ValueAxis::contentYChanged()
    This signal is emitted when the content Y changes.
*/

/*!
    \qmlsignal ValueAxis::contentHeightChanged()
    This signal is emitted when the content Height changes.
*/

/*!
    \qmlsignal ValueAxis::labelDecimalPlacesChanged()
    This signal is emitted when the value of labelDecimalPlaces changes.
*/

/*!
    \qmlsignal ValueAxis::minValueChanged()
    This signal is emitted when the minimum value of all connected series changes.
*/

/*!
    \qmlsignal ValueAxis::maxValueChanged()
    This signal is emitted when the maximum value of all connected series changes.
*/

QValueAxis::QValueAxis(QQuickItem* parent)
    : QAbstractAxis(*new QValueAxisPrivate(this), parent)
{
    autoScale()->setParent(this);

    connect(
        this, &QAbstractAxis::fontChanged,
        this, &QValueAxis::updateImplicitWidth
    );
    connect(
        this, &QAbstractAxis::ticksLengthChanged,
        this, &QValueAxis::updateImplicitWidth
    );
    connect(
        this, &QAbstractAxis::paddingChanged,
        this, &QValueAxis::updateImplicitWidth
    );
    connect(
        this, &QAbstractAxis::widthChanged,
        this, [this]() {
            Q_D(QValueAxis);
            d->valueAxisRenderer.markBorderDirty(QSGNode::DirtyGeometry);
        }
    );
    connect(
        this, &QAbstractAxis::heightChanged,
        this, [this]() {
            Q_D(QValueAxis);
            d->valueAxisRenderer.markBorderDirty(QSGNode::DirtyGeometry);
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QValueAxis::contentYChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QValueAxis::contentHeightChanged,
        this, [this]() {
            emit visibleLogicalRangeChanged();
        }
    );
    connect(
        this, &QAbstractAxis::visibleLogicalRangeChanged,
        this, [this]() {
            Q_D(QValueAxis);
            d->recomputeTickLogicals();
            updateImplicitWidth();
            update();
        }
    );

    auto asa = autoScale()->animation();
    connect(
        asa, &QChartsAbstractAnimation::valueChanged,
        this, [this, asa](const QVariant &value) {
            if (!asa->enabled())
                return;
            const QPointF &pointRange = value.toPointF();
            if (pointRange.isNull())
                return;
            setVisibleLogicalMin(pointRange.x());
            setVisibleLogicalMax(pointRange.y());
            emit visibleLogicalRangeChanged();
            update();
        }
    );

    emit autoScaleChanged();
}

void QValueAxis::componentComplete()
{
    QAbstractAxis::componentComplete();

    Q_D(QValueAxis);
    setImplicitWidth(d->preferredWidth());
}

QAutoScale* QValueAxis::autoScale()
{
    Q_D(QValueAxis);
    return &(d->autoScale);
}

QValueAxis::ScaleMode QValueAxis::scaleMode() const
{
    Q_D(const QValueAxis);
    return d->scaleMode;
}

void QValueAxis::setScaleMode(QValueAxis::ScaleMode value)
{
    Q_D(QValueAxis);
    d->scaleMode = value;
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    emit scaleModeChanged();
}

bool QValueAxis::inverted() const
{
    Q_D(const QValueAxis);
    return d->inverted;
}

void QValueAxis::setInverted(bool value)
{
    Q_D(QValueAxis);
    d->inverted = value;
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    emit invertedChanged();
}

bool QValueAxis::entireTextOnly() const
{
    Q_D(const QValueAxis);
    return d->entireTextOnly;
}

void QValueAxis::setEntireTextOnly(bool value)
{
    Q_D(QValueAxis);
    d->entireTextOnly = value;
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    emit entireTextOnlyChanged();
}

qreal QValueAxis::minimumWidth() const
{
    Q_D(const QValueAxis);
    return d->minimumWidth;
}

void QValueAxis::setMinimumWidth(qreal value)
{
    Q_D(QValueAxis);
    if (value > d->maximumWidth)
        qmlWarning(this) << "Minimum width value is larger than maximum width";
    d->minimumWidth = qMin(value, d->maximumWidth);
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markBorderDirty(QSGNode::DirtyGeometry);
    emit minimumWidthChanged();
}

qreal QValueAxis::maximumWidth() const
{
    Q_D(const QValueAxis);
    return d->maximumWidth;
}

void QValueAxis::setMaximumWidth(qreal value)
{
    Q_D(QValueAxis);
    if (value < d->minimumWidth)
        qmlWarning(this) << "Maximum width value is smaller than minimum width";
    d->maximumWidth = qMax(value, d->minimumWidth);
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
    d->valueAxisRenderer.markBorderDirty(QSGNode::DirtyGeometry);
    emit maximumWidthChanged();
}

int QValueAxis::labelDecimalPlaces() const
{
    Q_D(const QValueAxis);
    return d->labelDecimalPlaces;
}

void QValueAxis::setLabelDecimalPlaces(int value)
{
    Q_D(QValueAxis);
    d->labelDecimalPlaces = value;
    d->valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    emit labelDecimalPlacesChanged();
}

qreal QValueAxis::contentY() const
{
    Q_D(const QValueAxis);
    return d->contentY();
}

void QValueAxis::setContentY(qreal value)
{
    Q_D(QValueAxis);
    d->setContentY(value);
    emit contentYChanged();
}

qreal QValueAxis::contentHeight() const
{
    Q_D(const QValueAxis);
    return d->contentHeight();
}

void QValueAxis::setContentHeight(qreal value)
{
    Q_D(QValueAxis);
    d->setContentHeight(value);
    emit contentHeightChanged();
}

qreal QValueAxis::minValue() const
{
    Q_D(const QValueAxis);
    return d->minValue;
}

qreal QValueAxis::maxValue() const
{
    Q_D(const QValueAxis);
    return d->maxValue;
}

/*!
    \reimp
*/
QString QValueAxis::logicalToLabel(qreal logical) const
{
    Q_D(const QValueAxis);
    return d->logicalToLabel(logical);
}

/*!
    \reimp
*/
qreal QValueAxis::logicalToCoordinate(qreal logical) const
{
    Q_D(const QValueAxis);
    return d->logicalToCoordinate(logical);
}

/*!
    \reimp
*/
qreal QValueAxis::coordinateToLogical(qreal coordinate) const
{
    Q_D(const QValueAxis);
    return d->coordinateToLogical(coordinate);
}

void QValueAxis::updateImplicitWidth()
{
    Q_D(QValueAxis);
    d->updateImplicitWidth();
}

QValueAxisPrivate::QValueAxisPrivate(QValueAxis* q)
    : QAbstractAxisPrivate(q)
    , scaleMode(QValueAxis::Normal)
    , inverted(false)
    , entireTextOnly(false)
    , minimumWidth(0)
    , maximumWidth(75)
    , labelDecimalPlaces(2)
    , minValue(qInf())
    , maxValue(-qInf())
    , m_prevPreferredWidth(-qInf())
    , m_visibleLogicalMin(-1.0)
    , m_visibleLogicalMax(1.0)
{
    tickSpacing = 10;
    m_reNegativeZero.setPattern("-0[0\\.,\\ ]+");
}

QAbstractRenderer* QValueAxisPrivate::renderer()
{
    return &valueAxisRenderer;
}

qreal QValueAxisPrivate::visibleLogicalMin() const {
    return m_visibleLogicalMin;
}

void QValueAxisPrivate::setVisibleLogicalMin(qreal value) {
    m_visibleLogicalMin = value;
}

qreal QValueAxisPrivate::visibleLogicalMax() const {
    return m_visibleLogicalMax;
}

void QValueAxisPrivate::setVisibleLogicalMax(qreal value) {
    m_visibleLogicalMax = value;
}

void QValueAxisPrivate::setVisibleLogicalRange(qreal min, qreal max) {
    m_visibleLogicalMin = min;
    m_visibleLogicalMax = max;
}

qreal QValueAxisPrivate::contentY() const
{
    Q_Q(const QValueAxis);
    auto minMax = logicalMinMax();
    qreal range = visibleLogicalMax() - visibleLogicalMin();
    qreal raw = inverted
        ? (visibleLogicalMin() - minMax.front()) * q->height() / -range
        : (visibleLogicalMax() - minMax.back()) * q->height() / range;
    return std::round(raw * k_pixelRounding) / k_pixelRounding;
}

void QValueAxisPrivate::setContentY(qreal value)
{
    Q_Q(QValueAxis);
    qreal pixelsDelta = value - contentY();
    qreal unitsPerPixel = (visibleLogicalMax() - visibleLogicalMin()) / q->height();
    qreal unitsDelta = pixelsDelta * unitsPerPixel;
    if (inverted)
        unitsDelta = -unitsDelta;
    q->setVisibleLogicalMin(visibleLogicalMin() + unitsDelta);
    q->setVisibleLogicalMax(visibleLogicalMax() + unitsDelta);
}

qreal QValueAxisPrivate::contentHeight() const
{
    Q_Q(const QValueAxis);
    auto minMax = logicalMinMax();
    qreal range = minMax.back() - minMax.front();
    qreal raw = range * q->height() / (visibleLogicalMax() - visibleLogicalMin());
    return std::round(raw * k_pixelRounding) / k_pixelRounding;
}

void QValueAxisPrivate::setContentHeight(qreal value)
{
    Q_Q(QValueAxis);
    qreal pixelsSemiDelta = (contentHeight() - value) * 0.5;
    qreal unitsPerPixel = (visibleLogicalMax() - visibleLogicalMin()) / q->height();
    qreal unitsSemiDelta = pixelsSemiDelta * unitsPerPixel;
    q->setVisibleLogicalMin(visibleLogicalMin() - unitsSemiDelta);
    q->setVisibleLogicalMax(visibleLogicalMax() + unitsSemiDelta);
}

QString QValueAxisPrivate::logicalToLabel(qreal logical) const
{
    qreal displayValue = logical;
    if (scaleMode == QValueAxis::Logarithmic)
        displayValue = logicalToValue(logical, qQNaN());
    return formatValue(displayValue);
}

void QValueAxisPrivate::onSeriesChanged() {
    Q_Q(QValueAxis);
    updateMinMax();
    emit q->minValueChanged();
    emit q->maxValueChanged();
    emit q->contentYChanged();
    emit q->contentHeightChanged();
    q->setImplicitWidth(preferredWidth());
    recomputeTickLogicals();
}

void QValueAxisPrivate::onSeriesDataChanged(
    QAbstractSeries* series,
    int leftIndex,
    int rightIndex
) {
    Q_Q(QValueAxis);
    updateMinMax();
    emit q->minValueChanged();
    emit q->maxValueChanged();
    emit q->contentYChanged();
    emit q->contentHeightChanged();
    q->setImplicitWidth(preferredWidth());
    recomputeTickLogicals();
}

void QValueAxisPrivate::updateMinMax()
{
    auto min = qInf();
    auto max = -qInf();
    for (auto& series : seriesList) {
        if (series.isNull())
            continue;
        auto seriesPrivate = QAbstractSeriesPrivate::get(series);
        auto minMax = seriesPrivate->minMaxValues(
            0,
            series->modelMapper()->size() - 1
        );
        min = qMin(min, minMax.front());
        max = qMax(max, minMax.back());
    }
    minValue = min;
    maxValue = max;
}

std::array<qreal, 2> QValueAxisPrivate::logicalMinMax() const
{
    if (scaleMode == QValueAxis::Normal) {
        return { minValue, maxValue };
    } else if (scaleMode == QValueAxis::Logarithmic) {
        return {
            valueToLogical(minValue, qQNaN()),
            valueToLogical(maxValue, qQNaN())
        };
    } else {
        if (seriesList.empty())
            return { qQNaN(), qQNaN() };
        qreal minLogical = qInf();
        qreal maxLogical = -qInf();
        for (auto& series : seriesList) {
            if (!series)
                continue;
            auto seriesPrivate = QAbstractSeriesPrivate::get(series);
            qreal baseValue = seriesPrivate->firstVisibleValue();
            if (!qIsFinite(baseValue))
                continue;
            qreal seriesMin = seriesPrivate->minValue;
            qreal seriesMax = seriesPrivate->maxValue;
            minLogical = qMin(valueToLogical(seriesMin, baseValue), minLogical);
            maxLogical = qMax(valueToLogical(seriesMax, baseValue), maxLogical);
        }
        if (!qIsFinite(minLogical) || !qIsFinite(maxLogical))
                return { qQNaN(), qQNaN() };
        return { minLogical, maxLogical };
    }
}

qreal QValueAxisPrivate::logicalToValue(qreal logical, qreal baseValue) const
{
    if (scaleMode == QValueAxis::Normal)
        return logical;

    if ((scaleMode == QValueAxis::Percentage
         || scaleMode == QValueAxis::IndexedTo100)
        && qIsNaN(baseValue)
    ) {
        Q_Q(const QValueAxis);
        qmlWarning(q) << "baseValue is NaN";
    }

    if (scaleMode == QValueAxis::Logarithmic) {
        qreal m = qAbs(logical);
        if (m < k_epsilon)
            return 0;
        qreal res = std::pow(10, m - k_logicalOffset) - k_coordOffset;
        return logical < 0 ? -res : res;
    } else if (scaleMode == QValueAxis::Percentage) {
        if (baseValue < 0)
            logical = -logical;
        return (logical / 100) * baseValue + baseValue;
    } else if (scaleMode == QValueAxis::IndexedTo100) {
        logical -= 100;
        if (baseValue < 0)
            logical = -logical;
        return (logical / 100) * baseValue + baseValue;
    }
    return logical;
}

qreal QValueAxisPrivate::valueToLogical(qreal value, qreal baseValue) const
{
    if (scaleMode == QValueAxis::Normal)
        return value;

    if ((scaleMode == QValueAxis::Percentage
         || scaleMode == QValueAxis::IndexedTo100)
        && qIsNaN(baseValue)
    ) {
        Q_Q(const QValueAxis);
        qmlWarning(q) << "baseValue is NaN";
    }

    if (scaleMode == QValueAxis::Logarithmic) {
        qreal m = qAbs(value);
        if (m < k_epsilon)
            return 0;
        qreal res = std::log10(m + k_coordOffset) + k_logicalOffset;
        return value < 0 ? -res : res;
    } else if (scaleMode == QValueAxis::Percentage) {
        qreal result = 100 * (value - baseValue) / baseValue;
        return (baseValue < 0 ? -result : result);
    } else if (scaleMode == QValueAxis::IndexedTo100) {
        qreal result = 100 * (value - baseValue) / baseValue + 100;
        return (baseValue < 0 ? -result : result);
    }
    return value;
}


qreal QValueAxisPrivate::logicalToCoordinate(qreal logical) const
{
    if (!qIsFinite(logical)
        || !qIsFinite(visibleLogicalMin())
        || !qIsFinite(visibleLogicalMax()))
        return qQNaN();

    Q_Q(const QValueAxis);
    qreal height = q->height();
    return mapRanges(
        logical,
        inverted ? 0 : height,
        inverted ? height : 0,
        visibleLogicalMin(),
        visibleLogicalMax()
    );
}

qreal QValueAxisPrivate::coordinateToLogical(qreal coordinate) const
{
    if (!qIsFinite(coordinate)
        || !qIsFinite(visibleLogicalMin())
        || !qIsFinite(visibleLogicalMax()))
        return qQNaN();

    Q_Q(const QValueAxis);
    qreal height = q->height();
    return mapRanges(
        coordinate,
        visibleLogicalMin(),
        visibleLogicalMax(),
        inverted ? 0 : height,
        inverted ? height : 0
    );
}

qreal QValueAxisPrivate::valueToCoordinate(qreal value, qreal baseValue) const
{
    if (!qIsFinite(value) || !qIsFinite(minValue) || !qIsFinite(maxValue))
        return qQNaN();
    return valueToCoordinate(value, baseValue, visibleLogicalMin(), visibleLogicalMax());
}

qreal QValueAxisPrivate::valueToCoordinate(qreal value, qreal baseValue, qreal min, qreal max) const
{
    if (!qIsFinite(value) || !qIsFinite(min) || !qIsFinite(max))
        return qQNaN();
    Q_Q(const QValueAxis);
    qreal height = q->height();
    qreal logical = valueToLogical(value, baseValue);
    return mapRanges(
        logical,
        inverted ? 0 : height,
        inverted ? height : 0,
        min,
        max
    );
}

qreal QValueAxisPrivate::coordinateToValue(qreal coordinate, qreal baseValue) const
{
    if (!qIsFinite(coordinate))
        return qQNaN();
    qreal logical = coordinateToLogical(coordinate);
    return logicalToValue(logical, baseValue);
}

QList<QPointer<QTimeAxis>> QValueAxisPrivate::timeAxes() const {
    QList<QPointer<QTimeAxis>> axes;
    for (QPointer<QAbstractSeries> series : seriesList) {
        if (!series)
            continue;
        QPointer<QTimeAxis> timeAxis = series->timeAxis();
        if (!axes.contains(timeAxis))
            axes.append(timeAxis);
    }
    return axes;
}

QString QValueAxisPrivate::formatValue(qreal value) const
{
    auto formatter = tickLabelFormatter;
    QString label;
    if (tickLabelFormatter.isCallable()) {
        QJSValue jsLabel = tickLabelFormatter.call({value, locale.name()});
        if (!jsLabel.isString()) {
            Q_Q(const QValueAxis);
            qmlWarning(q)
                << "The 'tickLabelFormatter' function doesn't return String";
            return "";
        }
        label = jsLabel.toString();
    } else {
        label = locale.toString(value);
        label = labelDecimalPlaces > 0
            ? locale.toString(value, 'f', labelDecimalPlaces)
            : locale.toString((long)qRound(value));
        if (scaleMode == QValueAxis::Percentage)
            label += locale.percent();
    }
    if (m_reNegativeZero.match(label).hasMatch())
        label.removeFirst();
    return label;
}

void QValueAxisPrivate::recomputeTickLogicals()
{
    tickLogicals.clear();
    Q_Q(QValueAxis);
    qreal height = q->height();

    qreal bottom = coordinateToLogical(height - 1);
    qreal top = coordinateToLogical(0);

    if (scaleMode == QValueAxis::Logarithmic) {
        bottom = logicalToValue(bottom, qQNaN());
        top = logicalToValue(top, qQNaN());
    }

    qreal extraMargin = entireTextOnly
            ? fontMetrics.capHeight() * 0.5
            : 0;
    qreal minCoord = extraMargin;
    qreal maxCoord = height - 1 - extraMargin;

    qreal high = qMax(bottom, top);
    qreal low = qMin(bottom, top);
    if (high == low)
        return;

    qreal minTickHeight = qCeil(fontMetrics.capHeight() + tickSpacing);

    qreal span = calculateTickSpan(high, low, minTickHeight);
    qreal mod = std::fmod(high, span);
    mod += mod < 0 ? span : 0;

    int sign = (high >= low) ? 1 : -1;
    qreal prevCoord = qQNaN();

    for (qreal logical = high - mod; logical > low; logical -= span) {
        qreal adjusted = logical;
        if (scaleMode == QValueAxis::Logarithmic)
            adjusted = valueToLogical(logical, qQNaN());
        qreal coord = logicalToCoordinate(adjusted);

        if (!qIsNaN(prevCoord) && qAbs(coord - prevCoord) < minTickHeight)
            continue;

        if (coord < minCoord || coord > maxCoord)
            continue;

        tickLogicals.push_back(
            scaleMode == QValueAxis::Logarithmic ? adjusted : logical
        );
        prevCoord = coord;
        if (scaleMode == QValueAxis::Logarithmic) {
            span = calculateTickSpan(logical * sign, low, minTickHeight);
        }
    }

    valueAxisRenderer.markTicksDirty(QSGNode::DirtyGeometry);
    valueAxisRenderer.markLabelsDirty(QSGNode::DirtyGeometry);
}

qreal QValueAxisPrivate::calculateTickSpanVariation(
    const QList<qreal>&integralDividers,
    qreal high,
    qreal low,
    qreal maxTickSpan
) const {
    qreal base = qPow(10, labelDecimalPlaces);
    qreal minMovement = (base == 0) ? (0) : (1.0 / base);
    qreal resultTickSpan = qPow(10, qMax(0, qCeil(std::log10(high - low))));
    int index = 0;
    qreal c = integralDividers.front();

    while (true)
    {
        bool resultTickSpanLargerMinMovement = (
            (minMovement - resultTickSpan) <= k_epsilon
            && resultTickSpan > (minMovement + k_epsilon)
        );
        bool resultTickSpanLargerMaxTickSpan =
            (maxTickSpan * c - resultTickSpan) <= k_epsilon;
        bool resultTickSpanLarger1 = (1 - resultTickSpan) <= k_epsilon;
        bool haveToContinue = (
            resultTickSpanLargerMinMovement
            && resultTickSpanLargerMaxTickSpan
            && resultTickSpanLarger1
        );
        if (!haveToContinue)
            break;
        resultTickSpan /= c;
        c = integralDividers[++index % integralDividers.size()];
    }

    if (resultTickSpan <= (minMovement + k_epsilon))
        resultTickSpan = minMovement;

    resultTickSpan = qMax(1.0, resultTickSpan);

    if ((k_fractionalDividers.size() > 0) && resultTickSpan - 1 < k_epsilon) {
        index = 0;
        c = k_fractionalDividers.front();
        while (
            (maxTickSpan * c - resultTickSpan) <= k_epsilon
            && resultTickSpan > (minMovement + k_epsilon)
        ) {
            resultTickSpan /= c;
            c = k_fractionalDividers[++index % k_fractionalDividers.size()];
        }
    }
    return resultTickSpan;
}

qreal QValueAxisPrivate::calculateTickSpan(
    qreal high,
    qreal low,
    qreal minTickHeight
) const {
    Q_Q(const QValueAxis);

    if (high < low) {
        qmlWarning(q) << "CalculateTickSpan: high < low";
        return qQNaN();
    }
    qreal maxTickSpan = (high - low) * minTickHeight / q->height();

    return std::min({
        calculateTickSpanVariation({ 2, 2.5, 2 }, high, low, maxTickSpan),
        calculateTickSpanVariation({ 2, 2, 2.5 }, high, low, maxTickSpan),
        calculateTickSpanVariation({ 2.5, 2, 2 }, high, low, maxTickSpan)
    });
}


void QValueAxisPrivate::pan(qreal offset)
{
    if (visibleLogicalMax() - visibleLogicalMin() == 0)
        return;
    Q_Q(QValueAxis);
    if (inverted)
        offset *= -1;
    qreal unitsPerPixel = (visibleLogicalMax() - visibleLogicalMin()) / q->height();
    qreal unitOffet = offset * unitsPerPixel;
    q->setVisibleLogicalMin(visibleLogicalMin() + unitOffet);
    q->setVisibleLogicalMax(visibleLogicalMax() + unitOffet);
    emit q->contentYChanged();
}

void QValueAxisPrivate::zoom(qreal scale, qreal position)
{
    if (visibleLogicalMax() - visibleLogicalMin() == 0)
        return;
    Q_Q(QValueAxis);
    qreal pivot;
    if (qIsNaN(position)) {
        pivot = (visibleLogicalMax() + visibleLogicalMin()) * 0.5;
    } else {
        pivot = coordinateToLogical(position);
    }
    qreal minDelta = visibleLogicalMin() - pivot;
    qreal maxDelta = visibleLogicalMax() - pivot;
    minDelta /= scale;
    maxDelta /= scale;
    q->setVisibleLogicalMin(pivot + minDelta);
    q->setVisibleLogicalMax(pivot + maxDelta);
    emit q->contentYChanged();
    emit q->contentHeightChanged();
}

void QValueAxisPrivate::updateImplicitWidth()
{
    qreal prefWidth = qMax(preferredWidth(), minimumWidth);
    prefWidth = qMin(prefWidth, maximumWidth);
    prefWidth = qMax(prefWidth, m_prevPreferredWidth);
    Q_Q(QValueAxis);
    q->setImplicitWidth(prefWidth);
    m_prevPreferredWidth = prefWidth;
}

qreal QValueAxisPrivate::preferredWidth() const
{
    if (!qIsFinite(visibleLogicalMin()) || !qIsFinite(visibleLogicalMax()))
        return m_prevPreferredWidth;
    qreal displayMin = visibleLogicalMin();
    qreal displayMax = visibleLogicalMax();
    if (scaleMode == QValueAxis::Logarithmic) {
        displayMin = logicalToValue(visibleLogicalMin(), qQNaN());
        displayMax = logicalToValue(visibleLogicalMax(), qQNaN());
    }
    auto minLabel = formatValue(displayMin);
    auto maxLabel = formatValue(displayMax);
    qreal minLabelWidth = fontMetrics.boundingRect(minLabel).width();
    qreal maxLabelWidth = fontMetrics.boundingRect(maxLabel).width();
    // TODO use function, it is used in the renderer too, check time axis
    qreal offsetX = drawTicks ? 5 : 8;
    return qMax(minLabelWidth, maxLabelWidth) + offsetX + ticksLength + padding;
}

QT_END_NAMESPACE
