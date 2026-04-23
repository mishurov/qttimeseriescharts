// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QTIMEAXISRENDERER_P_H
#define QTIMEAXISRENDERER_P_H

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

class QTimeAxisRenderer : public QAbstractAxisRenderer
{
    Q_OBJECT

public:
    QTimeAxisRenderer();

private:
    void computeGeometry() override;

    QList<bool> m_bolds;
    QStringList m_boldLabels;
};

QT_END_NAMESPACE

#endif // QTIMEAXISRENDERER_P_H
