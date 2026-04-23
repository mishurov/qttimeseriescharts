// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTSERIESRENDERER_P_H
#define QABSTRACTSERIESRENDERER_P_H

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

QT_BEGIN_NAMESPACE

class QAbstractSeries;
class QAbstractSeriesPrivate;
class QTimeAxis;
class QTimeAxisPrivate;
class QValueAxis;
class QValueAxisPrivate;
class QAbstractModelMapper;
class QLineAppearance;
class QAreaAppearance;
class QHistogramAppearance;

class QAbstractSeriesRenderer : public QAbstractRenderer
{
    Q_OBJECT

public:
    QAbstractSeriesRenderer();

protected:
    QPointer<QAbstractSeries> series();

    bool isObjectDataValid() override;

    void assignCurrentItems();
    void assignCurrentAnimations();
    void assignCurrentConfiguration();

    QPointer<QAbstractSeries> m_s;
    QAbstractSeriesPrivate* m_sp;

    QPointer<QValueAxis> m_va;
    QValueAxisPrivate* m_vap;

    QPointer<QTimeAxis> m_ta;
    QTimeAxisPrivate* m_tap;
    int m_visibleMin;
    int m_visibleMax;

    bool m_autoScaling;
    qreal m_autoScaleMin;
    qreal m_autoScaleMax;

    bool m_dataScaling;
    bool m_dataBlending;
    qreal m_dataResizeValue;
    int m_dataResizeMin;
    int m_dataResizeMax;

    bool m_lastValueChanging;
    int m_lastValueIndex;
    qreal m_lastValue;

    qreal m_baseValue;
    qreal m_seriesHeight;
    QPointer<QAbstractModelMapper> m_mapper;
    bool m_isLine;
    bool m_isArea;
    bool m_isHistogram;
    QPointer<QLineAppearance> m_lineAppearance;
    QPointer<QAreaAppearance> m_areaAppearance;
    QPointer<QHistogramAppearance> m_histogramAppearance;
    qreal m_appearanceBaseValue;
    qreal m_appearanceBaseY;
    qreal m_dataScaleBaseY;
};

QT_END_NAMESPACE

#endif // QABSTRACTSERIESRENDERER_P_H
