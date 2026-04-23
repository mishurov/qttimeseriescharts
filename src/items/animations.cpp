// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "animations_p.h"

QT_BEGIN_NAMESPACE

/*!
    \class QChartsAbstractAnimation
    \inheaderfile items/animations.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all animation QML types.

    Specific inherited classes are used instead of the base class.
    It is used for configuring animation and read animation values.
*/

/*!
    \qmltype ChartsAbstractAnimation
    \nativetype QChartsAbstractAnimation
    \inqmlmodule QtTimeSeriesCharts
    \brief Base type for all animation types.

    This type can not be instantiated directly.
    It is used for configuring animation and read animation values.
*/

/*!
    \property QChartsAbstractAnimation::enabled
    \brief The enabled state of the animation for a QML element.

    By default, the value is \c false.
*/
/*!
    \qmlproperty bool ChartsAbstractAnimation::enabled

    The enabled state of the animation for an element.
    By default, the value is \c false.
*/

/*!
    \qmlsignal ChartsAbstractAnimation::enabledChanged()
    This signal is emitted when enabled changes.
*/

/*!
    \qmlsignal ChartsAbstractAnimation::valueChanged(var value)
    This signal is emitted when animated \a value changes.
*/


QChartsAbstractAnimation::QChartsAbstractAnimation(
    QChartsAbstractAnimationPrivate& d, QObject* parent
)
    : QObject(parent)
    , d_ptr(&d)
{
}

QChartsAbstractAnimation::~QChartsAbstractAnimation() {}

bool QChartsAbstractAnimation::enabled() const
{
    Q_D(const QChartsAbstractAnimation);
    return d->enabled;
}

void QChartsAbstractAnimation::setEnabled(bool value)
{
    Q_D(QChartsAbstractAnimation);
    d->enabled = value;
    emit enabledChanged();
}

/*!
    \qmlmethod var ChartsAbstractAnimation::currentValue()
    Returns current animated value.
*/
/*!
    Returns current animated value.
*/
QVariant QChartsAbstractAnimation::currentValue() const
{
    Q_D(const QChartsAbstractAnimation);
    return d->currentValue();
}

/*!
    \qmlmethod var ChartsAbstractAnimation::currentValue(real defaultValue = NaN)
    Returns current animated value as real if it can be converted and if the
    result of conversion is finite otherwise it returns the \a defaultValue or NaN.
*/
/*!
    Returns current animated value as qreal if it can be converted and if the
    result of conversion is finite otherwise it returns the \a defaultValue or
    a quiet NaN as a double.
*/
qreal QChartsAbstractAnimation::currentValueAsReal(qreal defaultValue) const
{
    Q_D(const QChartsAbstractAnimation);
    return d->currentValueAsReal(defaultValue);
}

/*!
    \qmlmethod bool ChartsAbstractAnimation::isRunning()
    Returns current running state of the animation.
*/
/*!
    Returns current running state of the animation.
*/
bool QChartsAbstractAnimation::isRunning() const
{
    Q_D(const QChartsAbstractAnimation);
    return d->isRunning();
}

QChartsAbstractAnimationPrivate::QChartsAbstractAnimationPrivate(
    QChartsAbstractAnimation* q
)
    : q_ptr(q)
    , enabled(false)
{
}

qreal QChartsAbstractAnimationPrivate::currentValueAsReal(qreal defaultValue) const
{
    auto variant = currentValue();
    if (variant.isNull())
        return defaultValue;
    bool ok;
    qreal value = variant.toReal(&ok);
    if (!qIsFinite(value))
        return defaultValue;
    return ok ? value : defaultValue;
}

/*!
    Handles the \a value change of the underlying animations in derived
    classes and emits its own valueChanged signal
*/
void QChartsAbstractAnimation::onValueChanged(const QVariant &value)
{
    emit valueChanged(value);
}


/*!
    \class QChartsAnimation
    \inheaderfile items/animations.h
    \inmodule QtTimeSeriesCharts
    \brief Basic animation class holding properties to configure animation.

    The class is used as a property of QML types to configure their animation.
*/

/*!
    \qmltype ChartsAnimation
    \nativetype QChartsAnimation
    \inqmlmodule QtTimeSeriesCharts
    \inherits ChartsAbstractAnimation
    \brief Basic animation type holding properties to configure animation.

    This type can not be instantiated directly.
    It is used as a property of other items to configure their animation.
*/

/*!
    \property QChartsAnimation::easingCurve
    \brief Easing curve of the animation.

    By default, the value is \c QEasingCurve::Linear, the default value
    may be different in the classes using this class as a property.
*/
/*!
    \qmlproperty easingCurve ChartsAnimation::easingCurve
    Easing curve of the animation.

    By default, the value is \c Easing.Linear, the default value
    may be different in the types using this type as a property.
*/

/*!
    \property QChartsAnimation::duration
    \brief Duration of the animation.

    This property describes the duration in milliseconds of the animation.
    The default duration is 250 milliseconds.
*/
/*!
    \qmlproperty int ChartsAnimation::duration
    Duration of the animation.

    This property describes the duration in milliseconds of the animation.
    The default duration is 250 milliseconds.
*/

/*!
    \qmlsignal ChartsAnimation::easingCurveChanged()
    This signal is emitted when easing curve changes.
*/

/*!
    \qmlsignal ChartsAnimation::durationChanged()
    This signal is emitted when duration changes.
*/

QChartsAnimation::QChartsAnimation(QObject *parent)
    : QChartsAbstractAnimation(*new QChartsAnimationPrivate(this), parent)
{
    Q_D(QChartsAnimation);
    d->variantAnimation.setParent(this);
    connect(
        &(d->variantAnimation), &QVariantAnimation::valueChanged,
        this, &QChartsAnimation::onValueChanged
    );
}

QEasingCurve QChartsAnimation::easingCurve() const
{
    Q_D(const QChartsAnimation);
    return d->variantAnimation.easingCurve();
}

void QChartsAnimation::setEasingCurve(const QEasingCurve& value)
{
    Q_D(QChartsAnimation);
    d->variantAnimation.setEasingCurve(value);
    emit easingCurveChanged();
}

int QChartsAnimation::duration() const
{
    Q_D(const QChartsAnimation);
    return d->variantAnimation.duration();
}

void QChartsAnimation::setDuration(int value)
{
    Q_D(QChartsAnimation);
    d->variantAnimation.setDuration(value);
    emit durationChanged();
}

QChartsAnimationPrivate::QChartsAnimationPrivate(QChartsAnimation* q)
    : QChartsAbstractAnimationPrivate(q)
{
}

QVariant QChartsAnimationPrivate::currentValue() const
{
    return variantAnimation.currentValue();
}

bool QChartsAnimationPrivate::isRunning() const
{
    return variantAnimation.state() == QAbstractAnimation::Running;
}

/*!
    \class QChartsAnimationInOut
    \inheaderfile items/animations.h
    \inmodule QtTimeSeriesCharts
    \brief Two states animation class holding properties to configure animations.

    The class is used as a property of QML types to configure their animation.
    It configures the increasing and decreasing animations.
*/

/*!
    \qmltype ChartsAnimationInOut
    \nativetype QChartsAnimationInOut
    \inqmlmodule QtTimeSeriesCharts
    \inherits ChartsAbstractAnimation
    \brief Two states animation type holding properties to configure animations.

    This type can not be instantiated directly.
    It is used as a property of other items to configure their animation.
    It configures the increasing and decreasing animations.
*/

/*!
    \property QChartsAnimationInOut::easingCurveIn
    \brief Easing curve of the increasing animation.

    By default, the value is \c QEasingCurve::Linear, the default value
    may be different in the classes using this class as a property.
*/
/*!
    \qmlproperty easingCurve ChartsAnimationInOut::easingCurveIn
    Easing curve of the increasing animation.

    By default, the value is \c Easing.Linear, the default value
    may be different in the types using this type as a property.
*/

/*!
    \property QChartsAnimationInOut::easingCurveOut
    \brief Easing curve of the decreasing animation.

    By default, the value is \c QEasingCurve::Linear, the default value
    may be different in the classes using this class as a property.
*/
/*!
    \qmlproperty easingCurve ChartsAnimationInOut::easingCurveOut
    Easing curve of the decreasing animation.

    By default, the value is \c Easing.Linear, the default value
    may be different in the types using this type as a property.
*/

/*!
    \property QChartsAnimationInOut::durationIn
    \brief Duration of the increasing animation.

    This property describes the duration in milliseconds of the increasing animation.
    The default duration is 250 milliseconds.
*/
/*!
    \qmlproperty int ChartsAnimationInOut::durationIn
    Duration of the increasing animation.

    This property describes the duration in milliseconds of the increasing animation.
    The default duration is 250 milliseconds.
*/

/*!
    \qmlsignal ChartsAnimationInOut::easingCurveInChanged()
    This signal is emitted when increasing easing curve changes.
*/

/*!
    \qmlsignal ChartsAnimationInOut::easingCurveOutChanged()
    This signal is emitted when increasing easing curve changes.
*/

/*!
    \qmlsignal ChartsAnimationInOut::durationInChanged()
    This signal is emitted when decreasing duration changes.
*/

/*!
    \qmlsignal ChartsAnimationInOut::durationOutChanged()
    This signal is emitted when decreasing duration changes.
*/

QChartsAnimationInOut::QChartsAnimationInOut(
    QChartsAnimationInOutPrivate &q, QObject *parent
)
    : QChartsAbstractAnimation(q, parent)
{
    Q_D(QChartsAnimationInOut);

    d->variantAnimationIn.setParent(this);
    d->variantAnimationOut.setParent(this);

    connect(
        &(d->variantAnimationIn), &QVariantAnimation::valueChanged,
        this, &QChartsAnimationInOut::onValueChanged
    );
    connect(
        &(d->variantAnimationOut), &QVariantAnimation::valueChanged,
        this, &QChartsAnimationInOut::onValueChanged
    );
    connect(
        &(d->variantAnimationIn), &QAbstractAnimation::stateChanged,
        this, &QChartsAnimationInOut::onStateChanged
    );
    connect(
        &(d->variantAnimationOut), &QAbstractAnimation::stateChanged,
        this, &QChartsAnimationInOut::onStateChanged
    );
}

QChartsAnimationInOut::QChartsAnimationInOut(QObject *parent)
    : QChartsAnimationInOut(*new QChartsAnimationInOutPrivate(this), parent)
{
}

QEasingCurve QChartsAnimationInOut::easingCurveIn() const
{
    Q_D(const QChartsAnimationInOut);
    return d->variantAnimationIn.easingCurve();
}

void QChartsAnimationInOut::setEasingCurveIn(const QEasingCurve& value)
{
    Q_D(QChartsAnimationInOut);
    d->variantAnimationIn.setEasingCurve(value);
    emit easingCurveInChanged();
}

int QChartsAnimationInOut::durationIn() const
{
    Q_D(const QChartsAnimationInOut);
    return d->variantAnimationIn.duration();
}

void QChartsAnimationInOut::setDurationIn(int value)
{
    Q_D(QChartsAnimationInOut);
    d->variantAnimationIn.setDuration(value);
    emit durationInChanged();
}

QEasingCurve QChartsAnimationInOut::easingCurveOut() const
{
    Q_D(const QChartsAnimationInOut);
    return d->variantAnimationOut.easingCurve();
}

void QChartsAnimationInOut::setEasingCurveOut(const QEasingCurve& value)
{
    Q_D(QChartsAnimationInOut);
    d->variantAnimationOut.setEasingCurve(value);
    emit easingCurveOutChanged();
}

int QChartsAnimationInOut::durationOut() const
{
    Q_D(const QChartsAnimationInOut);
    return d->variantAnimationOut.duration();
}

void QChartsAnimationInOut::setDurationOut(int value)
{
    Q_D(QChartsAnimationInOut);
    d->variantAnimationOut.setDuration(value);
    emit durationOutChanged();
}

/*!
    Handles the state change from \a oldState to \a newState
    of the underlying animations.
*/
void QChartsAnimationInOut::onStateChanged(
    QAbstractAnimation::State newState,
    QAbstractAnimation::State oldState
) {
    Q_D(QChartsAnimationInOut);
    if (newState == QAbstractAnimation::Running)
        d->currentAnimation = qobject_cast<QVariantAnimation *>(sender());
}

QChartsAnimationInOutPrivate::QChartsAnimationInOutPrivate(
    QChartsAnimationInOut* q
)
    : QChartsAbstractAnimationPrivate(q)
    , currentAnimation(&variantAnimationIn)
{
}

QVariant QChartsAnimationInOutPrivate::currentValue() const
{
    if (!currentAnimation)
        return QVariant();
    return currentAnimation->currentValue();
}

bool QChartsAnimationInOutPrivate::isRunning() const
{
    return variantAnimationIn.state() == QAbstractAnimation::Running
        || variantAnimationOut.state() == QAbstractAnimation::Running;
}

/*!
    \class QDataResizeAnimation
    \inheaderfile items/animations.h
    \inmodule QtTimeSeriesCharts
    \brief Configures the animation when time series data changes.

    The class is used as a property of QML types to configure their animation.
    It configures the animations when data appears and disappears.
*/

/*!
    \qmltype DataResizeAnimation
    \nativetype QDataResizeAnimation
    \inqmlmodule QtTimeSeriesCharts
    \inherits ChartsAnimationInOut
    \brief Configures the animation when time series data changes.

    This type can not be instantiated directly.
    It is used as a property of other items to configure their animation.
    It configures the animations when data appears and disappears.
*/

/*!
    \enum QDataResizeAnimation::Type
    Specifies the type of the animation on data resize.

    \value Fade Rendered data items fade in and fade out when appear and disappear.
    \value Scale Rendered data items are resized when appear and disappear.
    \value FadeAndScale Rendered data items fade and are resized.
*/
/*!
    \property QDataResizeAnimation::type
    \brief Type of the data resize animation.

    By default, the value is \c QDataResizeAnimation::Fade.
*/
/*!
    \qmlproperty QDataResizeAnimation::Type DataResizeAnimation::type
    \qmlenumeratorsfrom QDataResizeAnimation::Type
    Type of the data resize animation.

    By default, the value is \c DataResizeAnimation.Fade.
*/

/*!
    \qmlsignal CQDataResizeAnimation::typeChanged()
    This signal is emitted when type changes.
*/

QDataResizeAnimation::QDataResizeAnimation(QObject *parent)
    : QChartsAnimationInOut(*new QDataResizeAnimationPrivate(this), parent)
{
    Q_D(QDataResizeAnimation);
    connect(
        &(d->variantAnimationIn), &QAbstractAnimation::stateChanged,
        this, [this, d](
            QAbstractAnimation::State newState,
            QAbstractAnimation::State oldState
        ) {
            if (newState == QAbstractAnimation::Stopped)
                d->range = {-1, -1};
        }
    );
    connect(
        &(d->variantAnimationOut), &QAbstractAnimation::stateChanged,
        this, [this, d](
            QAbstractAnimation::State newState,
            QAbstractAnimation::State oldState
        ) {
            if (newState == QAbstractAnimation::Stopped)
                d->range = {-1, -1};
        }
    );
}

QDataResizeAnimation::Type QDataResizeAnimation::type() const
{
    Q_D(const QDataResizeAnimation);
    return d->type;
}

void QDataResizeAnimation::setType(QDataResizeAnimation::Type value)
{
    Q_D(QDataResizeAnimation);
    d->type = value;
    emit typeChanged();
}

/*!
    Returns the range, the first and the last indices of data items being animated.
*/
std::array<int, 2> QDataResizeAnimation::range() const
{
    Q_D(const QDataResizeAnimation);
    return d->range;
}

/*!
    Sets the \a value of the range, the first and the last indices
    of data items being animated. It is used in corresponding handlers
    when model's data changes.
*/
void QDataResizeAnimation::setRange(const std::array<int, 2>& value)
{
    Q_D(QDataResizeAnimation);
    d->range = value;
}

void QDataResizeAnimation::onStateChanged(
    QAbstractAnimation::State newState,
    QAbstractAnimation::State oldState
) {
    Q_D(QDataResizeAnimation);
    if (newState == QAbstractAnimation::Stopped)
        d->range = {-1, -1};
    else
        QChartsAnimationInOut::onStateChanged(newState, oldState);
}


QDataResizeAnimationPrivate::QDataResizeAnimationPrivate(
    QDataResizeAnimation* q
)
    : QChartsAnimationInOutPrivate(q)
    , type(QDataResizeAnimation::Fade)
    , range({-1, -1})
{
}

QT_END_NAMESPACE
