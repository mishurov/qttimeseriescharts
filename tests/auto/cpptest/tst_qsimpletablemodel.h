// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#ifndef TST_QSIMPLETABLEMODEL_H
#define TST_QSIMPLETABLEMODEL_H

#include <QtCore/QVariant>

class tst_QSimpleTableModel : public QObject
{
    Q_OBJECT
private slots:
    void setColumnNames();
    void setRowData();
    void clearRows();
    void clear();
    void insertColumns();
    void setData();
    void insertRow();
    void removeRow();
    void removeRows();
    void modelInAnotherThread();
    void removeColumnAndRow();
    void setHeaderData();
    void setHeaderDataWithProxyModel();
    void insertRowData();
    void appendRowData();
    void prependRowData();

private:
    QList<QVariantList> testData();
    inline void ignoreRowOutOfRangeWarning(int index);
    inline void ignoreIncorrectRowCountWarning(int count);
    inline void ignoreSectionOutOfRangeWarning(int section);
};


#endif // TST_QSIMPLETABLEMODEL_H
