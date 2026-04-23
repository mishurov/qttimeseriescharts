// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QOHLCSERIES_P_H
#define QOHLCSERIES_P_H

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

#include "qohlcseries.h"
#include "qabstractseries_p.h"
#include "appearances.h"
#include <rendering/qcandlestickrenderer_p.h>

QT_BEGIN_NAMESPACE

class QOhlcSeriesPrivate : public QAbstractSeriesPrivate
{
    Q_DECLARE_PUBLIC(QOhlcSeries)

public:
    QOhlcSeriesPrivate(QOhlcSeries* q);
    static QOhlcSeriesPrivate* get(QOhlcSeries *item) { return item->d_func(); }

    QAbstractRenderer* renderer() override;

    std::array<qreal, 2> dataPointMinMaxValues(int index) const override;

    QCandlestickRenderer candlestickRenderer;

    QCandlestickAppearance candlestickAppearance;
};

QT_END_NAMESPACE

#endif // QOHLCSERIES_P_H
