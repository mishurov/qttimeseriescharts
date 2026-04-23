// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTRENDERABLE_H
#define QABSTRACTRENDERABLE_H

#include <QtQuick/QQuickPaintedItem>

QT_BEGIN_NAMESPACE

class QAbstractRenderablePrivate;

class QAbstractRenderable : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor NOTIFY backgroundColorChanged)
    Q_DECLARE_PRIVATE(QAbstractRenderable)

    QML_ANONYMOUS
public:
    virtual ~QAbstractRenderable();

    virtual void paint(QPainter *painter) override;

    QColor backgroundColor() const;
    void setBackgroundColor(const QColor& value);

signals:
    void backgroundColorChanged();

protected:
    QAbstractRenderable(QAbstractRenderablePrivate &d, QQuickItem *parent);
    QScopedPointer<QAbstractRenderablePrivate> d_ptr;

    virtual QSGNode* updatePaintNode(QSGNode *oldNode, QQuickItem::UpdatePaintNodeData *data) override;
    virtual void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

private:
    Q_DISABLE_COPY(QAbstractRenderable)
};

QT_END_NAMESPACE

#endif // QABSTRACTRENDERABLE_H
