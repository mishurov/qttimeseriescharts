// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractaxisrenderer_p.h"
#include <items/axes/qabstractaxis.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QAbstractAxisRenderer::QAbstractAxisRenderer()
    : QAbstractRenderer()
    , m_borderNode(nullptr)
    , m_borderDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_ticksNode(nullptr)
    , m_ticksDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_labelsDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_textNode(nullptr)
{
}

QPointer<QAbstractAxis> QAbstractAxisRenderer::axis()
{
    return qobject_cast<QAbstractAxis*>(m_renderable);
}

bool QAbstractAxisRenderer::isObjectDataValid() {
    auto a = axis();
    return a != nullptr
        && a->ticksAlignment()
        && ((a->drawTicks() && m_ticksDirtyState.testAnyFlags(m_updateFlags))
            || (a->drawBorder() && m_borderDirtyState.testAnyFlags(m_updateFlags))
            || m_labelsDirtyState.testAnyFlags(m_updateFlags));
}

void QAbstractAxisRenderer::markBorderDirty(QSGNode::DirtyStateBit bit)
{
    m_borderDirtyState.setFlag(bit);
}

void QAbstractAxisRenderer::markTicksDirty(QSGNode::DirtyStateBit bit)
{
    m_ticksDirtyState.setFlag(bit);
}

void QAbstractAxisRenderer::markLabelsDirty(QSGNode::DirtyStateBit bit)
{
    m_labelsDirtyState.setFlag(bit);
}

RoundedRectangles::Corners QAbstractAxisRenderer::ticksCorners()
{
    switch (axis()->ticksAlignment())
    {
        case Qt::AlignLeft:
            return RoundedRectangles::Right;
        case Qt::AlignRight:
            return RoundedRectangles::Left;
        case Qt::AlignTop:
            return RoundedRectangles::Bottom;
        case Qt::AlignBottom:
            return RoundedRectangles::Top;
    }
    return RoundedRectangles::None;
}

QSGNode* QAbstractAxisRenderer::updateGeometryNodes(QSGNode *node) {
    auto a = axis();

    if (!m_borderNode && !m_ticksNode && !m_textNode) {
        m_borderNode = new QSGIndexedTrianglesGeoNode;
        m_ticksNode = new QSGIndexedTrianglesGeoNode;
        m_textNode = m_renderable->window()->createTextNode();
        node->appendChildNode(m_ticksNode);
        node->appendChildNode(m_borderNode);
        node->appendChildNode(m_textNode);
        m_borderNode->geometry()->setVertexDataPattern(QSGGeometry::StaticPattern);
    }

    if (a->drawTicks() && m_ticksDirtyState.testAnyFlags(m_updateFlags)) {
        if (m_ticksDirtyState.testAnyFlag(QSGNode::DirtyMaterial)) {
            m_ticksNode->updateColor(a->ticksColor());
            m_ticksDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        } 
        if (m_ticksDirtyState.testAnyFlag(QSGNode::DirtyGeometry)) {
            m_ticksNode->updateAll(
                m_ticks.shapeVertices(),
                m_ticks.shapeColors(),
                m_ticks.indices()
            );
            m_ticksDirtyState.setFlag(QSGNode::DirtyGeometry, false);
        }
    }

    if (a->drawBorder() && m_borderDirtyState.testAnyFlags(m_updateFlags)) {
        if (m_borderDirtyState.testAnyFlag(QSGNode::DirtyMaterial)) {
            m_borderNode->updateColor(a->borderColor());
            m_borderDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        }
        if (m_borderDirtyState.testAnyFlag(QSGNode::DirtyGeometry)) {
            m_borderNode->updateAll(
                m_border.shapeVertices(),
                m_border.shapeColors(),
                m_border.indices()
            );
            m_borderDirtyState.setFlag(QSGNode::DirtyGeometry, false);
        }
    }

    if (m_labelsDirtyState.testAnyFlags(m_updateFlags)) {
        if (m_labelsDirtyState.testAnyFlag(QSGNode::DirtyMaterial)) {
            m_textNode->setColor(a->tickLabelsColor());
            m_labelsDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        }
        if (m_labelsDirtyState.testAnyFlag(QSGNode::DirtyGeometry)) {
            m_textNode->clear();
            m_textNode->addTextLayout(QPointF(0, 0), &m_textLayout);
            m_textNode->addTextLayout(QPointF(0, 0), &m_boldTextLayout);
            m_labelsDirtyState.setFlag(QSGNode::DirtyGeometry, false);
        }
    }
    return node;
}

void QAbstractAxisRenderer::paintGeometry(QPainter *painter)
{
    auto a = axis();

    painter->setPen(a->tickLabelsColor());
    m_textLayout.draw(painter, QPointF(0, 0));
    m_boldTextLayout.draw(painter, QPointF(0, 0));
    m_labelsDirtyState.setFlag(QSGNode::DirtyMaterial, false);
    m_labelsDirtyState.setFlag(QSGNode::DirtyGeometry, false);

    painter->setPen(Qt::NoPen);

    if (a->drawTicks()) {
        painter->setBrush(a->ticksColor());
        painter->drawPath(m_ticks.path());
        m_ticksDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_ticksDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    if (a->drawBorder()) {
        painter->setBrush(a->borderColor());
        painter->drawPath(m_border.path());
        m_borderDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_borderDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
}

QT_END_NAMESPACE
