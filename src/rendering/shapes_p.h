// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef SHAPES_P_H
#define SHAPES_P_H

//
//  W A R N I N G
//  -------------
//
// This file is not part of the Qt Time Series Charts API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// I mean it.
//

#include <QtCore/QMap>
#include <QtCore/QVarLengthArray>
#include <QtGui/QPainterPath>

QT_BEGIN_NAMESPACE

class AbstractShape
{
public:
    virtual void clear();
    virtual void clearStroke();
    virtual void clearShape();
    const QPainterPath& path() const;
    const QList<QColor>& fillColors() const;
    const QList<QColor>& strokeColors() const;
    const QList<QPointF>& shapeVertices() const;
    const QList<QColor>& shapeColors() const;
    const QList<int>& indices() const;
    const QList<QPointF>& clippedStrokeVertices() const;
    const QList<QColor>& clippedStrokeColors() const;

protected:
    QPainterPath m_path;
    QList<QColor> m_fillColors;
    QList<QColor> m_strokeColors;
    QList<QPointF> m_shapeVertices;
    QList<QColor> m_shapeColors;
    // TODO: can be optimisied for not uploading indices every time
    QList<int> m_indices;
    QList<QPointF> m_clippedStrokeVertices;
    QList<QColor> m_clippedStrokeColors;
};


class RoundedRectangles : public AbstractShape
{
public:
    enum Corner {
        None = 0x0,
        TopLeft = 0x1,
        TopRight = 0x2,
        BottomLeft = 0x4,
        BottomRight = 0x8,
        Top = TopLeft | TopRight,
        Bottom = BottomLeft | BottomRight,
        Left = TopLeft | BottomLeft,
        Right = TopRight | BottomRight,
        All = Top | Bottom,
    };
    Q_DECLARE_FLAGS(Corners, Corner)

    RoundedRectangles();

    void addRectangle(
        const QPointF& topLeft,
        qreal width,
        qreal height,
        const QColor& fillColor
    );

    void addRoundedRectangle(
        const QPointF& topLeft,
        qreal width,
        qreal height,
        qreal radius,
        Corners corners,
        const QColor& fillColor
    );

    void addRoundedRectangleWithStroke(
        const QPointF& topLeft,
        qreal width,
        qreal height,
        qreal radius,
        Corners corners,
        const QColor& fillColor,
        const QColor& strokeColor,
        qreal strokeXOffset,
        qreal parentHeight
    );

private:
    inline void addRoundedCorner(
        QVarLengthArray<qreal>& positions,
        QVarLengthArray<int>& indices,
        qreal r,
        Corner corner
    );
    struct Rect {
            QVarLengthArray<qreal> positions;
            QVarLengthArray<int> indices;
    };
    inline Rect addRoundedRect(
        qreal w,
        qreal h,
        qreal r,
        Corners corners,
        qreal rcx,
        qreal rcy
    );

    int m_density;
    int m_size;
    QVarLengthArray<qreal> m_cosines;
    QVarLengthArray<qreal> m_sines;
};


class RoundedNGons : public AbstractShape
{
public:
    RoundedNGons();
    void addNgon(
        const QPointF& center,
        int sideCount,
        qreal radius,
        qreal cornerRadius,
        const QColor& color
    );
    void setClippedStroke(qreal width, qreal height, const QColor& color);

private:
    inline QPointF arcPoint(
        qreal param,
        qreal radius,
        const QPointF& center,
        bool cachedSines,
        int index
    );
    void computeNGonPoints(qreal sideCount, qreal radius, qreal cornerRadius);

    qreal m_radius;
    qreal m_cornerRadius;
    qreal m_sideCount;
    qreal m_density;

    QList<QPointF> m_nGonPoints;
    QMap<int, QPair<qreal, qreal>> m_sineCache;
};


class ColoredLine
{
public:
    void addSegment(
        const QPointF& position,
        qreal prevY,
        const QColor& topColor,
        const QColor& bottomColor,
        qreal parentHeight,
        qreal baselineY,
        qreal strokeWidth
    );
    void finalize(qreal baselineY, qreal parentHeight, qreal parentWidth);
    void clear();

    const QPainterPath& path() const;
    const QList<QPointF>& clippedVertices() const;
    const QList<QColor>& clippedColors() const;
    const QList<int>& clippedIndices() const;
    const QList<qreal>& gradientXs() const;
    const QList<QColor>& topGradientColors() const;
    const QList<QColor>& bottomGradientColors() const;

private:
    void addColumn(
        qreal x,
        const QColor& topColor,
        const QColor& bottomColor,
        qreal height,
        qreal baselineY,
        int index
    );

    QPainterPath m_path;

    QList<qreal> m_gradientXs;
    QList<QColor> m_topGradientColors;
    QList<QColor> m_bottomGradientColors;

    QList<QPointF> m_clippedVertices;
    QList<QColor> m_clippedColors;
    QList<int> m_clippedIndices;
};


class ColoredArea
{
public:
    void addSegment(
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
    );
    void addBaselineIntersection(qreal x, qreal baselineY);
    void finalize(qreal baselineY);
    void clear();

    const QPainterPath& path() const;
    const QList<QPointF>& shapeVertices() const;
    const QList<QPointF>& clippedVertices() const;
    const QList<QColor>& clippedColors() const;
    const QList<int>& clippedIndices() const;
    const QList<qreal>& gradientXs() const;
    const QList<qreal>& gradientAlphas() const;
    const QList<QColor>& topGradientColors() const;
    const QList<QColor>& bottomGradientColors() const;

private:
    QPainterPath m_path;
    QList<QPointF> m_bottomVertices;

    QList<qreal> m_gradientXs;
    QList<qreal> m_gradientAlphas;
    QList<QColor> m_topGradientColors;
    QList<QColor> m_bottomGradientColors;

    QList<QPointF> m_shapeVertices;
    QList<QPointF> m_clippedVertices;
    QList<QColor> m_clippedColors;
    QList<int> m_clippedIndices;
};

void dashToRectangles(
    const QList<qreal>& dashPattern,
    RoundedRectangles& rectangles,
    const QPointF& startPoint,
    const QPointF& endPoint,
    qreal lineWidth,
    const QColor& color,
    Qt::PenCapStyle capStyle,
    bool reversed = false
);

QT_END_NAMESPACE

#endif // SHAPES_P_H
