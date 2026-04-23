// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTRENDERABLE_P_H
#define QABSTRACTRENDERABLE_P_H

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

#include "qabstractrenderable.h"
#include <rendering/qabstractrenderer_p.h>

QT_BEGIN_NAMESPACE

class QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QAbstractRenderable)

public:
    QAbstractRenderablePrivate(QAbstractRenderable* q);
    virtual ~QAbstractRenderablePrivate() = default;
    QAbstractRenderable* q_ptr;
    static QAbstractRenderablePrivate* get(QAbstractRenderable *item) { return item->d_func(); }

    virtual QAbstractRenderer* renderer() = 0;
    QSGNode* updatePaintNode(
        QSGNode* oldNode,
        QQuickItem::UpdatePaintNodeData* updatePaintNodeData
    );

    QColor backgroundColor;
};

QT_END_NAMESPACE

#endif // QABSTRACTRENDERABLE_P_H
