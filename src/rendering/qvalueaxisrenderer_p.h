// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QVALUEAXISRENDERER_P_H
#define QVALUEAXISRENDERER_P_H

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

#include "qabstractaxisrenderer_p.h"

QT_BEGIN_NAMESPACE

class QValueAxisRenderer : public QAbstractAxisRenderer
{
    Q_OBJECT

public:
    QValueAxisRenderer();

private:
    void computeGeometry() override;
};

QT_END_NAMESPACE

#endif // QVALUEAXISRENDERER_P_H
