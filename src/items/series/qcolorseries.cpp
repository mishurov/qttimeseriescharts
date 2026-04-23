// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qcolorseries_p.h"
#include <datamodel/modelmappers.h>
#include <datamodel/qsimpletablemodel.h>

QT_BEGIN_NAMESPACE

/*!
    \class QColorSeries
    \inheaderfile items/series/qcolorseries.h
    \inmodule QtTimeSeriesCharts
    \brief Renders series with color data.

    Renders series with color data.
*/

/*!
    \qmltype ColorSeries
    \nativetype QColorSeries
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractSeries
    \brief Renders series with color data.

    Renders series with color data.
*/

/*!
    \property QColorSeries::modelMapper
    \brief Color model mapper for the series.

    Specifies the color model mapper for the series.

    \sa QColorModelMapper
*/
/*!
    \qmlproperty ColorModelMapper ColorSeries::modelMapper
    Color model mapper for the series.

    Specifies the color model mapper for the series.

    \sa ColorModelMapper
*/

QColorSeries::QColorSeries(QQuickItem* parent)
    : QAbstractSeries(*new QColorSeriesPrivate(this), parent)
{
    auto modelMapper = new QColorModelMapper(this);
    modelMapper->setSeries(this);
    modelMapper->setModel(new QSimpleTableModel(
        {"dateTime", "value", "color"},
        this
    ));
    modelMapper->setOrientation(Qt::Vertical);
    modelMapper->setDateTimeIndex(0);
    modelMapper->setValueIndex(1);
    modelMapper->setColorIndex(2);

    Q_D(QColorSeries);
    d->modelMapper = modelMapper;
    connectModelMapper();

    setRepresentation(Histogram);
}

QColorModelMapper* QColorSeries::colorModelMapper()
{
    Q_D(QColorSeries);
    return dynamic_cast<QColorModelMapper*>(d->modelMapper);
}


QColorSeriesPrivate::QColorSeriesPrivate(QColorSeries* q)
    : QAbstractSeriesPrivate(q)
{
}

QT_END_NAMESPACE
