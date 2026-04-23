// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractseriesrenderer_p.h"
#include <items/series/qabstractseries_p.h>
#include <items/axes/qvalueaxis_p.h>
#include <items/axes/qtimeaxis_p.h>
#include <datamodel/modelmappers.h>

QT_BEGIN_NAMESPACE

QAbstractSeriesRenderer::QAbstractSeriesRenderer()
    : QAbstractRenderer()
    , m_baseValue(qQNaN())
{
}

QPointer<QAbstractSeries> QAbstractSeriesRenderer::series()
{
    return qobject_cast<QAbstractSeries*>(m_renderable);
}

bool QAbstractSeriesRenderer::isObjectDataValid()
{
    auto s = series();
    return s != nullptr && s->timeAxis() && s->valueAxis();
}

void QAbstractSeriesRenderer::assignCurrentItems()
{
    m_s = series();
    m_sp = QAbstractSeriesPrivate::get(m_s);
    m_va = m_s->valueAxis();
    m_vap = QValueAxisPrivate::get(m_va);
    m_ta = m_s->timeAxis();
    m_tap = QTimeAxisPrivate::get(m_ta);

    auto visibleRange = m_tap->seriesVisibleRange(m_s);
    m_visibleMin = visibleRange.front();
    m_visibleMax = visibleRange.back();
    m_baseValue = m_s->firstVisibleValue();
}

void QAbstractSeriesRenderer::assignCurrentAnimations()
{
    // TODO ensure that assignCurrentItems() called first
    m_autoScaling = false;
    m_autoScaleMin = qQNaN();
    m_autoScaleMax = qQNaN();
    auto asa = m_s->autoScaleAnimation();
    if (asa->enabled() && asa->isRunning()) {
        auto rangePoint = asa->currentValue().toPointF();
        if (!rangePoint.isNull()) {
            m_autoScaleMin = rangePoint.x();
            m_autoScaleMax = rangePoint.y();
            m_autoScaling = true;
        }
    }

    m_dataScaling = false;
    m_dataBlending = false;
    m_dataResizeValue = qQNaN();
    m_dataResizeMin = -1;
    m_dataResizeMax = -1;
    auto dra = m_s->dataResizeAnimation();
    if (dra->enabled() && dra->isRunning()) {
        auto dataResizeRange = dra->range();
        m_dataResizeMin = dataResizeRange.front();
        m_dataResizeMax = dataResizeRange.back();
        if ((m_dataResizeMin >= m_visibleMin && m_dataResizeMin <= m_visibleMax)
            || (m_dataResizeMax >= m_visibleMin && m_dataResizeMax <= m_visibleMax))
        {
            m_dataResizeValue = dra->currentValueAsReal(m_dataResizeValue);
            if (qIsFinite(m_dataResizeValue)) {
                if (dra->type() == QDataResizeAnimation::FadeAndScale) {
                    m_dataBlending = true;
                    m_dataScaling = true;
                } else if (dra->type() == QDataResizeAnimation::Fade) {
                    m_dataBlending = true;
                } else if (dra->type() == QDataResizeAnimation::Scale) {
                    m_dataScaling = true;
                }
            }
        }
    }

    m_lastValueChanging = false;
    m_lastValueIndex = m_s->modelMapper()->size() - 1;
    m_lastValue = qQNaN();
    auto lva = m_s->lastValueAnimation();
    if (lva->enabled() && lva->isRunning()
        && (m_lastValueIndex >= m_visibleMin && m_lastValueIndex <= m_visibleMax))
    {
        m_lastValue = lva->currentValueAsReal(m_lastValue);
        if (qIsFinite(m_lastValue))
            m_lastValueChanging = true;
    }
}

void QAbstractSeriesRenderer::assignCurrentConfiguration()
{
    // TODO ensure that assignCurrentItems() and assignCurrentAnimations() called first
    m_seriesHeight = m_s->height();
    m_mapper = m_s->modelMapper();
    m_isLine = m_s->representation() == QAbstractSeries::Representation::Line;
    m_isArea = m_s->representation() == QAbstractSeries::Representation::Area;
    m_isHistogram = m_s->representation() == QAbstractSeries::Representation::Histogram;
    m_lineAppearance = m_s->lineAppearance();
    m_areaAppearance = m_s->areaAppearance();
    m_histogramAppearance = m_s->histogramAppearance();
    m_appearanceBaseValue = m_isArea
        ? m_areaAppearance->baseValue()
        : m_isHistogram
            ? m_histogramAppearance->baseValue()
            : qQNaN();
    m_appearanceBaseY = qIsFinite(m_appearanceBaseValue)
        ? m_vap->valueToCoordinate(m_appearanceBaseValue, m_baseValue)
        : m_seriesHeight;
    m_appearanceBaseY = qMin(m_seriesHeight, qMax(0.0, m_appearanceBaseY));
    m_dataScaleBaseY = qQNaN();
    if (m_dataScaling && !qobject_cast<QBandModelMapper*>(m_mapper)) {
        if (m_isArea || m_isHistogram) {
            m_dataScaleBaseY = m_appearanceBaseY;
        } else {
            int scaleIndex = m_dataResizeMin > 0 ? m_dataResizeMin - 1 : m_dataResizeMin;
            qreal scaleValue = m_mapper->value(scaleIndex);
            m_dataScaleBaseY = m_vap->valueToCoordinate(scaleValue, m_baseValue);
        }
    }
}

QT_END_NAMESPACE
