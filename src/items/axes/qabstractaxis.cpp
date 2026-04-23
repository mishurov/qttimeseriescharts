// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qabstractaxis_p.h"
#include <items/series/qabstractseries.h>
#include <datamodel/modelmappers.h>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QAbstractAxis
    \inheaderfile items/axes/qabstractaxis.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all axes QML types.

    Specific inherited classes are used instead of the base class.
*/

/*!
    \qmltype AbstractAxis
    \nativetype QAbstractAxis
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractRenderable
    \brief Base type for all axes types.

    This type can not be instantiated directly.
*/

/*!
    \property QAbstractAxis::ticksAlignment
    \brief Alignment of the axis ticks.

    Specifies the ticks alignment of the axis.
    TimeAxis is always horizontal and the property can be
    either
        \l {Qt::AlignmentFlag} {Qt::AlignTop}
        or \l {Qt::AlignmentFlag} {Qt::AlignBottom}.
    Value Axis is always vertical and the property can be
    either
        \l {Qt::AlignmentFlag} {Qt::AlignLeft}
        or \l {Qt::AlignmentFlag} {Qt::AlignRight}.
    If the property is unset or the property set to other value than mentioned
    above, the axis is not rendered.

    By default the value is unset.

    \sa Qt::AlignmentFlag
*/
/*!
    \qmlproperty Qt::Alignment AbstractAxis::ticksAlignment
    Alignment of the axis ticks.

    Specifies the ticks alignment of the axis.
    TimeAxis is always horizontal and the property can be
    either
        \l {Qt::AlignmentFlag} {Qt.AlignTop}
        or \l {Qt::AlignmentFlag} {Qt.AlignBottom}.
    Value Axis is always vertical and the property can be
    either
        \l {Qt::AlignmentFlag} {Qt.AlignLeft}
        or \l {Qt::AlignmentFlag} {Qt.AlignRight}.
    If the property is unset or the property set to other value than mentioned
    above, the axis is not rendered.

    The value can be one of:
    \value Qt.AlignTop Time Axis
    \value Qt.AlignBottom Time Axis
    \value Qt.AlignLeft Value Axis
    \value Qt.AlignRight Value Axis

    By default the value is unset.

    \sa Qt::AlignmentFlag
*/

/*!
    \property QAbstractAxis::drawTicks
    \brief Enables or disables axis ticks rendering.

    If this property is set to \c false, the axis ticks are not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool AbstractAxis::drawTicks
    Enables or disables axis ticks rendering.

    If this property is set to \c false, the axis ticks are not rendered.

    The default value is \c true .
*/

/*!
    \property QAbstractAxis::drawBorder
    \brief Enables or disables axis border rendering.

    If this property is set to \c false, the axis border is not rendered.

    The default value is \c true .
*/
/*!
    \qmlproperty bool AbstractAxis::drawBorder
    Enables or disables axis border rendering.

    If this property is set to \c false, the axis border is not rendered.

    The default value is \c true .
*/

/*!
    \property QAbstractAxis::ticksColor
    \brief The color of the ticks.

    Specifies the color of the ticks.

    The default value is \c #787878 .
*/
/*!
    \qmlproperty color AbstractAxis::ticksColor
    The color of the ticks.

    Specifies the color of the ticks.

    The default value is \c #787878 .
*/

/*!
    \property QAbstractAxis::tickLabelsColor
    \brief The color of the tick labels.

    Specifies the color of the tick labels.

    The default value is \c #787878 .
*/
/*!
    \qmlproperty color AbstractAxis::tickLabelsColor
    The color of the tick labels.

    Specifies the color of the tick labels.

    The default value is \c #787878 .
*/

/*!
    \property QAbstractAxis::ticksLength
    \brief The length of the ticks.

    Specifies the length of the ticks. The default value is 4.0.
*/
/*!
    \qmlproperty real AbstractAxis::ticksLength
    The length of the ticks.

    Specifies the length of the ticks. The default value is 4.0.
*/

/*!
    \property QAbstractAxis::ticksWidth
    \brief The width of the ticks.

    Specifies the width of the ticks. The default value is 1.0.
*/
/*!
    \qmlproperty real AbstractAxis::ticksWidth
    The width of the ticks.

    Specifies the width of the ticks. The default value is 1.0.
*/

/*!
    \property QAbstractAxis::ticksCapStyle
    \brief Cap style of the ticks.

    Specifies cap style the ticks.
    Default value \l {Qt::PenCapStyle} {Qt::FlatCap}.

    \sa Qt::PenCapStyle
*/
/*!
    \qmlproperty Qt::PenCapStyle AbstractAxis::ticksCapStyle
    Cap style of the ticks.

    Specifies cap style the ticks.

    The cap style can be one of:
    \value Qt.FlatCap The default
    \value Qt.SquareCap
    \value Qt.RoundCap

    \sa Qt::PenCapStyle
*/

/*!
    \property QAbstractAxis::borderColor
    \brief The color of the border.

    Specifies the color of the border.

    The default value is \c #787878 .
*/
/*!
    \qmlproperty color AbstractAxis::borderColor
    The color of the border.

    Specifies the color of the border.

    The default value is \c #787878 .
*/

/*!
    \property QAbstractAxis::borderWidth
    \brief The width of the border.

    Specifies the width of the border. The default value is 1.0.
*/
/*!
    \qmlproperty real AbstractAxis::borderWidth
    The width of the border.

    Specifies the width of the border. The default value is 1.0.
*/

/*!
    \property QAbstractAxis::borderCapStyle
    \brief Cap style of the border.

    Specifies cap style the border.
    Default value \l {Qt::PenCapStyle} {Qt::FlatCap}.

    \sa Qt::PenCapStyle
*/
/*!
    \qmlproperty Qt::PenCapStyle AbstractAxis::borderCapStyle
    Cap style of the border.

    Specifies cap style the border.

    The cap style can be one of:
    \value Qt.FlatCap The default
    \value Qt.SquareCap
    \value Qt.RoundCap

    \sa Qt::PenCapStyle
*/


/*!
    \property QAbstractAxis::font
    \brief The font of the axis labels.

    Specifies the font of the axis labels.
*/
/*!
    \qmlproperty font AbstractAxis::font
    The font of the axis labels.

    Specifies the font of the axis labels.
*/

/*!
    \property QAbstractAxis::tickLabelFormatter
    \brief Formatter JS function for labels.

    It is intended to be specified in QML, the function
    should return a string containing the text of the label.
    The function for QTimeAxis accepts three arguments: 
      a UTC timestamp in seconds, a tick weight type and a name of the locale.
    The function for QValueAxis accepts two arguments:
      a value and a name of the locale.

    By default the function is unset and the axis uses its own default formatting.
*/
/*!
    \qmlproperty var AbstractAxis::tickLabelFormatter
    Formatter function for labels.

    It is intended to be specified in QML, the function
    should return a string containing the text of the label.
    The function for TimeAxis accepts three arguments: 
      a UTC timestamp in seconds, a tick weight type and a name of the locale.
    The function for ValueAxis accepts two arguments:
      a value and a name of the locale.

    By default the function is unset and the axis uses its own default formatting.
*/

/*!
    \property QAbstractAxis::padding
    \brief The padding of the axis.

    Specifies the empty space from labels
    to the axis edge opposite to the border and ticks.
    The default value is 4.0.
*/
/*!
    \qmlproperty real AbstractAxis::padding
    The padding of the axis.

    Specifies the empty space from labels
    to the axis edge opposite to the border and ticks.
    The default value is 4.0.
*/

/*!
    \property QAbstractAxis::tickSpacing
    \brief The spacing between the ticks.

    Specifies spacing between ticks.
    A theoretical height of the ticks of QValueAxis is computed
      from the font and its size.
    A theoretical width of the ticks of QTimeAxis is computed
      from the font, its size and a potential length of the longest label text.

    The default value is 5.0.
*/
/*!
    \qmlproperty real AbstractAxis::tickSpacing
    The spacing between the ticks.

    Specifies spacing between ticks.
    A theoretical height of the ticks of ValueAxis is computed
      from the font and its size.
    A theoretical width of the ticks of TimeAxis is computed
      from the font, its size and a potential length of the longest label text.

    The default value is 5.0.
*/

/*!
    \property QAbstractAxis::localeName
    \brief The name of the locale for tick labels.

    Specifies the name of the locale.
*/
/*!
    \qmlproperty string AbstractAxis::localeName
    The name of the locale for tick labels.

    Specifies the name of the locale.
*/

/*!
    \property QAbstractAxis::gridLinesColor
    \brief The color of the grid lines.

    If the axis is connected to QGridLines, it can specify grid lines colors
    specific for this particular axis, if the value is unset, the QGridLines
    QML item uses its own value.

    The default value is unset .
*/
/*!
    \qmlproperty color AbstractAxis::gridLinesColor
    The color of the grid lines.

    If the axis is connected to GridLines, it can specify grid lines colors
    specific for this particular axis, if the value is unset, the GridLines
    item uses its own value.

    The default value is unset .
*/

/*!
    \property QAbstractAxis::gridLinesWidth
    \brief The width of the grid lines.

    If the axis is connected to QGridLines, it can specify grid lines width
    specific for this particular axis, if the value is \c qQNaN() ,
    the QGridLines QML item uses its own value.

    The default value is \c qQNaN() .
*/
/*!
    \qmlproperty real AbstractAxis::gridLinesWidth
    The width of the border.

    If the axis is connected to GridLines, it can specify grid lines width
    specific for this particular axis, if the value is \c NaN , the GridLines
    item uses its own value.

    The default value is \c NaN .
*/

/*!
    \property QAbstractAxis::visibleLogicalMin
    \brief Visible logical minimum of the axis.

    Specifies the minimum logical value of the visible range of the axis.
*/
/*!
    \qmlproperty real AbstractAxis::visibleLogicalMin
    Visible logical minimum of the axis.

    Specifies the maximum logical value of the visible range of the axis.
*/

/*!
    \qmlsignal AbstractAxis::ticksAlignmentChanged()
    This signal is emitted when the value of ticksAlignment changes.
*/

/*!
    \qmlsignal AbstractAxis::drawTicksChanged()
    This signal is emitted when the value of drawTicks changes.
*/

/*!
    \qmlsignal AbstractAxis::drawBorderChanged()
    This signal is emitted when the value of drawBorder changes.
*/

/*!
    \qmlsignal AbstractAxis::ticksColorChanged()
    This signal is emitted when the ticks color changes.
*/

/*!
    \qmlsignal AbstractAxis::tickLabelsColorChanged()
    This signal is emitted when the tick labels color changes.
*/

/*!
    \qmlsignal AbstractAxis::ticksLengthChanged()
    This signal is emitted when the ticks length changes.
*/

/*!
    \qmlsignal AbstractAxis::ticksWidthChanged()
    This signal is emitted when the ticks width changes.
*/

/*!
    \qmlsignal AbstractAxis::ticksCapStyleChanged()
    This signal is emitted when the ticks cap style changes.
*/

/*!
    \qmlsignal AbstractAxis::borderColorChanged()
    This signal is emitted when the border color changes.
*/

/*!
    \qmlsignal AbstractAxis::borderWidthWidthChanged()
    This signal is emitted when the border width changes.
*/

/*!
    \qmlsignal AbstractAxis::borderCapStyleChanged()
    This signal is emitted when the border cap style changes.
*/

/*!
    \qmlsignal AbstractAxis::gridLinesColorChanged()
    This signal is emitted when the tick grid lines color changes.
*/

/*!
    \qmlsignal AbstractAxis::gridLinesWidthChanged()
    This signal is emitted when the grid lines width changes.
*/

/*!
    \qmlsignal AbstractAxis::fontChanged()
    This signal is emitted when the font changes.
*/

/*!
    \qmlsignal AbstractAxis::tickLabelFormatter()
    This signal is emitted when the formatter function changes.
*/

/*!
    \qmlsignal AbstractAxis::paddingChanged()
    This signal is emitted when padding changes.
*/

/*!
    \qmlsignal AbstractAxis::tickSpacingChanged()
    This signal is emitted when tick spacing changes.
*/

/*!
    \qmlsignal AbstractAxis::localeNameChanged()
    This signal is emitted when locale name changes.
*/

/*!
    \qmlsignal AbstractAxis::visibleLogicalMinChanged()
    This signal is emitted when visible logical min changes.
*/

/*!
    \qmlsignal AbstractAxis::visibleLogicalMaxChanged()
    This signal is emitted when visible logical max changes.
*/


/*!
    \qmlmethod string AbstractAxis::logicalToLabel(real logical)
    Converts \a logical value of the axis to the label string.
*/

/*!
    \fn QString QAbstractAxis::logicalToLabel(qreal logical) const = 0
    Converts \a logical value of the axis to the label string.
*/

/*!
    \qmlmethod real AbstractAxis::logicalToCoordinate(real logical)
    Converts \a logical value of the axis to the coordinate in screen pixels.
*/
/*!
    \fn qreal QAbstractAxis::logicalToCoordinate(qreal logical) const = 0
    Converts \a logical value of the axis to the coordinate in screen pixels.
*/

/*!
    \qmlmethod real AbstractAxis::coordinateToLogical(real coordinate)
    Converts \a coordinate  in screen pixels to the logical value of the axis.
*/
/*!
    \fn qreal QAbstractAxis::coordinateToLogical(qreal coordinate) const = 0
    Converts \a coordinate  in screen pixels to the logical value of the axis.
*/

QAbstractAxis::QAbstractAxis(QAbstractAxisPrivate &d, QQuickItem* parent)
    : QAbstractRenderable(d, parent)
{
}

/*!
   Handles series data change of \a series in the range
   from \a leftIndex to \a rightIndex , to update maximum and minimum values
   and so on.
*/
void QAbstractAxis::onSeriesDataChanged(
    QAbstractSeries* series,
    int leftIndex,
    int rightIndex
) {
    Q_D(QAbstractAxis);
    d->onSeriesDataChanged(series, leftIndex, rightIndex);
}

Qt::Alignment QAbstractAxis::ticksAlignment() const
{
    Q_D(const QAbstractAxis);
    return d->ticksAlignment;
}

void QAbstractAxis::setTicksAlignment(Qt::Alignment value)
{
    Q_D(QAbstractAxis);
    d->ticksAlignment = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markBorderDirty(
        QSGNode::DirtyGeometry
    );
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyGeometry
    );
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markLabelsDirty(
        QSGNode::DirtyGeometry
    );
    emit ticksAlignmentChanged();
    update();
}

bool QAbstractAxis::drawTicks() const
{
    Q_D(const QAbstractAxis);
    return d->drawTicks;
}

void QAbstractAxis::setDrawTicks(bool value)
{
    Q_D(QAbstractAxis);
    d->drawTicks = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyGeometry
    );
    emit drawTicksChanged();
    update();
}

bool QAbstractAxis::drawBorder() const
{
    Q_D(const QAbstractAxis);
    return d->drawBorder;
}

void QAbstractAxis::setDrawBorder(bool value)
{
    Q_D(QAbstractAxis);
    d->drawBorder = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markBorderDirty(
        QSGNode::DirtyGeometry
    );
    emit drawBorderChanged();
    update();
}

QColor QAbstractAxis::tickLabelsColor() const
{
    Q_D(const QAbstractAxis);
    return d->tickLabelsColor;
}

void QAbstractAxis::setTickLabelsColor(const QColor& value)
{
    Q_D(QAbstractAxis);
    d->tickLabelsColor = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markLabelsDirty(
        QSGNode::DirtyMaterial
    );
    emit tickLabelsColorChanged();
    update();
}

QColor QAbstractAxis::ticksColor() const
{
    Q_D(const QAbstractAxis);
    return d->ticksColor;
}

void QAbstractAxis::setTicksColor(const QColor& value)
{
    Q_D(QAbstractAxis);
    d->ticksColor = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyMaterial
    );
    emit ticksColorChanged();
    update();
}

qreal QAbstractAxis::ticksWidth() const
{
    Q_D(const QAbstractAxis);
    return d->ticksWidth;
}

void QAbstractAxis::setTicksWidth(qreal value)
{
    Q_D(QAbstractAxis);
    d->ticksWidth = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyGeometry
    );
    emit ticksWidthChanged();
    update();
}

qreal QAbstractAxis::ticksLength() const
{
    Q_D(const QAbstractAxis);
    return d->ticksLength;
}

void QAbstractAxis::setTicksLength(qreal value)
{
    Q_D(QAbstractAxis);
    d->ticksLength = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyGeometry
    );
    emit ticksLengthChanged();
    update();
}

Qt::PenCapStyle QAbstractAxis::ticksCapStyle() const
{
    Q_D(const QAbstractAxis);
    return d->ticksCapStyle;
}

void QAbstractAxis::setTicksCapStyle(Qt::PenCapStyle value)
{
    Q_D(QAbstractAxis);
    d->ticksCapStyle = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markTicksDirty(
        QSGNode::DirtyGeometry
    );
    emit ticksCapStyleChanged();
    update();
}

qreal QAbstractAxis::padding() const
{
    Q_D(const QAbstractAxis);
    return d->padding;
}

void QAbstractAxis::setPadding(qreal value) 
{
    Q_D(QAbstractAxis);
    d->padding = value;
    auto r = qobject_cast<QAbstractAxisRenderer *>(d->renderer());
    r->markTicksDirty(QSGNode::DirtyGeometry);
    r->markLabelsDirty(QSGNode::DirtyGeometry);
    r->markBorderDirty(QSGNode::DirtyGeometry);
    emit paddingChanged();
}

qreal QAbstractAxis::tickSpacing() const
{
    Q_D(const QAbstractAxis);
    return d->tickSpacing;
}

void QAbstractAxis::setTickSpacing(qreal value)
{
    Q_D(QAbstractAxis);
    d->tickSpacing = value;
    auto r = qobject_cast<QAbstractAxisRenderer *>(d->renderer());
    r->markTicksDirty(QSGNode::DirtyGeometry);
    r->markLabelsDirty(QSGNode::DirtyGeometry);
    emit tickSpacingChanged();
}


QColor QAbstractAxis::borderColor() const
{
    Q_D(const QAbstractAxis);
    return d->borderColor;
}

void QAbstractAxis::setBorderColor(const QColor& value)
{
    Q_D(QAbstractAxis);
    d->borderColor = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markBorderDirty(
        QSGNode::DirtyMaterial
    );
    emit borderColorChanged();
    update();
}

qreal QAbstractAxis::borderWidth() const
{
    Q_D(const QAbstractAxis);
    return d->borderWidth;
}

void QAbstractAxis::setBorderWidth(qreal value)
{
    Q_D(QAbstractAxis);
    d->borderWidth = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markBorderDirty(
        QSGNode::DirtyGeometry
    );
    emit borderWidthChanged();
    update();
}

Qt::PenCapStyle QAbstractAxis::borderCapStyle() const
{
    Q_D(const QAbstractAxis);
    return d->borderCapStyle;
}

void QAbstractAxis::setBorderCapStyle(Qt::PenCapStyle value)
{
    Q_D(QAbstractAxis);
    d->borderCapStyle = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markBorderDirty(
        QSGNode::DirtyGeometry
    );
    emit borderCapStyleChanged();
    update();
}

QFont QAbstractAxis::font() const
{
    Q_D(const QAbstractAxis);
    return d->font;
}

void QAbstractAxis::setFont(const QFont& value)
{
    Q_D(QAbstractAxis);
    d->font = value;
    d->fontMetrics = QFontMetricsF(value);
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markLabelsDirty(
        QSGNode::DirtyGeometry
    );
    emit fontChanged();
    update();
}

const QJSValue& QAbstractAxis::tickLabelFormatter() const
{
    Q_D(const QAbstractAxis);
    return d->tickLabelFormatter;
}

void QAbstractAxis::setTickLabelFormatter(const QJSValue& value)
{
    Q_D(QAbstractAxis);
    d->tickLabelFormatter = value;
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markLabelsDirty(
        QSGNode::DirtyGeometry
    );
    emit tickLabelFormatterChanged();
    update();
}

QString QAbstractAxis::localeName() const
{
    Q_D(const QAbstractAxis);
    return d->locale.name();
}

void QAbstractAxis::setLocaleName(const QString& value)
{
    Q_D(QAbstractAxis);
    d->locale = QLocale(value);
    qobject_cast<QAbstractAxisRenderer *>(d->renderer())->markLabelsDirty(
        QSGNode::DirtyGeometry
    );
    emit localeNameChanged();
    update();
}

const QLocale& QAbstractAxis::locale() const
{
    Q_D(const QAbstractAxis);
    return d->locale;
}

QColor QAbstractAxis::gridLinesColor() const
{
    Q_D(const QAbstractAxis);
    return d->gridLinesColor;
}

void QAbstractAxis::setGridLinesColor(const QColor& value)
{
    Q_D(QAbstractAxis);
    d->gridLinesColor = value;
    emit gridLinesColorChanged();
}

qreal QAbstractAxis::gridLinesWidth() const
{
    Q_D(const QAbstractAxis);
    return d->gridLinesWidth;
}

void QAbstractAxis::setGridLinesWidth(qreal value)
{
    Q_D(QAbstractAxis);
    d->gridLinesWidth = value;
    emit gridLinesWidthChanged();
}

/*!
    \qmlmethod void AbstractAxis::pan(real offset)
    Pans the visible range of the axis by \a offset in screen pixels.
*/
/*!
    Pans the visible range of the axis by \a offset in screen pixels.
*/
void QAbstractAxis::pan(qreal offset)
{
    Q_D(QAbstractAxis);
    d->pan(offset);
    emit visibleLogicalRangeChanged();
}

/*!
    \qmlmethod void AbstractAxis::zoom(real scale, real position)
    Zooms the visible range of the axis by \a scale multiplier at \a position .
*/
/*!
    Zooms the visible range of the axis by \a scale multiplier at \a position .
*/
void QAbstractAxis::zoom(qreal scale, qreal position)
{
    Q_D(QAbstractAxis);
    d->zoom(scale, position);
    emit visibleLogicalRangeChanged();
}

qreal QAbstractAxis::visibleLogicalMin() const {
    Q_D(const QAbstractAxis);
    return d->visibleLogicalMin();
}

void QAbstractAxis::setVisibleLogicalMin(qreal value) {
    Q_D(QAbstractAxis);
    d->setVisibleLogicalMin(value);
    emit visibleLogicalMinChanged();
}

qreal QAbstractAxis::visibleLogicalMax() const {
    Q_D(const QAbstractAxis);
    return d->visibleLogicalMax();
}

void QAbstractAxis::setVisibleLogicalMax(qreal value) {
    Q_D(QAbstractAxis);
    d->setVisibleLogicalMax(value);
    emit visibleLogicalMaxChanged();
}

/*!
    \qmlmethod void AbstractAxis::setVisibleLogicalRange(real min, real max)
    Scales the visible range to the range from \a min to \a max logical values.
*/
/*!
    Scales the visible range to the range from \a min to \a max logical values.
*/
void QAbstractAxis::setVisibleLogicalRange(qreal min, qreal max)
{
    Q_D(QAbstractAxis);
    d->setVisibleLogicalRange(min, max);
    emit visibleLogicalMinChanged();
    emit visibleLogicalMaxChanged();
    emit visibleLogicalRangeChanged();
}


QAbstractAxisPrivate::QAbstractAxisPrivate(QAbstractAxis* q)
    : QAbstractRenderablePrivate(q)
    , drawTicks(true)
    , drawBorder(true)
    , tickLabelsColor("#787878")
    , ticksColor("#787878")
    , ticksWidth(1)
    , ticksLength(4)
    , padding(4)
    , tickSpacing(5)
    , borderColor("#787878")
    , borderWidth(1)
    , fontMetrics(font)
    , gridLinesColor(QColor())
    , gridLinesWidth(qQNaN())
{
}

void QAbstractAxisPrivate::addSeries(QPointer<QAbstractSeries> series)
{
    auto index = seriesList.indexOf(series);
    if (index < 0 && !series.isNull()) {
        seriesList.append(series);
        auto mapper = series->modelMapper();
        Q_Q(QAbstractAxis);
        // TODO: check call order, series should update their
        // saved min max first, probably add series own data upate signal
        // and emit it after series updated, which may be redundant
        QObject::connect(
            mapper, &QAbstractModelMapper::dataChanged,
            q, &QAbstractAxis::onSeriesDataChanged);
        onSeriesChanged();
    }
}

void QAbstractAxisPrivate::removeSeries(QPointer<QAbstractSeries> series)
{
    auto index = seriesList.indexOf(series);
    if (index > -1) {
        seriesList.removeAll(series);
        auto mapper = series->modelMapper();
        Q_Q(QAbstractAxis);
        QObject::disconnect(mapper, nullptr, q, nullptr);
        onSeriesChanged();
    }
}

qreal QAbstractAxisPrivate::mapRanges(
    qreal v,
    qreal outMin,
    qreal outMax,
    qreal inMin,
    qreal inMax
) const {
    return (v - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

QT_END_NAMESPACE
