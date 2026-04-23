// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <QtCore/QVariantAnimation>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

class QChartsAbstractAnimationPrivate;

class QChartsAbstractAnimation : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_DECLARE_PRIVATE(QChartsAbstractAnimation)

    QML_ANONYMOUS

public:
    virtual ~QChartsAbstractAnimation();

    bool enabled() const;
    void setEnabled(bool value);

    Q_INVOKABLE QVariant currentValue() const;
    Q_INVOKABLE qreal currentValueAsReal(qreal defaultValue = qQNaN()) const;
    Q_INVOKABLE bool isRunning() const;

protected:
    QChartsAbstractAnimation(
        QChartsAbstractAnimationPrivate &d,
        QObject *parent = nullptr
    );
    QScopedPointer<QChartsAbstractAnimationPrivate> d_ptr;

    void onValueChanged(const QVariant &value);

signals:
    void enabledChanged();
    void valueChanged(const QVariant &value);
};

class QChartsAnimationPrivate;

class QChartsAnimation : public QChartsAbstractAnimation {
    Q_OBJECT
    Q_PROPERTY(QEasingCurve easingCurve READ easingCurve WRITE setEasingCurve NOTIFY easingCurveChanged)
    Q_PROPERTY(int duration READ duration WRITE setDuration NOTIFY durationChanged)
    Q_DECLARE_PRIVATE(QChartsAnimation)

    QML_ANONYMOUS
public:
    QChartsAnimation(QObject *parent = nullptr);

    QEasingCurve easingCurve() const;
    void setEasingCurve(const QEasingCurve& value);

    int duration() const;
    void setDuration(int value);

signals:
    void easingCurveChanged();
    void durationChanged();

private:
    Q_DISABLE_COPY(QChartsAnimation)
};

class QChartsAnimationInOutPrivate;

class QChartsAnimationInOut : public QChartsAbstractAnimation {
    Q_OBJECT
    Q_PROPERTY(QEasingCurve easingCurveIn READ easingCurveIn WRITE setEasingCurveIn NOTIFY easingCurveInChanged)
    Q_PROPERTY(int durationIn READ durationIn WRITE setDurationIn NOTIFY durationInChanged)
    Q_PROPERTY(QEasingCurve easingCurveOut READ easingCurveOut WRITE setEasingCurveOut NOTIFY easingCurveOutChanged)
    Q_PROPERTY(int durationOut READ durationOut WRITE setDurationOut NOTIFY durationOutChanged)
    Q_DECLARE_PRIVATE(QChartsAnimationInOut)

    QML_ANONYMOUS
public:
    QChartsAnimationInOut(QObject *parent = nullptr);

    QEasingCurve easingCurveIn() const;
    void setEasingCurveIn(const QEasingCurve& value);

    int durationIn() const;
    void setDurationIn(int value);

    QEasingCurve easingCurveOut() const;
    void setEasingCurveOut(const QEasingCurve& value);

    int durationOut() const;
    void setDurationOut(int value);

signals:
    void easingCurveInChanged();
    void durationInChanged();
    void easingCurveOutChanged();
    void durationOutChanged();

protected:
    QChartsAnimationInOut(
        QChartsAnimationInOutPrivate &d,
        QObject *parent = nullptr
    );

    virtual void onStateChanged(
        QAbstractAnimation::State newState,
        QAbstractAnimation::State oldState
    );

private:
    Q_DISABLE_COPY(QChartsAnimationInOut)
};

class QDataResizeAnimationPrivate;

class QDataResizeAnimation : public QChartsAnimationInOut
{
    Q_OBJECT
    Q_PROPERTY(Type type READ type WRITE setType NOTIFY typeChanged)
    Q_DECLARE_PRIVATE(QDataResizeAnimation)

    QML_NAMED_ELEMENT(DataResizeAnimation)
    QML_UNCREATABLE("");
public:
    enum Type {
        Fade,
        Scale,
        FadeAndScale,
    };
    Q_ENUM(Type)
    QDataResizeAnimation(QObject *parent = nullptr);

    Type type() const;
    void setType(Type value);

    std::array<int, 2> range() const;
    void setRange(const std::array<int, 2>& value);

signals:
    void typeChanged();

protected:
    void onStateChanged(
        QAbstractAnimation::State newState,
        QAbstractAnimation::State oldState
    ) override;
private:
    Q_DISABLE_COPY(QDataResizeAnimation)
};



QT_END_NAMESPACE

#endif // ANIMATIONS_H
