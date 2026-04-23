// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qbandseries_p.h"
#include <datamodel/modelmappers.h>
#include <datamodel/qsimpletablemodel.h>

QT_BEGIN_NAMESPACE


/*!
    \class QBandSeries
    \inheaderfile items/series/qbandseries.h
    \inmodule QtTimeSeriesCharts
    \brief Renders series with band data.

    Renders series with band data.
*/

/*!
    \qmltype BandSeries
    \nativetype QBandSeries
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractSeries
    \brief Renders series with band data.

    Renders series with band data.
*/

/*!
    \property QBandSeries::modelMapper
    \brief Band model mapper for the series.

    Specifies the band model mapper for the series.

    \sa QBandModelMapper
*/
/*!
    \qmlproperty BandModelMapper BandSeries::modelMapper
    Band model mapper for the series.

    Specifies the band model mapper for the series.

    \sa BandModelMapper
*/

QBandSeries::QBandSeries(QQuickItem* parent)
    : QAbstractSeries(*new QBandSeriesPrivate(this), parent)
{
    auto modelMapper = new QBandModelMapper(this);
    modelMapper->setSeries(this);
    modelMapper->setModel(new QSimpleTableModel(
        {"dateTime", "upper", "lower"},
        this
    ));
    modelMapper->setOrientation(Qt::Vertical);
    modelMapper->setDateTimeIndex(0);
    modelMapper->setUpperIndex(1);
    modelMapper->setLowerIndex(2);

    Q_D(QBandSeries);
    d->modelMapper = modelMapper;
    connectModelMapper();

    d->representation = Area;
}

QBandModelMapper* QBandSeries::bandModelMapper()
{
    Q_D(QBandSeries);
    return dynamic_cast<QBandModelMapper*>(d->modelMapper);
}

QBandSeriesPrivate::QBandSeriesPrivate(QBandSeries* q)
    : QAbstractSeriesPrivate(q)
{
}

std::array<qreal, 2> QBandSeriesPrivate::dataPointMinMaxValues(int index) const
{
    auto mapper = dynamic_cast<QBandModelMapper*>(modelMapper);
    return { mapper->lower(index), mapper->upper(index) };
}

QT_END_NAMESPACE
