// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#include "qsimpletablemodel.h"
#include "qsimpletablemodel_p.h"

QT_BEGIN_NAMESPACE

/*!
    \class QSimpleTableModel
    \inheaderfile datamodel/qsimpletablemodel.h
    \inmodule QtTimeSeriesCharts
    \brief Provides an editable data model for for time series data.

    QSimpleTableModel is a simple tabular model for reading and writing
    data points from a table of time series data.
*/

/*!
    \qmltype SimpleTableModel
    \nativetype QSimpleTableModel
    \inqmlmodule QtTimeSeriesCharts
    \brief Provides an editable data model for for time series data.

    SimpleTableModel is a simple tabular model for reading and writing
    data points from a table of time series data.
*/


/*!
    \property QSimpleTableModel::columnNames
    \brief The list of names for the header data.

    Specifies the names of the columns for the header of the table.
    The names can be used as a reference to read and write corresponding data.
*/
/*!
    \qmlproperty list SimpleTableModel::columnNames
    \brief The list of names for the header data.

    Specifies the names of the columns for the header of the table.
    The names can be used as a reference to read and write corresponding data.
*/

/*!
    \property QSimpleTableModel::columnCount
    \brief The number of columns in the table.

    The property holds the number of columns in the table.
*/

/*!
    \qmlproperty int SimpleTableModel::columnCount
    \brief The number of columns in the table.

    The property holds the number of columns in the table.
*/
/*!
    \property QSimpleTableModel::rowData
    \brief The list of names for the header data.

    Specifies the data of the table, it is represented as
    a list of lists of QVariant values.
*/
/*!
    \qmlproperty list SimpleTableModel::rowData
    \brief The list of names for the header data.

    Specifies the data of the table, it is represented as
    a list of lists of var values.
*/

/*!
    \property QSimpleTableModel::namedRowData
    \brief The list of names for the header data.

    Specifies the data of the table, it is represented as
    a list of QVariantMap items who hold column names as keys
    and QVariant values.
*/
/*!
    \qmlproperty list SimpleTableModel::namedRowData
    \brief The list of names for the header data.

    Specifies the data of the table, it is represented as
    a list of JS objects who hold column names as keys
    and var values.
*/

/*!
    \property QSimpleTableModel::rowCount
    \brief The number of rows in the table.

    The property holds the number of rows in the table.
*/

/*!
    \qmlproperty int SimpleTableModel::rowCount
    \brief The number of rows in the table.

    The property holds the number of rows in the table.
*/

/*!
    \qmlsignal ChartsAnimation::columnNamesChanged()
    This signal is emitted when the column names change.
*/

/*!
    \qmlsignal ChartsAnimation::columnCountChanged()
    This signal is emitted when the column count changes.
*/

/*!
    \qmlsignal ChartsAnimation::rowDataChanged()
    This signal is emitted when row data changes.
*/

/*!
    \qmlsignal ChartsAnimation::namedRowDataChanged()
    This signal is emitted when named row data changes.
*/

/*!
    \qmlsignal ChartsAnimation::rowCountChanged()
    This signal is emitted when the column count changes.
*/

/*!
    Creates an empty QSimpleTableModel. Sets the parent to \a parent.
*/
QSimpleTableModel::QSimpleTableModel(QObject *parent)
    : QAbstractTableModel(parent)
    , d_ptr(new QSimpleTableModelPrivate(this))
{
}

/*!
    Creates an empty QSimpleTableModel. Creates the header with
    \a columnNames and sets the parent to \a parent.
*/
QSimpleTableModel::QSimpleTableModel(const QStringList& columnNames, QObject *parent)
    : QSimpleTableModel(parent)
{
    setColumnNames(columnNames);
}

QSimpleTableModel::~QSimpleTableModel()
{
}

int QSimpleTableModel::rowCount(const QModelIndex &parent) const
{
    Q_D(const QSimpleTableModel);
    return d->rowData.size();
}

int QSimpleTableModel::columnCount(const QModelIndex &parent) const
{
    Q_D(const QSimpleTableModel);
    return d->columnNames.size();
}

/*!
    \reimp
*/
QVariant QSimpleTableModel::data(const QModelIndex &index, int role) const
{
    Q_D(const QSimpleTableModel);
    return d->data(index, role);
}

/*!
    \reimp
*/
bool QSimpleTableModel::setData(
    const QModelIndex &index,
    const QVariant &value,
    int role
) {
    Q_D(QSimpleTableModel);
    return d->setData(index, value, role);
}

/*!
    \reimp
*/
QVariant QSimpleTableModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role
) const {
    Q_D(const QSimpleTableModel);
    return d->headerData(section, orientation, role);
}

/*!
    \reimp
*/
bool QSimpleTableModel::setHeaderData(
    int section,
    Qt::Orientation orientation,
    const QVariant &value,
    int role
) {
    Q_D(QSimpleTableModel);
    return d->setHeaderData(section, orientation, value, role);
}

/*!
    \reimp
*/
bool QSimpleTableModel::removeRows(int row, int count, const QModelIndex &parent)
{
    Q_D(QSimpleTableModel);
    return d->removeRows(row, count);
}

/*!
    \reimp
*/
bool QSimpleTableModel::insertRows(int row, int count, const QModelIndex &parent)
{
    Q_D(QSimpleTableModel);
    return d->insertRows(row, count);
}

/*!
    \reimp
*/
bool QSimpleTableModel::insertColumns(int column, int count, const QModelIndex &parent)
{
    Q_D(QSimpleTableModel);
    return d->insertColumns(column, count);
}

/*!
    \reimp
*/
bool QSimpleTableModel::removeColumns(int column, int count, const QModelIndex &parent)
{
    Q_D(QSimpleTableModel);
    return d->removeColumns(column, count);
}

QStringList QSimpleTableModel::columnNames() const
{
    Q_D(const QSimpleTableModel);
    return d->columnNames;
}

void QSimpleTableModel::setColumnNames(const QStringList &names)
{
    Q_D(QSimpleTableModel);
    d->setColumnNames(names);
}

QList<QVariantList> QSimpleTableModel::rowData() const
{
    Q_D(const QSimpleTableModel);
    return d->rowData;
}

void QSimpleTableModel::setRowData(const QList<QVariantList> &rows)
{
    Q_D(QSimpleTableModel);
    d->setRowData(rows);
}

QVariantList QSimpleTableModel::namedRowData() const
{
    Q_D(const QSimpleTableModel);
    QVariantList namedRows;
    for (auto& r : d->rowData)
        namedRows.append(d->rowListToRowMap(r));
    return namedRows;
}

void QSimpleTableModel::setNamedRowData(const QVariantList &rows)
{
    Q_D(QSimpleTableModel);

    QList<QVariantList> rowList;
    for (auto& r : rows)
        rowList.append(d->rowMapToRowList(r.toMap()));
    emit namedRowDataChanged();
}

/*!
    \qmlmethod void SimpleTableModel::clear()
    Removes row data and header from the table.
*/
/*!
    Removes row data and header from the table.
*/
void QSimpleTableModel::clear()
{
    clearRows();
    removeColumns(0, columnCount());
}

/*!
    \qmlmethod void SimpleTableModel::clearRows()
    Removes only row data from the table
    while leaving header and column names unchanged.
*/
/*!
    Removes only row data from the table
    while leaving header and column names unchanged.
*/
void QSimpleTableModel::clearRows()
{
    removeRows(0, rowCount());
}

/*!
    \qmlmethod void SimpleTableModel::eraseRows(int row, int count)
    Removes row data from the table starting from \a row,
    \a count  is the number of rows to remove.
    Header and column names stay unchanged.

    \sa insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
/*!
    Removes row data from the table starting from \a row,
    \a count  is the number of rows to remove.
    Header and column names stay unchanged.

    \sa insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
void QSimpleTableModel::eraseRows(int row, int count)
{
    removeColumns(row, count);
}

/*!
    \qmlmethod void SimpleTableModel::insertNamedRowData(int row, list rows)
    Inserts \a rows data into the table at the \a row position.
    The rows data is represented as a list of JS objects
    who hold column names as keys

    \sa eraseRows(), insertRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
/*!
    Inserts \a rows data into the table at the \a row position.
    The rows data is represented as a list of QVariantMap items
    who hold column names as keys and QVariant values.

    \sa eraseRows(), insertRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
void QSimpleTableModel::insertNamedRowData(int row, const QVariantList& rows)
{
    Q_D(QSimpleTableModel);

    QList<QVariantList> rowList;
    for (auto& r : rows) {
        rowList.append(d->rowMapToRowList(r.toMap()));
    }
    d->insertRowData(row, rowList);
    emit namedRowDataChanged();
}

/*!
    \qmlmethod void SimpleTableModel::insertRowData(int row, list rows)
    Inserts \a rows data into the table at the \a row position.
    The rows data is represented as a list of lists of var values.

    \sa eraseRows(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
/*!
    Inserts \a rows data into the table at the \a row position.
    The rows data is represented as a list of lists of QVariant values.

    \sa eraseRows(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
void QSimpleTableModel::insertRowData(int row, const QList<QVariantList>& rows)
{
    Q_D(QSimpleTableModel);
    d->insertRowData(row, rows);
}

/*!
    \qmlmethod void SimpleTableModel::appendNamedRowData(list rows)
    Appends \a rows data to the end of the table.
    The rows data is represented as a list of JS objects
    who hold column names as keys

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), prependRowData(), prependNamedRowData()
*/
/*!
    Appends \a rows data to the end of the table.
    The rows data is represented as a list of QVariantMap items
    who hold column names as keys and QVariant values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), prependRowData(), prependNamedRowData()
*/
void QSimpleTableModel::appendNamedRowData(const QVariantList& rows)
{
    Q_D(QSimpleTableModel);

    QList<QVariantList> rowList;
    for (auto& r : rows) {
        rowList.append(d->rowMapToRowList(r.toMap()));
    }
    d->appendRowData(rowList);
    emit namedRowDataChanged();
}

/*!
    \qmlmethod void SimpleTableModel::appendRowData(list rows)
    Appends \a rows data to the end of the table.
    The rows data is represented as a list of lists of var values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
/*!
    Appends \a rows data to the end of the table.
    The rows data is represented as a list of lists of QVariant values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendNamedRowData(), prependRowData(), prependNamedRowData()
*/
void QSimpleTableModel::appendRowData(const QList<QVariantList>& rows)
{
    Q_D(QSimpleTableModel);
    d->appendRowData(rows);
}

/*!
    \qmlmethod void SimpleTableModel::prependNamedRowData(list rows)
    Prepends \a rows data to the beginning of the table.
    The rows data is represented as a list of JS objects
    who hold column names as keys

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData()
*/
/*!
    Prepends \a rows data to the beginning of the table.
    The rows data is represented as a list of QVariantMap items
    who hold column names as keys and QVariant values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependRowData()
*/
void QSimpleTableModel::prependNamedRowData(const QVariantList& rows)
{
    Q_D(QSimpleTableModel);

    QList<QVariantList> rowList;
    for (auto& r : rows) {
        rowList.append(d->rowMapToRowList(r.toMap()));
    }
    d->prependRowData(rowList);
    emit namedRowDataChanged();
}

/*!
    \qmlmethod void SimpleTableModel::prependRowData(list rows)
    Prepends \a rows data to the beginning of the table.
    The rows data is represented as a list of lists of var values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependNamedRowData()
*/
/*!
    Prepends \a rows data to the beginning of the table.
    The rows data is represented as a list of lists of QVariant values.

    \sa eraseRows(), insertRowData(), insertNamedRowData(), appendRowData(), appendNamedRowData(), prependNamedRowData()
*/
void QSimpleTableModel::prependRowData(const QList<QVariantList>& rows)
{
    Q_D(QSimpleTableModel);
    d->prependRowData(rows);
}

/*!
    \qmlmethod void SimpleTableModel::setData(int row, string columnName, var value)
    Sets \a value for the data located at \a columnName and \a row.
*/
/*!
    Sets \a value for the data located at \a columnName and \a row.
*/
void QSimpleTableModel::setData(
    int row,
    const QString& columnName,
    const QVariant &value
) {
    // TODO move to private class
    if (row < 0 || row >= rowCount())
        return;

    Q_D(QSimpleTableModel);

    int column = d->columnNames.indexOf(columnName);
    if (column < 0 || column >= columnCount())
        return;

    const QModelIndex index(createIndex(row, column));
    setData(index, value);
}

/*!
    \qmlmethod void SimpleTableModel::data(int row, string columnName)
    Reads a value of the data located at \a columnName and \a row.
*/
/*!
    Reads a value of the data located at \a columnName and \a row.
*/
QVariant QSimpleTableModel::data(int row, const QString& columnName)
{
    if (row < 0 || row >= rowCount())
        return QVariant();

    Q_D(QSimpleTableModel);

    int column = d->columnNames.indexOf(columnName);
    if (column < 0 || column >= columnCount())
        return QVariant();

    return d->rowData.at(row).at(column);
}

QSimpleTableModelPrivate::QSimpleTableModelPrivate(QSimpleTableModel *q)
    : q_ptr(q)
{
}

inline std::array<int, 2> QSimpleTableModelPrivate::rowAndColumnFromIndex(
	const QModelIndex &index, int role) const
{
    Q_Q(const QSimpleTableModel);

    const int row = index.row();
    if (row < 0 || row >= rowData.size()) {
        qmlWarning(q) << "The row index " << row << " is out of range";
        return {-1, -1};
    }

    const int column = index.column();
    if (column < 0 || column >= columnNames.size()) {
        qmlWarning(q) << "The column index " << column << " is out of range";
        return {-1, -1};
    }

    if (role != Qt::DisplayRole) {
        qmlWarning(q) << "The model supports only DisplayRole";
        return {-1, -1};
    }
    return {row, column};
}

QVariant QSimpleTableModelPrivate::data(const QModelIndex &index, int role) const
{
    auto rowAndColumn = rowAndColumnFromIndex(index, role);
    const int row = rowAndColumn[0];
    const int column = rowAndColumn[1];
    if (row == -1 && column == -1)
        return QVariant();
    return rowData.at(row).at(column);
}

bool QSimpleTableModelPrivate::setData(
    const QModelIndex &index,
    const QVariant &value,
    int role
) {
    auto rowAndColumn = rowAndColumnFromIndex(index, role);
    const int row = rowAndColumn[0];
    const int column = rowAndColumn[1];
    if (row == -1 && column == -1)
        return false;

    rowData[row][column] = value;

    QVector<int> rolesChanged;
    rolesChanged.append(role);
    Q_Q(QSimpleTableModel);
    emit q->dataChanged(index, index, rolesChanged);

    return true;
}

QVariant QSimpleTableModelPrivate::headerData(
    int section,
    Qt::Orientation orientation,
    int role
) const {
    Q_Q(const QSimpleTableModel);

    if (orientation == Qt::Vertical) {
        qmlWarning(q) << "The model has only the horizontal header";
        return QVariant();
    }

    if (role != Qt::DisplayRole) {
        qmlWarning(q) << "The model supports only DisplayRole";
        return QVariant();
    }

    if (section < 0 || section >= columnNames.size()) {
        qmlWarning(q) << "The section index " << section << " is out of range";
        return QVariant();
    }
    return QVariant(columnNames.at(section));
}

bool QSimpleTableModelPrivate::setHeaderData(
    int section,
    Qt::Orientation orientation,
    const QVariant &value,
    int role
) {
    Q_Q(QSimpleTableModel);

    if (orientation == Qt::Vertical) {
        qmlWarning(q) << "The model has only the horizontal header";
        return false;
    }

    if (role != Qt::DisplayRole) {
        qmlWarning(q) << "The model supports only DisplayRole";
        return false;
    }

    if (section < 0 || section >= columnNames.size()) {
        qmlWarning(q) << "The section index " << section << " is out of range";
        return false;
    }

    if (!value.canConvert<QString>()) {
        qmlWarning(q) << "The header accepts only string data";
        return false;
    }
    columnNames[section] = value.toString();
    emit q->headerDataChanged(orientation, section, section);
    emit q->columnNamesChanged();
    return true;
}

bool QSimpleTableModelPrivate::insertRows(int row, int count)
{
    Q_Q(QSimpleTableModel);

    if (columnNames.size() <= 0) {
        qmlWarning(q) << "The model has no columns yet";
        return false;
    }

    if (row < 0 || row > rowData.size()) {
        qmlWarning(q) << "The row index " << row << " is out of range";
        return false;
    }

    if (count <= 0) {
        qmlWarning(q) << "The number of rows to insert "
            << count
            << " is zero or less";
        return false;
    }

    q->beginInsertRows(QModelIndex(), row, row + count - 1);

    rowData.reserve(rowData.size() + count);
    while (count--) {
        QVariantList rowToInsert(columnNames.size());
        rowData.insert(row, rowToInsert);
    }

    q->endInsertRows();

    emit q->rowCountChanged();
    emit q->rowDataChanged();
    return true;
}

bool QSimpleTableModelPrivate::removeRows(int row, int count)
{
    Q_Q(QSimpleTableModel);

    if (rowData.empty())
        return true;

    // TODO test these conditions
    if (row < 0 || row >= rowData.size()) {
        qmlWarning(q) << "The row index " << row << " is out of range";
        return false;
    }

    if (count <= 0 || row + count - 1 >= rowData.size()) {
        qmlWarning(q) << "The count value "
            << count
            << " is zero or less or larger than the remaining number of rows";
        return false;
    }

    q->beginRemoveRows(QModelIndex(), row, row + count - 1);

    auto firstIterator = rowData.begin() + row;
    auto lastIterator = firstIterator + count;
    rowData.erase(firstIterator, lastIterator);

    q->endRemoveRows();

    emit q->rowCountChanged();
    emit q->rowDataChanged();
    return true;
}

bool QSimpleTableModelPrivate::insertColumns(int column, int count)
{
    Q_Q(QSimpleTableModel);

    if (column < 0 || column > columnNames.size()) {
        qmlWarning(q) << "The column index " << column << " is out of range";
        return false;
    }

    if (count <= 0) {
        qmlWarning(q) << "The number of columns to insert " << count
            << " is zero or less";
        return false;
    }

    q->beginInsertColumns(QModelIndex(), column, column + count - 1);

    columnNames.insert(column, count, QString());
    for (QVariantList &row : rowData)
            row.insert(column, count, QVariant());

    q->endInsertColumns();

    emit q->columnCountChanged();
    emit q->columnNamesChanged();
    return true;
}

bool QSimpleTableModelPrivate::removeColumns(int column, int count)
{
    Q_Q(QSimpleTableModel);

    if (columnNames.empty())
        return true;

    if (column < 0 || column >= columnNames.size()) {
        qmlWarning(q) << "The column index " << column << " is out of range";
        return false;
    }

    if (count <= 0 || column + count - 1 >= columnNames.size()) {
        qmlWarning(q) << "The count value "
            << count <<
            " is less than zero or larger than the number of rows";
        return false;
    }

    q->beginRemoveColumns(QModelIndex(), column, column + count - 1);

    auto firstIterator = columnNames.begin() + column;
    auto lastIterator = firstIterator + count;
    columnNames.erase(firstIterator, lastIterator);
    for (QVariantList &row : rowData) {
        auto rowsFirstIterator = row.begin() + column;
        auto rowsLastIterator = rowsFirstIterator + count;
        row.erase(rowsFirstIterator, rowsLastIterator);
    }

    q->endRemoveColumns();

    emit q->columnCountChanged();
    emit q->columnNamesChanged();
    return true;
}

void QSimpleTableModelPrivate::setColumnNames(const QStringList &names)
{
    Q_Q(QSimpleTableModel);
    // TODO: smarter algorithm to account for existing names
    int namesSize = names.size();
    int columnNamesSize = columnNames.size();
    if (namesSize > columnNamesSize) {
        insertColumns(columnNamesSize, namesSize - columnNamesSize);
    } else if (namesSize < columnNamesSize) {
        removeColumns(namesSize, columnNamesSize - namesSize);
    } else {
        emit q->columnNamesChanged();
    }
    for (int i = 0; i < names.length(); i++)
        columnNames[i] = names[i];
    emit q->headerDataChanged(Qt::Horizontal, 0, names.size() - 1);
}

void QSimpleTableModelPrivate::setRowData(const QList<QVariantList> &rowsToSet)
{
    if (!validateRowData(rowsToSet))
        return;

    Q_Q(QSimpleTableModel);

    q->beginInsertRows(QModelIndex(), 0, rowsToSet.size() - 1);
    rowData = rowsToSet;
    q->endInsertRows();

    emit q->rowCountChanged();

    const QModelIndex topLeftModelIndex(q->createIndex(0, 0));
    const QModelIndex bottomRightModelIndex(
        q->createIndex(rowsToSet.size() - 1, columnNames.size() - 1)
    );

    emit q->dataChanged(topLeftModelIndex, bottomRightModelIndex);
    emit q->rowDataChanged();
}

void QSimpleTableModelPrivate::insertRowData(int row, const QList<QVariantList> &rowsToInsert)
{
    if (!validateRowData(rowsToInsert))
        return;

    Q_Q(QSimpleTableModel);

    if (row < 0 || row > rowData.size()) {
        qmlWarning(q) << "The row index " << row << " is out of range";
        return;
    }

    if (rowsToInsert.size() <= 0) {
        qmlWarning(q) << "The number of rows to insert "
            << rowsToInsert.size()
            << " is zero or less";
        return;
    }

    const QModelIndex topLeftModelIndex(q->createIndex(row, 0));
    const QModelIndex bottomRightModelIndex(q->createIndex(
        row + rowsToInsert.size() - 1, columnNames.size() - 1)
    );

    q->beginInsertRows(QModelIndex(), row, row + rowsToInsert.size() - 1);
    
    rowData.reserve(rowData.size() + rowsToInsert.size());
    int count = rowsToInsert.size();
    while (count--)
        rowData.insert(row, rowsToInsert.at(count));

    q->endInsertRows();

    emit q->rowCountChanged();
    emit q->rowDataChanged();
    emit q->dataChanged(topLeftModelIndex, bottomRightModelIndex);
}


void QSimpleTableModelPrivate::appendRowData(const QList<QVariantList> &rowsToAppend)
{
    insertRowData(rowData.size(), rowsToAppend);
}


void QSimpleTableModelPrivate::prependRowData(const QList<QVariantList> &rowsToPrepend)
{
    insertRowData(0, rowsToPrepend);
}


bool QSimpleTableModelPrivate::validateRowData(const QList<QVariantList> &rowsToValidate)
{
    Q_Q(QSimpleTableModel);

    if (columnNames.size() <= 0) {
        qmlWarning(q) << "The model has no columns yet";
        return false;
    }

    if (rowsToValidate.size() <= 0) {
        qmlWarning(q) << "No rows to insert";
        return false;
    }

    for (int i = 0; i < rowsToValidate.size(); i++) {
        if (rowsToValidate[i].size() != columnNames.size()) {
            qmlWarning(q) << "The size of the row at index " << i
                << " doesn't match the size of the model's columns";
            return false;
        }
    }
    return true;
}

QVariantList QSimpleTableModelPrivate::rowMapToRowList(const QVariantMap &rowMap) const
{
    int columnsSize = columnNames.size();
    if (rowMap.size() < columnsSize) {
        return QVariantList();
    }

    QVariantList rowList(columnNames.size());
    for (auto [key, value] : rowMap.asKeyValueRange()) {
        int index = columnNames.indexOf(key);
        if (index < 0)
            continue;
        rowList[index] = value;
    }
    return rowList;
}

QVariantMap QSimpleTableModelPrivate::rowListToRowMap(const QVariantList &rowList) const
{
    QVariantMap rowMap;
    for (int i = 0; i < rowList.size(); i++) {
        auto key = columnNames.at(i);
        auto value = rowList.at(i);
        rowMap[key] = value;
    }
    return rowMap;
}

QT_END_NAMESPACE
