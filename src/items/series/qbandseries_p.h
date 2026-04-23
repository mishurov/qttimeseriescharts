// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QBANDSERIES_P_H
#define QBANDSERIES_P_H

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

#include "qbandseries.h"
#include "qabstractseries_p.h"

QT_BEGIN_NAMESPACE

class QBandSeriesPrivate : public QAbstractSeriesPrivate
{
    Q_DECLARE_PUBLIC(QBandSeries)

public:
    QBandSeriesPrivate(QBandSeries* q);

    std::array<qreal, 2> dataPointMinMaxValues(int index) const override;
};

QT_END_NAMESPACE

#endif // QBANDSERIES_P_H
