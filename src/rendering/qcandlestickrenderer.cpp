// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qcandlestickrenderer_p.h"
#include "qcandlestickrenderer_p.h"
#include <items/qstrokeconfiguration.h>
#include <items/series/qohlcseries_p.h>
#include <items/axes/qtimeaxis_p.h>
#include <items/axes/qvalueaxis_p.h>
#include <datamodel/modelmappers.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QCandlestickRenderer::QCandlestickRenderer()
    : QAbstractSeriesRenderer()
    , m_bodiesNode(nullptr)
    , m_srokeStripNode(nullptr)
    , m_strokeClipNode(nullptr)
    , m_wicksNode(nullptr)
    , m_bodiesDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_strokeDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_wicksDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
{
}

void QCandlestickRenderer::markBodiesDirty(QSGNode::DirtyStateBit bit)
{
    m_bodiesDirtyState.setFlag(bit);
}

void QCandlestickRenderer::markStrokeDirty(QSGNode::DirtyStateBit bit)
{
    m_strokeDirtyState.setFlag(bit);
}

void QCandlestickRenderer::markWicksDirty(QSGNode::DirtyStateBit bit)
{
    m_wicksDirtyState.setFlag(bit);
}

QPointer<QOhlcSeries> QCandlestickRenderer::ohlcSeries() 
{
    return qobject_cast<QOhlcSeries*>(m_renderable);
}

bool QCandlestickRenderer::isObjectDataValid()
{
    auto s = ohlcSeries();
    return s != nullptr
        && s->timeAxis()
        && s->valueAxis()
        && (
            m_wicksDirtyState.testAnyFlags(m_updateFlags)
            || m_bodiesDirtyState.testAnyFlags(m_updateFlags)
            || m_strokeDirtyState.testAnyFlags(m_updateFlags)
        );
}

void QCandlestickRenderer::computeGeometry() {
    assignCurrentItems();
    if (m_visibleMin > m_visibleMax || !qIsFinite(m_baseValue))
        return;
    assignCurrentAnimations();
    assignCurrentConfiguration();

    m_bodies.clear();
    m_wicks.clear();

    auto s = ohlcSeries();
    auto mapper = s->ohlcModelMapper();
    auto colorMapper = qobject_cast<QColorModelMapper*>(m_mapper);

    auto appearance = s->candlestickAppearance();
    qreal barSemiSpacing = m_ta->barSpacing() * 0.5;
    qreal bodyWidth = m_ta->barSpacing() * appearance->bodyWidth();
    qreal bodySemiWidth = bodyWidth * 0.5;

    QColor bodyUpColor = appearance->bodyUpColor();
    QColor bodyDownColor = appearance->bodyDownColor();
    QColor wickUpColor = appearance->wickUpColor();
    QColor wickDownColor = appearance->wickDownColor();
    QColor strokeUpColor = appearance->strokeUpColor();
    QColor strokeDownColor = appearance->strokeDownColor();

    auto wickStrokeConf = appearance->wickStrokeConfiguration();
    qreal wickWidth = wickStrokeConf->width();
    qreal wickSemiWidth = wickWidth * 0.5;
    auto wickCapStyle = wickStrokeConf->capStyle();
    auto wickDashPattern = wickStrokeConf->dashPattern();

    qreal cornerRadius = appearance->cornerRadius();

    QColor dataColor;
    bool hasDataColor;
    QList<QColor*> colors;
    qreal value, x, y, sy, open, high, low, close, openY, highY, lowY, closeY;
    QColor bodyColor;
    QColor strokeColor;
    QColor wickColor;
    for (int seriesIndex = m_visibleMin; seriesIndex <= m_visibleMax; seriesIndex++) {
        int timeIndex = m_s->indexToTimeIndex(seriesIndex);
        if (timeIndex < 0)
            continue;
        x = m_ta->logicalToCoordinate(timeIndex);
        if (!qIsFinite(x))
            continue;

        if (m_lastValueChanging && seriesIndex == m_lastValueIndex)
            value = m_lastValue;
        else
            value = m_mapper->value(seriesIndex);
        if (!qIsFinite(value))
            continue;

        if (m_autoScaling)
            y = m_vap->valueToCoordinate(value, m_baseValue, m_autoScaleMin, m_autoScaleMax);
        else
            y = m_vap->valueToCoordinate(value, m_baseValue);

        qreal alpha = 1;
        bool itemScaling = false;
        if ((m_dataScaling || m_dataBlending)
            && seriesIndex >= m_dataResizeMin
            && seriesIndex <= m_dataResizeMax
        ) {
            itemScaling = m_dataScaling;
            //if (m_dataScaling && !bandMapper && (m_isLine || m_isArea || m_isHistogram))
            //    y = y + (m_dataScaleBaseY - y) * (1 - m_dataResizeValue);
            if (m_dataBlending)
                alpha = m_dataResizeValue;
        }

        hasDataColor = false;
        if (colorMapper) {
            dataColor = colorMapper->color(seriesIndex);
            hasDataColor = dataColor.isValid();
        }

        // actual rendering code
        open = mapper->open(seriesIndex);
        high = mapper->high(seriesIndex);
        low = mapper->low(seriesIndex);
        close = value;
        if (m_autoScaling) {
            openY = m_vap->valueToCoordinate(open, m_baseValue, m_autoScaleMin, m_autoScaleMax);
            highY = m_vap->valueToCoordinate(high, m_baseValue, m_autoScaleMin, m_autoScaleMax);
            lowY = m_vap->valueToCoordinate(low, m_baseValue, m_autoScaleMin, m_autoScaleMax);
        } else {
            openY = m_vap->valueToCoordinate(open, m_baseValue);
            highY = m_vap->valueToCoordinate(high, m_baseValue);
            lowY = m_vap->valueToCoordinate(low, m_baseValue);
        }
        closeY = y;

        bool bull = close > open;

        if (itemScaling) {
            qreal bodySemiHeight = qAbs(openY - closeY) * 0.5;
            qreal inverseValue = 1 - m_dataResizeValue;
            qreal bodyDeltaY = bodySemiHeight * inverseValue;
            qreal bodyMidY = qMin(openY, closeY) + bodySemiHeight;
            if (bull)
                 bodyDeltaY *= -1;
            qreal highDeltaY = bodyMidY - highY;
            qreal lowDeltaY = lowY - bodyMidY;
            openY += bodyDeltaY;
            closeY -= bodyDeltaY;
            highY += highDeltaY * inverseValue;
            lowY -= lowDeltaY * inverseValue;
        }

        if (hasDataColor) {
            bodyColor = dataColor;
            wickColor = dataColor;
        } else if (bull) {
            bodyColor = bodyUpColor;
            wickColor = wickUpColor;
            strokeColor = strokeUpColor;
        } else {
            bodyColor = bodyDownColor;
            wickColor = wickDownColor;
            strokeColor = strokeDownColor;
        }

        if (alpha < 1) {
            colors = { &bodyColor, &wickColor, &strokeColor };
            for (auto c : colors)
                c->setAlphaF(c->alphaF() * alpha);
        }

        m_bodies.addRoundedRectangleWithStroke(
            QPointF(x - bodySemiWidth, bull ? closeY : openY),
            bodyWidth,
            qAbs(openY - closeY),
            cornerRadius,
            RoundedRectangles::All,
            bodyColor,
            strokeColor,
            barSemiSpacing - bodySemiWidth,
            m_seriesHeight
        );

        sy = bull ? closeY : openY;
        if (sy > highY) {
            sy += wickSemiWidth;
            dashToRectangles(
                wickDashPattern,
                m_wicks,
                QPointF(x, highY),
                QPointF(x, sy),
                wickWidth,
                wickColor,
                wickCapStyle,
                false
            );
        }

        sy = bull ? openY : closeY;
        if (sy < lowY) {
            dashToRectangles(
                wickDashPattern,
                m_wicks,
                QPointF(x, sy),
                QPointF(x, lowY),
                wickWidth,
                wickColor,
                wickCapStyle,
                true
            );
        }
    }
}

QSGNode* QCandlestickRenderer::updateGeometryNodes(QSGNode *node) {
    auto s = this->ohlcSeries();

    bool drawBodies = s->candlestickAppearance()->drawBodies();
    bool bodiesDirty = m_bodiesDirtyState.testAnyFlags(m_updateFlags);
    bool drawStroke = s->candlestickAppearance()->drawStroke();
    bool strokeDirty = m_strokeDirtyState.testAnyFlags(m_updateFlags);
    bool wicksDirty = m_wicksDirtyState.testAnyFlags(m_updateFlags);

    if (!m_wicksNode) {
        m_wicksNode = new QSGIndexedTrianglesGeoNode;
        node->appendChildNode(m_wicksNode);
    }
    if (!m_bodiesNode) {
        m_bodiesNode = new QSGIndexedTrianglesGeoNode;
        node->appendChildNode(m_bodiesNode);
    }
    if (!m_strokeClipNode) {
        m_strokeClipNode = new QSGLineClipNode;
        node->appendChildNode(m_strokeClipNode);
    }
    if (!m_srokeStripNode) {
        m_srokeStripNode = new QSGStripGeoNode;
        m_strokeClipNode->appendChildNode(m_srokeStripNode);
    }

    if (wicksDirty) {
        m_wicksNode->updateAll(
            m_wicks.shapeVertices(),
            m_wicks.shapeColors(),
            m_wicks.indices()
        );
        m_wicksDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_wicksDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    if (drawBodies && bodiesDirty) {
        m_bodiesNode->updateAll(
            m_bodies.shapeVertices(),
            m_bodies.shapeColors(),
            m_bodies.indices()
        );
    } else if (!drawBodies) {
        m_bodiesNode->updateAll(
            QList<QPointF>(),
            QList<QColor>(),
            QList<int>()
        );
    }
    if (bodiesDirty) {
        m_bodiesDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_bodiesDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    if (drawStroke && strokeDirty) {
        m_strokeClipNode->setPath(
            m_bodies.path(),
            s->candlestickAppearance()->strokeConfiguration()->pen()
        );
        m_srokeStripNode->setPoints(
            m_bodies.clippedStrokeVertices(),
            m_bodies.clippedStrokeColors()
        );
    } else if (!drawStroke) {
        m_strokeClipNode->setPath(QPainterPath(), QPen());
    }
    if (strokeDirty) {
        m_strokeDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_strokeDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    return node;
}

void QCandlestickRenderer::paintGeometry(QPainter *painter) {
    auto s = ohlcSeries();
    int barIndex = -1;
    QPainterPath barPath;
    painter->setPen(Qt::NoPen);
    for (int i = 0; i < m_wicks.path().elementCount(); i++) {
        auto element = m_wicks.path().elementAt(i);
        if (element.type == QPainterPath::MoveToElement) {
            if (barIndex > -1)
                painter->drawPath(barPath);
            barIndex++;
            barPath.clear();
            barPath.moveTo(element.x, element.y);
            painter->setBrush(m_wicks.fillColors().at(barIndex));
        } else {
            barPath.lineTo(element.x, element.y);
        }
    }
    painter->drawPath(barPath);
    m_wicksDirtyState.setFlag(QSGNode::DirtyMaterial, false);
    m_wicksDirtyState.setFlag(QSGNode::DirtyGeometry, false);

    auto appearance = s->candlestickAppearance();
    bool drawStroke = appearance->drawStroke();
    bool drawBodies = appearance->drawBodies();
    auto pen = appearance->strokeConfiguration()->pen();

    barIndex = -1;
    for (int i = 0; i < m_bodies.path().elementCount(); i++) {
        auto element = m_bodies.path().elementAt(i);
        if (element.type == QPainterPath::MoveToElement) {
            if (barIndex > -1)
                painter->drawPath(barPath);
            barIndex++;
            barPath.clear();
            barPath.moveTo(element.x, element.y);
            if (drawBodies) {
                painter->setBrush(m_bodies.fillColors().at(barIndex));
            } else {
                painter->setBrush(Qt::NoBrush); 
            }
            if (drawStroke) {
                pen.setColor(m_bodies.strokeColors().at(barIndex));
                painter->setPen(pen);
            } else {
                painter->setPen(Qt::NoPen);
            }
        } else {
            barPath.lineTo(element.x, element.y);
        }
    }
    painter->drawPath(barPath);

    if (drawBodies) {
        m_bodiesDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_bodiesDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
    if (drawStroke) {
        m_strokeDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_strokeDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
}

QT_END_NAMESPACE
