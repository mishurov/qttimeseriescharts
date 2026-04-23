// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QSGNODES_P_H
#define QSGNODES_P_H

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

#include "stroker_p.h"
#include <QtQuick/QSGRectangleNode>
#include <QtQuick/QSGClipNode>
#include <QtGui/QPen>

QT_BEGIN_NAMESPACE

class BasicGeometryMixin
{
public:
    BasicGeometryMixin();
    QColor premultiplyAlpha(const QColor& color);

protected:
    inline void setupGeometry(QSGBasicGeometryNode* instance, QSGGeometry *geometry);
    int m_size;
};


class QSGAbstractTrianglesNode : public QSGGeometryNode, public BasicGeometryMixin
{
public:
    QSGAbstractTrianglesNode();
    void updateColor(const QColor& color);

protected:
    inline bool needsUpdate(QSGGeometry *geometry, int size);
    int m_size;
};


class QSGStripGeoNode : public QSGGeometryNode, BasicGeometryMixin
{
public:
    QSGStripGeoNode();
    void setPoints(const QList<QPointF>& points, const QList<QColor>& colors);
};


class QSGLineClipNode : public QSGClipNode, BasicGeometryMixin
{
public:
    QSGLineClipNode();
    void setPath(const QPainterPath& path, const QPen& pen);

private:
    Stroker m_stroker;
    qreal m_penWidth;
};


class QSGStripClipNode : public QSGClipNode, BasicGeometryMixin
{
public:
    QSGStripClipNode();
    void setPoints(const QList<QPointF>& points);
};


class QSGFansGeoNode : public QSGAbstractTrianglesNode
{
public:
    void setPath(
        const QPainterPath& path,
        const QList<QPointF>& centers,
        const QColor& color
    );
};


class QSGIndexedTrianglesGeoNode : public QSGAbstractTrianglesNode
{
public:
    void updateAll(
        const QList<QPointF>& vertices,
        const QList<QColor>& colors,
        const QList<int>& indices
    );
};

QT_END_NAMESPACE

#endif // QSGNODES_P_H
