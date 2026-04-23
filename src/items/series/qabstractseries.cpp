// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractseries_p.h"
#include <datamodel/modelmappers.h>
#include <items/axes/qvalueaxis_p.h>
#include <items/axes/qtimeaxis_p.h>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QAbstractSeries
    \inheaderfile items/series/qabstractseries.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all series QML types.

    The visual representation of the series is configurend by
    the representation property and configuration of
    the corresponding appearance properties.

    Specific inherited classes are used instead of the base class.
*/

/*!
    \qmltype AbstractSeries
    \nativetype QAbstractSeries
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractRenderable
    \brief Base type for all series types.

    The visual representation of the series is configurend by
    the representation property and configuration of
    the corresponding appearance properties.

    This type can not be instantiated directly.
*/

/*!
    \property QAbstractSeries::timeAxis
    \brief Time axis of the series.

    Specifies the time axis of the series

    \sa QTimeAxis
*/
/*!
    \qmlproperty TimeAxis AbstractSeries::timeAxis
    Time axis of the series.

    Specifies the time axis of the series

    \sa TimeAxis
*/

/*!
    \property QAbstractSeries::valueAxis
    \brief Value axis of the series.

    Specifies the value axis of the series

    \sa QValueAxis
*/
/*!
    \qmlproperty ValueAxis AbstractSeries::valueAxis
    Value axis of the series.

    Specifies the value axis of the series

    \sa ValueAxis
*/

/*!
    \enum QAbstractSeries::Representation
    Specifies the representation of the series.
    \value Line Series rendered as line.
    \value Area Series rendered as area.
    \value Histogram Series rendered as histogram.
    \value Candlesticks Series rendered as candlesticks.
*/
/*!
    \property QAbstractSeries::representation
    \brief Representation of the series.

    Specifies how series is represented.
*/
/*!
    \qmlproperty QAbstractSeries::Representation AbstractSeries::representation
    \qmlenumeratorsfrom QAbstractSeries::Representation
    Representation of the series.

    Specifies how series is represented.
*/

/*!
    \property QAbstractSeries::lineAppearance
    \brief Configures line appearance of the series.

    Specifies the configuration the series rendered as line.

    \sa QLineAppearance
*/
/*!
    \qmlproperty LineAppearance AbstractSeries::lineAppearance
    Configures line appearance of the series.

    Specifies the configuration the series rendered as line.

    \sa LineAppearance
*/

/*!
    \property QAbstractSeries::areaAppearance
    \brief Configures area appearance of the series.

    Specifies the configuration the series rendered as area.

    \sa QAreaAppearance
*/
/*!
    \qmlproperty AreaAppearance AbstractSeries::areaAppearance
    Configures area appearance of the series.

    Specifies the configuration the series rendered as area.

    \sa AreaAppearance
*/

/*!
    \property QAbstractSeries::histogramAppearance
    \brief Configures histogram appearance of the series.

    Specifies the configuration the series rendered as histogram.

    \sa QHistogramAppearance
*/
/*!
    \qmlproperty HistogramAppearance AbstractSeries::histogramAppearance
    Configures histogram appearance of the series.

    Specifies the configuration the series rendered as histogram.

    \sa HistogramAppearance
*/

/*!
    \property QAbstractSeries::autoScaleAnimation
    \brief Configures auto scale animation of the series.

    Specifies the configuration of the series auto scale animation.
    It can be used for parallax effect, when different series scale
    with different timing from each other and the axis auto scale.

    \sa QChartsAnimation
*/
/*!
    \qmlproperty ChartsAnimation AbstractSeries::autoScaleAnimation
    Configures auto scale animation of the series.

    Specifies the configuration of the series auto scale animation.
    It can be used for parallax effect, when different series scale
    with different timing from each other and the axis auto scale.

    \sa ChartsAnimation
*/

/*!
    \property QAbstractSeries::dataResizeAnimation
    \brief Configures data resize animation of the series.

    Specifies the configuration the series data resize animation.

    \sa QDataResizeAnimation
*/
/*!
    \qmlproperty DataResizeAnimation AbstractSeries::dataResizeAnimation
    Configures data resize animation of the series.

    Specifies the configuration the series data resize animation.

    \sa DataResizeAnimation
*/

/*!
    \property QAbstractSeries::lastValueAnimation
    \brief Configures last value animation of the series.

    Specifies the configuration the series last value animation.

    \sa QChartsAnimation
*/
/*!
    \qmlproperty ChartsAnimation AbstractSeries::lastValueAnimation
    Configures last value animation of the series.

    Specifies the configuration the series last value animation.

    \sa ChartsAnimation
*/

/*!
    \qmlsignal AbstractSeries::timeAxisChanged()
    This signal is emitted when timeAxis changes.
*/

/*!
    \qmlsignal AbstractSeries::valueAxisChanged()
    This signal is emitted when valueAxis changes.
*/

/*!
    \qmlsignal AbstractSeries::representationChanged()
    This signal is emitted when representation changes.
*/

/*!
    \qmlsignal AbstractSeries::lineAppearanceChanged()
    This signal is emitted when line appearance changes.
*/

/*!
    \qmlsignal AbstractSeries::areaAppearanceChanged()
    This signal is emitted when area appearance changes.
*/

/*!
    \qmlsignal AbstractSeries::historgramAppearanceChanged()
    This signal is emitted when histogram appearance changes.
*/

/*!
    \qmlsignal AbstractSeries::autoScaleAnimationChanged()
    This signal is emitted when auto scale animation changes.
*/

/*!
    \qmlsignal AbstractSeries::dataResizeAnimationChanged()
    This signal is emitted when data resize animation changes.
*/

/*!
    \qmlsignal AbstractSeries::lastValueAnimationChanged()
    This signal is emitted when last value animation changes.
*/

QAbstractSeries::QAbstractSeries(QAbstractSeriesPrivate &d, QQuickItem* parent)
    : QAbstractRenderable(d, parent)
{
    setClip(true);

    d.histogramAppearance.setSeries(this);
    d.lineAppearance.setSeries(this);
    d.areaAppearance.setSeries(this);

    d.areaRenderer.setRenderable(this);
    d.histogramRenderer.setRenderable(this);

    auto asa = autoScaleAnimation();
    connect(
        asa, &QChartsAbstractAnimation::valueChanged,
        this, [this, asa](const QVariant &value) {
            if (!asa->enabled() || !asa->isRunning())
                return;
            const QPointF &pointRange = value.toPointF();
            if (pointRange.isNull())
                return;
            markRenderersDirty();
            update();
        }
    );
    auto dra = dataResizeAnimation();
    connect(
        dra, &QChartsAbstractAnimation::valueChanged,
        this, [this, dra](const QVariant &value) {
            if (!dra->enabled() || !dra->isRunning())
                return;
            bool ok;
            value.toReal(&ok);
            if (!ok)
                return;
            markRenderersDirty();
            update();
        }
    );
    auto drap = QDataResizeAnimationPrivate::get(dataResizeAnimation());
    connect(
        &(drap->variantAnimationOut), &QVariantAnimation::stateChanged,
        this, [this, &d](
            QAbstractAnimation::State newState,
            QAbstractAnimation::State oldState
        ) {
            if (newState != QAbstractAnimation::Stopped)
                return;
            d.modelMapper->clearGhostData();
            d.previousSize = d.modelMapper->size();
            d.updateMinMaxValues();
        }
    );

    auto lva = lastValueAnimation();
    connect(
        lva, &QChartsAbstractAnimation::valueChanged,
        this, [this, lva](const QVariant &value) {
            if (!lva->enabled())
                return;
            bool ok;
            value.toReal(&ok);
            if (!ok)
                return;
            markRenderersDirty();
            update();
        }
    );

    emit lineAppearanceChanged();
    emit areaAppearanceChanged();
    emit histogramAppearanceChanged();
    emit autoScaleAnimationChanged();
}

QAbstractModelMapper* QAbstractSeries::modelMapper()
{
    Q_D(QAbstractSeries);
    return d->modelMapper;
}

QAbstractModelMapper* QAbstractSeries::modelMapper() const
{
    Q_D(const QAbstractSeries);
    return d->modelMapper;
}

QPointer<QTimeAxis> QAbstractSeries::timeAxis() const
{
    Q_D(const QAbstractSeries);
    return d->timeAxis;
}

void QAbstractSeries::setTimeAxis(QPointer<QTimeAxis> value)
{
    Q_D(QAbstractSeries);
    auto oldValue = d->timeAxis;
    if (oldValue) {
        disconnect(oldValue.data(), nullptr, this, nullptr);
    }
    d->timeAxis = value;
    d->updateAxesSeries(oldValue, value);
    if (d->timeAxis) {
        connect(
            d->timeAxis.data(), &QAbstractAxis::visibleLogicalRangeChanged,
            this, [this]() {
                QAbstractSeries::markRenderersDirty();
                if (!valueAxis()->autoScale()->enabled())
                    update();
            }
        );
        connect(
            d->timeAxis.data(), &QObject::destroyed,
            this, [this]() { setTimeAxis(nullptr); }
        );
    }
    emit timeAxisChanged();
}

QPointer<QValueAxis> QAbstractSeries::valueAxis() const
{
    Q_D(const QAbstractSeries);
    return d->valueAxis;
}

void QAbstractSeries::setValueAxis(QPointer<QValueAxis> value)
{
    Q_D(QAbstractSeries);
    auto oldValue = d->valueAxis;
    if (oldValue) {
        disconnect(oldValue.data(), nullptr, this, nullptr);
    }

    d->valueAxis = value;
    d->updateAxesSeries(oldValue, value);

    if (d->valueAxis) {
        connect(
            d->valueAxis.data(), &QAbstractAxis::visibleLogicalRangeChanged,
            this, [this]() {
                markRenderersDirty();
                update();
            }
        );
        connect(
            d->valueAxis.data()->autoScale(), &QAutoScale::marginTopChanged,
            this, &QAbstractSeries::markRenderersDirty
        );
        connect(
            d->valueAxis.data()->autoScale(), &QAutoScale::marginBottomChanged,
            this, &QAbstractSeries::markRenderersDirty
        );
        connect(
            d->valueAxis.data(), &QValueAxis::scaleModeChanged,
            this, &QAbstractSeries::markRenderersDirty
        );
        connect(
            d->valueAxis.data(), &QValueAxis::invertedChanged,
            this, &QAbstractSeries::markRenderersDirty
        );
        connect(
            d->valueAxis.data(), &QObject::destroyed,
            this, [this]() { setValueAxis(nullptr); }
        );
    }
    emit valueAxisChanged();
}

QAbstractSeries::Representation QAbstractSeries::representation() const
{
    Q_D(const QAbstractSeries);
    return d->representation;
}

void QAbstractSeries::setRepresentation(Representation value)
{
    Q_D(QAbstractSeries);
    d->representation = value;
    markRenderersDirty();
    emit representationChanged();
}

QLineAppearance* QAbstractSeries::lineAppearance()
{
    Q_D(QAbstractSeries);
    return &(d->lineAppearance);
}

QAreaAppearance* QAbstractSeries::areaAppearance()
{
    Q_D(QAbstractSeries);
    return &(d->areaAppearance);
}

QHistogramAppearance* QAbstractSeries::histogramAppearance()
{
    Q_D(QAbstractSeries);
    return &(d->histogramAppearance);
}

QChartsAnimation* QAbstractSeries::autoScaleAnimation()
{
    Q_D(QAbstractSeries);
    return &(d->autoScaleAnimation);
}

QDataResizeAnimation* QAbstractSeries::dataResizeAnimation()
{
    Q_D(QAbstractSeries);
    return &(d->dataResizeAnimation);
}

QChartsAnimation* QAbstractSeries::lastValueAnimation()
{
    Q_D(QAbstractSeries);
    return &(d->lastValueAnimation);
}

/*!
    \qmlmethod int AbstractSeries::indexToTimeIndex(int index)
    Converts series \a index to the index of the connected TimeAxis,
    which is also its logical value.

    \sa timeIndexToIndex()
*/
/*!
    Converts series \a index to the index of the connected QTimeAxis,
    which is also its logical value.

    \sa timeIndexToIndex()
*/
int QAbstractSeries::indexToTimeIndex(int index) const
{
    Q_D(const QAbstractSeries);
    return d->indexToTimeIndex(index);
}

/*!
    \qmlmethod int AbstractSeries::timeIndexToIndex(int timeIndex)
    Converts \a timeIndex of the connected TimeAxis,
    which is also its logical value, to a series index.

    \sa indexToTimeIndex()
*/
/*!
    Converts \a timeIndex of the connected QTimeAxis,
    which is also its logical value, to a series index.

    \sa indexToTimeIndex()
*/
int QAbstractSeries::timeIndexToIndex(int timeIndex) const
{
    Q_D(const QAbstractSeries);
    return d->timeIndexToIndex(timeIndex);
}

/*!
    \qmlmethod int AbstractSeries::firstVisibleIndex()
    Returns first visible index of the series.

    \sa lastVisibleIndex()
*/
/*!
    Returns first visible index of the series.

    \sa lastVisibleIndex()
*/
int QAbstractSeries::firstVisibleIndex() const
{
    Q_D(const QAbstractSeries);
    return d->firstVisibleIndex();
}

/*!
    \qmlmethod real AbstractSeries::firstVisibleValue()
    Returns first visible value of the series.

    \sa lastVisibleValue()
*/
/*!
    Returns first visible value of the series.

    \sa lastVisibleValue()
*/
qreal QAbstractSeries::firstVisibleValue() const
{
    Q_D(const QAbstractSeries);
    return d->firstVisibleValue();
}

/*!
    \qmlmethod int AbstractSeries::lastVisibleIndex()
    Returns last visible index of the series.

    \sa lastVisibleIndex()
*/
/*!
    Returns last visible index of the series.

    \sa lastVisibleIndex()
*/
int QAbstractSeries::lastVisibleIndex() const
{
    Q_D(const QAbstractSeries);
    return d->lastVisibleIndex();
}

/*!
    \qmlmethod real AbstractSeries::lastVisibleValue()
    Returns last visible value of the series.

    \sa firstVisibleValue()
*/
/*!
    Returns last visible value of the series.

    \sa firstVisibleValue()
*/
qreal QAbstractSeries::lastVisibleValue() const
{
    Q_D(const QAbstractSeries);
    return d->lastVisibleValue();
}

/*!
    \qmlmethod real AbstractSeries::valueToLogical(qreal value)
    Converts series \a value to the logical value of the connected ValueAxis.
*/
/*!
    Converts series \a value to the logical value of the connected QValueAxis.
*/
qreal QAbstractSeries::valueToLogical(qreal value) const
{
    Q_D(const QAbstractSeries);
    return d->valueToLogical(value);
}

/*!
    Connects the series handlers to model mapper's signals.
*/
void QAbstractSeries::connectModelMapper()
{
    Q_D(QAbstractSeries);
    connect(
        d->modelMapper, &QAbstractModelMapper::dataChanged,
        this, &QAbstractSeries::onModelDataChanged
    );
    connect(
        d->modelMapper, &QAbstractModelMapper::dataAboutToBeRemoved,
        this, &QAbstractSeries::onModelDataAboutToBeRemoved
    );
}

/*!
    Handles model mapper's signal of data change
    in the range from \a leftIndex to \a rightIndex for \a series.
*/
void QAbstractSeries::onModelDataChanged(
    QAbstractSeries* series,
    int leftIndex,
    int rightIndex
) {
    Q_D(QAbstractSeries);
    d->updateMinMaxValues();
    d->animateOnDataChanged(leftIndex, rightIndex, true);
}

/*!
    Handles model mapper's signal of data removal
    in the range from \a leftIndex to \a rightIndex for \a series.
*/
void QAbstractSeries::onModelDataAboutToBeRemoved(
    QAbstractSeries* series,
    int leftIndex,
    int rightIndex
) {
    Q_D(QAbstractSeries);
    d->animateOnDataChanged(leftIndex, rightIndex, false);
}

/*!
    Marks series internal renderers dirty.
*/
void QAbstractSeries::markRenderersDirty()
{
    Q_D(QAbstractSeries);
    d->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    d->areaRenderer.markFillDirty(QSGNode::DirtyGeometry);
    d->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    d->histogramRenderer.markBarsDirty(QSGNode::DirtyGeometry);
}

QAbstractSeriesPrivate::QAbstractSeriesPrivate(QAbstractSeries* q)
    : QAbstractRenderablePrivate(q)
    , timeAxis(nullptr)
    , valueAxis(nullptr)
    , representation(QAbstractSeries::Line)
    , previousSize(0)
    , modelMapper(nullptr)
    , minValue(qInf())
    , maxValue(-qInf())
{
    autoScaleAnimation.setEasingCurve(QEasingCurve::OutCubic);
}

QAbstractRenderer* QAbstractSeriesPrivate::renderer()
{
    if (representation != QAbstractSeries::Line
        && representation != QAbstractSeries::Area
        && representation != QAbstractSeries::Histogram
    ) {
        Q_Q(QAbstractSeries);
        qmlWarning(q) << "Unsupported representation, falling back to Lines";
    }
    return representation == QAbstractSeries::Histogram
        ? static_cast<QAbstractRenderer*>(&histogramRenderer)
        : static_cast<QAbstractRenderer*>(&areaRenderer);
}

void QAbstractSeriesPrivate::updateAxesSeries(
    QPointer<QAbstractAxis> oldAxis,
    QPointer<QAbstractAxis> newAxis
) {
    if (oldAxis.isNull() && newAxis.isNull())
        return;

    Q_Q(QAbstractSeries);
    if (!oldAxis.isNull()) {
        auto oldAxisPrivate = QAbstractAxisPrivate::get(oldAxis);
        oldAxisPrivate->removeSeries(QPointer(q));
    }
    if (!newAxis.isNull()) {
        auto newAxisPrivate = QAbstractAxisPrivate::get(newAxis);
        newAxisPrivate->addSeries(QPointer(q));
    }
}

std::array<qreal, 2> QAbstractSeriesPrivate::dataPointMinMaxValues(
    int index
) const {
    qreal value = modelMapper->value(index);
    qreal baseValue = representation == QAbstractSeries::Histogram
        ? histogramAppearance.baseValue()
        : representation == QAbstractSeries::Area
            ? areaAppearance.baseValue()
            : qQNaN();
    if (qIsFinite(baseValue))
        return { qMin(value, baseValue), qMax(value, baseValue) };
    return { value, value };
}

std::array<qreal, 2> QAbstractSeriesPrivate::minMaxValues(
    int leftIndex,
    int rightIndex
) {
    int firstIndex = 0;
    int lastIndex = modelMapper->size() - 1;
    if (lastIndex < 0)
        return { qInf(), -qInf() };
    leftIndex = qMax(leftIndex, firstIndex);
    rightIndex = qMin(rightIndex, lastIndex);

    if (
        leftIndex == firstIndex
        && rightIndex == lastIndex
        && qIsFinite(minValue)
        && qIsFinite(maxValue)
    )
        return { minValue, maxValue };

    qreal min = qInf();
    qreal max = -qInf();
    for (int i = leftIndex; i <= rightIndex; i++) {
        if (modelMapper->isItemEmpty(i))
            continue;
        std::array<qreal, 2> minMax = dataPointMinMaxValues(i);
        min = qMin(min, minMax.front());
        max = qMax(max, minMax.back());
    }
    if (qIsInf(min) || qIsInf(max) || min > max)
        return { qInf(), -qInf() };

    return { min, max };
}

void QAbstractSeriesPrivate::updateMinMaxValues() {
    minValue = qQNaN(); // forces update
    auto minMax = minMaxValues(0, modelMapper->size() - 1);
    minValue = minMax.front();
    maxValue = minMax.back();
}

int QAbstractSeriesPrivate::indexToTimeIndex(int index) const
{
    if (!timeAxis || modelMapper->empty())
        return -1;
    auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
    Q_Q(const QAbstractSeries);
    return timeAxisPrivate->seriesIndexToTimePointIndex(q, index);
}

int QAbstractSeriesPrivate::timeIndexToIndex(int timeIndex) const
{
    if (!timeAxis || modelMapper->empty())
        return -1;
    auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
    Q_Q(const QAbstractSeries);
    return timeAxisPrivate->timeIndexToSeriesIndex(q, timeIndex);
}

int QAbstractSeriesPrivate::firstVisibleIndex() const {
    if (!timeAxis || modelMapper->empty())
        return -1;
    qreal visibleMin = timeAxis->visibleLogicalMin();
    if (!qIsFinite(visibleMin))
        return -1;
    auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
    int timeIndex = qMax(qRound(visibleMin), 0);
    Q_Q(const QAbstractSeries);
    int seriesIndex = timeAxisPrivate->seekSeriesIndexFromTimeIndex(
        q, timeIndex, true
    );
    if (seriesIndex < 0 || seriesIndex >= modelMapper->size())
        return -1;
    return seriesIndex;
}

int QAbstractSeriesPrivate::lastVisibleIndex() const {
    if (!timeAxis || modelMapper->empty())
        return -1;
    qreal visibleMax = timeAxis->visibleLogicalMax();
    if (!qIsFinite(visibleMax))
        return -1;
    auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
    int timeIndex = qMin(
        qRound(visibleMax),
        timeAxisPrivate->timePoints.size() - 1
    );
    Q_Q(const QAbstractSeries);
    int seriesIndex = timeAxisPrivate->seekSeriesIndexFromTimeIndex(
        q, timeIndex, false
    );
    if (seriesIndex < 0 || seriesIndex >= modelMapper->size())
        return qQNaN();
    return seriesIndex;
}

qreal QAbstractSeriesPrivate::firstVisibleValue() const {
    int index = firstVisibleIndex();
    if (index < 0)
        return qQNaN();
    return modelMapper->value(index);
}

qreal QAbstractSeriesPrivate::lastVisibleValue() const
{
    int index = lastVisibleIndex();
    if (index < 0)
        return qQNaN();
    return modelMapper->value(index);
}

qreal QAbstractSeriesPrivate::valueToLogical(qreal value) const
{
    if (!valueAxis)
        return qQNaN();
    auto scaleMode = valueAxis->scaleMode();
    if (scaleMode == QValueAxis::Normal)
        return value;
    auto valueAxisPrivate = QValueAxisPrivate::get(valueAxis);
    if (scaleMode == QValueAxis::Logarithmic)
        return valueAxisPrivate->valueToLogical(value, qQNaN());
    return valueAxisPrivate->valueToLogical(value, firstVisibleValue());
}

void QAbstractSeriesPrivate::animateOnDataChanged(
    int leftIndex,
    int rightIndex,
    bool notRemoved
) {
    int newSize = modelMapper->size();
    auto csa = &dataResizeAnimation;
    if (notRemoved) {
        if (csa->enabled() && newSize != previousSize && newSize > 0) {
            auto csap = QDataResizeAnimationPrivate::get(csa);
            csap->variantAnimationOut.stop();
            csap->variantAnimationIn.stop();
            csa->setRange({leftIndex, rightIndex});
            csap->variantAnimationIn.setStartValue(0.0);
            csap->variantAnimationIn.setEndValue(1.0);
            csap->variantAnimationIn.start();
        }

        int lastIndex = newSize - 1;
        auto lva = &lastValueAnimation;
        if (lva->enabled() && newSize > 0) {
            qreal value = modelMapper->value(lastIndex);
            auto lvap = QChartsAnimationPrivate::get(lva);
            lvap->variantAnimation.stop();
            if (newSize == previousSize
                && leftIndex == rightIndex
                && leftIndex == lastIndex
            ) {
                qreal startValue = lva->currentValueAsReal(value);
                lvap->variantAnimation.setStartValue(startValue);
                lvap->variantAnimation.setEndValue(value);
                lvap->variantAnimation.start();
            } else {
                lvap->variantAnimation.setStartValue(value);
            }
            if (!lva->isRunning()) {
                lvap->variantAnimation.setStartValue(value);
                lvap->variantAnimation.setEndValue(value);
            }
        }
        previousSize = newSize;
    } else {
        if (csa->enabled()) {
            auto csap = QDataResizeAnimationPrivate::get(csa);
            csap->variantAnimationIn.stop();
            csap->variantAnimationOut.stop();
            csa->setRange({leftIndex, rightIndex});
            csap->variantAnimationOut.setStartValue(1.0);
            csap->variantAnimationOut.setEndValue(0.0);
            csap->variantAnimationOut.start();
        } else {
            modelMapper->clearGhostData();
            previousSize = modelMapper->size();
            updateMinMaxValues();
        }
    }
}

QT_END_NAMESPACE
