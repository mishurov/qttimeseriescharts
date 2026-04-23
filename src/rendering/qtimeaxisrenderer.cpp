// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qtimeaxisrenderer_p.h"
#include <items/axes/qtimeaxis_p.h>

QT_BEGIN_NAMESPACE

QTimeAxisRenderer::QTimeAxisRenderer()
    : QAbstractAxisRenderer()
{
}

void QTimeAxisRenderer::computeGeometry()
{
    auto a = qobject_cast<QTimeAxis*>(axis());
    auto alignment = a->ticksAlignment();
    if (alignment != Qt::AlignTop && alignment != Qt::AlignBottom)
        return;
    auto ap = QTimeAxisPrivate::get(a);

    bool drawTicks = a->drawTicks()
        && m_ticksDirtyState.testAnyFlag(QSGNode::DirtyGeometry);
    bool drawBorder = a->drawBorder()
        && m_borderDirtyState.testAnyFlag(QSGNode::DirtyGeometry);
    bool drawLabels = m_labelsDirtyState.testAnyFlag(QSGNode::DirtyGeometry);

    if (drawTicks || drawLabels) {
        TimePointWeight maxTimePointWeight = TimePointWeight::LessThanSecond;
        QList<int> visibleTickIndinces;
        qreal visibleMin = a->visibleLogicalMin();
        qreal visibleMax = a->visibleLogicalMax();

        Qt::PenCapStyle ticksCapStyle;
        qreal tickWidth;
        qreal tickSemiWidth;
        qreal tickLength;
        qreal tickTop;
        if (drawTicks) {
            ticksCapStyle = a->ticksCapStyle();
            tickWidth = a->ticksWidth();
            tickSemiWidth = tickWidth * 0.5;
            tickLength = a->ticksLength();
            if (ticksCapStyle != Qt::FlatCap)
                tickLength += tickSemiWidth;

            m_ticks.clear();
            tickTop = alignment == Qt::AlignTop ? 0 : a->height() - tickLength;
        }

        for (const int& index : ap->tickIndices) {
            if (index < visibleMin || index > visibleMax)
                continue;
            maxTimePointWeight = qMax(
                maxTimePointWeight,
                ap->timePoints.at(index).weight
            );
            visibleTickIndinces.append(index);
        }
        if (maxTimePointWeight > TimePointWeight::Hour1
            && maxTimePointWeight < TimePointWeight::Day)
                maxTimePointWeight = TimePointWeight::Hour1;

        if (drawLabels) {
            m_coords.clear();
            m_bolds.clear();
            m_labels.clear();
            m_boldLabels.clear();
        }
        for (const int& index : visibleTickIndinces) {
            //qreal x = a->timeIndexToCoordinate(index);
            qreal x = a->logicalToCoordinate(index);
            if (drawLabels) {
                m_coords.append(x);
                TimePoint timePoint = ap->timePoints.at(index);
                auto labelText = ap->formatTimePoint(timePoint);
                bool isBold = timePoint.weight >= maxTimePointWeight;
                m_bolds.append(isBold);
                QStringList& labels = isBold ? m_boldLabels : m_labels;
                labels.append(labelText);
            }
            if (drawTicks) {
                m_ticks.addRoundedRectangle(
                    QPointF(x - tickSemiWidth, tickTop),
                    tickWidth,
                    tickLength,
                    ticksCapStyle == Qt::RoundCap ? tickWidth * 0.5 : 0, 
                    ticksCorners(),
                    a->ticksColor()
                );
            }
        }

        if (drawLabels) {
            qreal offsetY = a->drawTicks() ? tickLength : 5;
            qreal labelY = alignment == Qt::AlignTop
                ? offsetY
                : a->height() - offsetY;
            qreal offsetHeight;

            auto font = a->font();
            // axis private has fontmetrics
            auto& regularMetrics = ap->fontMetrics;
            m_textLayout.clearLayout();
            m_boldTextLayout.clearLayout();
            m_textLayout.setFont(font);
            font.setBold(true);
            auto boldMetrics = QFontMetricsF(font);
            m_boldTextLayout.setFont(font);

            m_textLayout.setText(m_labels.join("\n"));
            m_boldTextLayout.setText(m_boldLabels.join("\n"));
            m_textLayout.beginLayout();
            m_boldTextLayout.beginLayout();
            for (int i = 0; i < m_coords.size(); i++) {
                qreal x = m_coords.at(i);
                bool isBold = m_bolds.at(i);
                QString labelText = isBold
                    ? m_boldLabels.takeFirst()
                    : m_labels.takeFirst();
                auto metrics = isBold ? boldMetrics : regularMetrics;
                auto labelBBox = metrics.boundingRect(labelText);
                offsetHeight = alignment == Qt::AlignTop
                    ? 0
                    : labelBBox.height();
                QTextLine line = isBold
                    ? m_boldTextLayout.createLine()
                    : m_textLayout.createLine();
                line.setNumColumns(labelText.length());
                //line.setLineWidth(labelBBox.width());
                line.setPosition(
                    QPointF(x - labelBBox.width() * 0.5,
                    labelY - offsetHeight)
                );
            }
            m_textLayout.endLayout();
            m_boldTextLayout.endLayout();
        }
    }

    if (drawBorder) {
        m_border.clear();
        qreal borderWidth = a->borderWidth();
        qreal borderTop = alignment == Qt::AlignTop
            ? 0
            : a->height() - borderWidth;
        m_border.addRoundedRectangle(
            QPointF(0, borderTop),
            a->width(),
            borderWidth,
            a->borderCapStyle() == Qt::RoundCap
                ? borderWidth * 0.5
                : 0,
            RoundedRectangles::All,
            a->borderColor()
        );
    }
}

QT_END_NAMESPACE
