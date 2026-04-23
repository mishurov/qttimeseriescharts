// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QCONSTANTLINE_P_H
#define QCONSTANTLINE_P_H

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

#include "qconstantline.h"
#include "qabstractrenderable_p.h"
#include <rendering/qconstantlinerenderer_p.h>

QT_BEGIN_NAMESPACE

class QConstantLinePrivate : public QAbstractRenderablePrivate
{
    Q_DECLARE_PUBLIC(QConstantLine)

public:
    QConstantLinePrivate(QConstantLine* q);

    QAbstractRenderer* renderer() override;

    Qt::Orientations orientation;

    QColor color;
    QList<qreal> dashPattern;
    Qt::PenCapStyle capStyle;

    QConstantLineRenderer constantLineRenderer;
};

QT_END_NAMESPACE

#endif // QCONSTANTLINE_P_H
