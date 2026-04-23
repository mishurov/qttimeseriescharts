// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QSIMPLETABLEMODEL_H
#define QSIMPLETABLEMODEL_H

#include <exports.h>
#include <QtCore/QAbstractTableModel>
#include <QtQml/QtQml>

QT_BEGIN_NAMESPACE

class QSimpleTableModelPrivate;

class Q_TIMESERIESCHARTS_EXPORT QSimpleTableModel : public QAbstractTableModel {
    Q_OBJECT
    Q_PROPERTY(QStringList columnNames READ columnNames WRITE setColumnNames NOTIFY columnNamesChanged REQUIRED)
    Q_PROPERTY(int columnCount READ columnCount NOTIFY columnCountChanged)
    Q_PROPERTY(QList<QVariantList> rowData READ rowData WRITE setRowData NOTIFY rowDataChanged)
    Q_PROPERTY(QVariantList namedRowData READ namedRowData WRITE setNamedRowData NOTIFY namedRowDataChanged)
    Q_PROPERTY(int rowCount READ rowCount NOTIFY rowCountChanged)
    Q_DECLARE_PRIVATE(QSimpleTableModel)

    QML_NAMED_ELEMENT(SimpleTableModel)
public:
    QSimpleTableModel(QObject *parent = nullptr);
    QSimpleTableModel(const QStringList& columnNames, QObject *parent = nullptr);
    virtual ~QSimpleTableModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(
        const QModelIndex &index,
        int role = Qt::DisplayRole
    ) const override;

    bool setData(
        const QModelIndex &index,
        const QVariant &value,
        int role = Qt::DisplayRole
    ) override;

    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole
    ) const override;

    bool setHeaderData(
        int section,
        Qt::Orientation orientation,
        const QVariant &value,
        int role = Qt::DisplayRole
    ) override;

    bool removeRows(
        int row,
        int count,
        const QModelIndex &parent = QModelIndex()
    ) override;

    bool insertRows(
        int row,
        int count,
        const QModelIndex &parent = QModelIndex()
    ) override;

    bool insertColumns(
        int column,
        int count,
        const QModelIndex &parent = QModelIndex()
    ) override;

    bool removeColumns(
        int column,
        int count,
        const QModelIndex &parent = QModelIndex()
    ) override;

    QList<QVariantList> rowData() const;
    void setRowData(const QList<QVariantList> &rows);

    QVariantList namedRowData() const;
    void setNamedRowData(const QVariantList &rows);

    QStringList columnNames() const;
    void setColumnNames(const QStringList &names);

    Q_INVOKABLE void clear();
    Q_INVOKABLE void clearRows();
    Q_INVOKABLE void eraseRows(int row, int count);

    Q_INVOKABLE void insertNamedRowData(int row, const QVariantList& rows);
    Q_INVOKABLE void insertRowData(int row, const QList<QVariantList>& rows);

    Q_INVOKABLE void appendNamedRowData(const QVariantList& rows);
    Q_INVOKABLE void appendRowData(const QList<QVariantList>& rows);

    Q_INVOKABLE void prependNamedRowData(const QVariantList& rows);
    Q_INVOKABLE void prependRowData(const QList<QVariantList>& rows);

    Q_INVOKABLE void setData(int row, const QString& column, const QVariant &value);
    Q_INVOKABLE QVariant data(int row, const QString& column);

signals:
    void columnCountChanged();
    void columnNamesChanged();
    void rowCountChanged();
    void rowDataChanged();
    void namedRowDataChanged();

protected:
    QScopedPointer<QSimpleTableModelPrivate> d_ptr;

private:
    Q_DISABLE_COPY(QSimpleTableModel)
};

QT_END_NAMESPACE

#endif // QSIMPLETABLEMODEL_H
