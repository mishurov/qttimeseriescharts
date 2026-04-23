// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef ANIMATIONS_P_H
#define ANIMATIONS_P_H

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

#include "animations.h"

QT_BEGIN_NAMESPACE

class QChartsAbstractAnimationPrivate
{
    Q_DECLARE_PUBLIC(QChartsAbstractAnimation)

public:
    QChartsAbstractAnimationPrivate(QChartsAbstractAnimation* q);
    virtual ~QChartsAbstractAnimationPrivate() = default;
    QChartsAbstractAnimation *q_ptr;

    virtual QVariant currentValue() const = 0;
    qreal currentValueAsReal(qreal defaultValue) const;
    virtual bool isRunning() const = 0;

    bool enabled;
};

class QChartsAnimationPrivate : public QChartsAbstractAnimationPrivate
{
    Q_DECLARE_PUBLIC(QChartsAnimation)

public:
    QChartsAnimationPrivate(QChartsAnimation* q);
    static QChartsAnimationPrivate* get(QChartsAnimation *item) { return item->d_func(); }

    QVariant currentValue() const;
    bool isRunning() const;

    QVariantAnimation variantAnimation;
};

class QChartsAnimationInOutPrivate : public QChartsAbstractAnimationPrivate
{
    Q_DECLARE_PUBLIC(QChartsAnimationInOut)

public:
    QChartsAnimationInOutPrivate(QChartsAnimationInOut* q);

    QVariant currentValue() const;
    bool isRunning() const;

    QVariantAnimation variantAnimationOut;
    QVariantAnimation variantAnimationIn;
    QPointer<QVariantAnimation> currentAnimation;
};

class QDataResizeAnimationPrivate : public QChartsAnimationInOutPrivate
{
    Q_DECLARE_PUBLIC(QDataResizeAnimation)

public:
    QDataResizeAnimationPrivate(QDataResizeAnimation* q);
    static QDataResizeAnimationPrivate* get(QDataResizeAnimation *item) { return item->d_func(); }

    QDataResizeAnimation::Type type;
    std::array<int, 2> range;
};

QT_END_NAMESPACE

#endif // ANIMATIONS_P_H
