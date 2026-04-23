// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qarearenderer_p.h"
#include <items/qstrokeconfiguration.h>
#include <items/series/qcolorseries_p.h>
#include <items/axes/qtimeaxis_p.h>
#include <items/axes/qvalueaxis_p.h>
#include <datamodel/modelmappers.h>
#include <QtGui/QPainter>

QT_BEGIN_NAMESPACE

QAreaRenderer::QAreaRenderer()
    : QAbstractSeriesRenderer()
    , m_strokeClipNode(nullptr)
    , m_strokeGeoNode(nullptr)
    , m_fillClipNode(nullptr)
    , m_fillGeoNode(nullptr)
    , m_strokeDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
    , m_fillDirtyState(QSGNode::DirtyGeometry | QSGNode::DirtyMaterial)
{
}

void QAreaRenderer::markStrokeDirty(QSGNode::DirtyStateBit bit)
{
    m_strokeDirtyState.setFlag(bit);
}

void QAreaRenderer::markFillDirty(QSGNode::DirtyStateBit bit)
{
    m_fillDirtyState.setFlag(bit);
}

bool QAreaRenderer::isObjectDataValid()
{
    auto s = series();
    return QAbstractSeriesRenderer::isObjectDataValid()
        && s->lineAppearance()->strokeConfiguration()->width() > 0;
}

QPair<bool, bool> QAreaRenderer::drawStrokeFill()
{
    auto s = this->series();
    auto representation = s->representation();
    auto lineAppearance = s->lineAppearance();
    auto areaAppearance = s->areaAppearance();
    bool drawStroke = false;
    if (representation == QAbstractSeries::Representation::Line)
        drawStroke = lineAppearance->drawStroke();
    else if (representation == QAbstractSeries::Representation::Area)
        drawStroke = areaAppearance->drawStroke();
    bool drawFill = representation == QAbstractSeries::Representation::Area
        && areaAppearance->drawFill();
    return { drawStroke, drawFill };
}

void QAreaRenderer::computeGeometry()
{
    assignCurrentItems();
    if (m_visibleMin == m_visibleMax || !qIsFinite(m_baseValue))
        return;
    assignCurrentAnimations();
    assignCurrentConfiguration();

    auto dsf = drawStrokeFill();
    bool drawStroke = dsf.first;
    bool drawFill = dsf.second;
    bool strokeDirty = m_strokeDirtyState.testAnyFlags(m_updateFlags);
    bool fillDirty = m_fillDirtyState.testAnyFlags(m_updateFlags);

    bool renderStroke = drawStroke && strokeDirty;
    bool renderFill = drawFill && fillDirty;

    if (strokeDirty) {
        m_line.clear();
        m_lineLower.clear();
    }
    if (fillDirty) {
        m_area.clear();
    }

    auto colorMapper = qobject_cast<QColorModelMapper*>(m_mapper);
    auto bandMapper = qobject_cast<QBandModelMapper*>(m_mapper);

    bool isStepped = false;
    bool isSmooth = false;
    if (m_isLine) {
        isStepped = m_lineAppearance->stepped();
        isSmooth = m_lineAppearance->smoothColors();
    } else if (m_isArea) {
        isStepped = m_areaAppearance->stepped();
        isSmooth = m_areaAppearance->smoothColors();
    }

    QColor confTopLineColor, confBottomLineColor;
    qreal strokeWidth = 1;
    if (renderStroke) {
        if (m_isLine) {
            confTopLineColor = m_lineAppearance->strokeColor();
            confBottomLineColor = confTopLineColor;
            strokeWidth = m_lineAppearance->strokeWidth();
        } else if (m_isArea) {
            confTopLineColor = m_areaAppearance->strokeColor();
            confBottomLineColor = m_areaAppearance->bottomStrokeColor();
            strokeWidth = m_areaAppearance->strokeWidth();
        }
    }

    QColor configTopBaseColor, configTopTipColor, configBottomBaseColor, configBottomTipColor;
    if (renderFill) {
        if (m_isArea) {
            configTopBaseColor = m_areaAppearance->baseColor();
            configTopTipColor = m_areaAppearance->topColor();
            configBottomBaseColor = m_areaAppearance->bottomBaseColor();
            configBottomTipColor = m_areaAppearance->bottomColor();
        }
    }

    QColor dataColor;
    bool hasDataColor;
    QList<QColor*> colors;

    qreal value, x, y;
    qreal lowerY = qQNaN();
    qreal prevX = qQNaN();
    qreal prevY = qQNaN();
    qreal prevLowerY = qQNaN();
    QColor prevTopLineColor, prevBottomLineColor;
    QColor prevTopBaseColor, prevTopTipColor, prevBottomBaseColor, prevBottomTipColor;
    bool isFirst = true;
    for (int seriesIndex = m_visibleMin; seriesIndex <= m_visibleMax; seriesIndex++) {
        int timeIndex = m_s->indexToTimeIndex(seriesIndex);
        if (timeIndex < 0)
            continue;
        x = m_ta->logicalToCoordinate(timeIndex);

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

        if (bandMapper) {
            qreal lowerValue = bandMapper->lower(seriesIndex);
            // TODO: maybe band should use middle between upper and lower
            // of the first visible value as a base for percentage and indexed
            lowerY = m_vap->valueToCoordinate(lowerValue, m_baseValue);
            if (itemScaling) {
                qreal semiHeight = qAbs(y - lowerY) * 0.5;
                qreal inverseValue = (1 - m_dataResizeValue);
                y = y + semiHeight * inverseValue;
                lowerY = lowerY - semiHeight * inverseValue;
            }
        }

        if (renderStroke) {
            QColor topLineColor = confTopLineColor;
            QColor bottomLineColor = confBottomLineColor;
            if (hasDataColor) {
                if (m_isLine)
                    topLineColor = bottomLineColor = dataColor;
            }

            if (alpha < 1) {
                colors = { &topLineColor, &bottomLineColor };
                for (auto c : colors)
                    c->setAlphaF(c->alphaF() * alpha);
            }

            if (!isSmooth && hasDataColor && !isFirst) {
                m_line.addSegment(
                    QPointF(x, y),
                    isStepped ? prevY : qQNaN(),
                    prevTopLineColor,
                    prevBottomLineColor,
                    m_seriesHeight,
                    m_appearanceBaseY,
                    strokeWidth
                );
            }
            m_line.addSegment(
                QPointF(x, y),
                isStepped ? prevY : qQNaN(),
                topLineColor,
                bottomLineColor,
                m_seriesHeight,
                m_appearanceBaseY,
                strokeWidth
            );

            if (bandMapper) {
                m_lineLower.addSegment(
                    QPointF(x, lowerY),
                    isStepped ? prevLowerY : qQNaN(),
                    topLineColor,
                    bottomLineColor,
                    m_seriesHeight,
                    m_appearanceBaseY,
                    strokeWidth
                );
            }

            prevTopLineColor = topLineColor;
            prevBottomLineColor = bottomLineColor;
        }

        if (renderFill) {
            // if baseline intersection, add degenerate triangle
            if (!bandMapper && !isStepped && !isFirst
                && (m_appearanceBaseY < y) != (m_appearanceBaseY < prevY)
            ) {
                qreal baseX =
                    (x - prevX) / (y - prevY) * m_appearanceBaseY
                  - (x - prevX) / (y - prevY) * prevY + prevX;
                m_area.addBaselineIntersection(baseX, m_appearanceBaseY);
            }

            QColor topBaseColor = configTopBaseColor;
            QColor topTipColor = configTopTipColor;
            QColor bottomBaseColor = configBottomBaseColor;
            QColor bottomTipColor = configBottomTipColor;
            if (hasDataColor) {
                if (m_isArea)
                    topBaseColor = topTipColor = bottomBaseColor = bottomTipColor = dataColor;
            }
            if (alpha < 1) {
                colors = { &topBaseColor, &topTipColor, &bottomBaseColor, &bottomTipColor };
                for (auto c : colors)
                    c->setAlphaF(c->alphaF() * alpha);
            }
            if (!isSmooth && hasDataColor && !isFirst) {
                m_area.addSegment(
                    QPointF(x, y),
                    isStepped ? prevY : qQNaN(),
                    alpha,
                    prevTopTipColor,
                    prevTopBaseColor,
                    prevBottomBaseColor,
                    prevBottomTipColor,
                    m_seriesHeight,
                    m_appearanceBaseY,
                    lowerY,
                    prevLowerY
                );
            }

            m_area.addSegment(
                QPointF(x, y),
                isStepped ? prevY : qQNaN(),
                alpha,
                topTipColor,
                topBaseColor,
                bottomBaseColor,
                bottomTipColor,
                m_seriesHeight,
                m_appearanceBaseY,
                lowerY,
                prevLowerY
            );

            prevTopBaseColor = topBaseColor;
            prevTopTipColor = topTipColor;
            prevBottomBaseColor = bottomBaseColor;
            prevBottomTipColor = bottomTipColor;

            prevX = x;
        }

        prevY = y;
        prevLowerY = lowerY;
        isFirst = false;
    }

    if (renderStroke) {
        m_line.finalize(m_appearanceBaseY, m_seriesHeight, strokeWidth);
        if (bandMapper)
            m_lineLower.finalize(m_appearanceBaseY, m_seriesHeight, strokeWidth);
    }
    if (renderFill)
        m_area.finalize(m_appearanceBaseY);
}

QSGNode* QAreaRenderer::updateGeometryNodes(QSGNode *node) {
    if (!m_fillClipNode) {
        m_fillClipNode = new QSGStripClipNode;
        node->appendChildNode(m_fillClipNode);
    }
    if (!m_fillGeoNode) {
        m_fillGeoNode = new QSGIndexedTrianglesGeoNode;
        m_fillClipNode->appendChildNode(m_fillGeoNode);
    }
    if (!m_strokeClipNode) {
        m_strokeClipNode = new QSGLineClipNode;
        node->appendChildNode(m_strokeClipNode);
    }
    if (!m_strokeGeoNode) {
        m_strokeGeoNode = new QSGIndexedTrianglesGeoNode;
        m_strokeClipNode->appendChildNode(m_strokeGeoNode);
    }

    auto dsf = drawStrokeFill();
    bool drawStroke = dsf.first;
    bool drawFill = dsf.second;
    bool strokeDirty = m_strokeDirtyState.testAnyFlags(m_updateFlags);
    bool fillDirty = m_fillDirtyState.testAnyFlags(m_updateFlags);


    if (drawFill && fillDirty) {
        m_fillClipNode->setPoints(m_area.shapeVertices());
        m_fillGeoNode->updateAll(
            m_area.clippedVertices(),
            m_area.clippedColors(),
            m_area.clippedIndices()
        );
    } else if (!drawFill) {
        m_fillClipNode->setPoints(QList<QPointF>());
    }
    if (fillDirty) {
        m_fillDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_fillDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    if (drawStroke && strokeDirty) {
        auto s = series();
        auto representation = s->representation();
        auto lineAppearance = s->lineAppearance();
        auto areaAppearance = s->areaAppearance();
        QPainterPath path;
        path.addPath(m_line.path());
        path.addPath(m_lineLower.path());
        m_strokeClipNode->setPath(
            path,
            representation == QAbstractSeries::Representation::Line
                ? lineAppearance->strokeConfiguration()->pen()
                : areaAppearance->strokeConfiguration()->pen()
        );
        m_strokeGeoNode->updateAll(
            m_line.clippedVertices(),
            m_line.clippedColors(),
            m_line.clippedIndices()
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

QList<qreal> QAreaRenderer::getGradientPositions(const QList<qreal>& gradientXs)
{
    if (gradientXs.empty())
        return gradientXs;
    QList<qreal> fixed;
    qreal startX = gradientXs.front();
    qreal endX = gradientXs.back();
    qreal distance = endX - startX;
    qreal prevP = qQNaN();
    for (int i = 0; i < gradientXs.size(); i += 1) {
        qreal p = (gradientXs.at(i) - startX) / distance;
        if (p == prevP && p < 1)
            p += 0.001;
        else if (p >= 1 && prevP < p - 0.001)
            p -= 0.001;
        prevP = p;
        fixed.append(p);
    }
    return fixed;
}

void QAreaRenderer::paintGeometry(QPainter *painter)
{
    if (!m_lineAppearance || !m_areaAppearance)
        return;

    auto dsf = drawStrokeFill();

    bool drawStroke = dsf.first;
    bool strokeDirty = m_strokeDirtyState.testAnyFlags(m_updateFlags);

    auto topLineColors = m_line.topGradientColors();
    auto bottomLineColors = m_line.bottomGradientColors();
    auto lineGradientPositions = getGradientPositions(m_line.gradientXs());
    int linePositionsSize = lineGradientPositions.size();
    bool renderStroke = (
        drawStroke
        && strokeDirty
        && linePositionsSize > 1
        && linePositionsSize <= topLineColors.size()
        && linePositionsSize <= bottomLineColors.size()
    );

    QPainterPath clip;
    clip.addRect(m_s->boundingRect());
    painter->setPen(Qt::NoPen);
    qreal seriesWidth = m_s->width();

    if (renderStroke) {
        QPen pen = m_isLine
            ? m_lineAppearance->strokeConfiguration()->pen()
            : m_areaAppearance->strokeConfiguration()->pen();
        auto startX = m_line.gradientXs().front();
        auto endX = m_line.gradientXs().back();
        QLinearGradient topLineGradient(startX, 0, endX, 0);
        QLinearGradient bottomLineGradient(startX, 0, endX, 0);
        for (int i = 0; i < lineGradientPositions.size(); i += 1) {
            qreal p = lineGradientPositions.at(i);
            topLineGradient.setColorAt(p, topLineColors.at(i));
            bottomLineGradient.setColorAt(p, bottomLineColors.at(i));
        }
        auto stroker = QPainterPathStroker(pen);
        QPainterPath path;
        path.addPath(m_line.path());
        path.addPath(m_lineLower.path());
        QPainterPath clipPath = stroker.createStroke(path);
        painter->setClipPath(clipPath.intersected(clip));
        painter->setBrush(topLineGradient);
        painter->drawRect(0, 0, seriesWidth, m_appearanceBaseY);
        painter->setBrush(bottomLineGradient);
        painter->drawRect(0, m_appearanceBaseY, seriesWidth, m_seriesHeight);

        m_strokeDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_strokeDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }

    bool drawFill = dsf.second;
    bool fillDirty = m_fillDirtyState.testAnyFlags(m_updateFlags);

    auto areaGradientPositions = getGradientPositions(m_area.gradientXs());
    int areaPositionsSize = areaGradientPositions.size();
    auto areaAlphas = m_area.gradientAlphas();

    bool renderFill = (
        drawFill
        && fillDirty
        && areaPositionsSize > 1
        && areaPositionsSize <= areaAlphas.size()
    );

    if (renderFill) {
        auto startX = m_area.gradientXs().front();
        auto endX = m_area.gradientXs().back();

        auto alphaColor = QColor(128, 128, 128, 255);
        QLinearGradient alphaGradient(startX, 0, endX, 0);
        for (int i = 0; i < areaGradientPositions.size(); i += 1) {
            qreal p = areaGradientPositions.at(i);
            alphaColor.setAlpha(int(255 * areaAlphas.at(i)));
            alphaGradient.setColorAt(p, alphaColor);
        }

        auto topAreaColors = m_area.topGradientColors();
        auto bottomAreaColors = m_area.bottomGradientColors();
        QLinearGradient topAreaGradient;
        QLinearGradient bottomAreaGradient;

        bool isGradientHorizontal = (
            qobject_cast<QColorModelMapper*>(m_mapper)
            && areaPositionsSize <= topAreaColors.size()
            && areaPositionsSize <= bottomAreaColors.size()
        );
        if (isGradientHorizontal) {
            topAreaGradient = QLinearGradient(startX, 0, endX, 0);
            bottomAreaGradient = QLinearGradient(startX, 0, endX, 0);
            for (int i = 0; i < areaGradientPositions.size(); i += 1) {
                qreal p = areaGradientPositions.at(i);
                topAreaGradient.setColorAt(p, topAreaColors.at(i));
                bottomAreaGradient.setColorAt(p, bottomAreaColors.at(i));
            }
        } else {
            topAreaGradient = QLinearGradient(0, 0, 0, m_appearanceBaseY);
            bottomAreaGradient = QLinearGradient(0, m_appearanceBaseY, 0, m_seriesHeight);

            QColor topTopColor = m_areaAppearance->topColor();
            QColor topBaseColor = m_areaAppearance->baseColor();
            QColor bottomBaseColor = m_areaAppearance->bottomBaseColor();
            QColor bottomTipColor = m_areaAppearance->bottomColor();

            topAreaGradient.setColorAt(0, topTopColor);
            topAreaGradient.setColorAt(1, topBaseColor);
            bottomAreaGradient.setColorAt(0, bottomBaseColor);
            bottomAreaGradient.setColorAt(1, bottomTipColor);
        }

        painter->setClipPath(m_area.path().intersected(clip));
        painter->setBrush(topAreaGradient);
        painter->drawRect(0, 0, seriesWidth, m_appearanceBaseY);
        painter->setBrush(bottomAreaGradient);
        painter->drawRect(0, m_appearanceBaseY, seriesWidth, m_seriesHeight);

        if (!isGradientHorizontal) {
            painter->setCompositionMode(QPainter::CompositionMode_DestinationIn);
            painter->setBrush(alphaGradient);
            painter->drawRect(m_s->boundingRect());
            painter->setCompositionMode(QPainter::CompositionMode_SourceOver);
        }

        m_fillDirtyState.setFlag(QSGNode::DirtyMaterial, false);
        m_fillDirtyState.setFlag(QSGNode::DirtyGeometry, false);
    }
}

QT_END_NAMESPACE
