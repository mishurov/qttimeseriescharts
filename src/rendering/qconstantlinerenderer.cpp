// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qconstantlinerenderer_p.h"
#include <items/qconstantline.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QConstantLineRenderer::QConstantLineRenderer()
    : QAbstractRenderer()
    , m_dashesNode(nullptr)
    , m_dirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
{}

QPointer<QConstantLine> QConstantLineRenderer::line()
{
    return qobject_cast<QConstantLine*>(m_renderable);
}

bool QConstantLineRenderer::isObjectDataValid()
{
    return line() != nullptr && m_dirtyState.testAnyFlags(m_updateFlags);
}

QSGNode* QConstantLineRenderer::updateGeometryNodes(QSGNode *node)
{
    if (!m_dashesNode) {
        m_dashesNode = new QSGIndexedTrianglesGeoNode;
        node->appendChildNode(m_dashesNode);
    }
    if (m_dirtyState.testAnyFlag(QSGNode::DirtyMaterial)) {
        auto color = line()->color();
        m_dashesNode->updateColor(color);
        m_dirtyState.setFlag(QSGNode::DirtyMaterial, false);
    }
    if (m_dirtyState.testAnyFlag(QSGNode::DirtyGeometry)) {
        m_dashesNode->updateAll(
            m_dashes.shapeVertices(),
            m_dashes.shapeColors(),
            m_dashes.indices()
        );
        m_dirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
    return node;
}


inline qreal QConstantLineRenderer::lineWidth()
{
    auto l = line();
    return l->orientation() == Qt::Horizontal ? l->height() : l->width();
}

void QConstantLineRenderer::computeGeometry()
{
    if (!m_dirtyState.testAnyFlag(QSGNode::DirtyGeometry))
        return;

    m_dashes.clear();

    auto l = line();
    qreal width = l->width(),
          height = l->height(),
          halfWidth = width * 0.5,
          halfHeight = height * 0.5;

    bool isH = l->orientation() == Qt::Horizontal;

    QPointF start = isH ? QPointF(0, halfHeight) : QPointF(halfWidth, 0);
    QPointF end = isH ? QPointF(width, halfHeight) : QPointF(halfWidth, height);

    dashToRectangles(
        l->dashPattern(),
        m_dashes,
        start,
        end,
        lineWidth(),
        l->color(),
        l->capStyle(),
        false
    );
}

void QConstantLineRenderer::markDirty(QSGNode::DirtyStateBit bit)
{
    m_dirtyState.setFlag(bit);
}

void QConstantLineRenderer::paintGeometry(QPainter *painter)
{
    painter->setPen(Qt::NoPen);
    painter->setBrush(line()->color());
    painter->drawPath(m_dashes.path());
    m_dirtyState.setFlag(QSGNode::DirtyMaterial, false);
    m_dirtyState.setFlag(QSGNode::DirtyGeometry, false);
}

QT_END_NAMESPACE
