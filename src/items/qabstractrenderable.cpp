// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractrenderable_p.h"
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

/*!
    \class QAbstractRenderable
    \inheaderfile items/qabstractrenderable.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all renderable QML types.

    Specific inherited classes are used instead of the base class.
*/

/*!
    \qmltype AbstractRenderable
    \nativetype QAbstractRenderable
    \inqmlmodule QtTimeSeriesCharts
    \brief Base type for all renderable types.

    This type cannot be instantiated directly.
*/

/*!
    \property QAbstractRenderable::backgroundColor
    \brief Background color of the renderable.

    By default, the value is unset and background is transparent.
*/
/*!
    \qmlproperty color AbstractRenderable::backgroundColor
    Background color of the renderable.

    By default, the value is unset and background is transparent.
*/

/*!
    \qmlsignal AbstractRenderable::backgroundColorChanged()
    This signal is emitted when background color changes.
*/

QAbstractRenderable::QAbstractRenderable(
    QAbstractRenderablePrivate &d,
    QQuickItem *parent
)
    : QQuickPaintedItem(parent)
    , d_ptr(&d)
{
    setAntialiasing(true);
    setRenderTarget(QQuickPaintedItem::FramebufferObject);

    auto r = d.renderer();
    if (r)
        r->setRenderable(this);
}

QAbstractRenderable::~QAbstractRenderable() {}

void QAbstractRenderable::paint(QPainter *painter)
{
    const QPainter::RenderHints painterHints = QPainter::Antialiasing
        | QPainter::TextAntialiasing
        | QPainter::SmoothPixmapTransform;
    painter->setRenderHints(painterHints);

    Q_D(QAbstractRenderable);
    d->renderer()->paint(painter);
}

QColor QAbstractRenderable::backgroundColor() const
{
    Q_D(const QAbstractRenderable);
    return d->backgroundColor;
}

void QAbstractRenderable::setBackgroundColor(const QColor& value)
{
    Q_D(QAbstractRenderable);
    d->backgroundColor = value;
    d->renderer()->markBackgroundDirty(QSGNode::DirtyMaterial);

    emit backgroundColorChanged();
    update();
}

QSGNode* QAbstractRenderable::updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *data)
{
    Q_D(QAbstractRenderable);
    return d->renderer()->updatePaintNode(oldNode, data);
}

void QAbstractRenderable::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    Q_D(QAbstractRenderable);
    d->renderer()->markBackgroundDirty(QSGNode::DirtyGeometry);
    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
}

QAbstractRenderablePrivate::QAbstractRenderablePrivate(QAbstractRenderable* q)
    : q_ptr(q)
{}

QSGNode* QAbstractRenderablePrivate::updatePaintNode(
    QSGNode* oldNode,
    QQuickItem::UpdatePaintNodeData* updatePaintNodeData
) {
    Q_Q(QAbstractRenderable);
    return q->QQuickPaintedItem::updatePaintNode(oldNode, updatePaintNodeData);
}

QT_END_NAMESPACE
