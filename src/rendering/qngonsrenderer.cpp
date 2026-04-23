// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qngonsrenderer_p.h"
#include <items/qngons.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QNGonsRenderer::QNGonsRenderer()
    : QAbstractRenderer()
    , m_dirtyShapeState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_dirtyStrokeState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_shapesNode(nullptr)
    , m_lineClipNode(nullptr)
    , m_stripGeoNode(nullptr)
{}

QPointer<QNGons> QNGonsRenderer::nGons()
{
    return qobject_cast<QNGons*>(m_renderable);
}

bool QNGonsRenderer::isObjectDataValid()
{
    return nGons() != nullptr
        && (
            m_dirtyShapeState.testAnyFlags(m_updateFlags)
            || m_dirtyStrokeState.testAnyFlags(m_updateFlags)
           );
}

void QNGonsRenderer::computeGeometry()
{
    auto ns = nGons();

    if (m_dirtyShapeState.testAnyFlag(QSGNode::DirtyGeometry)
        || m_dirtyStrokeState.testAnyFlags(m_updateFlags)
    ) {
        m_roundedNGons.clearStroke();
        const QPen& pen = ns->strokeConfiguration()->pen();
        m_roundedNGons.setClippedStroke(ns->width(), ns->height(), pen.color());
    }

    if (!m_dirtyShapeState.testAnyFlags(m_updateFlags))
        return;

    // TODO index/color update optimisation
    m_roundedNGons.clearShape();
    auto rads = ns->radiuses();
    auto coords = coordinates();
    auto colors = ns->fillColors();
    int coordsSize = coords.size();
    int colorsSize = colors.size();
    int radsSize = rads.size();
    for (int i = 0; i < coordsSize; i++) {
        auto& coord = coords.at(i);
        int radiusIndex = qMin(i, radsSize - 1);
        qreal radius = rads.at(radiusIndex);
        int colorIndex = qMin(i, colorsSize - 1);
        const QColor& fillColor = colors.at(colorIndex);
        m_roundedNGons.addNgon(
            coord,
            ns->sideCount(),
            radius,
            ns->cornerRadius(),
            fillColor
        );
    }
}

QSGNode* QNGonsRenderer::updateGeometryNodes(QSGNode *node)
{
    if (!m_shapesNode) {
        m_shapesNode = new QSGIndexedTrianglesGeoNode;
        node->appendChildNode(m_shapesNode);
    }

    // TODO not good probably lineclip should create linestrip inside
    if (!m_lineClipNode) {
        m_lineClipNode = new QSGLineClipNode;
        node->appendChildNode(m_lineClipNode);
    }
    if (!m_stripGeoNode) {
        m_stripGeoNode = new QSGStripGeoNode;
        m_lineClipNode->appendChildNode(m_stripGeoNode);
    }

    if (m_dirtyShapeState.testAnyFlags(m_updateFlags)) {
        m_shapesNode->updateAll(
            m_roundedNGons.shapeVertices(),
            m_roundedNGons.shapeColors(),
            m_roundedNGons.indices()
        );
    }

    if (
        m_dirtyShapeState.testAnyFlag(QSGNode::DirtyGeometry)
        || m_dirtyStrokeState.testAnyFlags(m_updateFlags)
    ) {
        auto ns = nGons();
        const QPen& pen = ns->strokeConfiguration()->pen();
        if (
            m_dirtyShapeState.testAnyFlag(QSGNode::DirtyGeometry)
            || m_dirtyStrokeState.testAnyFlag(QSGNode::DirtyGeometry)
        ) {
            m_lineClipNode->setPath(m_roundedNGons.path(), pen);
        }
        m_stripGeoNode->setPoints(
            m_roundedNGons.clippedStrokeVertices(),
            {pen.color()}
        );
    }

    m_dirtyShapeState.setFlag(QSGNode::DirtyMaterial, false);
    m_dirtyShapeState.setFlag(QSGNode::DirtyGeometry, false);
    m_dirtyStrokeState.setFlag(QSGNode::DirtyMaterial, false);
    m_dirtyStrokeState.setFlag(QSGNode::DirtyGeometry, false);
    return node;
}

void QNGonsRenderer::markShapeDirty(QSGNode::DirtyStateBit bit)
{
    m_dirtyShapeState.setFlag(bit);
}

void QNGonsRenderer::markStrokeDirty(QSGNode::DirtyStateBit bit)
{
    m_dirtyStrokeState.setFlag(bit);
}

QList<QPointF> QNGonsRenderer::coordinates()
{
    auto ns = nGons();
    auto coordinates = ns->coordinates();
    auto radiuses = ns->radiuses();
    if (radiuses.empty())
        return {};

    if (coordinates.empty()) {
        auto strokeWidth = ns->strokeConfiguration()->width();
        auto radius = radiuses.at(0);
        qreal fullRadius = radius + strokeWidth;
        return { QPointF(fullRadius, fullRadius) };
    }
    return coordinates;
}

void QNGonsRenderer::paintGeometry(QPainter *painter)
{
    auto ns = nGons();
    const QPen& pen = ns->strokeConfiguration()->pen();
    painter->setPen(pen);
    auto colors = ns->fillColors();
    int colorsSize = colors.size();
    const auto& originalPath = m_roundedNGons.path();
    QPainterPath currentPath;
    int nGonIndex = 0;
    int elCount = originalPath.elementCount();
    for (int i = 0; i <= elCount; ++i) {
        const auto& el = i < elCount
            ? originalPath.elementAt(i)
            : originalPath.elementAt(i - 1);
        if (el.isMoveTo() || i == elCount) {
            if (!currentPath.isEmpty()) {
                int colorIndex = qMin(nGonIndex, colorsSize - 1);
                const QColor& fillColor = colors.at(colorIndex);
                painter->setBrush(fillColor);
                painter->drawPath(currentPath);
                nGonIndex++;
            }
            currentPath = QPainterPath();
            currentPath.moveTo(el.x, el.y);
        } else if (el.isLineTo()) {
            currentPath.lineTo(el.x, el.y);
        }
    }

    m_dirtyShapeState.setFlag(QSGNode::DirtyMaterial, false);
    m_dirtyShapeState.setFlag(QSGNode::DirtyGeometry, false);
    m_dirtyStrokeState.setFlag(QSGNode::DirtyMaterial, false);
    m_dirtyStrokeState.setFlag(QSGNode::DirtyGeometry, false);
}

QT_END_NAMESPACE
