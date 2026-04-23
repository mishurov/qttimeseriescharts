// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QNGONS_P_H
#define QNGONS_P_H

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

#include "qngons.h"
#include "qabstractrenderable_p.h"
#include <rendering/qngonsrenderer_p.h>

QT_BEGIN_NAMESPACE

class QNGonsPrivate : public QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QNGons)

public:
    QNGonsPrivate(QNGons* q);

    QAbstractRenderer* renderer() override;

    QStrokeConfiguration strokeConfiguration;
    int sideCount;
    qreal cornerRadius;
    QList<QPointF> coordinates;
    QList<qreal> radiuses;
    QList<QColor> fillColors;

    QNGonsRenderer nGonsRenderer;
};

QT_END_NAMESPACE

#endif // QNGONS_P_H
