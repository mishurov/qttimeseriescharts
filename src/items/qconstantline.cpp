// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qconstantline_p.h"
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QConstantLine
    \inheaderfile items/qconstantline.h
    \inmodule QtTimeSeriesCharts
    \brief Renders a vertical or horizontal line.

    The class renders a vertical or horizontal line with customisable
    color and stroke configuration.
*/

/*!
    \qmltype ConstantLine
    \nativetype QConstantLine
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractRenderable
    \brief Renders a vertical or horizontal line.

    The type renders a vertical or horizontal line with customisable
    color and stroke configuration.
*/

/*!
    \property QConstantLine::orientation
    \brief Orientation of the line.

    Specifies the orientation of the line, mainly used for informational
    purposes by other QML types
    By default, the value is unset.

    \sa Qt::Orientation
*/
/*!
    \qmlproperty Qt::Orientations ConstantLine::orientation
    Orientation of the line.

    Specifies the orientation of the line, mainy used for informational
    purposes by other types

    The orientation can be one of:
    \value Qt.Horizontal Horizontal line
    \value Qt.Vertical Vertical line

    By default, the value is unset.
    \sa Qt::Orientation
*/

/*!
    \property QConstantLine::color
    \brief Color of the line.
    By default, the value is unset and color is transparent.
*/
/*!
    \qmlproperty color ConstantLine::color
    Color of the line.

    By default, the value is unset and color is transparent.
*/

/*!
    \property QConstantLine::dashPattern
    \brief Dash pattern of the line.

    The pattern must be specified as an even number of positive entries
    where the entries 1, 3, 5... are the dashes and 2, 4, 6... are the spaces. 
    By default, the value is unset and the stroke is solid.
    \sa QPen::setDashPattern()
*/
/*!
    \qmlproperty list ConstantLine::dashPattern
    Dash pattern of the line.

    The pattern must be specified as an even number of positive entries
    where the entries 1, 3, 5... are the dashes and 2, 4, 6... are the spaces. 
    By default, the value is unset and the stroke is solid.
    \sa QPen::setDashPattern()
*/

/*!
    \property QConstantLine::capStyle
    \brief Cap style of the line.

    Specifies cap style the line.
    Default value \l {Qt::PenCapStyle} {Qt::FlatCap}.

    \sa Qt::PenCapStyle
*/
/*!
    \qmlproperty Qt::PenCapStyle ConstantLine::capStyle
    Cap style of the line.

    Specifies cap style the line.

    The cap style can be one of:
    \value Qt.FlatCap The default
    \value Qt.SquareCap
    \value Qt.RoundCap

    \sa Qt::PenCapStyle
*/

/*!
    \qmlsignal ChartsAnimation::orientationChanged()
    This signal is emitted when orientation changes.
*/

/*!
    \qmlsignal ChartsAnimation::colorChanged()
    This signal is emitted when color changes.
*/

/*!
    \qmlsignal ChartsAnimation::dashPatternChanged()
    This signal is emitted when dash pattern changes.
*/

/*!
    \qmlsignal ChartsAnimation::capStyleChanged()
    This signal is emitted when cap style changes.
*/

QConstantLine::QConstantLine(QQuickItem* parent)
    : QAbstractRenderable(*new QConstantLinePrivate(this), parent)
{
}

void QConstantLine::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    Q_D(QConstantLine);
    d->constantLineRenderer.markDirty(QSGNode::DirtyGeometry);
    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
}


Qt::Orientations QConstantLine::orientation() const
{
    Q_D(const QConstantLine);
    return d->orientation;
}

void QConstantLine::setOrientation(Qt::Orientations value)
{
    Q_D(QConstantLine);
    d->orientation = value;
    d->constantLineRenderer.markDirty(QSGNode::DirtyGeometry);
    update();
    emit orientationChanged();
}

QColor QConstantLine::color() const
{
    Q_D(const QConstantLine);
    return d->color;
}

void QConstantLine::setColor(const QColor& value)
{
    Q_D(QConstantLine);
    d->color = value;
    d->constantLineRenderer.markDirty(QSGNode::DirtyMaterial);
    update();
    emit colorChanged();
}

QList<qreal> QConstantLine::dashPattern() const
{
    Q_D(const QConstantLine);
    return d->dashPattern;
}

void QConstantLine::setDashPattern(const QList<qreal>& value)
{
    if (!value.empty() && value.size() % 2 != 0) {
        qmlWarning(this) << "The number of entries of the pattern should be even"
            << ", the last entry will be ignored.";
    }
    Q_D(QConstantLine);
    d->dashPattern = value;
    d->constantLineRenderer.markDirty(QSGNode::DirtyGeometry);
    update();
    emit dashPatternChanged();
}


Qt::PenCapStyle QConstantLine::capStyle() const
{
    Q_D(const QConstantLine);
    return d->capStyle;
}

void QConstantLine::setCapStyle(Qt::PenCapStyle value)
{
    Q_D(QConstantLine);
    d->capStyle = value;
    d->constantLineRenderer.markDirty(QSGNode::DirtyGeometry);
    update();
    emit capStyleChanged();
}

QConstantLinePrivate::QConstantLinePrivate(QConstantLine* q)
    : QAbstractRenderablePrivate(q)
    , capStyle(Qt::FlatCap)
{
}

QAbstractRenderer* QConstantLinePrivate::renderer()
{
    return &constantLineRenderer;
}


QT_END_NAMESPACE
