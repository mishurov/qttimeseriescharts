// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qhistogramrenderer_p.h"
#include <items/qstrokeconfiguration.h>
#include <items/series/qcolorseries_p.h>
#include <items/axes/qtimeaxis_p.h>
#include <items/axes/qvalueaxis_p.h>
#include <datamodel/modelmappers.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QHistogramRenderer::QHistogramRenderer()
    : QAbstractSeriesRenderer()
    , m_barsNode(nullptr)
    , m_lineClipNode(nullptr)
    , m_stripGeoNode(nullptr)
    , m_barsDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_strokeDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
{
}

void QHistogramRenderer::markBarsDirty(QSGNode::DirtyStateBit bit)
{
    m_barsDirtyState.setFlag(bit);
}

void QHistogramRenderer::markStrokeDirty(QSGNode::DirtyStateBit bit)
{
    m_strokeDirtyState.setFlag(bit);
}

bool QHistogramRenderer::isObjectDataValid()
{
    auto s = series();
    return s != nullptr
        && s->timeAxis()
        && s->valueAxis()
        && (
            m_strokeDirtyState.testAnyFlags(m_updateFlags)
            || m_barsDirtyState.testAnyFlags(m_updateFlags)
        );
}

void QHistogramRenderer::computeGeometry() {
    assignCurrentItems();
    if (m_visibleMin > m_visibleMax || !qIsFinite(m_baseValue))
        return;
    assignCurrentAnimations();
    assignCurrentConfiguration();

    m_bars.clear();
    QColor confFillColor = m_histogramAppearance->fillColor();
    QColor confStrokeColor = m_histogramAppearance->strokeColor();
    qreal width = m_ta->barSpacing() * m_histogramAppearance->barWidth();
    qreal radius = m_histogramAppearance->cornerRadius();
    qreal semiWidth = width * 0.5;
    qreal semiBar = m_ta->barSpacing() * 0.5;

    auto colorMapper = qobject_cast<QColorModelMapper*>(m_mapper);
    auto bandMapper = qobject_cast<QBandModelMapper*>(m_mapper);
    QColor dataColor;
    bool hasDataColor;
    QList<QColor*> colors;
    qreal value, x, y, y0, height;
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
            if (m_dataScaling && !bandMapper && (m_isLine || m_isArea || m_isHistogram))
                y = y + (m_dataScaleBaseY - y) * (1 - m_dataResizeValue);
            if (m_dataBlending)
                alpha = m_dataResizeValue;
        }

        hasDataColor = false;
        if (colorMapper) {
            dataColor = colorMapper->color(seriesIndex);
            hasDataColor = dataColor.isValid();
        }

        // TODO actual rendering code
        y0 = m_appearanceBaseY;

        if (bandMapper) {
            qreal lowerValue = bandMapper->lower(seriesIndex);
            qreal lowerY = m_vap->valueToCoordinate(lowerValue, m_baseValue);

            if (y0 > lowerY) {
                y0 = lowerY;
            } else {
                qreal topHeight = qAbs(y0 - y);
                qreal bottomHeight = qAbs(y0 - lowerY);
                if (topHeight < bottomHeight) {
                    y = y0;
                    y0 = lowerY;
                }
            }

            if (itemScaling) {
                qreal semiHeight = qAbs(y0 - y) * 0.5;
                qreal deltaY = semiHeight * (1 - m_dataResizeValue);
                y += deltaY;
                y0 -= deltaY;
            }
        }

        height = qAbs(y - y0);

        QColor fillColor = confFillColor;
        QColor strokeColor = confStrokeColor;
        if (hasDataColor || !fillColor.isValid())
            fillColor = dataColor;
        if (!strokeColor.isValid())
            strokeColor = dataColor;

        if (alpha < 1) {
            colors = { &fillColor, &strokeColor };
            for (auto c : colors)
                c->setAlphaF(c->alphaF() * alpha);
        }

        m_bars.addRoundedRectangleWithStroke(
            QPointF(x - semiWidth, y <= y0 ? y : y0),
            width,
            height,
            radius,
            y <= y0 ? RoundedRectangles::Top : RoundedRectangles::Bottom,
            fillColor,
            strokeColor,
            semiBar - semiWidth,
            m_seriesHeight
        );
    }
}

QSGNode* QHistogramRenderer::updateGeometryNodes(QSGNode *node) {
    auto s = series();
    bool drawFill = s->histogramAppearance()->drawFill();
    bool barsDirty = m_barsDirtyState.testAnyFlags(m_updateFlags);
    bool drawStroke = s->histogramAppearance()->drawStroke();
    bool strokeDirty = m_strokeDirtyState.testAnyFlags(m_updateFlags);

    if (!m_barsNode) {
        m_barsNode = new QSGIndexedTrianglesGeoNode;
        node->appendChildNode(m_barsNode);
    }
    if (!m_lineClipNode) {
        m_lineClipNode = new QSGLineClipNode;
        node->appendChildNode(m_lineClipNode);
    }
    if (!m_stripGeoNode) {
        m_stripGeoNode = new QSGStripGeoNode;
        m_lineClipNode->appendChildNode(m_stripGeoNode);
    }
    QList<QColor> fillColor = { s->histogramAppearance()->fillColor() };

    if (drawFill && barsDirty) {
        m_barsNode->updateAll(
            m_bars.shapeVertices(),
            m_bars.shapeColors(),
            m_bars.indices()
        );
    } else if (!drawFill) {
        m_barsNode->updateAll(
            QList<QPointF>(),
            QList<QColor>(),
            QList<int>()
        );
    }
    if (barsDirty) {
        m_barsDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_barsDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    if (drawStroke && strokeDirty) {
        m_lineClipNode->setPath(
            m_bars.path(),
            s->histogramAppearance()->strokeConfiguration()->pen()
        );
        m_stripGeoNode->setPoints(
            m_bars.clippedStrokeVertices(),
            m_bars.clippedStrokeColors()
        );
    } else if (!drawStroke) {
        m_lineClipNode->setPath(QPainterPath(), QPen());
    }
    if (strokeDirty) {
        m_strokeDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_strokeDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
    return node;
}

void QHistogramRenderer::paintGeometry(QPainter *painter)
{
    if (!m_histogramAppearance)
        return;

    bool drawStroke = m_histogramAppearance->drawStroke();
    bool drawFill = m_histogramAppearance->drawFill();
    QPen pen = m_histogramAppearance->strokeConfiguration()->pen();

    int barIndex = -1;
    QPainterPath barPath;
    for (int i = 0; i < m_bars.path().elementCount(); i++) {
        auto element = m_bars.path().elementAt(i);
        if (element.type == QPainterPath::MoveToElement) {
            if (barIndex > -1)
                painter->drawPath(barPath);
            barIndex++;
            barPath.clear();
            barPath.moveTo(element.x, element.y);
            if (drawFill) {
                painter->setBrush(m_bars.fillColors().at(barIndex));
            } else {
                painter->setBrush(Qt::NoBrush); 
            }
            if (drawStroke) {
                pen.setColor(m_bars.strokeColors().at(barIndex));
                painter->setPen(pen);
            } else {
                painter->setPen(Qt::NoPen); 
            }
        } else {
            barPath.lineTo(element.x, element.y);
        }
    }
    painter->drawPath(barPath);
    if (drawFill) {
        m_barsDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_barsDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
    if (drawStroke) {
        m_strokeDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_strokeDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
}

QT_END_NAMESPACE
