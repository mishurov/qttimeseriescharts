// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "shapes_p.h"
#include <QtCore/qmath.h>
#include <QtGui/QColor>

#include <QtQml/QQmlInfo>
#include <QtCore/QDebug>

QT_BEGIN_NAMESPACE

#define CORNER_FLATNESS M_PI / 4

void AbstractShape::clear()
{
    clearStroke();
    clearShape();
}

void AbstractShape::clearStroke()
{
    m_strokeColors.clear();
    m_clippedStrokeVertices.clear();
    m_clippedStrokeColors.clear();
}

void AbstractShape::clearShape()
{
    m_path.clear();
    m_fillColors.clear();

    m_shapeVertices.clear();
    m_shapeColors.clear();
    m_indices.clear();
}

const QPainterPath& AbstractShape::path() const
{
    return m_path;
}

const QList<QColor>& AbstractShape::fillColors() const
{
    return m_fillColors;
}

const QList<QColor>& AbstractShape::strokeColors() const
{
    return m_strokeColors;
}

const QList<QPointF>& AbstractShape::shapeVertices() const
{
    return m_shapeVertices;
}

const QList<QColor>& AbstractShape::shapeColors() const
{
    return m_shapeColors;
}

const QList<int>& AbstractShape::indices() const
{
    return m_indices;
}

const QList<QPointF>& AbstractShape::clippedStrokeVertices() const
{
    return m_clippedStrokeVertices;
}

const QList<QColor>& AbstractShape::clippedStrokeColors() const
{
    return m_clippedStrokeColors;
}


RoundedRectangles::RoundedRectangles()
    : m_density(-1)
    , m_size(-1)
{}


inline void RoundedRectangles::addRoundedCorner(
    QVarLengthArray<qreal>& positions,
    QVarLengthArray<int>& indices,
    qreal r,
    Corner corner
) {
    int idx, offset;
    qreal xc, yc, cos, sin, cosSign = 1, sinSign = 1;
    QVarLengthArray<qreal> *cosines = &m_cosines;
    QVarLengthArray<qreal> *sines = &m_sines;
    offset = positions.size() / 2;
    xc = positions[offset * 2 - 2];
    yc = positions[offset * 2 - 1];
    switch (corner)
    {
        case BottomLeft:
            cosSign = -1;
            cosines = &m_sines;
            sines = &m_cosines;
            break;
        case TopLeft:
            cosSign = -1;
            sinSign = -1;
            break;
        case TopRight:
            sinSign = -1;
            cosines = &m_sines;
            sines = &m_cosines;
            break;
        default:
            break;
    }

    for (int i = 0; i <= m_density; i++) {
        cos = cosines->at(i) * cosSign;
        sin = sines->at(i) * sinSign;
        qreal pts[] = { xc + r * cos, yc + r * sin };
        positions.append(pts, 2);

        if (i == 0 && corner == BottomRight)
            m_path.moveTo(pts[0], pts[1]);
        else
            m_path.lineTo(pts[0], pts[1]);

        if (i < m_density) {
            idx = i + offset;
            int ids[] = { offset - 1, idx, idx + 1 };
            indices.append(ids, 3);
        }
    }
}


inline RoundedRectangles::Rect RoundedRectangles::addRoundedRect(
    qreal w,
    qreal h,
    qreal r,
    Corners corners,
    qreal rcx,
    qreal rcy
) {
    qreal w2 = w * 0.5;
    qreal h2 = h * 0.5;
    r = qMin(h2, qMin(w2, r));
    qreal wi = w2 - r;
    qreal hi = h2 - r;

    QVarLengthArray<qreal> positions;
    QVarLengthArray<int> indices;

    int c0, c1, c2, c3, offset, tl, tr, br, bl;

    bool bottomRightEnabled = corners.testAnyFlag(BottomRight);
    bool bottomLeftEnabled = corners.testAnyFlag(BottomLeft);
    bool topLeftEnabled = corners.testAnyFlag(TopLeft);
    bool topRightEnabled = corners.testAnyFlag(TopRight);
    bool onlyLeft = corners == (TopLeft | BottomLeft);
    bool onlyRight = corners == (TopRight | BottomRight);
    bool all = corners == (TopRight | BottomRight | TopLeft | BottomLeft);

    bool drawBottom = all
        || ((bottomRightEnabled || bottomLeftEnabled)
        && !onlyLeft && !onlyRight
        && !(bottomLeftEnabled && topLeftEnabled && topRightEnabled)
        && !(bottomRightEnabled && topRightEnabled && topLeftEnabled));

    bool drawTop = all
        || ((topLeftEnabled || topRightEnabled)
        && !onlyLeft
        && !onlyRight
        && !(topLeftEnabled && bottomLeftEnabled && bottomRightEnabled)
        && !(topRightEnabled && bottomRightEnabled && bottomLeftEnabled));

    bool drawLeft = bottomLeftEnabled
        && topLeftEnabled
        && (!bottomRightEnabled || !topRightEnabled);
    bool drawRight = bottomRightEnabled
        && topRightEnabled
        && (!bottomLeftEnabled || !topLeftEnabled);

    for (int i = 0; i < 2; i++) {
        qreal m = i ? -1 : 1;
        if (i ? topLeftEnabled : bottomRightEnabled) {
            qreal pts[] = { wi * m + rcx, hi * m + rcy };
            positions.append(pts, 2);
            addRoundedCorner(positions, indices, r, i ? TopLeft : BottomRight);
        } else {
            if (
                i
                ? (topLeftEnabled && !bottomLeftEnabled)
                : (bottomLeftEnabled && !topLeftEnabled)
            ) {
                qreal pts[] = { w2 * m + rcx, hi * m  + rcy };
                positions.append(pts, 2);
            }
            qreal pts[2] = { w2 * m + rcx, h2 * m + rcy };
            positions.append(pts, 2);
            if (i)
                m_path.lineTo(pts[0], pts[1]);
            else
                m_path.moveTo(pts[0], pts[1]);
        }
        offset = positions.size() / 2;
        if (i ? drawTop : drawBottom) {
            c0 = offset;
            c1 = offset - (
                (i ? topLeftEnabled : bottomRightEnabled) ? m_density : 0
            ) - 2;
            c2 = offset - 1;
            c3 = offset + 1;
            int ids[] = { c1, c2, c3, c3, c0, c1 };
            indices.append(ids, 6);
            if (i) {
                tl = offset - (topLeftEnabled ? m_density : 0) - 1;
                tr = offset + (topRightEnabled ? m_density : 0) + 1;
            } else {
                br = offset - (bottomRightEnabled ? m_density : 0) - 1;
                bl = offset + (bottomLeftEnabled ? m_density : 0) + 1;
            }
        } else {
            if (i) {
                tl = offset - 1;
                tr = offset + (topRightEnabled ? 1 : 0);
            } else {
                bl = offset + (bottomLeftEnabled ? 1 : 0);
                br = offset - 1;
            }
        }

        if (i ? topRightEnabled : bottomLeftEnabled) {
            qreal pts[] = { -wi * m + rcx, hi * m + rcy };
            positions.append(pts, 2);
            addRoundedCorner(positions, indices, r, i ? TopRight : BottomLeft);
        } else {
            if (
                i
                ? (topLeftEnabled && !bottomLeftEnabled)
                : (bottomRightEnabled && !topRightEnabled)
            ) {
                qreal pts[] = { -w2 * m + rcx, hi * m + rcy };
                positions.append(pts, 2);
            }
            qreal pts[2] = { -w2 * m + rcx, h2 * m + rcy };
            positions.append(pts, 2);
            m_path.lineTo(pts[0], pts[1]);
        }
        if (i ? drawRight : drawLeft) {
            offset = positions.size() / 2;
            c0 = i ? 1 : (offset + 1);
            c1 = i ? 0 : offset;
            c2 = offset - m_density - 2;
            c3 = offset - 1;
            int ids[] = { c1, c2, c3, c3, c0, c1 };
            indices.append(ids, 6);
        }
    }

    int ids[] = { br, tr, tl, tl, bl, br };
    indices.append(ids, 6);

    if (
        corners == (TopLeft | TopRight | BottomRight)
        || corners == (TopRight | BottomRight)
    )
        br = 1;

    m_path.lineTo(positions[br * 2], positions[br * 2 + 1]);

    return { positions, indices };
}

void RoundedRectangles::addRectangle(
    const QPointF& topLeft,
    qreal width,
    qreal height,
    const QColor& fillColor
) {
    addRoundedRectangleWithStroke(
        topLeft,
        width,
        height,
        0,
        RoundedRectangles::None,
        fillColor,
        QColor(),
        0,
        0
    );
}

void RoundedRectangles::addRoundedRectangle(
    const QPointF& topLeft,
    qreal width,
    qreal height,
    qreal radius,
    Corners corners,
    const QColor& fillColor
) {
    addRoundedRectangleWithStroke(
        topLeft,
        width,
        height,
        radius,
        corners,
        fillColor,
        QColor(),
        0,
        0
    );
}

void RoundedRectangles::addRoundedRectangleWithStroke(
    const QPointF& topLeft,
    qreal width,
    qreal height,
    qreal radius,
    Corners corners,
    const QColor& fillColor,
    const QColor& strokeColor,
    qreal strokeXOffset,
    qreal parentHeight
) {
    bool isRounded = radius > 1 && !corners.testAnyFlag(None);

    int density = 0;
    if (isRounded)
        density = qMax<int>(4, radius * CORNER_FLATNESS);
    if (density > 24)
        density = 24;

    if (m_density != density) {
        m_density = density;
        m_cosines.clear();
        m_sines.clear();
        for (int j = 0; j <= m_density; j++) {
            qreal theta = M_PI / 2 * j / qreal(m_density);
            m_cosines.append(qFastCos(theta));
            m_sines.append(qFastSin(theta));
        }
    }

    auto rect = addRoundedRect(
        width,
        height,
        isRounded ? radius : 0,
        isRounded ? corners : None,
        topLeft.x() + width / 2,
        topLeft.y() + height / 2
    );

    int indexOffset = m_shapeVertices.size();
    for (int i = 0; i < rect.positions.size() / 2; i++) {
        m_shapeVertices.append(
            {rect.positions[i * 2], rect.positions[i * 2 + 1]}
        );
        m_shapeColors.append(fillColor);
    }
    for (int i = 0; i < rect.indices.size(); i++)
        m_indices.append(rect.indices[i] + indexOffset);

    m_fillColors.append(fillColor);

    qreal x = topLeft.x();
    m_clippedStrokeVertices.append({
        QPoint(x - strokeXOffset, 0),
        QPoint(x - strokeXOffset, parentHeight),
        QPoint(x + width + strokeXOffset, 0),
        QPoint(x + width + strokeXOffset, parentHeight),
    });
    m_clippedStrokeColors.append(
        { strokeColor, strokeColor, strokeColor, strokeColor }
    );
    m_strokeColors.append(strokeColor);
}


RoundedNGons::RoundedNGons()
    : m_radius(-1)
    , m_cornerRadius(-1)
    , m_sideCount(-1)
    , m_density(-1)
{}


inline QPointF RoundedNGons::arcPoint(
    qreal param,
    qreal radius,
    const QPointF& center,
    bool cachedSines,
    int index
) {
    qreal cos, sin;

    if (cachedSines) {
        cos = m_sineCache[index].first;
        sin = m_sineCache[index].second;
    } else {
        qreal angle = param * 2.0 * M_PI;
        cos = qFastCos(angle);
        sin = qFastSin(angle);
        m_sineCache[index] = { cos, sin };
    }
    qreal x = center.x() + cos * radius;
    qreal y = center.y() + sin * radius;

    return QPointF(x, y);
}


void RoundedNGons::computeNGonPoints(qreal sideCount, qreal radius, qreal cornerRadius)
{
    qreal density = 1;
    cornerRadius = qMax(0.0, qMin(cornerRadius, radius));
    if (cornerRadius > 0) {
        density = qMax<qreal>(4.0, cornerRadius * CORNER_FLATNESS);
        if (density > 24)
            density = 24;
    }
    if (
        m_nGonPoints.size()
        && radius == m_radius
        && cornerRadius == m_cornerRadius
        && density == m_density
        && sideCount == m_sideCount
    )
        return;
    m_radius = radius;
    m_cornerRadius = cornerRadius;

    bool cachedSines = m_sineCache.size()
        && density == m_density
        && sideCount == m_sideCount;
    m_density = density;
    m_sideCount = sideCount;
    if (!cachedSines)
        m_sineCache.clear();

    m_nGonPoints.clear();
    qreal offsetFactor = int(sideCount) % 2 == 0 ? 0.5 : 0.25;
    qreal arcCenterRadius = radius - cornerRadius;
    qreal paramPerSide = 1.0 / sideCount;
    qreal paramPerSegment = 1.0 / density;
    int keyOffset = sideCount * density;
    for (int i = 0; i < sideCount; i++) {
        qreal arcCenterParam = i * paramPerSide - paramPerSide * offsetFactor;
        qreal startParam = arcCenterParam - 0.5 * paramPerSide;
        qreal endParam = arcCenterParam + 0.5 * paramPerSide;
        QPointF roundingCenterPoint = arcPoint(
            arcCenterParam,
            arcCenterRadius,
            QPointF(0, 0),
            cachedSines,
            i
        );
        qreal paramRange = endParam - startParam;
        for (int j = 0; j <= density; j++) {
            qreal param = startParam + paramRange * j * paramPerSegment;
            QPointF p = arcPoint(
                param,
                cornerRadius,
                roundingCenterPoint,
                cachedSines,
                keyOffset + i * density + j
            );
            m_nGonPoints.append(p);
            if (cornerRadius == 0)
                break;
        }
    }
    m_nGonPoints.append(m_nGonPoints.at(0));
}


void RoundedNGons::addNgon(
    const QPointF& center,
    int sideCount,
    qreal radius,
    qreal cornerRadius,
    const QColor& color
) {
    computeNGonPoints(sideCount, radius, cornerRadius);

    int centerIndex = m_shapeVertices.size(); 
    m_shapeVertices.append(center);
    m_shapeColors.append(color);

    for (int i = 0; i < m_nGonPoints.size(); i++) {
        QPointF p = m_nGonPoints.at(i);
        p.setX(p.x() + center.x());
        p.setY(p.y() + center.y());
        if (i == 0)
            m_path.moveTo(p);
        else
            m_path.lineTo(p);
        m_indices.append(centerIndex);
        m_indices.append(m_shapeVertices.size() - 1);
        m_indices.append(m_shapeVertices.size());
        m_shapeVertices.append(p);
        m_shapeColors.append(color);
    }
    m_fillColors.append(color);
}


void RoundedNGons::setClippedStroke(qreal width, qreal height, const QColor& color)
{
    m_clippedStrokeVertices.append({
        QPointF(0, height),
        QPointF(0, 0),
        QPointF(width, height),
        QPointF(width, 0),
    });
    m_clippedStrokeColors.append({ color, color, color, color });
    m_strokeColors.append(color);
}


const QPainterPath& ColoredLine::path() const
{
    return m_path;
}

const QList<QPointF>& ColoredLine::clippedVertices() const
{
    return m_clippedVertices;
}

const QList<QColor>& ColoredLine::clippedColors() const
{
    return m_clippedColors;
}

const QList<int>& ColoredLine::clippedIndices() const
{
    return m_clippedIndices;
}

const QList<qreal>& ColoredLine::gradientXs() const
{
    return m_gradientXs;
}

const QList<QColor>& ColoredLine::topGradientColors() const
{
    return m_topGradientColors;
}

const QList<QColor>& ColoredLine::bottomGradientColors() const
{
    return m_bottomGradientColors;
}

void ColoredLine::clear()
{
    m_path.clear();

    m_gradientXs.clear();
    m_topGradientColors.clear();
    m_bottomGradientColors.clear();

    m_clippedVertices.clear();
    m_clippedColors.clear();
    m_clippedIndices.clear();
}


void ColoredLine::addColumn(
    qreal x,
    const QColor& topColor,
    const QColor& bottomColor,
    qreal height,
    qreal baselineY,
    int index
) {
    bool baselineVisible = baselineY > 0 && baselineY < height;

    m_clippedVertices.append({x, 0});
    m_clippedColors.append(baselineY > 0 ? topColor : bottomColor);

    if (baselineVisible) {
        m_clippedVertices.append({QPointF(x, baselineY), QPointF(x, baselineY)});
        m_clippedColors.append(topColor);
        m_clippedColors.append(bottomColor);
    }
    m_clippedVertices.append({x, height});
    m_clippedColors.append(baselineY >= height ? topColor : bottomColor);

    if (!index)
        return;

    if (baselineVisible) {
        m_clippedIndices.append({
            index - 4, index,     index + 1,
            index + 1, index - 3, index - 4,
            index - 2, index + 2, index + 3,
            index + 3, index - 1, index - 2,
        });
    } else {
        m_clippedIndices.append({
            index - 2, index,     index + 1,
            index + 1, index - 1, index - 2,
        });
    }
}


void ColoredLine::addSegment(
    const QPointF& position,
    qreal prevY,
    const QColor& topColor,
    const QColor& bottomColor,
    qreal parentHeight,
    qreal baselineY,
    qreal strokeWidth
) {
    int index = m_clippedVertices.size();
    qreal x = position.x();
    bool stepped = !qIsNaN(prevY);

    QColor computedBottomColor = bottomColor;
    if (!bottomColor.isValid())
        computedBottomColor = topColor;

    if (!index) {
        addColumn(
            x - strokeWidth,
            topColor,
            computedBottomColor,
            parentHeight,
            baselineY,
            index
        );
    }

    qreal offsetX = stepped ? strokeWidth * 0.7 : 0;
    addColumn(
        x - offsetX,
        topColor,
        computedBottomColor,
        parentHeight,
        baselineY,
        m_clippedVertices.size()
    );

    if (index) {
        if (stepped)
            m_path.lineTo(x, prevY);
        m_path.lineTo(x, position.y());
    } else {
        m_path.moveTo(x, position.y());
    }

    m_gradientXs.append(x - offsetX);
    m_topGradientColors.append(topColor);
    m_bottomGradientColors.append(computedBottomColor);
}

void ColoredLine::finalize(qreal baselineY, qreal parentHeight, qreal strokeWidth)
{
    if (m_gradientXs.empty())
        return;
    qreal x = m_gradientXs.back();
    auto topColor = m_topGradientColors.back();
    auto bottomColor = m_bottomGradientColors.back();
    addColumn(
        x + strokeWidth,
        topColor,
        bottomColor,
        parentHeight,
        baselineY,
        m_clippedVertices.size()
    );
}

void ColoredArea::clear()
{
    m_path.clear();
    m_bottomVertices.clear();

    m_gradientXs.clear();
    m_gradientAlphas.clear();
    m_topGradientColors.clear();
    m_bottomGradientColors.clear();

    m_shapeVertices.clear();
    m_clippedVertices.clear();
    m_clippedColors.clear();
    m_clippedIndices.clear();
}


void ColoredArea::addSegment(
    const QPointF& position,
    qreal prevY,
    qreal alpha,
    const QColor& topTipColor,
    const QColor& topBaseColor,
    const QColor& bottomBaseColor,
    const QColor& bottomTipColor,
    qreal parentHeight,
    qreal baselineY,
    qreal lowerY,
    qreal prevLowerY
) {
    int index = m_clippedVertices.size();
    qreal x = position.x();
    qreal currentY = position.y();
    bool isStepped = !qIsNaN(prevY);
    bool isBand = !qIsNaN(lowerY);
    qreal bottomY = isBand ? lowerY : baselineY;
    qreal prevBottomY = !qIsNaN(prevLowerY) ? prevLowerY : bottomY;

    if (index) {
        if (isStepped) {
            m_path.lineTo(x, prevY);
            if (isBand)
                m_bottomVertices.append({x, prevBottomY});
        }
        m_path.lineTo(x, currentY);
        if (isBand)
            m_bottomVertices.append({x, bottomY});
    } else {
        m_path.moveTo(x, currentY);
        if (isBand)
            m_bottomVertices.append({x, bottomY});
    }

    m_gradientXs.append(x);
    m_gradientAlphas.append(alpha);
    m_topGradientColors.append(topTipColor);
    m_bottomGradientColors.append(bottomTipColor);

    if (isStepped) {
        m_shapeVertices.append({x, prevY});
        m_shapeVertices.append({x, prevBottomY});
    }
    m_shapeVertices.append({x, currentY});
    m_shapeVertices.append({x, bottomY});

    bool baselineVisible = baselineY > 0 && baselineY < parentHeight;

    m_clippedVertices.append({x, 0});
    m_clippedColors.append(baselineY > 0 ? topTipColor : bottomBaseColor);
    if (baselineVisible) {
        m_clippedVertices.append({QPointF(x, baselineY), QPointF(x, baselineY)});
        m_clippedColors.append(topBaseColor);
        m_clippedColors.append(bottomBaseColor);
    }
    m_clippedVertices.append({x, parentHeight});
    m_clippedColors.append(
        baselineY >= parentHeight
        ? topBaseColor
        : bottomTipColor
    );

    if (!index)
            return;

    if (baselineVisible) {
        m_clippedIndices.append({
            index - 4, index,     index + 1,
            index + 1, index - 3, index - 4,
            index - 2, index + 2, index + 3,
            index + 3, index - 1, index - 2,
        });
    } else {
        m_clippedIndices.append({
            index - 2, index,     index + 1,
            index + 1, index - 1, index - 2,
        });
    }
}


void ColoredArea::addBaselineIntersection(qreal x, qreal baselineY)
{
    m_shapeVertices.append({x, baselineY});
    m_shapeVertices.append({x, baselineY});
}


void ColoredArea::finalize(qreal baselineY)
{
    if (!m_path.elementCount())
            return;
    auto first = m_path.elementAt(0);
    auto last = m_path.elementAt(m_path.elementCount() - 1);
    if (first == last)
            return;
    int size = m_bottomVertices.size();
    if (size > 0) {
        for (int i = size - 1; i > -1; i--) {
            auto& v = m_bottomVertices.at(i);
            m_path.lineTo(v.x(), v.y());
        }
    } else {
        m_path.lineTo(last.x, baselineY);
        m_path.lineTo(first.x, baselineY);
    }
    m_path.lineTo(first.x, first.y);
}

// TODO class hierarchy remove repetitions
const QPainterPath& ColoredArea::path() const
{
    return m_path;
}

const QList<QPointF>& ColoredArea::shapeVertices() const
{
    return m_shapeVertices;
}

const QList<QPointF>& ColoredArea::clippedVertices() const
{
    return m_clippedVertices;
}

const QList<QColor>& ColoredArea::clippedColors() const
{
    return m_clippedColors;
}

const QList<int>& ColoredArea::clippedIndices() const
{
    return m_clippedIndices;
}

const QList<qreal>& ColoredArea::gradientXs() const
{
    return m_gradientXs;
}

const QList<qreal>& ColoredArea::gradientAlphas() const
{
    return m_gradientAlphas;
}

const QList<QColor>& ColoredArea::topGradientColors() const
{
    return m_topGradientColors;
}

const QList<QColor>& ColoredArea::bottomGradientColors() const
{
    return m_bottomGradientColors;
}

void dashToRectangles(
    const QList<qreal>& dashPattern,
    RoundedRectangles& rectangles,
    const QPointF& startPoint,
    const QPointF& endPoint,
    qreal lineWidth,
    const QColor& color,
    Qt::PenCapStyle capStyle,
    bool reversed
) {
    if (startPoint.x() != endPoint.x() && startPoint.y() != endPoint.y()) {
        qmlWarning(nullptr) << "dashToRectangles: the line between start and end"
            << " is not horizontal or vertical";
    }

    bool isH = startPoint.y() == endPoint.y();
    qreal halfWidth = lineWidth * 0.5;
    QPoint topLeft;
    qreal w, h;

    int size = dashPattern.size();
    if (size < 2) {
        if (isH) {
            topLeft = QPoint(startPoint.x(), startPoint.y() - halfWidth);
            w = endPoint.x() - startPoint.x(), h = lineWidth;
        } else {
            topLeft = QPoint(startPoint.x() - halfWidth, startPoint.y());
            w = lineWidth, h = endPoint.y() - startPoint.y();
        }
        rectangles.addRoundedRectangle(
            topLeft,
            w,
            h,
            capStyle == Qt::RoundCap ? lineWidth * 0.5 : 0,
            RoundedRectangles::All,
            color
        );
        return;
    }
    if (size % 2 != 0)
            size--;

    qreal coord = isH ? startPoint.x() : startPoint.y();
    qreal end = isH ? endPoint.x() : endPoint.y();
    if (reversed)
        std::swap(coord, end);

    while (reversed ? coord >= end : coord < end)
    {
        for (int i = 1; i < dashPattern.size(); i += 2) {
            qreal length = dashPattern[i - 1] * lineWidth;
            if (capStyle != Qt::FlatCap)
                length += lineWidth;
            length = reversed
                ? coord - qMax(coord - length, end)
                : qMin(coord + length, end) - coord;
            if (isH) {
                topLeft = QPoint(coord, startPoint.y() - halfWidth);
                w = length, h = lineWidth;
            } else {
                topLeft = QPoint(startPoint.x() - halfWidth, coord);
                w = lineWidth, h = length;
            }
            rectangles.addRoundedRectangle(
                topLeft,
                w,
                h,
                capStyle == Qt::RoundCap ? halfWidth : 0,
                RoundedRectangles::All,
                color
            );
            qreal shift = length + dashPattern[i] * lineWidth;
            coord += reversed ? -shift : shift;
            if (reversed ? coord <= end : coord >= end)
                break;
        }
    }
}

QT_END_NAMESPACE
