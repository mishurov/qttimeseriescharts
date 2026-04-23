// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QSIMPLETABLEMODEL_P_H
#define QSIMPLETABLEMODEL_P_H

//
//  W A R N I N G
//  -------------
//
// This file is not part of the Qt Time Series Charts API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// I mean it.
//

#include "qsimpletablemodel.h"

QT_BEGIN_NAMESPACE

class QSimpleTableModelPrivate
{
    Q_DECLARE_PUBLIC(QSimpleTableModel)

public:
    QSimpleTableModelPrivate(QSimpleTableModel *q);
    virtual ~QSimpleTableModelPrivate() = default;
    QSimpleTableModel *q_ptr;

    inline std::array<int, 2> rowAndColumnFromIndex(
        const QModelIndex &index,
        int role
    ) const;
    QVariant data(const QModelIndex &index, int role) const;
    bool setData(const QModelIndex &index, const QVariant &value, int role);

    QVariant headerData(int section, Qt::Orientation orientation, int role) const;
    bool setHeaderData(
        int section,
        Qt::Orientation orientation,
        const QVariant &value, int role
    );

    bool insertRows(int row, int count);
    bool removeRows(int row, int count);
    bool insertColumns(int column, int count);
    bool removeColumns(int column, int count);

    void setColumnNames(const QStringList &names);
    void setRowData(const QList<QVariantList> &rowsToSet);
    void insertRowData(int row, const QList<QVariantList> &rowsToInsert);
    void appendRowData(const QList<QVariantList> &rowsToAppend);
    void prependRowData(const QList<QVariantList> &rowsToPrepend);
    bool validateRowData(const QList<QVariantList> &rowsToValidate);

    QVariantList rowMapToRowList(const QVariantMap &rowMap) const;
    QVariantMap rowListToRowMap(const QVariantList &rowList) const;

    QStringList columnNames;
    QList<QVariantList> rowData;
};

QT_END_NAMESPACE

#endif // QSIMPLETABLEMODEL_P_H
