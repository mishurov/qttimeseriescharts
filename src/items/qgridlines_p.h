// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QGRIDLINES_P_H
#define QGRIDLINES_P_H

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

#include "qgridlines.h"
#include "qabstractrenderable_p.h"
#include <rendering/qgridlinesrenderer_p.h>

QT_BEGIN_NAMESPACE

class QGridLinesPrivate : public QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QGridLines)

public:
    QGridLinesPrivate(QGridLines* q);

    QAbstractRenderer* renderer() override;

    QList<QAbstractAxis *> axes;
    QColor horizontalLinesColor;
    QColor verticalLinesColor;
    qreal horizontalLinesWidth;
    qreal verticalLinesWidth;

    QGridLinesRenderer gridLinesRenderer;
};

QT_END_NAMESPACE

#endif // QGRIDLINES_P_H
