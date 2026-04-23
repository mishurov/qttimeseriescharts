// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QNGONSRENDERER_P_H
#define QNGONSRENDERER_P_H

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

#include "qabstractrenderer_p.h"
#include "qsgnodes_p.h"
#include "shapes_p.h"

QT_BEGIN_NAMESPACE

class QNGons;

class QNGonsRenderer : public QAbstractRenderer {
    Q_OBJECT

public:
    QNGonsRenderer();
    void markShapeDirty(QSGNode::DirtyStateBit bit);
    void markStrokeDirty(QSGNode::DirtyStateBit bit);

private:
    QPointer<QNGons> nGons();
    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    QList<QPointF> coordinates();
private:
    QSGNode::DirtyState m_dirtyShapeState;
    QSGNode::DirtyState m_dirtyStrokeState;
    RoundedNGons m_roundedNGons;
    QSGIndexedTrianglesGeoNode* m_shapesNode;
    QSGLineClipNode* m_lineClipNode;
    QSGStripGeoNode* m_stripGeoNode;
};

QT_END_NAMESPACE

#endif // QNGONSRENDERER_P_H
