// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "modelmappers.h"
#include "modelmappers_p.h"
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

/*!
    \class QAbstractModelMapper
    \inheaderfile datamodel/odelmappers.h
    \inmodule QtTimeSeriesCharts
    \brief Base class for all model mapper types.

    Specific inherited classes are used instead of the base class.
    It is used to connect models to series. It maps model fields to
    corresponding vales recognisable by series to render data and connects
    model signals to rerender series on data updates. It also provides
    a universal interface to access the data rendered by series.
*/

/*!
    \qmltype AbstractModelMapper
    \nativetype QAbstractModelMapper
    \inqmlmodule QtTimeSeriesCharts
    \brief Base type for all model mapper types.

    Specific inherited classes are used instead of the base class.
    It is used to connect models to series. It maps model fields to
    corresponding vales recognisable by series to render data and connects
    model signals to rerender series on data updates. It also provides
    a universal interface to access the data rendered by series.
*/

/*!
    \property QAbstractModelMapper::model
    \brief A model connected to the series via this mapper.

    Specifies the the model to connect to the series.
*/
/*!
    \qmlproperty QAbstractItemModel* AbstractModelMapper::model
    \brief A model connected to the series via this mapper.

    Specifies the the model to connect to the series.
*/

/*!
    \property QAbstractModelMapper::orientation
    \brief The orientation of the model data.

    Specifies the the orientation of the model data.
    If it is \l {Qt::Orientation} {Qt::Vertical}, data items are arranged
    in the series of rows with columns for time, value, etc.
*/
/*!
    \qmlproperty Qt::Orientation AbstractModelMapper::orientation
    \brief The orientation of the model data.

    Specifies the the orientation of the model data.
    If it is \l {Qt::Orientation} {Qt.Vertical}, data items are arranged
    in the series of rows with columns for time, value, etc.

    The orientation can be one of:
    \value Qt.Horizontal
    \value Qt.Vertical The default
*/

/*!
    \property QAbstractModelMapper::dateTimeIndex
    \brief The index of a row or a column containing time data.

    Specifies the index of a row or a column containing time data.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int AbstractModelMapper::dateTimeIndex
    \brief The index of a row or a column containing time data.

    Specifies the index of a row or a column containing time data.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \qmlsignal AbstractModelMapper::modelChanged()
    This signal is emitted when model changes.
*/

/*!
    \qmlsignal AbstractModelMapper::orientationChanged()
    This signal is emitted when orientation changes.
*/

/*!
    \qmlsignal AbstractModelMapper::dateTimeIndexChanged()
    This signal is emitted when the index of time data changes.
*/

QAbstractModelMapper::QAbstractModelMapper(
    QAbstractModelMapperPrivate &d,
    QObject *parent
)
    : QObject(parent)
    , d_ptr(&d)
{
}

QAbstractModelMapper::~QAbstractModelMapper() {}

QAbstractItemModel* QAbstractModelMapper::model() const
{
    Q_D(const QAbstractModelMapper);
    return d->model;
}

void QAbstractModelMapper::setModel(QAbstractItemModel* model)
{
    Q_D(QAbstractModelMapper);

    if (d->model) {
        emit dataChanged(d->series, 0, 0);
        disconnect(d->model, nullptr, this, nullptr);
    }

    d->model = model;

    if (d->model) {
        connect(
            d->model, &QAbstractItemModel::modelReset,
            this, &QAbstractModelMapper::onModelAmended
        );
        connect(
            d->model, &QAbstractItemModel::layoutChanged,
            this, &QAbstractModelMapper::onModelAmended
        );
        connect(
            d->model, &QAbstractItemModel::dataChanged,
            this, &QAbstractModelMapper::onDataChanged
        );
        connect(
            d->model, &QAbstractItemModel::columnsInserted,
            this, &QAbstractModelMapper::onColumnsInserted
        );
        connect(
            d->model, &QAbstractItemModel::columnsRemoved,
            this, &QAbstractModelMapper::onColumnsRemoved
        );
        connect(
            d->model, &QAbstractItemModel::rowsInserted,
            this, &QAbstractModelMapper::onRowsInserted
        );
        connect(
            d->model, &QAbstractItemModel::rowsRemoved,
            this, &QAbstractModelMapper::onRowsRemoved
        );
        connect(
            d->model, &QAbstractItemModel::rowsAboutToBeRemoved,
            this, &QAbstractModelMapper::onRowsAboutToBeRemoved
        );
        connect(
            d->model, &QAbstractItemModel::columnsAboutToBeRemoved,
            this, &QAbstractModelMapper::onColumnsAboutToBeRemoved
        );
        connect(
            d->model, &QAbstractItemModel::destroyed,
            this, &QAbstractModelMapper::onModelDestroyed
        );
    }
    emit modelChanged();
}


Qt::Orientation QAbstractModelMapper::orientation() const
{
    Q_D(const QAbstractModelMapper);
    return d->orientation;
}


void QAbstractModelMapper::setOrientation(Qt::Orientation orientation)
{
    Q_D(QAbstractModelMapper);
    d->orientation = orientation;
    emit orientationChanged();
    emit modelAltered();
}


int QAbstractModelMapper::dateTimeIndex() const
{
    Q_D(const QAbstractModelMapper);
    return d->dateTimeIndex;
}


void QAbstractModelMapper::setDateTimeIndex(int index)
{
    Q_D(QAbstractModelMapper);
    if (!d->validateIndex(index, d->dateTimeIndex))
        return;
    d->dateTimeIndex = index;
    emit dateTimeIndexChanged();
}

/*!
    Sets a \a series to whom a model will be connected.
    It is used internally by series. Series instances
    create their correpsonding mappers automatiacally.
*/
void QAbstractModelMapper::setSeries(QAbstractSeries* series)
{
    Q_D(QAbstractModelMapper);
    d->series = series;
}

/*!
    \qmlmethod int QAbstractModelMapper::size()
    Returns the number of entries in the model.
*/
/*!
    Returns the number of entries in the model.
*/
int QAbstractModelMapper::size() const
{
    Q_D(const QAbstractModelMapper);
    const auto& model = d->model;
    const auto& ghostData = d->ghostData;
    if (!model)
        return 0;

    if (!ghostData.empty()) {
        return ghostData.count();
    } else {
        return d->orientation == Qt::Vertical
            ? model->rowCount()
            : model->columnCount();
    }
}

/*!
    Returns \c true if the number of entries in the model equals 0.
*/
bool QAbstractModelMapper::empty() const
{
    return size() <= 0;
}

/*!
    Returns \c true if the value of the model entry at \a index is not finite.
*/
bool QAbstractModelMapper::isItemEmpty(int index) const
{
    return !qIsFinite(value(index));
}

/*!
    \qmlmethod date QAbstractModelMapper::dateTime(int index)
    Returns the time data of the model entry at \a index.
*/
/*!
    Returns the time data of the model entry at \a index.
*/
QDateTime QAbstractModelMapper::dateTime(int index) const
{
    Q_D(const QAbstractModelMapper);

    if (!d->validateModelAccess(index))
        return QDateTime();

    if (!d->validateFieldIndex(d->dateTimeIndex))
        return QDateTime();

    auto data = getData(index, d->dateTimeIndex);
    if (!data.canConvert<QDateTime>()) {
        if (data.canConvert<qint64>()) {
            return QDateTime::fromMSecsSinceEpoch(
                data.value<qint64>(),
                QTimeZone::UTC
            );
        } else {
            qmlWarning(this) << "Can't convert data to QDateTime or qlonglong (milliseconds timestamp) at "
                << index << ", "
                << d->dateTimeIndex << " for series "
                << static_cast<const void*>(d->series);
            return QDateTime();
        }
    }
    return data.toDateTime().toTimeZone(QTimeZone::UTC);
}


/*!
    Handles the signal when model structure is modified.
*/
void QAbstractModelMapper::onModelAmended()
{
    Q_D(QAbstractModelMapper);
    emit dataChanged(d->series, 0, 0);
}

/*!
    Returns qreal value of a model at \a dataIndex and \a valueIndex
    if it can be converted to qreal.
*/
qreal QAbstractModelMapper::modelValue(int dataIndex, int valueIndex) const
{
    Q_D(const QAbstractModelMapper);

    if (!d->validateModelAccess(dataIndex))
        return qQNaN();

    if (!d->validateFieldIndex(valueIndex))
        return qQNaN();

    auto data = getData(dataIndex, valueIndex);
    bool ok;
    qreal result = data.toReal(&ok);
    if (!ok) {
        qmlWarning(this) << "Can't convert data to qreal at "
            << dataIndex << ", "
            << valueIndex << " for series "
            << static_cast<const void*>(d->series);
        return qQNaN();
    }
    return result;
}

/*!
    Creates a QModelIndex at \a dataIndex and \a valueIndex
    of the connected model.
*/
QModelIndex QAbstractModelMapper::modelIndex(int dataIndex, int valueIndex) const
{
    Q_D(const QAbstractModelMapper);
    return d->orientation == Qt::Vertical
        ? d->model->index(dataIndex, valueIndex)
        : d->model->index(valueIndex, dataIndex);
}


/*!
    Creates a QVariant value of the model at \a dataIndex and \a valueIndex.
*/
QVariant QAbstractModelMapper::getData(int dataIndex, int valueIndex) const
{
    Q_D(const QAbstractModelMapper);

    const auto& ghostData = d->ghostData;
    if (!ghostData.empty())
        return ghostData[dataIndex][valueIndex];
    else
        return d->model->data(modelIndex(dataIndex, valueIndex));
}

/*!
    Handles model's data change signals in the range
    from \a topLeft to \a bottomRight indices with \a roles
    and reemits its own dataChanged signal.
*/
void QAbstractModelMapper::onDataChanged(
    const QModelIndex &topLeft,
    const QModelIndex &bottomRight,
    const QList<int> &roles
) {
    Q_D(QAbstractModelMapper);

    int leftIndex = d->orientation == Qt::Vertical
        ? topLeft.row()
        : topLeft.column();
    int rightIndex = d->orientation == Qt::Vertical
        ? bottomRight.row()
        : bottomRight.column();
    emit dataChanged(d->series, leftIndex, rightIndex);
}

/*!
    Handles model's columns inseted signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onColumnsInserted(
    const QModelIndex &parent,
    int first,
    int last
) {
    if (orientation() == Qt::Vertical)
        emit modelAltered();
}

/*!
    Handles model's columns removed signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onColumnsRemoved(
    const QModelIndex &parent,
    int first,
    int last
) {
    Q_D(QAbstractModelMapper);
    if (d->orientation == Qt::Horizontal)
        emit dataChanged(d->series, first, last);
    else if (d->orientation == Qt::Vertical)
        emit modelAltered();
}

/*!
    Handles model's rows inseted signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onRowsInserted(
    const QModelIndex &parent,
    int first,
    int last
) {
    if (orientation() == Qt::Horizontal)
        emit modelAltered();
}

/*!
    Handles model's rows removed signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onRowsRemoved(
    const QModelIndex &parent,
    int first,
    int last
) {
    Q_D(QAbstractModelMapper);
    if (d->orientation == Qt::Vertical)
        emit dataChanged(d->series, first, last);
    else if (d->orientation == Qt::Horizontal)
        emit modelAltered();
}

/*!
    Handles model's columns removal signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onColumnsAboutToBeRemoved(
    const QModelIndex &parent,
    int first,
    int last
) {
    Q_D(QAbstractModelMapper);
    if (d->orientation == Qt::Horizontal) {
        fillGhostData(first, last);
        dataAboutToBeRemoved(d->series, first, last);
    }
}

/*!
    Handles model's rows removal signal
    in the range from \a first to \a last with \a parent index.
*/
void QAbstractModelMapper::onRowsAboutToBeRemoved(
    const QModelIndex &parent,
    int first,
    int last
) {
    Q_D(QAbstractModelMapper);
    if (d->orientation == Qt::Vertical) {
        fillGhostData(first, last);
        dataAboutToBeRemoved(d->series, first, last);
    }
}

/*!
    Returns \c true if data ghosting is enabled.
*/
bool QAbstractModelMapper::dataGhosting() const
{
    Q_D(const QAbstractModelMapper);
    return d->dataGhosting;
}

/*!
    Enables data ghosting if \a value is \c true.
    Gosting is a trick for the animation, when data is removed,
    model mapper copies the data and holds it until animation ends
    and calls clearGhostData() to to remove the temporary data.

    \sa clearGhostData()
*/
void QAbstractModelMapper::setDataGhosting(bool value)
{
    Q_D(QAbstractModelMapper);
    d->dataGhosting = value;
}

/*!
    Removes the data temporarily saved for animation.

    \sa setDataGhosting()
*/
void QAbstractModelMapper::clearGhostData()
{
    Q_D(QAbstractModelMapper);
    int first = d->ghostLeftIndex;
    int last = d->ghostRightIndex;
    d->ghostData.clear();
    d->ghostLeftIndex = -1;
    d->ghostRightIndex = -1;
    emit dataChanged(d->series, first, last);
}

/*!
    Saves the data in the range from \a first to \a last
    to keep it temporarily for animation.

    \sa setDataGhosting()
*/
void QAbstractModelMapper::fillGhostData(int first, int last)
{
    if (!dataGhosting())
        return;

    Q_D(QAbstractModelMapper);
    auto& model = d->model;

    int dataEntriesCount = d->orientation == Qt::Vertical
        ? model->rowCount()
        : model->columnCount();
    int valuesEntriesCount = d->orientation == Qt::Vertical
        ? model->columnCount()
        : model->rowCount();
    for (int i = 0; i < dataEntriesCount; i++) {
        QVariantList data;
        for (int j = 0; j < valuesEntriesCount; j++) {
            data.push_back(model->data(modelIndex(i, j)));
        }
        d->ghostData.insert(i, data);
    }
    d->ghostLeftIndex = first;
    d->ghostRightIndex = last;
}

/*!
    Handles destruction of a model.
*/
void QAbstractModelMapper::onModelDestroyed()
{
    Q_D(QAbstractModelMapper);
    d->model = nullptr;
}


QAbstractModelMapperPrivate::QAbstractModelMapperPrivate(QAbstractModelMapper* q)
    : q_ptr(q)
    , model(nullptr)
    , series(nullptr)
    , orientation(Qt::Vertical)
    , dateTimeIndex(-1)
    , dataGhosting(true)
{}

QString QAbstractModelMapperPrivate::indexWarning(
    const QString& indexName,
    int index
) const {
    return QString(
        "the %1 is already set to the same value: %2. "
        "Leaving the index unchanged"
    ).arg(indexName).arg(index);
}

bool QAbstractModelMapperPrivate::validateIndex(int newIndex, int currentIndex) const
{
    Q_Q(const QAbstractModelMapper);

    if (newIndex == dateTimeIndex) {
        qmlWarning(q) << indexWarning("dateTimeIndex", newIndex);
        return false;
    }
    if (newIndex == currentIndex)
        return false;
    return true;
}

int QAbstractModelMapperPrivate::recordCount() const
{
    if (!model)
        return 0;

    if (!ghostData.empty())
        return ghostData.size();
    else
        return orientation == Qt::Vertical
            ? model->rowCount()
            : model->columnCount();
}

int QAbstractModelMapperPrivate::fieldCount() const
{
    if (!model)
        return 0;
    return orientation == Qt::Vertical
        ? model->columnCount()
        : model->rowCount();
}

bool QAbstractModelMapperPrivate::validateModelAccess(int recordIndex) const
{
    Q_Q(const QAbstractModelMapper);
    if (!model) {
        qmlWarning(q) << "the mapper has no model assigned to it";
        return false;
    }
    if (recordIndex < 0 || recordIndex >= recordCount()) {
        qmlWarning(q) << "index " << recordIndex << " is out of range";
        return false;
    }
    return true;
}

bool QAbstractModelMapperPrivate::validateFieldIndex(int fieldIndex) const
{
    Q_Q(const QAbstractModelMapper);
    if (!model) {
        qmlWarning(q) << "the mapper has no model assigned to it";
        return false;
    }
    if (fieldIndex < -1 || fieldIndex >= fieldCount()) {
        qmlWarning(q) << "the index " << fieldIndex <<
            " of the row/column containing data is out of range";
        return false;
    }
    return true;
}

/*!
    \class QValueModelMapper
    \inheaderfile datamodel/modelmappers.h
    \inmodule QtTimeSeriesCharts
    \brief Connects a model to QValueSeries.

    It connects a model to QValueSeries. It expect from a model to contain
    items with time and floating number value.
*/

/*!
    \qmltype ValueModelMapper
    \nativetype QValueModelMapper
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractModelMapper
    \brief Connects a model to ValueSeries.

    It connects a model to ValueSeries. It expect from a model to contain
    items with time and floating number value.
*/

/*!
    \property QValueModelMapper::valueIndex
    \brief The index of a row or a column containing floating point number data.

    Specifies the index of a row or a column containing floating point number data.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int ValueModelMapper::valueIndex
    \brief The index of a row or a column containing floating point number data.

    Specifies the index of a row or a column containing floating point number data.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \qmlsignal ValueModelMapper::valueIndexChanged()
    This signal is emitted when the index of value data changes.
*/

QValueModelMapper::QValueModelMapper(QValueModelMapperPrivate &d, QObject *parent)
    : QAbstractModelMapper(d, parent)
{
    // construction code here
}

QValueModelMapper::QValueModelMapper(QObject* parent)
    : QValueModelMapper(*new QValueModelMapperPrivate(this), parent)
{
}

/*!
    \qmlmethod real QValueModelMapper::value(int index)
    Returns the primary value of the model entry at \a index.
*/
/*!
    Returns the primary value of the model entry at \a index.
*/
qreal QValueModelMapper::value(int index) const
{
    Q_D(const QValueModelMapper);
    return modelValue(index, d->valueIndex);
}

int QValueModelMapper::valueIndex() const
{
    Q_D(const QValueModelMapper);
    return d->valueIndex;
}

void QValueModelMapper::setValueIndex(int index)
{
    Q_D(QValueModelMapper);
    if (!d->validateIndex(index, d->valueIndex))
        return;
    d->valueIndex = index;
    emit valueIndexChanged();
}

QValueModelMapperPrivate::QValueModelMapperPrivate(QValueModelMapper* q)
    : QAbstractModelMapperPrivate(q)
    , valueIndex(-1)
{
}

bool QValueModelMapperPrivate::validateIndex(int newIndex, int currentIndex) const
{
    Q_Q(const QValueModelMapper);

    if (newIndex == valueIndex) {
        qmlWarning(q) << indexWarning("valueIndex", newIndex);
        return false;
    }
    return QAbstractModelMapperPrivate::validateIndex(newIndex, currentIndex);
}

/*!
    \class QColorModelMapper
    \inheaderfile datamodel/modelmappers.h
    \inmodule QtTimeSeriesCharts
    \brief Connects a model to QColorSeries.

    It connects a model to QColorSeries. It expect from a model to contain
    items with time, floating number value and color data.
*/

/*!
    \qmltype ColorModelMapper
    \nativetype QColorModelMapper
    \inqmlmodule QtTimeSeriesCharts
    \inherits ValueModelMapper
    \brief Connects a model to ColorSeries.

    It connects a model to ColorSeries. It expect from a model to contain
    items with time, floating number value and color data.
*/

/*!
    \property QColorModelMapper::colorIndex
    \brief The index of a row or a column containing color data.

    Specifies the index of a row or a column containing color data.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int ColorModelMapper::colorIndex
    \brief The index of a row or a column containing color data.

    Specifies the index of a row or a column containing color data.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \qmlsignal ColorModelMapper::colorIndexChanged()
    This signal is emitted when the index of color data changes.
*/

QColorModelMapper::QColorModelMapper(QObject* parent)
    : QValueModelMapper(*new QColorModelMapperPrivate(this), parent)
{
}

/*!
    \qmlmethod color QColorModelMapper::color(int index)
    Returns the color data of the model entry at \a index.
*/
/*!
    Returns the color data of the model entry at \a index.
*/
QColor QColorModelMapper::color(int index) const
{
    Q_D(const QColorModelMapper);

    if (!d->validateModelAccess(index))
        return QColor();

    if (!d->validateFieldIndex(d->colorIndex))
        return QColor();

    auto data = getData(index, d->colorIndex);
    if (!data.canConvert<QColor>()) {
        qmlWarning(this) << "Can't convert data to QColor at "
            << index << ", " << d->colorIndex << " for series "
            << static_cast<const void*>(d->series);
        return QColor();
    }
    return data.value<QColor>();
}

int QColorModelMapper::colorIndex() const
{
    Q_D(const QColorModelMapper);
    return d->colorIndex;
}

void QColorModelMapper::setColorIndex(int index)
{
    Q_D(QColorModelMapper);
    if (!d->validateIndex(index, d->colorIndex))
        return;
    d->colorIndex = index;
    emit colorIndexChanged();
}

QColorModelMapperPrivate::QColorModelMapperPrivate(QColorModelMapper* q)
    : QValueModelMapperPrivate(q)
    , colorIndex(-1)
{
}

bool QColorModelMapperPrivate::validateIndex(int newIndex, int currentIndex) const
{
    Q_Q(const QColorModelMapper);

    if (newIndex == colorIndex) {
        qmlWarning(q) << indexWarning("colorIndex", newIndex);
        return false;
    }
    return QValueModelMapperPrivate::validateIndex(newIndex, currentIndex);
}

/*!
    \class QBandModelMapper
    \inheaderfile datamodel/modelmappers.h
    \inmodule QtTimeSeriesCharts
    \brief Connects a model to QBandSeries.

    It connects a model to QBandSeries. It expect from a model to contain
    items with time and floating number value.
*/

/*!
    \qmltype BandModelMapper
    \nativetype QBandModelMapper
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractModelMapper
    \brief Connects a model to BandSeries.

    It connects a model to BandSeries. It expect from a model to contain
    items with time and two floating number values: upper and lower.
*/

/*!
    \property QBandModelMapper::upperIndex
    \brief The index of a row or a column containing data for upper value.

    Specifies the index of a row or a column containing
    floating point number data for upper value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int BandModelMapper::upperIndex
    \brief The index of a row or a column containing data for upper value.

    Specifies the index of a row or a column containing
    floating point number data for upper value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \property QBandModelMapper::lowerIndex
    \brief The index of a row or a column containing data for lower value.

    Specifies the index of a row or a column containing
    floating point number data for lower value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int BandModelMapper::lowerIndex
    \brief The index of a row or a column containing data for lower value.

    Specifies the index of a row or a column containing
    floating point number data for lower value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \qmlsignal BandModelMapper::upperIndexChanged()
    This signal is emitted when the index of upper value data changes.
*/

/*!
    \qmlsignal BandModelMapper::lowerIndexChanged()
    This signal is emitted when the index of lower value data changes.
*/

QBandModelMapper::QBandModelMapper(QObject* parent)
    : QAbstractModelMapper(*new QBandModelMapperPrivate(this), parent)
{
}

/*!
    \qmlmethod real QBandModelMapper::value(int index)
    Returns the primary value of the model entry at \a index,
    which is equal to the upper value at the same index.
*/
/*!
    Returns the primary value of the model entry at \a index,
    which is equal to the upper value at the same index.
*/
qreal QBandModelMapper::value(int index) const
{
    return upper(index);
}

/*!
    \reimp
*/
bool QBandModelMapper::isItemEmpty(int index) const
{
    return qIsNaN(upper(index)) || qIsNaN(lower(index));
}

/*!
    \qmlmethod real QBandModelMapper::upper(int index)
    Returns the upper value of the model entry at \a index .
*/
/*!
    Returns the upper value of the model entry at \a index .
*/
qreal QBandModelMapper::upper(int index) const
{
    Q_D(const QBandModelMapper);
    return modelValue(index, d->upperIndex);
}

/*!
    \qmlmethod real QBandModelMapper::lower(int index)
    Returns the lower value of the model entry at \a index .
*/
/*!
    Returns the lower value of the model entry at \a index .
*/
qreal QBandModelMapper::lower(int index) const
{
    Q_D(const QBandModelMapper);
    return modelValue(index, d->lowerIndex);
}

int QBandModelMapper::upperIndex() const
{
    Q_D(const QBandModelMapper);
    return d->upperIndex;
}

void QBandModelMapper::setUpperIndex(int index)
{
    Q_D(QBandModelMapper);
    if (!d->validateIndex(index, d->upperIndex))
        return;
    d->upperIndex = index;
    emit upperIndexChanged();
}

int QBandModelMapper::lowerIndex() const
{
    Q_D(const QBandModelMapper);
    return d->lowerIndex;
}

void QBandModelMapper::setLowerIndex(int index)
{
    Q_D(QBandModelMapper);
    if (!d->validateIndex(index, d->lowerIndex))
        return;
    d->lowerIndex = index;
    emit lowerIndexChanged();
}

QBandModelMapperPrivate::QBandModelMapperPrivate(QBandModelMapper* q)
    : QAbstractModelMapperPrivate(q)
    , upperIndex(-1)
    , lowerIndex(-1)
{
}

bool QBandModelMapperPrivate::validateIndex(int newIndex, int currentIndex) const
{
    Q_Q(const QBandModelMapper);

    if (newIndex == upperIndex) {
        qmlWarning(q) << indexWarning("upperIndex", newIndex);
        return false;
    }
    if (newIndex == lowerIndex) {
        qmlWarning(q) << indexWarning("lowerIndex", newIndex);
        return false;
    }
    return QAbstractModelMapperPrivate::validateIndex(newIndex, currentIndex);
}

/*!
    \class QOhlcModelMapper
    \inheaderfile datamodel/modelmappers.h
    \inmodule QtTimeSeriesCharts
    \brief Connects a model to QOhlcSeries.

    It connects a model to QOhlcSeries. It expect from a model to contain
    items with time and 4 floating number values: open, low, high and close.
*/

/*!
    \qmltype OhlcModelMapper
    \nativetype QOhlcModelMapper
    \inqmlmodule QtTimeSeriesCharts
    \inherits AbstractModelMapper
    \brief Connects a model to OhlcSeries.

    It connects a model to OhlcSeries. It expect from a model to contain
    items with time and 4 floating number values: open, low, high and close.
*/

/*!
    \property QOhlcModelMapper::openIndex
    \brief The index of a row or a column containing data for open value.

    Specifies the index of a row or a column containing
    floating point number data for open value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int OhlcModelMapper::openIndex
    \brief The index of a row or a column containing data for open value.

    Specifies the index of a row or a column containing
    floating point number data for open value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \property QOhlcModelMapper::highIndex
    \brief The index of a row or a column containing data for high value.

    Specifies the index of a row or a column containing
    floating point number data for high value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int OhlcModelMapper::highIndex
    \brief The index of a row or a column containing data for high value.

    Specifies the index of a row or a column containing
    floating point number data for high value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \property QOhlcModelMapper::lowIndex
    \brief The index of a row or a column containing data for low value.

    Specifies the index of a row or a column containing
    floating point number data for low value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int OhlcModelMapper::lowIndex
    \brief The index of a row or a column containing data for low value.

    Specifies the index of a row or a column containing
    floating point number data for low value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \property QOhlcModelMapper::closeIndex
    \brief The index of a row or a column containing data for close value.

    Specifies the index of a row or a column containing
    floating point number data for close value.
    If the orientation is \l {Qt::Orientation} {Qt::Vertical}, the value
    of this property sets the index of the column in the model.
*/
/*!
    \qmlproperty int OhlcModelMapper::closeIndex
    \brief The index of a row or a column containing data for close value.

    Specifies the index of a row or a column containing
    floating point number data for close value.
    If the orientation is \l {Qt::Orientation} {Qt.Vertical}, the value
    of this property sets the index of the column in the model.
*/

/*!
    \qmlsignal OhlcModelMapper::openIndexChanged()
    This signal is emitted when the index of open value data changes.
*/

/*!
    \qmlsignal OhlcModelMapper::highIndexChanged()
    This signal is emitted when the index of high value data changes.
*/

/*!
    \qmlsignal OhlcModelMapper::lowIndexChanged()
    This signal is emitted when the index of low value data changes.
*/

/*!
    \qmlsignal OhlcModelMapper::closeIndexChanged()
    This signal is emitted when the index of close value data changes.
*/

QOhlcModelMapper::QOhlcModelMapper(QObject* parent)
    : QAbstractModelMapper(*new QOhlcModelMapperPrivate(this), parent)
{
}

/*!
    \qmlmethod real QOhlcModelMapper::value(int index)
    Returns the primary value of the model entry at \a index,
    which is equal to the close value at the same index.
*/
/*!
    Returns the primary value of the model entry at \a index,
    which is equal to the close value at the same index.
*/
qreal QOhlcModelMapper::value(int index) const
{
    return close(index);
}

/*!
    \reimp
*/
bool QOhlcModelMapper::isItemEmpty(int index) const
{
    return qIsNaN(close(index))
        || qIsNaN(open(index))
        || qIsNaN(high(index))
        || qIsNaN(low(index));
}

/*!
    \qmlmethod real QOhlcModelMapper::open(int index)
    Returns the open value of the model entry at \a index .
*/
/*!
    Returns the open value of the model entry at \a index .
*/
qreal QOhlcModelMapper::open(int index) const
{
    Q_D(const QOhlcModelMapper);
    return modelValue(index, d->openIndex);
}

/*!
    \qmlmethod real QOhlcModelMapper::high(int index)
    Returns the high value of the model entry at \a index .
*/
/*!
    Returns the high value of the model entry at \a index .
*/
qreal QOhlcModelMapper::high(int index) const
{
    Q_D(const QOhlcModelMapper);
    return modelValue(index, d->highIndex);
}

/*!
    \qmlmethod real QOhlcModelMapper::low(int index)
    Returns the low value of the model entry at \a index .
*/
/*!
    Returns the low value of the model entry at \a index .
*/
qreal QOhlcModelMapper::low(int index) const
{
    Q_D(const QOhlcModelMapper);
    return modelValue(index, d->lowIndex);
}

/*!
    \qmlmethod real QOhlcModelMapper::close(int index)
    Returns the close value of the model entry at \a index .
*/
/*!
    Returns the close value of the model entry at \a index .
*/
qreal QOhlcModelMapper::close(int index) const
{
    Q_D(const QOhlcModelMapper);
    return modelValue(index, d->closeIndex);
}

int QOhlcModelMapper::openIndex() const
{
    Q_D(const QOhlcModelMapper);
    return d->openIndex;
}

void QOhlcModelMapper::setOpenIndex(int index)
{
    Q_D(QOhlcModelMapper);
    if (!d->validateIndex(index, d->openIndex))
        return;
    d->openIndex = index;
    emit openIndexChanged();
}

int QOhlcModelMapper::highIndex() const
{
    Q_D(const QOhlcModelMapper);
    return d->highIndex;
}

void QOhlcModelMapper::setHighIndex(int index)
{
    Q_D(QOhlcModelMapper);
    if (!d->validateIndex(index, d->highIndex))
        return;
    d->highIndex = index;
    emit highIndexChanged();
}

int QOhlcModelMapper::lowIndex() const
{
    Q_D(const QOhlcModelMapper);
    return d->lowIndex;
}

void QOhlcModelMapper::setLowIndex(int index)
{
    Q_D(QOhlcModelMapper);
    if (!d->validateIndex(index, d->lowIndex))
        return;
    d->lowIndex = index;
    emit lowIndexChanged();
}

int QOhlcModelMapper::closeIndex() const
{
    Q_D(const QOhlcModelMapper);
    return d->closeIndex;
}

void QOhlcModelMapper::setCloseIndex(int index)
{
    Q_D(QOhlcModelMapper);
    if (!d->validateIndex(index, d->closeIndex))
        return;
    d->closeIndex = index;
    emit closeIndexChanged();
}

QOhlcModelMapperPrivate::QOhlcModelMapperPrivate(QOhlcModelMapper* q)
    : QAbstractModelMapperPrivate(q)
    , openIndex(-1)
    , highIndex(-1)
    , lowIndex(-1)
    , closeIndex(-1)
{
}

bool QOhlcModelMapperPrivate::validateIndex(int newIndex, int currentIndex) const
{
    Q_Q(const QOhlcModelMapper);

    if (newIndex == openIndex) {
        qmlWarning(q) << indexWarning("openIndex", newIndex);
        return false;
    }
    if (newIndex == highIndex) {
        qmlWarning(q) << indexWarning("highIndex", newIndex);
        return false;
    }
    if (newIndex == lowIndex) {
        qmlWarning(q) << indexWarning("lowIndex", newIndex);
        return false;
    }
    if (newIndex == closeIndex) {
        qmlWarning(q) << indexWarning("closeIndex", newIndex);
        return false;
    }
    return QAbstractModelMapperPrivate::validateIndex(newIndex, currentIndex);
}

QT_END_NAMESPACE
