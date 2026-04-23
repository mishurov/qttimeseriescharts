// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QCANDLESTICKRENDERER_P_H
#define QCANDLESTICKRENDERER_P_H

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

class QOhlcSeries;

class QCandlestickRenderer : public QAbstractSeriesRenderer
{
    Q_OBJECT

public:
    QCandlestickRenderer();

    void markBodiesDirty(QSGNode::DirtyStateBit bit);
    void markStrokeDirty(QSGNode::DirtyStateBit bit);
    void markWicksDirty(QSGNode::DirtyStateBit bit);
private:
    QPointer<QOhlcSeries> ohlcSeries();

    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    RoundedRectangles m_bodies;
    QSGIndexedTrianglesGeoNode* m_bodiesNode;
    QSGStripGeoNode* m_srokeStripNode;
    QSGLineClipNode* m_strokeClipNode;

    RoundedRectangles m_wicks;
    QSGIndexedTrianglesGeoNode* m_wicksNode;

    QSGNode::DirtyState m_bodiesDirtyState;
    QSGNode::DirtyState m_strokeDirtyState;
    QSGNode::DirtyState m_wicksDirtyState;
};

QT_END_NAMESPACE

#endif // QCANDLESTICKRENDERER_P_H
