// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QGRIDLINESRENDERER_P_H
#define QGRIDLINESRENDERER_P_H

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

class QGridLines;
class QAbstractAxis;

class QGridLinesRenderer : public QAbstractRenderer
{
    Q_OBJECT

public:
    QGridLinesRenderer();

    void markAxisGridLinesDirty(
        QAbstractAxis* axis,
        QSGNode::DirtyStateBit bit,
        bool on = true
    );

private:
    QPointer<QGridLines> gridLines();

    bool isObjectDataValid() override;
    void computeGeometry() override;
    QSGNode* updateGeometryNodes(QSGNode *node) override;
    void paintGeometry(QPainter *painter) override;

    const QColor axisLinesColor(QAbstractAxis* axis);
    qreal axisLinesWidth(QAbstractAxis* axis);

    QMap<QAbstractAxis*, RoundedRectangles> m_lines;
    QMap<QAbstractAxis*, QSGIndexedTrianglesGeoNode*> m_nodes;
    QMap<QAbstractAxis*, QSGNode::DirtyState> m_dirtyStates;
};

QT_END_NAMESPACE

#endif // QGRIDLINESRENDERER_P_H
