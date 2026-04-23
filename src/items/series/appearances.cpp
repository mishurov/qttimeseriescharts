// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "appearances_p.h"
#include <items/series/qabstractseries_p.h>
#include <items/series/qohlcseries_p.h>

QT_BEGIN_NAMESPACE

/*!
    \class QAbstractStrokeAppearance
    \inheaderfile items/series/appearances.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all appearance QML types.

    Specific inherited classes are used instead of the base class.
    It is used for configuring appearance of series.
*/

/*!
    \qmltype AbstractStrokeAppearance
    \nativetype QAbstractStrokeAppearance
    \inqmlmodule QtTimeSeriesCharts
    \brief Base type for all appearance types.

    This type can not be instantiated directly.
    It is used for configuring appearance of series.
*/

/*!
    \property QAbstractStrokeAppearance::strokeConfiguration
    \brief Configures the stroke of the appearance.

    Specifies the stroke configuration of the appearance

    \sa QStrokeConfiguration
*/
/*!
    \qmlproperty StrokeConfiguration AbstractStrokeAppearance::strokeConfiguration
    Configures the stroke of the appearance.

    Specifies the stroke configuration of the appearance

    \sa StrokeConfiguration
*/

QAbstractStrokeAppearance::QAbstractStrokeAppearance(
    QAbstractStrokeAppearancePrivate &d,
    QObject* parent
)
    : QObject(parent)
    , d_ptr(&d)
{
    d.strokeConfiguration.setParent(this);
    connect(
        &d.strokeConfiguration, &QStrokeConfiguration::strokeConfigurationDirty,
        this, &QAbstractStrokeAppearance::onStrokeConfigurationDirty
    );
}

QAbstractStrokeAppearance::~QAbstractStrokeAppearance() {}

void QAbstractStrokeAppearance::setSeries(QAbstractSeries* value) {
    Q_D(QAbstractStrokeAppearance);
    setParent(value);
    d->series = value;
}

QStrokeConfiguration* QAbstractStrokeAppearance::strokeConfiguration()
{
    Q_D(QAbstractStrokeAppearance);
    return &(d->strokeConfiguration);
}

QAbstractStrokeAppearancePrivate::QAbstractStrokeAppearancePrivate(
    QAbstractStrokeAppearance* q
)
    : q_ptr(q)
{}

/*!
    \class QLineAppearance
    \inheaderfile items/series/appearances.h
    \inmodule QtTimeSeriesCharts
    \brief Configures line appearance for series.

    It is used as a property to configure line appearance of series.
*/

/*!
    \qmltype LineAppearance
    \nativetype QLineAppearance
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractStrokeAppearance
    \brief Configures line appearance for series.

    This type can not be instantiated directly.
    It is used as a property to configure line appearance of series.
*/

/*!
    \property QLineAppearance::drawStroke
    \brief Enables or disables stroke rendering.

    If this property is set to \c false, the stroke is not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool LineAppearance::drawStroke
    Enables or disables stroke rendering.

    If this property is set to \c false, the stroke is not rendered.

    The default value is \c true .
*/


/*!
    \property QLineAppearance::strokeColor
    \brief The color of the stroke.

    Specifies the color of the stroke, it modifies the stroke configuration.

    The default value is \c #2196f3 .
*/
/*!
    \qmlproperty color LineAppearance::strokeColor
    The color of the stroke.

    Specifies the color of the stroke, it modifies the stroke configuration.

    The default value is \c #2196f3 .
*/

/*!
    \property QLineAppearance::strokeWidth
    \brief The width of the stroke.

    Specifies the width of the stroke, it modifies the stroke configuration.
*/
/*!
    \qmlproperty real LineAppearance::strokeWidth
    The width of the stroke.

    Specifies the width of the stroke, it modifies the stroke configuration.
*/

/*!
    \property QLineAppearance::stepped
    \brief Enables rendering the line as steps.

    If the enabled, it renders the line as steps.

    The default value is \c false .
*/
/*!
    \qmlproperty bool LineAppearance::stepped
    Enables rendering the line as steps.

    If the enabled, it renders the line as steps.

    The default value is \c false .
*/

/*!
    \property QLineAppearance::smoothColors
    \brief Renders line colors as gradients.

    If the series contains color data, the color is rendered as gradient
    instead of solid colors at each segment.

    The default value is \c false .
*/
/*!
    \qmlproperty bool LineAppearance::smoothColors
    Renders line colors as gradients.

    If the series contains color data, the color is rendered as gradient
    instead of solid colors at each segment.

    The default value is \c false .
*/

/*!
    \qmlsignal LineAppearance::drawStrokeChanged()
    This signal is emitted when the value of drawStroke changes.
*/

/*!
    \qmlsignal LineAppearance::strokeColorChanged()
    This signal is emitted when the stroke color changes.
*/

/*!
    \qmlsignal LineAppearance::strokeWidthChanged()
    This signal is emitted when the stroke width changes.
*/

/*!
    \qmlsignal LineAppearance::steppedChanged()
    This signal is emitted when the value of stepped changes.
*/

/*!
    \qmlsignal LineAppearance::smoothColorsChanged()
    This signal is emitted when the value of smoothColors changes.
*/

QLineAppearance::QLineAppearance(QLineAppearancePrivate &d, QObject *parent)
    : QAbstractStrokeAppearance(d, parent)
{
    // construction code here
}

QLineAppearance::QLineAppearance(QObject* parent)
    : QLineAppearance(*new QLineAppearancePrivate(this), parent)
{
}

/*!
    Handles the signal emitted when stroke configuration dirty \a bit changes.
*/
void QLineAppearance::onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit)
{
    Q_D(QLineAppearance);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(bit);
    s->update();
}

bool QLineAppearance::drawStroke() const
{
    Q_D(const QLineAppearance);
    return d->drawStroke;
}

void QLineAppearance::setDrawStroke(bool value)
{
    Q_D(QLineAppearance);
    d->drawStroke = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit drawStrokeChanged();
    s->update();
}

QColor QLineAppearance::strokeColor() const
{
    Q_D(const QLineAppearance);
    return d->strokeConfiguration.color();
}

void QLineAppearance::setStrokeColor(const QColor& value)
{
    Q_D(QLineAppearance);
    d->strokeConfiguration.setColor(value);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit strokeColorChanged();
    s->update();
}

qreal QLineAppearance::strokeWidth() const
{
    Q_D(const QLineAppearance);
    return d->strokeConfiguration.width();
}

void QLineAppearance::setStrokeWidth(qreal value)
{
    Q_D(QLineAppearance);
    d->strokeConfiguration.setWidth(value);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit strokeWidthChanged();
    s->update();
}

bool QLineAppearance::stepped() const
{
    Q_D(const QLineAppearance);
    return d->stepped;
}

void QLineAppearance::setStepped(bool value)
{
    Q_D(QLineAppearance);
    d->stepped = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit steppedChanged();
    s->update();
}

bool QLineAppearance::smoothColors() const
{
    Q_D(const QLineAppearance);
    return d->smoothColors;
}

void QLineAppearance::setSmoothColors(bool value)
{
    Q_D(QLineAppearance);
    d->smoothColors = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit smoothColorsChanged();
    s->update();
}

QLineAppearancePrivate::QLineAppearancePrivate(QLineAppearance* q)
    : QAbstractStrokeAppearancePrivate(q)
    , drawStroke(true)
    , stepped(false)
    , smoothColors(false)
{
    strokeConfiguration.setColor(QColor("#2196f3"));
}

/*!
    \class QAreaAppearance
    \inheaderfile items/series/appearances.h
    \inmodule QtTimeSeriesCharts
    \brief Configures area appearance for series.

    It is used as a property to configure area appearance of series.
*/

/*!
    \qmltype AreaAppearance
    \nativetype QAreaAppearance
    \inqmlmodule QtTimeSeriesCharts
    \inherits LineAppearance
    \brief Configures area appearance for series.

    This type can not be instantiated directly.
    It is used as a property to configure area appearance of series.
*/

/*!
    \property QAreaAppearance::drawFill
    \brief Enables or disables fill rendering.

    If this property is set to \c false, the fill is not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool AreaAppearance::drawFill
    Enables or disables fill rendering.

    If this property is set to \c false, the fill is not rendered.

    The default value is \c true .
*/

/*!
    \property QAreaAppearance::topColor
    \brief The top gradient color of the area.

    Specifies of top gradient color. The area has a base line property,
    the base line can be at the bottom of the chart or somewhere in the middle.
    If it is in the middle, the area consist of the part above the base line
    and the part below the base line. The color properties define the gradients
    and stroke colors of those parts. If QColorSeries have their own color
    data, the area is rendered using the series data.

    The default value is \c #504ef2 .

    \sa baseValue
*/
/*!
    \qmlproperty color AreaAppearance::topColor
    The top gradient color of the area.

    Specifies of top gradient color. The area has a base line property,
    the base line can be at the bottom of the chart or somewhere in the middle.
    If it is in the middle, the area consist of the part above the base line
    and the part below the base line. The color properties define the gradients
    and stroke colors of those parts. If ColorSeries have their own color
    data, the area is rendered using the series data.

    The default value is \c #504ef2 .

    \sa baseValue
*/

/*!
    \property QAreaAppearance::baseColor
    \brief The gradient color of the area above the base line.

    Specifies of the gradient color of the area above the base line.

    The default value is \c #65ad05bb .

    \sa topColor, baseValue
*/
/*!
    \qmlproperty color AreaAppearance::baseColor
    The gradient color of the area above the base line.

    Specifies the gradient color of the area above the base line.

    The default value is \c #65ad05bb .

    \sa topColor, baseValue
*/

/*!
    \property QAreaAppearance::bottomBaseColor
    \brief The gradient color of the area above the base line.

    Specifies of the gradient color of the area above the base line.

    The default value is \c #49eb34bb .

    \sa topColor, baseValue
*/
/*!
    \qmlproperty color AreaAppearance::bottomBaseColor
    The gradient color of the area below the base line.

    Specifies the gradient color of the area below the base line.

    The default value is \c #49eb34bb .

    \sa topColor, baseValue
*/

/*!
    \property QAreaAppearance::bottomColor
    \brief The bottom gradient color of the area.

    Specifies of the bottom gradient color of the area.

    The default value is \c #eb345f .

    \sa topColor, baseValue
*/
/*!
    \qmlproperty color AreaAppearance::bottomColor
    The bottom gradient color of the area.

    Specifies of the bottom gradient color of the area.

    The default value is \c #eb345f .

    \sa topColor, baseValue
*/

/*!
    \property QAreaAppearance::bottomStrokeColor
    \brief The color of the stroke under the base line.

    Specifies of the bottom stroke color.

    The default value is \c #ff0000 .

    \sa topColor, baseValue
*/
/*!
    \qmlproperty color AreaAppearance::bottomStrokeColor
    The color of the stroke under the base line.

    Specifies the bottom stroke color.

    The default value is \c #ff0000 .

    \sa topColor, baseValue
*/

/*!
    \property QAreaAppearance::baseValue
    \brief The base value of the area.

    Specifies the base value of the chart in the logical units of the QValueAxis,
    it defines the location of the base line that splits area at
    the top and bottom parts. If it is not a finite value, the base line is
    located at the bottom of the chart.

    The default value is \c qQNaN() .

    \sa topColor
*/
/*!
    \qmlproperty real AreaAppearance::baseValue
    The base value of the area.

    Specifies the base value of the chart in the logical units of the ValueAxis,
    it defines the location of the base line that splits area at
    the top and bottom parts. If it is not a finite value, the base line is
    located at the bottom of the chart.

    The default value is \c NaN .

    \sa topColor
*/

/*!
    \qmlsignal AreaAppearance::drawFillChanged()
    This signal is emitted when the value of drawFill changes.
*/

/*!
    \qmlsignal AreaAppearance::topColorChanged()
    This signal is emitted when the top color changes.
*/

/*!
    \qmlsignal AreaAppearance::baseColorChanged()
    This signal is emitted when the base color changes.
*/

/*!
    \qmlsignal AreaAppearance::bottomBaseColorChanged()
    This signal is emitted when the bottom base color changes.
*/

/*!
    \qmlsignal AreaAppearance::bottomColorChanged()
    This signal is emitted when the bottom color changes.
*/

/*!
    \qmlsignal AreaAppearance::bottomStrokeColorChanged()
    This signal is emitted when the bottom stroke color changes.
*/

/*!
    \qmlsignal AreaAppearance::baseValueChanged()
    This signal is emitted when the base value changes.
*/

QAreaAppearance::QAreaAppearance(QObject* parent)
    : QLineAppearance(*new QAreaAppearancePrivate(this), parent)
{
}

bool QAreaAppearance::drawFill() const
{
    Q_D(const QAreaAppearance);
    return d->drawFill;
}

void QAreaAppearance::setDrawFill(bool value)
{
    Q_D(QAreaAppearance);
    d->drawFill = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit drawFillChanged();
    s->update();
}

QColor QAreaAppearance::topColor() const
{
    Q_D(const QAreaAppearance);
    return d->topColor;
}

void QAreaAppearance::setTopColor(const QColor& value)
{
    Q_D(QAreaAppearance);
    d->topColor = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markFillDirty(QSGNode::DirtyMaterial);
    emit topColorChanged();
    s->update();
}

QColor QAreaAppearance::baseColor() const
{
    Q_D(const QAreaAppearance);
    return d->baseColor;
}

void QAreaAppearance::setBaseColor(const QColor& value)
{
    Q_D(QAreaAppearance);
    d->baseColor = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markFillDirty(QSGNode::DirtyMaterial);
    emit baseColorChanged();
    s->update();
}

QColor QAreaAppearance::bottomStrokeColor() const
{
    Q_D(const QAreaAppearance);
    return d->bottomStrokeColor;
}

void QAreaAppearance::setBottomStrokeColor(const QColor& value)
{
    Q_D(QAreaAppearance);
    d->bottomStrokeColor = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyMaterial);
    emit bottomStrokeColorChanged();
    s->update();
}

QColor QAreaAppearance::bottomBaseColor() const
{
    Q_D(const QAreaAppearance);
    return d->bottomBaseColor;
}

void QAreaAppearance::setBottomBaseColor(const QColor& value)
{
    Q_D(QAreaAppearance);
    d->bottomBaseColor = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markFillDirty(QSGNode::DirtyMaterial);
    emit bottomBaseColorChanged();
    s->update();
}

QColor QAreaAppearance::bottomColor() const
{
    Q_D(const QAreaAppearance);
    return d->bottomColor;
}

void QAreaAppearance::setBottomColor(const QColor& color)
{
    Q_D(QAreaAppearance);
    d->bottomColor = color;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markFillDirty(QSGNode::DirtyMaterial);
    emit bottomColorChanged();
    s->update();
}

qreal QAreaAppearance::baseValue() const
{
    Q_D(const QAreaAppearance);
    return d->baseValue;
}

void QAreaAppearance::setBaseValue(qreal value)
{
    Q_D(QAreaAppearance);
    d->baseValue = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->areaRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->areaRenderer.markFillDirty(QSGNode::DirtyGeometry);
    emit baseValueChanged();
    s->update();
}


QAreaAppearancePrivate::QAreaAppearancePrivate(QAreaAppearance* q)
    : QLineAppearancePrivate(q)
    , drawFill(true)
    , topColor("#504ef2")
    , baseColor("#65ad05bb")
    , bottomStrokeColor("#ff0000")
    , bottomBaseColor("#49eb34bb")
    , bottomColor("#eb345f")
    , baseValue(qQNaN())
{
    strokeConfiguration.setColor(QColor("#5c64f7"));
}

/*!
    \class QHistogramAppearance
    \inheaderfile items/series/appearances.h
    \inmodule QtTimeSeriesCharts
    \brief Configures histogram appearance for series.

    It is used as a property to configure histogram appearance of series.
*/

/*!
    \qmltype HistogramAppearance
    \nativetype QHistogramAppearance
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractStrokeAppearance
    \brief Configures histogram appearance for series.

    This type can not be instantiated directly.
    It is used as a property to configure histogram appearance of series.
*/

/*!
    \property QHistogramAppearance::fillColor
    \brief The color of the fill.

    Specifies the color of the bars.

    The default value is \c #f07713 .
*/
/*!
    \qmlproperty color HistogramAppearance::fillColor
    The color of the fill.

    Specifies the color of the bars.

    The default value is \c #f07713 .
*/

/*!
    \property QHistogramAppearance::strokeColor
    \brief The color of the stroke.

    Specifies the color of the stroke, it modifies the stroke configuration.

    The default value is \c #ebe309 .
*/
/*!
    \qmlproperty color HistogramAppearance::strokeColor
    The color of the stroke.

    Specifies the color of the stroke, it modifies the stroke configuration.

    The default value is \c #ebe309 .
*/

/*!
    \property QHistogramAppearance::strokeWidth
    \brief The width of the stroke.

    Specifies the width of the stroke, it modifies the stroke configuration.

    The default value is 1.0.
*/
/*!
    \qmlproperty real HistogramAppearance::strokeWidth
    The width of the stroke.

    Specifies the width of the stroke, it modifies the stroke configuration.

    The default value is 1.0.
*/

/*!
    \property QHistogramAppearance::baseValue
    \brief The base value of the histogram.

    Specifies the base value of the chart in the logical units of the QValueAxis,
    it defines the location of the base line that defines the base of the
    histogram bars. If the series values are smaller than the base value,
    the bars are directed downwards. If the base value is not finite, the base
    line is located at the bottom of the chart.

    The default value is \c qQNaN() .
*/
/*!
    \qmlproperty real HistogramAppearance::baseValue
    The base value of the histogram.

    Specifies the base value of the chart in the logical units of the ValueAxis,
    it defines the location of the base line that defines the base of the
    histogram bars. If the series values are smaller than the base value,
    the bars are directed downwards. If the base value is not finite, the base
    line is located at the bottom of the chart.

    The default value is \c NaN .
*/

/*!
    \property QHistogramAppearance::barWidth
    \brief The width of the bars.

    Specifies the width of the bars, it is a proportional value to
    QTimeAxis::barSpacing, 0.8 means that the bars will fill 80% of the axis
    space of one time unit.

    The default value is 0.8.
*/
/*!
    \qmlproperty real HistogramAppearance::barWidth
    The width of the bars.

    Specifies the width of the bars, it is a proportional value to
    TimeAxis::barSpacing, 0.8 means that the bars will fill 80% of the axis
    space for one time unit.

    The default value is 0.8.
*/

/*!
    \property QHistogramAppearance::cornerRadius
    \brief The corner radius of the bars.

    Specifies the corner radius of the bars.

    The default value is 0.0.
*/
/*!
    \qmlproperty real HistogramAppearance::cornerRadius
    The corner radius of the bars.

    Specifies the corner radius of the bars.

    The default value is 0.0.
*/

/*!
    \property QHistogramAppearance::drawStroke
    \brief Enables or disables stroke rendering.

    If this property is set to \c false, the stroke is not rendered.

    The default value is \c false .
*/
/*!
    \qmlproperty bool HistogramAppearance::drawStroke
    Enables or disables stroke rendering.

    If this property is set to \c false, the stroke is not rendered.

    The default value is \c false .
*/

/*!
    \property QHistogramAppearance::drawFill
    \brief Enables or disables fill rendering.

    If this property is set to \c false, the fill is not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool HistogramAppearance::drawFill
    Enables or disables fill rendering.

    If this property is set to \c false, the fill is not rendered.

    The default value is \c true .
*/

/*!
    \qmlsignal HistogramAppearance::fillColorChanged()
    This signal is emitted when the fill color changes.
*/

/*!
    \qmlsignal HistogramAppearance::strokeColorChanged()
    This signal is emitted when the stroke color changes.
*/

/*!
    \qmlsignal HistogramAppearance::strokeWidthChanged()
    This signal is emitted when the stroke width changes.
*/

/*!
    \qmlsignal HistogramAppearance::baseValueChanged()
    This signal is emitted when the base value changes.
*/

/*!
    \qmlsignal HistogramAppearance::barWidthChanged()
    This signal is emitted when the bar width changes.
*/

/*!
    \qmlsignal HistogramAppearance::cornerRadiusChanged()
    This signal is emitted when the corner radius changes.
*/

/*!
    \qmlsignal HistogramAppearance::drawStrokeChanged()
    This signal is emitted when the value of drawStroke changes.
*/

/*!
    \qmlsignal HistogramAppearance::drawFillChanged()
    This signal is emitted when the value of drawFill changes.
*/

QHistogramAppearance::QHistogramAppearance(QObject* parent)
    : QAbstractStrokeAppearance(*new QHistogramAppearancePrivate(this), parent)
{
}

/*!
    \reimp
*/
void QHistogramAppearance::onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit)
{
    Q_D(QHistogramAppearance);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(bit);
    s->update();
}

QColor QHistogramAppearance::fillColor() const
{
    Q_D(const QHistogramAppearance);
    return d->fillColor;
}

void QHistogramAppearance::setFillColor(const QColor& color)
{
    Q_D(QHistogramAppearance);
    d->fillColor = color;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markBarsDirty(QSGNode::DirtyMaterial);
    emit fillColorChanged();
    s->update();
}

QColor QHistogramAppearance::strokeColor() const
{
    Q_D(const QHistogramAppearance);
    return d->strokeConfiguration.color();
}

void QHistogramAppearance::setStrokeColor(const QColor& color)
{
    Q_D(QHistogramAppearance);
    d->strokeConfiguration.setColor(color);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyMaterial);
    emit strokeColorChanged();
    s->update();
}

qreal QHistogramAppearance::strokeWidth() const
{
    Q_D(const QHistogramAppearance);
    return d->strokeConfiguration.width();
}

void QHistogramAppearance::setStrokeWidth(qreal value)
{
    Q_D(QHistogramAppearance);
    d->strokeConfiguration.setWidth(value);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit strokeWidthChanged();
    s->update();
}

qreal QHistogramAppearance::baseValue() const
{
    Q_D(const QHistogramAppearance);
    return d->baseValue;
}

void QHistogramAppearance::setBaseValue(qreal value)
{
    Q_D(QHistogramAppearance);
    d->baseValue = value;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->histogramRenderer.markBarsDirty(QSGNode::DirtyGeometry);
    emit baseValueChanged();
    s->update();
}

qreal QHistogramAppearance::barWidth() const
{
    Q_D(const QHistogramAppearance);
    return d->barWidth;
}

void QHistogramAppearance::setBarWidth(qreal width)
{
    Q_D(QHistogramAppearance);
    d->barWidth = qMin(1.0, qMax(0.0, qAbs(width)));
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->histogramRenderer.markBarsDirty(QSGNode::DirtyGeometry);
    emit barWidthChanged();
    s->update();
}

qreal QHistogramAppearance::cornerRadius() const
{
    Q_D(const QHistogramAppearance);
    return d->cornerRadius;
}

void QHistogramAppearance::setCornerRadius(qreal radius)
{
    Q_D(QHistogramAppearance);
    d->cornerRadius = qAbs(radius);
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->histogramRenderer.markBarsDirty(QSGNode::DirtyGeometry);
    emit cornerRadiusChanged();
    s->update();
}

bool QHistogramAppearance::drawStroke() const
{
    Q_D(const QHistogramAppearance);
    return d->drawStroke;
}

void QHistogramAppearance::setDrawStroke(bool drawStroke)
{
    Q_D(QHistogramAppearance);
    d->drawStroke = drawStroke;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit drawStrokeChanged();
    s->update();
}

bool QHistogramAppearance::drawFill() const
{
    Q_D(const QHistogramAppearance);
    return d->drawFill;
}

void QHistogramAppearance::setDrawFill(bool drawFill)
{
    Q_D(QHistogramAppearance);
    d->drawFill = drawFill;
    auto s = d->series;
    auto sp = QAbstractSeriesPrivate::get(s);
    sp->histogramRenderer.markBarsDirty(QSGNode::DirtyGeometry);
    emit drawFillChanged();
    s->update();
}

QHistogramAppearancePrivate::QHistogramAppearancePrivate(QHistogramAppearance* q)
    : QAbstractStrokeAppearancePrivate(q)
    , fillColor("#f07713")
    , baseValue(qQNaN())
    , barWidth(0.8)
    , cornerRadius(0)
    , drawStroke(false)
    , drawFill(true)
{
    strokeConfiguration.setColor(QColor("#ebe309"));
    strokeConfiguration.setWidth(1);
    strokeConfiguration.setJoinStyle(Qt::MiterJoin);
}

/*!
    \class QCandlestickAppearance
    \inheaderfile items/series/appearances.h
    \inmodule QtTimeSeriesCharts
    \brief Configures candlestick appearance for series.

    It is used as a property to configure candlestick appearance of series.
*/

/*!
    \qmltype CandlestickAppearance
    \nativetype QCandlestickAppearance
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractStrokeAppearance
    \brief Configures candlestick appearance for series.

    This type can not be instantiated directly.
    It is used as a property to configure candlestick appearance of series.
*/

/*!
    \property QCandlestickAppearance::bodyUpColor
    \brief The color of the bodies if close value is greater than open value.

    Specifies the color of the bodies if close value is greater than open value.

    The default value is \c #269635 .
*/
/*!
    \qmlproperty color CandlestickAppearance::bodyUpColor
    The color of the bodies if close value is greater than open value.

    Specifies the color of the bodies if close value is greater than open value.

    The default value is \c #269635 .
*/

/*!
    \property QCandlestickAppearance::bodyDownColor
    \brief The color of the bodies if close value is less or equal to open value.

    Specifies the color of the bodies if close value is less or equal to open value.

    The default value is \c #e3250b .
*/
/*!
    \qmlproperty color CandlestickAppearance::bodyDownColor
    The color of the bodies if close value is less or equal to open value.

    Specifies the color of the bodies if close value is less or equal to open value.

    The default value is \c #e3250b .
*/

/*!
    \property QCandlestickAppearance::strokeUpColor
    \brief The color of the bodies stroke if close value is greater than open value.

    Specifies the color of the bodies stroke if close value is greater than open value.

    The default value is \c #3cd651 .
*/
/*!
    \qmlproperty color CandlestickAppearance::strokeUpColor
    The color of the bodies stroke if close value is greater than open value.

    Specifies the color of the bodies stroke if close value is greater than open value.

    The default value is \c #3cd651 .
*/

/*!
    \property QCandlestickAppearance::strokeDownColor
    \brief The color of the bodies stroke if close value is less or equal to open value.

    Specifies the color of the bodies stroke if close value is less or equal to open value.

    The default value is \c #fa5255 .
*/
/*!
    \qmlproperty color CandlestickAppearance::strokeDownColor
    The color of the bodies stroke if close value is less or equal to open value.

    Specifies the color of the bodies stroke if close value is less or equal to open value.

    The default value is \c #fa5255 .
*/

/*!
    \property QCandlestickAppearance::wickUpColor
    \brief The color of the wicks if close value is greater than open value.

    Specifies the color of the wicks if close value is greater than open value.

    The default value is \c #269635 .
*/
/*!
    \qmlproperty color CandlestickAppearance::wickUpColor
    The color of the wicks if close value is greater than open value.

    Specifies the color of the wicks if close value is greater than open value.

    The default value is \c #269635 .
*/

/*!
    \property QCandlestickAppearance::wickDownColor
    \brief The color of the wicks if close value is less or equal to open value.

    Specifies the color of the wicks if close value is less or equal to open value.

    The default value is \c #e3250b .
*/
/*!
    \qmlproperty color CandlestickAppearance::wickDownColor
    The color of the wicks if close value is less or equal to open value.

    Specifies the color of the wicks if close value is less or equal to open value.

    The default value is \c #e3250b .
*/

/*!
    \property QCandlestickAppearance::wickStrokeConfiguration
    \brief Configures the wicks stroke of the appearance.

    Specifies the wicks stroke configuration of the appearance

    \sa QStrokeConfiguration
*/
/*!
    \qmlproperty StrokeConfiguration CandlestickAppearance::wickStrokeConfiguration
    Configures the wicks stroke of the appearance.

    Specifies the wicks stroke configuration of the appearance

    \sa StrokeConfiguration
*/

/*!
    \property QCandlestickAppearance::bodyWidth
    \brief The width of the bodies bars.

    Specifies the width of the bodies bars, it is a proportional value to
    QTimeAxis::barSpacing, 0.8 means that the bars will fill 80% of the axis
    space of one time unit.

    The default value is 0.8.
*/
/*!
    \qmlproperty real CandlestickAppearance::bodyWidth
    The width of the bodies bars.

    Specifies the width of the bodies bars, it is a proportional value to
    TimeAxis::barSpacing, 0.8 means that the bars will fill 80% of the axis
    space for one time unit.

    The default value is 0.8.
*/

/*!
    \property QCandlestickAppearance::cornerRadius
    \brief The corner radius of the bodies bars.

    Specifies the corner radius of the bodies bars.

    The default value is 0.0.
*/

/*!
    \qmlproperty real CandlestickAppearance::cornerRadius
    The corner radius of the bodies bars.

    Specifies the corner radius of the bodies bars.

    The default value is 0.0.
*/
/*!
    \property QCandlestickAppearance::drawStroke
    \brief Enables or disables stroke rendering for bodies.

    If this property is set to \c false, the bodes stroke is not rendered.

    The default value is \c false .
*/
/*!
    \qmlproperty bool CandlestickAppearance::drawStroke
    Enables or disables stroke rendering for bodies.

    If this property is set to \c false, the bodies stroke is not rendered.

    The default value is \c false .
*/

/*!
    \property QCandlestickAppearance::drawBodies
    \brief Enables or disables fill rendering for bodies.

    If this property is set to \c false, the bodies fill is not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool CandlestickAppearance::drawBodies
    Enables or disables fill rendering.

    If this property is set to \c false, the bodies fill is not rendered.

    The default value is \c true .
*/

/*!
    \qmlsignal CandlestickAppearance::bodyUpColorChanged()
    This signal is emitted when the bodies up color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::bodyDownColorChanged()
    This signal is emitted when the bodies down color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::strokeUpColorChanged()
    This signal is emitted when the bodies stroke up color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::strokeDownColorChanged()
    This signal is emitted when the bodies stroke down color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::wickUpColorChanged()
    This signal is emitted when the wicks up color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::wickDownColorChanged()
    This signal is emitted when the wicks down color changes.
*/

/*!
    \qmlsignal CandlestickAppearance::bodyWidthChanged()
    This signal is emitted when the body width changes.
*/

/*!
    \qmlsignal CandlestickAppearance::cornerRadiusChanged()
    This signal is emitted when the corner radius changes.
*/

/*!
    \qmlsignal CandlestickAppearance::drawStrokeChanged()
    This signal is emitted when the value of drawStroke changes.
*/

/*!
    \qmlsignal CandlestickAppearance::drawBodiesChanged()
    This signal is emitted when the value of drawBodies changes.
*/

QCandlestickAppearance::QCandlestickAppearance(QObject* parent)
    : QAbstractStrokeAppearance(*new QCandlestickAppearancePrivate(this), parent)
{
    Q_D(QCandlestickAppearance);
    d->wickStrokeConfiguration.setParent(this);
}


/*!
    \reimp
*/
void QCandlestickAppearance::onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit)
{
    Q_D(QCandlestickAppearance);
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(bit);
    s->update();
}

QColor QCandlestickAppearance::bodyUpColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->bodyUpColor;
}

void QCandlestickAppearance::setBodyUpColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->bodyUpColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markBodiesDirty(QSGNode::DirtyMaterial);
    emit bodyUpColorChanged();
    s->update();
}

QColor QCandlestickAppearance::bodyDownColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->bodyDownColor;
}

void QCandlestickAppearance::setBodyDownColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->bodyDownColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markBodiesDirty(QSGNode::DirtyMaterial);
    emit bodyDownColorChanged();
    s->update();
}

QColor QCandlestickAppearance::strokeUpColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->strokeUpColor;
}

void QCandlestickAppearance::setStrokeUpColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->strokeUpColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(QSGNode::DirtyMaterial);
    emit strokeUpColorChanged();
    s->update();
}

QColor QCandlestickAppearance::strokeDownColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->strokeDownColor;
}

void QCandlestickAppearance::setStrokeDownColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->strokeDownColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(QSGNode::DirtyMaterial);
    emit strokeDownColorChanged();
    s->update();
}

QColor QCandlestickAppearance::wickUpColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->wickUpColor;
}

void QCandlestickAppearance::setWickUpColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->wickUpColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markWicksDirty(QSGNode::DirtyMaterial);
    emit wickUpColorChanged();
    s->update();
}

QColor QCandlestickAppearance::wickDownColor() const
{
    Q_D(const QCandlestickAppearance);
    return d->wickDownColor;
}

void QCandlestickAppearance::setWickDownColor(const QColor& color)
{
    Q_D(QCandlestickAppearance);
    d->wickDownColor = color;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markWicksDirty(QSGNode::DirtyMaterial);
    emit wickDownColorChanged();
    s->update();
}

QStrokeConfiguration* QCandlestickAppearance::wickStrokeConfiguration()
{
    Q_D(QCandlestickAppearance);
    return &(d->wickStrokeConfiguration);
}

qreal QCandlestickAppearance::bodyWidth() const
{
    Q_D(const QCandlestickAppearance);
    return d->bodyWidth;
}

void QCandlestickAppearance::setBodyWidth(qreal width)
{
    Q_D(QCandlestickAppearance);
    d->bodyWidth = qMin(1.0, qMax(0.0, qAbs(width)));
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->candlestickRenderer.markBodiesDirty(QSGNode::DirtyGeometry);
    emit bodyWidthChanged();
    s->update();
}

qreal QCandlestickAppearance::cornerRadius() const
{
    Q_D(const QCandlestickAppearance);
    return d->cornerRadius;
}

void QCandlestickAppearance::setCornerRadius(qreal radius)
{
    Q_D(QCandlestickAppearance);
    d->cornerRadius = qAbs(radius);
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    sp->candlestickRenderer.markBodiesDirty(QSGNode::DirtyGeometry);
    emit cornerRadiusChanged();
    s->update();
}

bool QCandlestickAppearance::drawStroke() const
{
    Q_D(const QCandlestickAppearance);
    return d->drawStroke;
}

void QCandlestickAppearance::setDrawStroke(bool drawStroke)
{
    Q_D(QCandlestickAppearance);
    d->drawStroke = drawStroke;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markStrokeDirty(QSGNode::DirtyGeometry);
    emit drawStrokeChanged();
    s->update();
}

bool QCandlestickAppearance::drawBodies() const
{
    Q_D(const QCandlestickAppearance);
    return d->drawBodies;
}

void QCandlestickAppearance::setDrawBodies(bool drawBodies)
{
    Q_D(QCandlestickAppearance);
    d->drawBodies = drawBodies;
    auto s = qobject_cast<QOhlcSeries*>(d->series);
    auto sp = QOhlcSeriesPrivate::get(s);
    sp->candlestickRenderer.markBodiesDirty(QSGNode::DirtyGeometry);
    emit drawBodiesChanged();
    s->update();
}

QCandlestickAppearancePrivate::QCandlestickAppearancePrivate(QCandlestickAppearance* q)
    : QAbstractStrokeAppearancePrivate(q)
    , bodyUpColor("#269635")
    , bodyDownColor("#e3250b")
    , strokeUpColor("#3cd651")
    , strokeDownColor("#fa5255")
    , wickUpColor("#269635")
    , wickDownColor("#e3250b")
    , bodyWidth(0.9)
    , cornerRadius(0)
    , drawStroke(false)
    , drawBodies(true)
{
    strokeConfiguration.setWidth(1);
    strokeConfiguration.setJoinStyle(Qt::MiterJoin);
}

QT_END_NAMESPACE
