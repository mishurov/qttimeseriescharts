// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QCONSTANTLINERENDERER_P_H
#define QCONSTANTLINERENDERER_P_H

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

class QConstantLine;

class QConstantLineRenderer : public QAbstractRenderer
{
    Q_OBJECT

public:
    QConstantLineRenderer();

    void markDirty(QSGNode::DirtyStateBit bit);

private:
    QPointer<QConstantLine> line();

    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    inline qreal lineWidth();

    RoundedRectangles m_dashes;
    QSGIndexedTrianglesGeoNode* m_dashesNode;
    QSGNode::DirtyState m_dirtyState;
};

QT_END_NAMESPACE

#endif // QCONSTANTLINERENDERER_P_H
