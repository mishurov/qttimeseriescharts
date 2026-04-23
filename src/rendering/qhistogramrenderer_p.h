// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QHISTOGRAMRENDERER_P_H
#define QHISTOGRAMRENDERER_P_H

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

class QHistogramRenderer : public QAbstractSeriesRenderer
{
    Q_OBJECT

public:
    QHistogramRenderer();
    void markBarsDirty(QSGNode::DirtyStateBit bit);
    void markStrokeDirty(QSGNode::DirtyStateBit bit);

private:
    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    RoundedRectangles m_bars;
    QSGIndexedTrianglesGeoNode* m_barsNode;
    QSGLineClipNode* m_lineClipNode;
    QSGStripGeoNode* m_stripGeoNode;

    QSGNode::DirtyState m_barsDirtyState;
    QSGNode::DirtyState m_strokeDirtyState;
};

QT_END_NAMESPACE

#endif // QHISTOGRAMRENDERER_P_H
