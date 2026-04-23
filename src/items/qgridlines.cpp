// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qgridlines_p.h"
#include <items/axes/qvalueaxis.h>
#include <items/axes/qtimeaxis.h>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QGridLines
    \inheaderfile items/qconstantline.h
    \inmodule QtTimeSeriesCharts
    \brief Renders grid lines for connected axes.

    The class renders grid lines for the ticks of the connected axes
    with customisable color and width.
*/

/*!
    \qmltype GridLines
    \nativetype QGridLines
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractRenderable
    \brief Renders grid lines for connected axes.

    The class renders grid lines for connected axes with customisable
    color and width.
*/

/*!
    \property QGridLines::axes
    \brief Axes for whom grid lines should be rendered.

    Specifies the axes for whose ticks grid lines should be rendered
*/
/*!
    \qmlproperty list GridLines::axes
    Axes for whom grid lines should be rendered.

    Specifies the axes for whose ticks grid lines should be rendered
*/

/*!
    \property QGridLines::horizontalLinesColor
    \brief Color of the horizontal lines.

    Specifies the color of the horizontal lines. If axis defines its own
    color for grid lines, this value will be overriden.
    By default, the value is \c #78787878 .
*/
/*!
    \qmlproperty color GridLines::horizontalLinesColor
    Color of the horizontal lines.

    Specifies the color of the horizontal lines. If axis defines its own
    color for grid lines, this value will be overriden.
    By default, the value is \c #78787878 .
*/

/*!
    \property QGridLines::verticalLinesColor
    \brief Color of the vertical lines.

    Specifies the color of the vertical lines. If axis defines its own
    color for grid lines, this value will be overriden.
    By default, the value is \c #78787878 .
*/
/*!
    \qmlproperty color GridLines::verticalLinesColor
    Color of the vertical lines.

    Specifies the color of the vertical lines. If axis defines its own
    color for grid lines, this value will be overriden.
    By default, the value is \c #78787878 .
*/

/*!
    \property QGridLines::horizontalLinesWidth
    \brief Width of the horizontal lines.

    Specifies the width of the horizontal lines. If axis defines its own
    width for grid lines, this value will be overriden.
    By default, the value is 1.0.
*/
/*!
    \qmlproperty real GridLines::horizontalLinesWidth
    Width of the horizontal lines.

    Specifies the width of the horizontal lines. If axis defines its own
    width for grid lines, this value will be overriden.
    By default, the value is 1.0.
*/

/*!
    \property QGridLines::verticalLinesWidth
    \brief Width of the vertical lines.

    Specifies the width of the vertical lines. If axis defines its own
    width for grid lines, this value will be overriden.
    By default, the value is 1.0.
*/
/*!
    \qmlproperty real GridLines::verticalLinesWidth
    Width of the vertical lines.

    Specifies the width of the vertical lines. If axis defines its own
    width for grid lines, this value will be overriden.
    By default, the value is 1.0.
*/

/*!
    \qmlsignal ChartsAnimation::axesChanged()
    This signal is emitted when connected axes change.
*/

/*!
    \qmlsignal ChartsAnimation::horizontalLinesColorChanged()
    This signal is emitted when the color of the horizontal lines changes.
*/

/*!
    \qmlsignal ChartsAnimation::verticalLinesColorChanged()
    This signal is emitted when the color of the vertical lines changes.
*/

/*!
    \qmlsignal ChartsAnimation::horizontalLinesWidthChanged()
    This signal is emitted when the width of the horizontal lines changes.
*/

/*!
    \qmlsignal ChartsAnimation::verticalLinesWidthChanged()
    This signal is emitted when the width of the vertical lines changes.
*/

QGridLines::QGridLines(QQuickItem* parent)
    : QAbstractRenderable(*new QGridLinesPrivate(this), parent)
{
}

void QGridLines::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    Q_D(QGridLines);
    if (newGeometry.isValid()) {
        auto& renderer = d->gridLinesRenderer;
        bool isWidthChanged = newGeometry.width() != oldGeometry.width();
        for (QAbstractAxis *axis : d->axes) {
            if (isWidthChanged) {
                if (auto valueAxis = qobject_cast<QValueAxis*>(axis))
                    renderer.markAxisGridLinesDirty(
                        valueAxis,
                        QSGNode::DirtyGeometry
                    );
            } else {
                if (auto timeAxis = qobject_cast<QTimeAxis*>(axis))
                    renderer.markAxisGridLinesDirty(
                        timeAxis,
                        QSGNode::DirtyGeometry
                    );
            }
        }
    }
    QAbstractRenderable::geometryChange(newGeometry, oldGeometry);
}

const QList<QAbstractAxis *>& QGridLines::axes() const
{
    Q_D(const QGridLines);
    return d->axes;
}

void QGridLines::setAxes(QList<QAbstractAxis *>& axes)
{
    Q_D(QGridLines);
    for (QAbstractAxis *axis : d->axes)
        removeAxis(axis);
    for (QAbstractAxis *axis : axes)
        addAxis(axis);
}

/*!
    \qmlmethod void GridLines::addAxis(AbstractAxis axis)
    Adds \a axis to the list of connected axes.
*/
/*!
    Adds \a axis to the list of connected axes.
*/
void QGridLines::addAxis(QAbstractAxis *axis)
{
    Q_D(QGridLines);

    if (!axis || d->axes.contains(axis))
        return;
    d->axes.append(axis);
    auto& renderer = d->gridLinesRenderer;

    connect(
        axis, &QAbstractAxis::gridLinesColorChanged,
        this, &QGridLines::updateDirtyMaterial
    );

    connect(
        axis, &QAbstractAxis::gridLinesWidthChanged,
        this, &QGridLines::updateDirtyGeometry
    );

    connect(
        axis, &QTimeAxis::visibleLogicalRangeChanged,
        this, &QGridLines::updateDirtyGeometry
    );

    renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial);
    renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry);
    emit axesChanged();
    update();
}

/*!
    \qmlmethod void GridLines::removeAxis(AbstractAxis axis)
    Removes \a axis from the list of connected axes if it exists in the list.
*/
/*!
    Removes \a axis from the list of connected axes if it exists in the list.
*/
void QGridLines::removeAxis(QAbstractAxis *axis)
{
    Q_D(QGridLines);
    if (!axis || !d->axes.contains(axis))
        return;
    d->axes.removeOne(axis);
    disconnect(axis, nullptr, this, nullptr);
    emit axesChanged();
    update();
}

const QColor& QGridLines::horizontalLinesColor() const
{
    Q_D(const QGridLines);
    return d->horizontalLinesColor;
}

void QGridLines::setHorizontalLinesColor(const QColor& color)
{
    Q_D(QGridLines);
    d->horizontalLinesColor = color;
    auto& renderer = d->gridLinesRenderer;
    for (auto axis : d->axes) {
        if (qobject_cast<QValueAxis*>(axis))
            renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial);
    }
    emit horizontalLinesColorChanged();
    update();
}

const QColor& QGridLines::verticalLinesColor() const
{
    Q_D(const QGridLines);
    return d->verticalLinesColor;
}

void QGridLines::setVerticalLinesColor(const QColor& color)
{
    Q_D(QGridLines);
    d->verticalLinesColor = color;
    auto& renderer = d->gridLinesRenderer;
    for (auto axis : d->axes) {
        if (qobject_cast<QTimeAxis*>(axis))
            renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial);
    }
    emit verticalLinesColorChanged();
    update();
}

qreal QGridLines::horizontalLinesWidth() const
{
    Q_D(const QGridLines);
    return d->horizontalLinesWidth;
}

void QGridLines::setHorizontalLinesWidth(qreal width)
{
    Q_D(QGridLines);
    d->horizontalLinesWidth = width;
    auto& renderer = d->gridLinesRenderer;
    for (auto axis : d->axes) {
        if (qobject_cast<QValueAxis*>(axis))
            renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry);
    }
    emit horizontalLinesWidthChanged();
    update();
}

qreal QGridLines::verticalLinesWidth() const
{
    Q_D(const QGridLines);
    return d->verticalLinesWidth;
}

void QGridLines::setVerticalLinesWidth(qreal width)
{
    Q_D(QGridLines);
    d->verticalLinesWidth = width;
    auto& renderer = d->gridLinesRenderer;
    for (auto axis : d->axes) {
        if (qobject_cast<QTimeAxis*>(axis))
            renderer.markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry);
    }
    update();
}

void QGridLines::updateDirtyGeometry()
{
    auto axis = qobject_cast<QAbstractAxis*>(sender());
    if (!axis)
        return;
    Q_D(QGridLines);
    d->gridLinesRenderer.markAxisGridLinesDirty(axis, QSGNode::DirtyGeometry);
    emit verticalLinesWidthChanged();
    update();
}

void QGridLines::updateDirtyMaterial()
{
    auto axis = qobject_cast<QAbstractAxis*>(sender());
    if (!axis)
        return;
    Q_D(QGridLines);
    d->gridLinesRenderer.markAxisGridLinesDirty(axis, QSGNode::DirtyMaterial);
    update();
}

QGridLinesPrivate::QGridLinesPrivate(QGridLines* q)
    : QAbstractRenderablePrivate(q)
    , horizontalLinesColor("#78787878")
    , verticalLinesColor("#78787878")
    , horizontalLinesWidth(1)
    , verticalLinesWidth(1)
{
}

QAbstractRenderer* QGridLinesPrivate::renderer()
{
    return &gridLinesRenderer;
}

QT_END_NAMESPACE
