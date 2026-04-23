// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qohlcseries_p.h"
#include <datamodel/modelmappers.h>
#include <datamodel/qsimpletablemodel.h>

QT_BEGIN_NAMESPACE

/*!
    \class QOhlcSeries
    \inheaderfile items/series/qohlcseries.h
    \inmodule QtTimeSeriesCharts
    \brief Renders series with OHLC data.

    Renders series with OHLC data.
*/

/*!
    \qmltype OhlcSeries
    \nativetype QOhlcSeries
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractSeries
    \brief Renders series with OHLC data.

    Renders series with OHLC data.
*/

/*!
    \property QOhlcSeries::candlestickAppearance
    \brief Configures candlestick appearance of the series.

    Specifies the configuration the series rendered as candlesticks.

    \sa QCandlestickAppearance
*/
/*!
    \qmlproperty CandlestickAppearance OhlcSeries::candlestickAppearance
    Configures candlestick appearance of the series.

    Specifies the configuration the series rendered as candlesticks.

    \sa CandlestickAppearance
*/

/*!
    \property QOhlcSeries::modelMapper
    \brief OHLC model mapper for the series.

    Specifies the OHLC model mapper for the series.

    \sa QOhlcModelMapper
*/
/*!
    \qmlproperty OhlcModelMapper OhlcSeries::modelMapper
    OHLC model mapper for the series.

    Specifies the OHLC model mapper for the series.

    \sa OhlcModelMapper
*/

/*!
    \qmlsignal OhlcSeries::candlestickAppearanceChanged()
    This signal is emitted when candlestick appearance changes.
*/


QOhlcSeries::QOhlcSeries(QQuickItem* parent)
    : QAbstractSeries(*new QOhlcSeriesPrivate(this), parent)
{
    Q_D(QOhlcSeries);
    d->candlestickAppearance.setSeries(this);
    d->candlestickRenderer.setRenderable(this);

    auto modelMapper = new QOhlcModelMapper(this);
    modelMapper->setSeries(this);
    modelMapper->setModel(new QSimpleTableModel(
        {"dateTime", "open", "high", "low", "close"},
        this
    ));
    modelMapper->setOrientation(Qt::Vertical);
    modelMapper->setDateTimeIndex(0);
    modelMapper->setOpenIndex(1);
    modelMapper->setHighIndex(2);
    modelMapper->setLowIndex(3);
    modelMapper->setCloseIndex(4);

    d->modelMapper = modelMapper;
    connectModelMapper();

    d->representation = Candlesticks;
    emit candlestickAppearanceChanged();
}

QCandlestickAppearance* QOhlcSeries::candlestickAppearance()
{
    Q_D(QOhlcSeries);
    return &(d->candlestickAppearance);
}

QOhlcModelMapper* QOhlcSeries::ohlcModelMapper()
{
    Q_D(QOhlcSeries);
    return dynamic_cast<QOhlcModelMapper*>(d->modelMapper);
}

void QOhlcSeries::markRenderersDirty()
{
    Q_D(QOhlcSeries);
    // TODO potentially can cause seg faults on destruction
    d->candlestickRenderer.markBodiesDirty(QSGNode::DirtyGeometry);
    d->candlestickRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    d->candlestickRenderer.markWicksDirty(QSGNode::DirtyGeometry);
    QAbstractSeries::markRenderersDirty();
}

QOhlcSeriesPrivate::QOhlcSeriesPrivate(QOhlcSeries* q)
    : QAbstractSeriesPrivate(q)
{
}

QAbstractRenderer* QOhlcSeriesPrivate::renderer()
{
    if (representation == QAbstractSeries::Candlesticks)
        return &candlestickRenderer;
    else
        return QAbstractSeriesPrivate::renderer();
}

std::array<qreal, 2> QOhlcSeriesPrivate::dataPointMinMaxValues(int index) const
{
    auto mapper = dynamic_cast<QOhlcModelMapper*>(modelMapper);
    return { mapper->low(index), mapper->high(index) };
}

QT_END_NAMESPACE
