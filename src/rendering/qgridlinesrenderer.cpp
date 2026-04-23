// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qgridlinesrenderer_p.h"
#include <items/qgridlines.h>
#include <items/axes/qtimeaxis_p.h>
#include <items/axes/qvalueaxis_p.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QGridLinesRenderer::QGridLinesRenderer()
    : QAbstractRenderer()
{
}

QPointer<QGridLines> QGridLinesRenderer::gridLines()
{
    return qobject_cast<QGridLines*>(m_renderable);
}

bool QGridLinesRenderer::isObjectDataValid()
{
    auto g = gridLines();
    if (g == nullptr)
        return false;
    for (QAbstractAxis* axis : g->axes()) {
        if (m_dirtyStates.value(axis).testAnyFlags(m_updateFlags))
            return true;
    }
    return false;
}

QSGNode* QGridLinesRenderer::updateGeometryNodes(QSGNode *node)
{
    auto linesKeys = m_lines.keys();
    for (QAbstractAxis* axis : linesKeys) {
        QSGIndexedTrianglesGeoNode* linesNode = m_nodes.value(axis, nullptr);
        if (!linesNode) {
            linesNode = new QSGIndexedTrianglesGeoNode;
            node->appendChildNode(linesNode);
            m_nodes.insert(axis, linesNode);
        }
        if (m_dirtyStates.value(axis).testAnyFlag(QSGNode::DirtyMaterial)) {
            linesNode->updateColor(axisLinesColor(axis));
            markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial, false);
        }
        if (m_dirtyStates.value(axis).testAnyFlag(QSGNode::DirtyGeometry)) {
            linesNode->updateAll(
                m_lines[axis].shapeVertices(),
                m_lines[axis].shapeColors(),
                m_lines[axis].indices()
            );
            markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry, false);
        }
    }
    auto nodesKeys = m_nodes.keys();
    for (QAbstractAxis* axis : nodesKeys) {
        if (linesKeys.contains(axis))
            continue;
        QSGIndexedTrianglesGeoNode* linesNode = m_nodes.value(axis, nullptr);
        if (!linesNode)
            continue;
        node->removeChildNode(linesNode);
        m_nodes.remove(axis);
        delete linesNode;
        if (m_dirtyStates.contains(axis))
            m_dirtyStates.remove(axis);
    }
    return node;
}

const QColor QGridLinesRenderer::axisLinesColor(QAbstractAxis* axis)
{
    if (axis->gridLinesColor().isValid())
        return axis->gridLinesColor();

    bool isHorizontal = !!qobject_cast<QTimeAxis*>(axis);
    return isHorizontal
        ? gridLines()->verticalLinesColor()
        : gridLines()->horizontalLinesColor();
}

qreal QGridLinesRenderer::axisLinesWidth(QAbstractAxis* axis)
{
    if (qIsFinite(axis->gridLinesWidth()) && axis->gridLinesWidth())
        return axis->gridLinesWidth();

    bool isHorizontal = !!qobject_cast<QTimeAxis*>(axis);
    return isHorizontal
        ? gridLines()->verticalLinesWidth()
        : gridLines()->horizontalLinesWidth();
}

void QGridLinesRenderer::paintGeometry(QPainter *painter)
{
    painter->setPen(Qt::NoPen);
    for (QAbstractAxis* axis : m_lines.keys()) {
        painter->setBrush(axisLinesColor(axis));
        painter->drawPath(m_lines[axis].path());
        markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry, false);
        markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial, false);
    }
}

void QGridLinesRenderer::markAxisGridLinesDirty(
    QAbstractAxis* axis,
    QSGNode::DirtyStateBit bit,
    bool on
) {
    auto flags = m_dirtyStates.value(axis);
    flags.setFlag(bit, on);
    m_dirtyStates.insert(axis, flags);
}

void QGridLinesRenderer::computeGeometry()
{
    QList<QRectF> axisLines;

    for (QAbstractAxis* axis : gridLines()->axes()) {
        if (!m_dirtyStates.value(axis).testAnyFlag(QSGNode::DirtyGeometry))
            continue;
        qreal width = axisLinesWidth(axis), halfWidth = width * 0.5;
        if (!width)
            continue;
        auto valueAxis = qobject_cast<QValueAxis*>(axis);
        if (valueAxis) {
            auto valueAxisPrivate = QValueAxisPrivate::get(valueAxis);
            m_lines[axis].clear();
            for (const qreal& logical : valueAxisPrivate->tickLogicals) {
                qreal y = valueAxis->logicalToCoordinate(logical);
                y = gridLines()->mapFromItem(valueAxis, QPointF(0, y)).y();
                m_lines[axis].addRectangle(
                    QPointF(0, y - halfWidth),
                    gridLines()->width(),
                    width,
                    axisLinesColor(axis)
                );
            }
            continue;
        }
        auto timeAxis = qobject_cast<QTimeAxis*>(axis);
        if (!timeAxis)
            continue;
        qreal visibleMin = timeAxis->visibleLogicalMin();
        qreal visibleMax = timeAxis->visibleLogicalMax();
        m_lines[axis].clear();
        auto timeAxisPrivate = QTimeAxisPrivate::get(timeAxis);
        for (const int& index : timeAxisPrivate->tickIndices) {
            if (index < visibleMin || index > visibleMax)
                continue;
            qreal x = timeAxis->logicalToCoordinate(index);
            x = gridLines()->mapFromItem(timeAxis, QPointF(x, 0)).x();
            m_lines[axis].addRectangle(
                QPointF(x - halfWidth, 0),
                width,
                gridLines()->height(),
                axisLinesColor(axis)
            );
        }
    }
}

QT_END_NAMESPACE
