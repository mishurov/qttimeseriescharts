// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qstrokeconfiguration.h"

QT_BEGIN_NAMESPACE

/*!
    \class QStrokeConfiguration
    \inheaderfile items/qstrokeconfiguration.h
    \inmodule QtTimeSeriesCharts
    \brief Configures stroke properties.

    The class renders a vertical or horizontal line with customisable
    color and stroke configuration.
    The class configures stroke properties for some renderable QML items. It is used as a property.
*/

/*!
    \qmltype StrokeConfiguration
    \nativetype QStrokeConfiguration
    \inqmlmodule QtTimeSeriesCharts
    \brief Configures stroke properties.

    The type configures stroke properties for some renderable items. It can't be instantiated directly and is used as a property.
*/

/*!
    \property QStrokeConfiguration::color
    \brief Color of the stroke.
    By default, the value is unset and color is transparent.
*/
/*!
    \qmlproperty color StrokeConfiguration::color
    Color of the stroke.

    By default, the value is unset and color is transparent.
*/

/*!
    \property QStrokeConfiguration::width
    \brief Width of the stroke.
    By default, the value is 2.0.
*/
/*!
    \qmlproperty real StrokeConfiguration::width
    Width of the stroke.

    By default, the value is 2.0.
*/

/*!
    \property QStrokeConfiguration::miterLimit
    \brief Miter limit of the stroke.

    The miter limit is only relevant when the join style is set
    to \l {Qt::PenJoinStyle} {Qt::MiterJoin}.

    \sa Qt::PenJoinStyle
*/
/*!
    \qmlproperty real StrokeConfiguration::miterLimit
    Miter limit of the stroke.

    The miter limit is only relevant when the join style is set
    to \l {Qt::PenJoinStyle} {Qt.MiterJoin}.

    \sa Qt::PenJoinStyle
*/

/*!
    \property QStrokeConfiguration::capStyle
    \brief Cap style of the stroke.

    Specifies cap style the stroke.
    Default value \l {Qt::PenCapStyle} {Qt::FlatCap}.

    \sa Qt::PenCapStyle
*/
/*!
    \qmlproperty Qt::PenCapStyle StrokeConfiguration::capStyle
    Cap style of the stroke.

    Specifies cap style the stroke.

    The cap style can be one of:
    \value Qt.FlatCap The default
    \value Qt.SquareCap
    \value Qt.RoundCap

    \sa Qt::PenCapStyle
*/

/*!
    \property QStrokeConfiguration::joinStyle
    \brief Join style of the stroke.

    Specifies join style the stroke.
    Default value \l {Qt::PenJoinStyle} {Qt::BevelJoin}.

    \sa Qt::PenJoinStyle
*/
/*!
    \qmlproperty Qt::PenCapStyle StrokeConfiguration::joinStyle
    Join style of the stroke.

    Specifies join style the stroke.

    The join style can be one of:
    \value Qt.MiterJoin
    \value Qt.BevelJoin The default
    \value Qt.RoundJoin

    \sa Qt::PenJoinStyle
*/

/*!
    \property QStrokeConfiguration::dashPattern
    \brief Dash pattern of the stroke.

    The pattern must be specified as an even number of positive entries
    where the entries 1, 3, 5... are the dashes and 2, 4, 6... are the spaces. 
    By default, the value is unset and the stroke is solid.
    \sa QPen::setDashPattern()
*/
/*!
    \qmlproperty list StrokeConfiguration::dashPattern
    Dash pattern of the stroke.

    The pattern must be specified as an even number of positive entries
    where the entries 1, 3, 5... are the dashes and 2, 4, 6... are the spaces. 
    By default, the value is unset and the stroke is solid.
    \sa QPen::setDashPattern()
*/

/*!
    \qmlsignal StrokeConfiguration::colorChanged()
    This signal is emitted when color changes.
*/

/*!
    \qmlsignal StrokeConfiguration::widthChanged()
    This signal is emitted when width changes.
*/

/*!
    \qmlsignal StrokeConfiguration::miterLimitChanged()
    This signal is emitted when miter limit changes.
*/

/*!
    \qmlsignal StrokeConfiguration::capStyleChanged()
    This signal is emitted when cap style changes.
*/

/*!
    \qmlsignal StrokeConfiguration::joinStyleChanged()
    This signal is emitted when join style changes.
*/

/*!
    \qmlsignal StrokeConfiguration::dashPatternChanged()
    This signal is emitted when dash pattern changes.
*/

QStrokeConfiguration::QStrokeConfiguration(QObject *parent)
    : QObject(parent)
    , m_pen(QBrush(), 2, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin)
{
}

QColor QStrokeConfiguration::color() const
{
    return m_pen.color();
}

void QStrokeConfiguration::setColor(const QColor& value)
{
    m_pen.setColor(value);
    emit colorChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyMaterial);
}

qreal QStrokeConfiguration::width() const
{
    return m_pen.widthF();
}

void QStrokeConfiguration::setWidth(qreal value)
{
    m_pen.setWidthF(value);
    emit widthChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyGeometry);
}

qreal QStrokeConfiguration::miterLimit() const
{
    return m_pen.miterLimit();
}

void QStrokeConfiguration::setMiterLimit(qreal value)
{
    m_pen.setMiterLimit(value);
    emit miterLimitChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyGeometry);
}

Qt::PenCapStyle QStrokeConfiguration::capStyle() const
{
    return m_pen.capStyle();
}

void QStrokeConfiguration::setCapStyle(Qt::PenCapStyle value)
{
    m_pen.setCapStyle(value);
    emit capStyleChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyGeometry);
}

Qt::PenJoinStyle QStrokeConfiguration::joinStyle() const
{
    return m_pen.joinStyle();
}

void QStrokeConfiguration::setJoinStyle(Qt::PenJoinStyle value)
{
    m_pen.setJoinStyle(value);
    emit joinStyleChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyGeometry);
}

QList<qreal> QStrokeConfiguration::dashPattern()
{
    return m_pen.dashPattern();
}

void QStrokeConfiguration::setDashPattern(const QList<qreal> &value)
{
    m_pen.setDashPattern(value);
    m_pen.setStyle(value.empty() ? Qt::SolidLine : Qt::CustomDashLine);
    emit dashPatternChanged();
    emit strokeConfigurationDirty(QSGNode::DirtyGeometry);
}

QPen QStrokeConfiguration::pen() const
{
    return m_pen;
}

QT_END_NAMESPACE
