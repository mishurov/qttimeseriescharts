// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTAXISRENDERER_P_H
#define QABSTRACTAXISRENDERER_P_H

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
#include <QtQuick/QSGTextNode>

QT_BEGIN_NAMESPACE

class QAbstractAxis;

class QAbstractAxisRenderer : public QAbstractRenderer
{
    Q_OBJECT

public:
    QAbstractAxisRenderer();

    void markBorderDirty(QSGNode::DirtyStateBit bit);
    void markTicksDirty(QSGNode::DirtyStateBit bit);
    void markLabelsDirty(QSGNode::DirtyStateBit bit);

protected:
    QPointer<QAbstractAxis> axis();

    bool isObjectDataValid() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    RoundedRectangles::Corners ticksCorners();

    RoundedRectangles m_border;
    QSGIndexedTrianglesGeoNode* m_borderNode;
    QSGNode::DirtyState m_borderDirtyState;

    RoundedRectangles m_ticks;
    QSGIndexedTrianglesGeoNode* m_ticksNode;
    QSGNode::DirtyState m_ticksDirtyState;

    QSGNode::DirtyState m_labelsDirtyState;
    QStringList m_labels;

    QTextLayout m_textLayout;
    QTextLayout m_boldTextLayout;
    QSGTextNode* m_textNode;

    QList<qreal> m_coords;
};

QT_END_NAMESPACE

#endif // QABSTRACTAXISRENDERER_P_H
