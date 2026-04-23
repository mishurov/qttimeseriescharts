// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qngons_p.h"
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QNGons
    \inheaderfile items/qngons.h
    \inmodule QtTimeSeriesCharts
    \brief Renders closed polygons with n sides.

    The class renders one or more closed plolygons with n sides of equal size such as triangles, squares, hexagons, etc. Colours, corner radius and other preoperties can be configured.
*/

/*!
    \qmltype NGons
    \nativetype QNGons
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractRenderable
    \brief Renders closed polygons with n sides.

    The type renders one or more closed plolygons with n sides of equal size such as triangles, squares, hexagons, etc. Colours, corner radius and other preoperties can be configured.
*/

/*!
    \property QNGons::strokeConfiguration
    \brief Configures the stroke of n-gons.

    Specifies the stroke configuration of the n-gons

    \sa QStrokeConfiguration
*/
/*!
    \qmlproperty StrokeConfiguration NGons::strokeConfiguration
    Configures the stroke of n-gons.

    Specifies the stroke configuration of the n-gons

    \sa StrokeConfiguration
*/

/*!
    \property QNGons::sideCount
    \brief The number n of n-gon sides.

    Specifies the number of side, 3 would render trinagles,
    4 would render squares, etc. This property is set for
    all n-gons rendered by the QML item.

    The default value is 4.
*/
/*!
    \qmlproperty int NGons::sideCount
    The number n of n-gon sides.

    Specifies the number of side, 3 would render trinagles,
    4 would render squares, etc. This property is set for
    all n-gons rendered by this item.

    The default value is 4.
*/

/*!
    \property QNGons::cornerRadius
    \brief The corner radius of the n-gons.

    Specifies the corner radius of n-gons, this property is set for
    all n-gons rendered by the QML item.

    The default value is 0.0.
*/
/*!
    \qmlproperty real NGons::cornerRadius
    The corner radius of the n-gons.

    Specifies the corner radius of n-gons, this property is set for
    all n-gons rendered by this item.

    The default value is 0.0.
*/

/*!
    \property QNGons::coordinates
    \brief The list of coordinates of the n-gons.

    Specifies the central coordinates of the n-gons to be rendered,
    the number of points in list defines the number of n-gons.
*/
/*!
    \qmlproperty list NGons::coordinates
    The list of coordinates of the n-gons..

    Specifies the central coordinates of the n-gons to be rendered,
    the number of points in list defines the number of n-gons.
*/

/*!
    \property QNGons::radiuses
    \brief The list of radiuses of the n-gons.

    Specifies the radiuses of the n-gons to be rendered.
    If the number of radiues smaller than the number of coordinates,
    the n-gons will use the last radius in the list.
    In order to draw all n-gons with the same radius it is enough
    to pass a list with one element.

    The default value is  \tt\{10.0\} .
*/
/*!
    \qmlproperty list NGons::radiuses
    The list of radiuses of the n-gons..

    Specifies the radiuses of the n-gons to be rendered.
    If the number of radiues smaller than the number of coordinates,
    the n-gons will use the last radius in the list.
    In order to draw all n-gons with the same radius it is enough
    to pass a list with one element.

    The default value is \c [10.0] .
*/

/*!
    \property QNGons::fillColors
    \brief The list of colors of the n-gons.

    Specifies the colors of the n-gons to be rendered.
    If the number of colors smaller than the number of coordinates,
    the n-gons will use the last colors in the list.
    In order to draw all n-gons with the same color it is enough
    to pass a list with one element.

    The default value is \tt\{"green"\} .
*/
/*!
    \qmlproperty list NGons::fillColors
    The list of colors of the n-gons..

    Specifies the colors of the n-gons to be rendered.
    If the number of colors than the number of coordinates,
    the n-gons will use the last colors in the list.
    In order to draw all n-gons with the same color it is enough
    to pass a list with one element.

    The default value is \c ["green"] .
*/

/*!
    \property QNGons::strokeColor
    \brief The stroke color of the n-gons.

    Specifies the stroke color of the n-gons.
    It updates the stroke configuration of the QML item.
    This property is set for all n-gons rendered by the QML item.

    The default value is \c "yellow" .

    \sa QStrokeConfiguration
*/
/*!
    \qmlproperty color NGons::strokeColor
    The strokeColor of the n-gons..

    Specifies the stroke color of the n-gons.
    It updates the stroke configuration of the item.
    This property is set for all n-gons rendered by the item.

    The default value is \c "yellow" .

    \sa StrokeConfiguration
*/

/*!
    \property QNGons::strokeWidth
    \brief The stroke width of the n-gons.

    Specifies the stroke width of the n-gons.
    It updates the stroke configuration of the QML item.
    This property is set for all n-gons rendered by the QML item.

    The default value is 0.0.

    \sa QStrokeConfiguration
*/
/*!
    \qmlproperty real NGons::strokeWidth
    The strokeColor of the n-gons..

    Specifies the stroke width of the n-gons.
    It updates the stroke configuration of the item.
    This property is set for all n-gons rendered by the item.

    The default value is 0.0.

    \sa StrokeConfiguration
*/

/*!
    \qmlsignal ChartsAnimation::sideCountChanged()
    This signal is emitted when the number of sides changes.
*/

/*!
    \qmlsignal ChartsAnimation::cornerRadiusChanged()
    This signal is emitted when the radous of corners changes.
*/

/*!
    \qmlsignal ChartsAnimation::coordinatesChanged()
    This signal is emitted when the coordinates change.
*/

/*!
    \qmlsignal ChartsAnimation::radiusesChanged()
    This signal is emitted when the radiuses change.
*/

/*!
    \qmlsignal ChartsAnimation::fillColorsChanged()
    This signal is emitted when the colors change.
*/

/*!
    \qmlsignal ChartsAnimation::strokeColorChanged()
    This signal is emitted when the stroke color changes.
*/

/*!
    \qmlsignal ChartsAnimation::strokeWidthChanged()
    This signal is emitted when the stroke width changes.
*/


QNGons::QNGons(QQuickItem *parent)
    : QAbstractRenderable(*new QNGonsPrivate(this), parent)
{
    setRadiuses({10.0});
    setClip(true);

    connect(
        strokeConfiguration(), &QStrokeConfiguration::strokeConfigurationDirty,
        this, &QNGons::onStrokeConfigurationDirty
    );
}

void QNGons::onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit) {
    Q_D(QNGons);
    d->nGonsRenderer.markStrokeDirty(bit);
    update();
}

QStrokeConfiguration* QNGons::strokeConfiguration()
{
    Q_D(QNGons);
    return &(d->strokeConfiguration);
}

int QNGons::sideCount() const
{
    Q_D(const QNGons);
    return d->sideCount;
}

void QNGons::setSideCount(int value)
{
    if (value < 3) {
        qmlWarning(this) << "n-gon should have at least 3 sides, setting value to 3";
        value = 3;
    }
    Q_D(QNGons);
    d->sideCount = value;
    d->nGonsRenderer.markShapeDirty(QSGNode::DirtyGeometry);
    emit sideCountChanged();
    update();
}

qreal QNGons::cornerRadius() const
{
    Q_D(const QNGons);
    return d->cornerRadius;
}

void QNGons::setCornerRadius(qreal value)
{
    Q_D(QNGons);
    d->cornerRadius = qAbs(value);
    d->nGonsRenderer.markShapeDirty(QSGNode::DirtyGeometry);
    emit cornerRadiusChanged();
    update();
}

QList<QPointF> QNGons::coordinates() const
{
    Q_D(const QNGons);
    return d->coordinates;
}

void QNGons::setCoordinates(const QList<QPointF>& value)
{
    Q_D(QNGons);
    d->coordinates = value;
    updateImplicitSize();
    d->nGonsRenderer.markShapeDirty(QSGNode::DirtyGeometry);
    emit coordinatesChanged();
    update();
}

QList<qreal> QNGons::radiuses() const
{
    Q_D(const QNGons);
    return d->radiuses;
}

void QNGons::setRadiuses(const QList<qreal>& value)
{
    Q_D(QNGons);
    d->radiuses = value;
    updateImplicitSize();
    d->nGonsRenderer.markShapeDirty(QSGNode::DirtyGeometry);
    emit radiusesChanged();
    update();
}

QList<QColor> QNGons::fillColors() const
{
    Q_D(const QNGons);
    return d->fillColors;
}

void QNGons::setFillColors(const QList<QColor>& value)
{
    Q_D(QNGons);
    d->fillColors = value;
    d->nGonsRenderer.markShapeDirty(QSGNode::DirtyMaterial);
    emit fillColorsChanged();
    update();
}

QColor QNGons::strokeColor() const
{
    Q_D(const QNGons);
    return d->strokeConfiguration.color();
}

void QNGons::setStrokeColor(const QColor& value)
{
    Q_D(QNGons);
    d->strokeConfiguration.setColor(value);
    d->nGonsRenderer.markStrokeDirty(QSGNode::DirtyMaterial);
    emit strokeColorChanged();
    update();
}

qreal QNGons::strokeWidth() const
{
    Q_D(const QNGons);
    return d->strokeConfiguration.width();
}

void QNGons::setStrokeWidth(qreal value)
{
    Q_D(QNGons);
    d->strokeConfiguration.setWidth(value);
    d->nGonsRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit strokeWidthChanged();
    update();
}

void QNGons::updateImplicitSize()
{
    auto rs = radiuses();
    auto cs = coordinates();
    if (rs.empty()) {
        setImplicitWidth(0);
        setImplicitHeight(0);
        return;
    }
    qreal strokeWidth = strokeConfiguration()->width();
    if (cs.empty()) {
        qreal r = rs.at(0) + strokeWidth;
        setImplicitWidth(r * 2);
        setImplicitHeight(r * 2);
    } else {
        qreal minX = qInf(), maxX = -qInf(),
              minY = qInf(), maxY = -qInf();
        int csSize = cs.size();
        int rsSize = rs.size();
        for (int i = 0; i < csSize; i++) {
            auto& c = cs.at(i);
            int radiusIndex = qMin(i, rsSize - 1);
            qreal r = rs.at(radiusIndex) + strokeWidth;
            minX = qMin(minX, c.x() - r);
            maxX = qMax(maxX, c.x() + r);
            minY = qMin(minY, c.y() - r);
            maxY = qMax(maxY, c.y() + r);
        }
        setImplicitWidth(maxX - minX);
        setImplicitHeight(maxY - minY);
    }
}


QNGonsPrivate::QNGonsPrivate(QNGons* q)
    : QAbstractRenderablePrivate(q)
    , sideCount(4)
    , cornerRadius(0)
    , radiuses({10})
    , fillColors({"green"})
{
    strokeConfiguration.setColor("yellow");
    strokeConfiguration.setWidth(0);
    strokeConfiguration.setCapStyle(Qt::FlatCap);
    strokeConfiguration.setJoinStyle(Qt::MiterJoin);
}

QAbstractRenderer* QNGonsPrivate::renderer()
{
    return &nGonsRenderer;
}

QT_END_NAMESPACE
