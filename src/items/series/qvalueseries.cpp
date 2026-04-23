// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qvalueseries_p.h"
#include <datamodel/modelmappers.h>
#include <datamodel/qsimpletablemodel.h>

QT_BEGIN_NAMESPACE

/*!
    \class QValueSeries
    \inheaderfile items/series/qvalueseries.h
    \inmodule QtTimeSeriesCharts
    \brief Renders series with value data.

    Renders series with value data.
*/

/*!
    \qmltype ValueSeries
    \nativetype QValueSeries
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractSeries
    \brief Renders series with value data.

    Renders series with value data.
*/

/*!
    \property QValueSeries::modelMapper
    \brief Value model mapper for the series.

    Specifies the value model mapper for the series.

    \sa QValueModelMapper
*/
/*!
    \qmlproperty ValueModelMapper ValueSeries::modelMapper
    Value model mapper for the series.

    Specifies the value model mapper for the series.

    \sa ValueModelMapper
*/

QValueSeries::QValueSeries(QQuickItem* parent)
    : QAbstractSeries(*new QValueSeriesPrivate(this), parent)
{
    auto modelMapper = new QValueModelMapper(this);
    modelMapper->setSeries(this);
    modelMapper->setModel(new QSimpleTableModel({"dateTime", "value"}, this));
    modelMapper->setOrientation(Qt::Vertical);
    modelMapper->setDateTimeIndex(0);
    modelMapper->setValueIndex(1);

    Q_D(QValueSeries);
    d->modelMapper = modelMapper;
    connectModelMapper();
}

QValueModelMapper* QValueSeries::valueModelMapper()
{
    Q_D(QValueSeries);
    return dynamic_cast<QValueModelMapper*>(d->modelMapper);
}

QValueSeriesPrivate::QValueSeriesPrivate(QValueSeries* q)
    : QAbstractSeriesPrivate(q)
{
}

QT_END_NAMESPACE
