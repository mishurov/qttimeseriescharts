// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QVALUESERIES_P_H
#define QVALUESERIES_P_H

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

#include "qvalueseries.h"
#include "qabstractseries_p.h"

QT_BEGIN_NAMESPACE

class QValueSeriesPrivate : public QAbstractSeriesPrivate
{
    Q_DECLARE_PUBLIC(QValueSeries)

public:
    QValueSeriesPrivate(QValueSeries* q);
};

QT_END_NAMESPACE

#endif // QVALUESERIES_P_H
