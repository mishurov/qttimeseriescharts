// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTRENDERER_P_H
#define QABSTRACTRENDERER_P_H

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

#include <QtQuick/QQuickItem>
#include <QtQuick/QSGRendererInterface>
#include <QtQuick/QSGRectangleNode>

QT_BEGIN_NAMESPACE

class QAbstractRenderable;

class QAbstractRenderer : public QObject
{
    Q_OBJECT

public:
    QAbstractRenderer();

    QSGNode* updatePaintNode(QSGNode *node,
            QQuickItem::UpdatePaintNodeData *data);
    void paint(QPainter *painter);

    void markBackgroundDirty(QSGNode::DirtyStateBit bit);

    void setRenderable(QAbstractRenderable* renderable);

protected:
    QSGRendererInterface::GraphicsApi graphicsApi() const;
    bool isGraphicsApiValid() const;
    bool isGraphicsApiRhiBased() const;
    virtual bool isObjectDataValid() = 0;
    virtual void computeGeometry() = 0;
    virtual QSGNode* updateGeometryNodes(QSGNode *node) = 0;
    virtual void paintGeometry(QPainter *painter) = 0;

protected:
    QPointer<QAbstractRenderable> m_renderable;
    qreal m_devicePixelRatio;
    QFlags<QSGNode::DirtyStateBit> m_updateFlags;
    QSGRectangleNode* m_rootNode;
    QSGNode* m_paintedNode;
private:
    QSGNode::DirtyState m_backgroundDirtyState;
};

QT_END_NAMESPACE

#endif // QABSTRACTRENDERER_P_H
