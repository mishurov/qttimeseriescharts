// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qsgnodes_p.h"
#include <QtQuick/QSGVertexColorMaterial>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

BasicGeometryMixin::BasicGeometryMixin()
    : m_size(-1)
{}


inline void BasicGeometryMixin::setupGeometry(
    QSGBasicGeometryNode* instance,
    QSGGeometry *geometry
) {
    geometry->setVertexDataPattern(QSGGeometry::DynamicPattern);
    instance->setGeometry(geometry);
    instance->setFlag(QSGNode::OwnsGeometry);
}


QColor BasicGeometryMixin::premultiplyAlpha(const QColor& color)
{
    if (color.alpha() == 255)
        return color;
    else if (color.alpha() == 0)
        return QColor(0, 0, 0, 0);

    qreal premult = color.alpha() / qreal(255);
    return QColor(
        int(color.red() * premult),
        int(color.green() * premult),
        int(color.blue() * premult),
        color.alpha()
    );
}


QSGAbstractTrianglesNode::QSGAbstractTrianglesNode()
{
    QSGGeometry *g = new QSGGeometry(
        QSGGeometry::defaultAttributes_ColoredPoint2D(),
        0
    );
    g->setDrawingMode(QSGGeometry::DrawTriangles);
    setupGeometry(this, g);
    setMaterial(new QSGVertexColorMaterial);
    setFlag(QSGNode::OwnsMaterial);
}


void QSGAbstractTrianglesNode::updateColor(const QColor& color)
{
    QSGGeometry *g = geometry();
    QSGGeometry::ColoredPoint2D *vd = g->vertexDataAsColoredPoint2D();
    auto c = premultiplyAlpha(color);
    for (int i = 0; i < g->vertexCount(); i++) {
        vd[i].r = c.red();
        vd[i].g = c.green();
        vd[i].b = c.blue();
        vd[i].a = c.alpha();
    }
    g->markVertexDataDirty();
    markDirty(QSGNode::DirtyGeometry);
}


inline bool QSGAbstractTrianglesNode::needsUpdate(QSGGeometry *geometry, int size)
{
    if (size >= 3)
        return true;

    if (m_size >= 3) {
        m_size = size;
        geometry->allocate(1, 1);
        geometry->markVertexDataDirty();
        geometry->markIndexDataDirty();
        markDirty(QSGNode::DirtyGeometry);
    }
    return false;
}


QSGStripGeoNode::QSGStripGeoNode()
{
    QSGGeometry *g = new QSGGeometry(
        QSGGeometry::defaultAttributes_ColoredPoint2D(),
        0
    );
    g->setDrawingMode(QSGGeometry::DrawTriangleStrip);
    setupGeometry(this, g);
    setMaterial(new QSGVertexColorMaterial);
    setFlag(QSGNode::OwnsMaterial);
}


void QSGStripGeoNode::setPoints(
    const QList<QPointF>& points,
    const QList<QColor>& colors
) {
    QSGGeometry *g = geometry();
    int size = points.size();
    if (size < 3) {
        if (m_size >= 3) {
            m_size = size;
            g->allocate(1);
            g->markVertexDataDirty();
            markDirty(QSGNode::DirtyGeometry);
        }
        return;
    }

    if (!colors.size())
        qmlWarning(nullptr) << "StripGeoNode: colors are empty";

    if (colors.size() > 1 && colors.size() != points.size()) {
        qmlWarning(nullptr) << "StripGeoNode: "
            << "number of colors should be 1 or equal to the number of points";
    }

    m_size = size;
    g->allocate(size);
    QSGGeometry::ColoredPoint2D *v = g->vertexDataAsColoredPoint2D();
    for (int i = 0; i < size; i++) {
        QColor color;
        if (colors.size() == 1)
            color = colors.first();
        else if (colors.size() == size)
            color = colors[i];

        auto c = premultiplyAlpha(color);
        v[i].set(
            points[i].x(),
            points[i].y(),
            c.red(),
            c.green(),
            c.blue(),
            c.alpha()
        );
    }
    g->markVertexDataDirty();
    markDirty(QSGNode::DirtyGeometry);
}


QSGLineClipNode::QSGLineClipNode()
    : m_penWidth(0)
{
    QSGGeometry *g = new QSGGeometry(
        QSGGeometry::defaultAttributes_Point2D(),
        0
    );
    g->setDrawingMode(QSGGeometry::DrawTriangleStrip);
    setupGeometry(this, g);
}


void QSGLineClipNode::setPath(const QPainterPath& path, const QPen& pen)
{
    if (pen.widthF() <= 0)
        return;

    QSGGeometry *g = geometry();

    int size = path.elementCount();

    if (size < 2 || pen.widthF() <= 0) {
        if (m_penWidth > 0 || m_size >= 2) {
            if (m_penWidth > 0)
                m_penWidth = pen.widthF();
            if (m_size >= 2)
                m_size = size;
            g->allocate(1);
            g->markVertexDataDirty();
            markDirty(QSGNode::DirtyGeometry);
        }
        return;
    }

    m_size = size;
    m_penWidth = pen.widthF();

    m_stroker.process(path, pen);
    g->allocate(m_stroker.vertexCount() / 2);
    QSGGeometry::Point2D *vd = g->vertexDataAsPoint2D();
    for (int i = 0; i < m_stroker.vertexCount() / 2; i++) {
        float x = m_stroker.vertices()[i * 2];
        float y = m_stroker.vertices()[i * 2 + 1];
        vd[i].set(x, y);
    }
    g->markVertexDataDirty();
    markDirty(QSGNode::DirtyGeometry);
}


QSGStripClipNode::QSGStripClipNode()
{
    QSGGeometry *g = new QSGGeometry(
        QSGGeometry::defaultAttributes_Point2D(),
        0
    );
    g->setDrawingMode(QSGGeometry::DrawTriangleStrip);
    setupGeometry(this, g);
}


void QSGStripClipNode::setPoints(const QList<QPointF>& points)
{
    QSGGeometry *g = geometry();
    int size = points.size();
    if (size < 3) {
        if (m_size >= 3) {
            m_size = size;
            g->allocate(1);
            g->markVertexDataDirty();
            markDirty(QSGNode::DirtyGeometry);
        }
        return;
    }

    m_size = size;
    g->allocate(size);
    QSGGeometry::Point2D *v = g->vertexDataAsPoint2D();
    for (int i = 0; i < size; i++)
        v[i].set(points[i].x(), points[i].y());
    g->markVertexDataDirty();
    markDirty(QSGNode::DirtyGeometry);
}


void QSGFansGeoNode::setPath(
    const QPainterPath& path,
    const QList<QPointF>& centers,
    const QColor& color
) {
    QSGGeometry *g = geometry();
    int size = path.elementCount();

    if (!needsUpdate(g, size))
        return;

    m_size = size;
    int centersCount = centers.count();
    g->allocate(size + centersCount, size * 3);
    QSGGeometry::ColoredPoint2D *vd = g->vertexDataAsColoredPoint2D();
    quint16 *id = g->indexDataAsUShort();

    int ci = 0;
    int vi = 0;
    int cvi = 0;

    for (int i = 0; i < size; i++) {
        auto el = path.elementAt(i);
        auto c = premultiplyAlpha(color);
        if (el.type == QPainterPath::MoveToElement) {
            auto center = centers.at(ci++);
            vd[vi++].set(
                center.x(),
                center.y(),
                c.red(),
                c.green(),
                c.blue(),
                c.alpha()
            );
            cvi = vi - 1;
        }
        vd[vi++].set(el.x, el.y, c.red(), c.green(), c.blue(), c.alpha());

        id[i * 3] = cvi;
        id[i * 3 + 1] = vi - 2;
        id[i * 3 + 2] = vi - 1;
    }

    g->markVertexDataDirty();
    g->markIndexDataDirty();
    markDirty(QSGNode::DirtyGeometry);
}


void QSGIndexedTrianglesGeoNode::updateAll(
    const QList<QPointF>& vertices,
    const QList<QColor>& colors,
    const QList<int>& indices
) {
    int size = vertices.size();
    if (size != colors.size()) {
        qmlWarning(nullptr)
            << "IndexedTrianglesGeoNode: vertices size doesn't match colors size";
        return;
    }

    QSGGeometry *g = geometry();

    if (!needsUpdate(g, size))
        return;

    m_size = size;
    g->allocate(vertices.size(), indices.size());
    QSGGeometry::ColoredPoint2D *vd = g->vertexDataAsColoredPoint2D();
    for (int i = 0; i < size; i++) {
        auto v = vertices[i];
        auto color = colors[i];
        auto c = premultiplyAlpha(color);
        vd[i].set(v.x(), v.y(), c.red(), c.green(), c.blue(), c.alpha());
    }
    g->markVertexDataDirty();

    quint16 *id = g->indexDataAsUShort();
    for (int i = 0; i < indices.size(); i++)
        id[i] = indices[i];
    g->markIndexDataDirty();

    markDirty(QSGNode::DirtyGeometry);
}

QT_END_NAMESPACE
