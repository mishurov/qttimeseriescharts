// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qvalueaxisrenderer_p.h"
#include <items/axes/qvalueaxis_p.h>

QT_BEGIN_NAMESPACE

QValueAxisRenderer::QValueAxisRenderer()
    : QAbstractAxisRenderer()
{
}

void QValueAxisRenderer::computeGeometry()
{
    auto a = qobject_cast<QValueAxis*>(axis());
    auto alignment = a->ticksAlignment();
    if (alignment != Qt::AlignLeft && alignment != Qt::AlignRight)
        return;
    auto ap = QValueAxisPrivate::get(a);

    bool drawTicks = a->drawTicks()
        && m_ticksDirtyState.testAnyFlag(QSGNode::DirtyGeometry);
    bool drawBorder = a->drawBorder()
        && m_borderDirtyState.testAnyFlag(QSGNode::DirtyGeometry);
    bool drawLabels = m_labelsDirtyState.testAnyFlag(QSGNode::DirtyGeometry);

    qreal axisWidth = a->width();

    if (drawTicks || drawLabels) {
        Qt::PenCapStyle ticksCapStyle;
        qreal tickWidth;
        qreal tickSemiWidth;
        qreal tickLength;
        qreal tickLeft;
        if (drawTicks) {
            m_ticks.clear();
            ticksCapStyle = a->ticksCapStyle();
            tickWidth = a->ticksWidth();
            tickSemiWidth = tickWidth * 0.5;
            tickLength = a->ticksLength();
            if (ticksCapStyle != Qt::FlatCap)
                tickLength += tickSemiWidth;
            tickLeft = alignment == Qt::AlignLeft ? 0 : axisWidth - tickLength;
        }

        m_coords.clear();
        m_labels.clear();
        for (const qreal& logical : ap->tickLogicals) {
            qreal y = a->logicalToCoordinate(logical);
            if (drawLabels) {
                m_coords.append(y);
                qreal displayValue = ap->scaleMode == QValueAxis::Logarithmic
                    ? ap->logicalToValue(logical, qQNaN())
                    : logical;
                auto labelText = ap->formatValue(displayValue);
                m_labels.append(labelText);
            }
            if (drawTicks) {
                m_ticks.addRoundedRectangle(
                    QPointF(tickLeft, y - tickSemiWidth),
                    tickLength,
                    tickWidth,
                    ticksCapStyle == Qt::RoundCap ? tickWidth * 0.5 : 0,
                    ticksCorners(),
                    a->ticksColor()
                );
            }
        }

        if (drawLabels) {
            qreal offsetX = a->drawTicks() ? tickLength + 3 : 5;
            qreal labelX = alignment == Qt::AlignLeft
                ? offsetX
                : axisWidth - offsetX;
            qreal offsetWidth;
            m_textLayout.clearLayout();
            m_textLayout.setFont(a->font());
            auto metrics = ap->fontMetrics;
            m_textLayout.setText(m_labels.join("\n"));
            m_textLayout.beginLayout();
            for (int i = 0; i < m_coords.size(); i++) {
                qreal y = m_coords.at(i);
                QString labelText = m_labels.at(i);
                auto labelBBox = metrics.boundingRect(labelText);
                offsetWidth = alignment == Qt::AlignLeft
                    ? 0
                    : labelBBox.width();
                QTextLine line = m_textLayout.createLine();
                line.setNumColumns(labelText.length());
                //line.setLineWidth(labelBBox.width());
                line.setPosition(
                    QPointF(labelX - offsetWidth, y - labelBBox.height() * 0.5)
                );
            }
            m_textLayout.endLayout();
        }
    }

    if (drawBorder) {
        m_border.clear();
        qreal borderWidth = a->borderWidth();
        qreal borderLeft = alignment == Qt::AlignLeft
            ? 0
            : axisWidth - borderWidth;
        m_border.addRoundedRectangle(
            QPointF(borderLeft, 0),
            borderWidth,
            a->height(),
            a->borderCapStyle() == Qt::RoundCap ? borderWidth * 0.5 : 0,
            RoundedRectangles::All,
            a->borderColor()
        );
    }
}

QT_END_NAMESPACE
