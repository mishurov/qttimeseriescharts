// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QAREARENDERER_P_H
#define QAREARENDERER_P_H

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

#include "qabstractseriesrenderer_p.h"
#include "qsgnodes_p.h"
#include "shapes_p.h"

QT_BEGIN_NAMESPACE

class QAreaRenderer : public QAbstractSeriesRenderer
{
    Q_OBJECT

public:
    QAreaRenderer();
    void markStrokeDirty(QSGNode::DirtyStateBit bit);
    void markFillDirty(QSGNode::DirtyStateBit bit);

private:
    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;
    void paintGeometry2(QPainter *painter);
private:
    QPair<bool, bool> drawStrokeFill();

    ColoredLine m_line;
    ColoredLine m_lineLower;
    ColoredArea m_area;
    // TODO probably clip node with nodes inside
    QSGLineClipNode* m_strokeClipNode;
    QSGIndexedTrianglesGeoNode* m_strokeGeoNode;
    QSGStripClipNode* m_fillClipNode;
    QSGIndexedTrianglesGeoNode* m_fillGeoNode;
    QSGNode::DirtyState m_strokeDirtyState;
    QSGNode::DirtyState m_fillDirtyState;

    QList<qreal> getGradientPositions(const QList<qreal>& gradientXs);
};

QT_END_NAMESPACE

#endif // QAREARENDERER_P_H
