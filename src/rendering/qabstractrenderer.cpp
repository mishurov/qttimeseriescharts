// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractrenderer_p.h"
#include <items/qabstractrenderable.h>
#include <items/qabstractrenderable_p.h>
#include <QtQuick/QQuickWindow>

QT_BEGIN_NAMESPACE

QAbstractRenderer::QAbstractRenderer()
    : QObject(nullptr),
    m_renderable(nullptr),
    m_updateFlags({QSGNode::DirtyGeometry, QSGNode::DirtyMaterial}),
    m_rootNode(nullptr),
    m_paintedNode(nullptr),
    m_backgroundDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
{}

void QAbstractRenderer::setRenderable(QAbstractRenderable* renderable) {
    setParent(renderable);
    m_renderable = QPointer<QAbstractRenderable>(renderable);
}

QSGRendererInterface::GraphicsApi QAbstractRenderer::graphicsApi() const
{
    if (!m_renderable || !m_renderable->window())
        return QSGRendererInterface::Unknown;
    return m_renderable->window()->rendererInterface()->graphicsApi();
}

bool QAbstractRenderer::isGraphicsApiValid() const
{
    auto api = graphicsApi();
    return api != QSGRendererInterface::Unknown
        && api != QSGRendererInterface::Null;
}

bool QAbstractRenderer::isGraphicsApiRhiBased() const
{
    return QSGRendererInterface::isApiRhiBased(graphicsApi());
}

void QAbstractRenderer::markBackgroundDirty(QSGNode::DirtyStateBit bit)
{
    m_backgroundDirtyState.setFlag(bit);
}


QSGNode* QAbstractRenderer::updatePaintNode(QSGNode *node,
    QQuickItem::UpdatePaintNodeData *data)
{
    if (!isGraphicsApiValid()
        || !m_renderable
        || !m_renderable->window()
        || !isObjectDataValid()
    )
        return m_rootNode;

    if (!m_rootNode)
        m_rootNode = m_renderable->window()->createRectangleNode();

    if (m_backgroundDirtyState.testAnyFlags(m_updateFlags)) {
        auto color = m_renderable->backgroundColor();
        if (m_backgroundDirtyState.testAnyFlag(QSGNode::DirtyMaterial)) {
            m_rootNode->setColor(color);
            m_backgroundDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        }
        if (m_backgroundDirtyState.testAnyFlag(QSGNode::DirtyGeometry)) {
            m_rootNode->setRect(
                color.isValid() ? m_renderable->boundingRect() : QRectF()
            );
            m_backgroundDirtyState.setFlag(QSGNode::DirtyGeometry, false);
        }
    }

    computeGeometry();
    if (!isGraphicsApiRhiBased()) {
        auto renderablePrivate = QAbstractRenderablePrivate::get(m_renderable);
        if (!m_paintedNode) {
            m_paintedNode = renderablePrivate->updatePaintNode(nullptr, data);
            if (!m_paintedNode)
                return m_rootNode;
            m_rootNode->prependChildNode(m_paintedNode);
        } else {
            renderablePrivate->updatePaintNode(m_paintedNode, data);
        }
        return m_rootNode;
    }
    return updateGeometryNodes(m_rootNode);
}

void QAbstractRenderer::paint(QPainter *painter)
{
    paintGeometry(painter);
}

QT_END_NAMESPACE
