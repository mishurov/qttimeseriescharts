// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef STROKER_P_H
#define STROKER_P_H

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

#include <QtCore/qmath.h>
#include <QtCore/QVarLengthArray>
#include <QtGui/QPainterPath>

QT_BEGIN_NAMESPACE

class Dasher
{
public:
    Dasher();

    struct qreal2d {
        qreal x;
        qreal y;
        bool isFinite();
    };
    struct Element {
        QPainterPath::ElementType type;
        qreal x;
        qreal y;
        operator qreal2d();
    };

    void process(
        const QList<qreal>& coords,
        const QList<QPainterPath::ElementType>& pathTypes,
        const QPen &pen
    );
    int elementCount() const;
    qreal *points();
    QPainterPath::ElementType* elementTypes();

private:
    inline void addElement(QPainterPath::ElementType type, qreal x, qreal y);
    QList<qreal> m_points;
    QList<QPainterPath::ElementType> m_types;

    inline void moveTo(qreal x, qreal y);
    inline void lineTo(qreal x, qreal y);

    void processCurrentSubpath();
    inline void emitMoveTo(qreal x, qreal y);
    inline void emitLineTo(qreal x, qreal y);

    QList<qreal> m_dashPattern;
    qreal m_dashOffset;
    qreal m_strokeWidth;
    qreal m_miterLimit;
    qreal m_dashThreshold;
    QList<Element> m_elements;
};


class Stroker
{
public:
    Stroker();
    void process(const QPainterPath& path, const QPen& pen);
    int vertexCount() const;
    const float* vertices() const;

private:
    inline void emitLineSegment(float x, float y, float nx, float ny);
    void skipDuplicatePoints(const qreal **pts, const qreal *endPts);
    void moveTo(const qreal *pts);
    inline void lineTo(const qreal *pts);
    void join(const qreal *pts);
    inline void normalVector(
        float x1,
        float y1,
        float x2,
        float y2,
        float *nx,
        float *ny
    );
    void endCap();
    void arcPoints(
        float cx,
        float cy,
        float fromX,
        float fromY,
        float toX,
        float toY,
        QVarLengthArray<float> &points
    );
    void endCapOrJoinClosed(const qreal *start, bool endsAtStart);

    QList<float> m_vertices;
    int m_index;
    float m_cx, m_cy;
    float m_nvx, m_nvy;
    float m_width;
    int m_roundness;            // Number of line segments in a round join
    qreal m_sinTheta;          // sin(m_roundness / 360);
    qreal m_cosTheta;          // cos(m_roundness / 360);
    qreal m_miterLimit;

    Qt::PenJoinStyle m_joinStyle;
    Qt::PenCapStyle m_capStyle;

    Dasher m_dasher;
};

QT_END_NAMESPACE

#endif // STROKER_P_H
