// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#include "tst_qsimpletablemodel.h"
#include <datamodel/qsimpletablemodel.h>
#include <QtTest/QTest>
#include <QtTest/QSignalSpy>

QList<QVariantList> tst_QSimpleTableModel::testData() {
    return {
        {QVariant(1), QVariant("harry"), QVariant(1)},
        {QVariant(2), QVariant("trond"), QVariant(2)},
        {QVariant(3), QVariant("vohi"), QVariant(3)}
    };
}

inline void tst_QSimpleTableModel::ignoreRowOutOfRangeWarning(int index) {
    QTest::ignoreMessage(
        QtWarningMsg,
        QString(
            "<Unknown File>: QML QSimpleTableModel: The row index %1 is out of range"
        ).arg(index).toStdString().c_str()
    );
}

inline void tst_QSimpleTableModel::ignoreIncorrectRowCountWarning(int count)
{
    QTest::ignoreMessage(
        QtWarningMsg,
        QString(
            "<Unknown File>: QML QSimpleTableModel: The count value %1 is zero"
            " or less or larger than the remaining number of rows"
        ).arg(count).toStdString().c_str()
    );
}

inline void tst_QSimpleTableModel::ignoreSectionOutOfRangeWarning(int section)
{
    QTest::ignoreMessage(QtWarningMsg,
        QString(
                "<Unknown File>: QML QSimpleTableModel: The section index %1 is out of range"
        ).arg(section).toStdString().c_str()
    );
}

void tst_QSimpleTableModel::setColumnNames()
{
    QSimpleTableModel model;
    QSignalSpy columnNamesChangedSpy(&model, SIGNAL(columnNamesChanged()));
    QSignalSpy columnCountChangedSpy(&model, SIGNAL(columnCountChanged()));

    QStringList newNames = {"one", "two", "three"};
    model.setColumnNames(newNames);
    QCOMPARE(model.columnCount(), 3);
    QCOMPARE(model.columnNames(), newNames);
    QCOMPARE(columnNamesChangedSpy.size(), 1);
    QCOMPARE(columnCountChangedSpy.size(), 1);
    QCOMPARE(model.headerData(0, Qt::Horizontal).toString(), newNames[0]);
    QCOMPARE(model.headerData(1, Qt::Horizontal).toString(), newNames[1]);
    QCOMPARE(model.headerData(2, Qt::Horizontal).toString(), newNames[2]);
    ignoreSectionOutOfRangeWarning(3);
    QVERIFY(model.headerData(3, Qt::Horizontal).isNull());

    newNames = {"four", "five"};
    model.setColumnNames(newNames);
    QCOMPARE(model.columnCount(), 2);
    QCOMPARE(model.columnNames(), newNames);
    QCOMPARE(columnNamesChangedSpy.size(), 2);
    QCOMPARE(columnCountChangedSpy.size(), 2);
    QCOMPARE(model.headerData(0, Qt::Horizontal).toString(), newNames[0]);
    QCOMPARE(model.headerData(1, Qt::Horizontal).toString(), newNames[1]);
    ignoreSectionOutOfRangeWarning(2);
    QVERIFY(model.headerData(2, Qt::Horizontal).isNull());

    model.setColumnNames({});
    QCOMPARE(model.columnCount(), 0);
    ignoreSectionOutOfRangeWarning(1);
    QVERIFY(model.headerData(1, Qt::Horizontal).isNull());
}

void tst_QSimpleTableModel::setRowData()
{
    QSimpleTableModel model;
    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model has no columns yet"
    );
    model.setRowData({{"one", 2}, {3, "four"}});
    QCOMPARE(model.rowCount(), 0);

    model.insertColumns(0, 2);
    QList<QVariantList> newRows({{"one", 2}, {3, "four"}});
    model.setRowData(newRows);
    QCOMPARE(model.rowCount(), newRows.size());
    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);
    QCOMPARE(model.rowData(), newRows);
    QCOMPARE(model.data(model.index(0, 0)).toString(), newRows[0][0]);
    QCOMPARE(model.data(model.index(0, 1)).toInt(), newRows[0][1]);
    QCOMPARE(model.data(model.index(1, 0)).toInt(), newRows[1][0]);
    QCOMPARE(model.data(model.index(1, 1)).toString(), newRows[1][1]);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(2, 0)), QVariant());

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The size of the row"
        " at index 0 doesn't match the size of the model's columns"
    );
    model.setRowData({{"one", 2, 4}, {3, "four", 5}, {4, 5, 6}});
    QCOMPARE(model.columnCount(), 2);
    QCOMPARE(model.rowCount(), 2);
    newRows = {{"five", 6}, {7, "eight"}, {"nine", 10}};
    model.setRowData(newRows);
    QCOMPARE(model.rowCount(), newRows.size());
    QCOMPARE(model.rowData(), newRows);
    QCOMPARE(model.data(model.index(2, 1)).toInt(), newRows[2][1]);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(2, 3)), QVariant());
}

void tst_QSimpleTableModel::clearRows()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());
    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));
    QCOMPARE(model.rowCount(), 3);

    model.clearRows();

    QCOMPARE(model.rowCount(), 0);
    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);
}

void tst_QSimpleTableModel::clear()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());
    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.columnCount(), 3);

    model.clear();

    QCOMPARE(model.rowCount(), 0);
    QCOMPARE(model.columnCount(), 0);
}

void tst_QSimpleTableModel::insertColumns()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QSignalSpy columnNamesChangedSpy(&model, SIGNAL(columnNamesChanged()));
    QSignalSpy columnCountChangedSpy(&model, SIGNAL(columnCountChanged()));

    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.columnCount(), 3);

    QCOMPARE(model.data(model.index(0, 0)).toInt(), 1);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(0, 2)).toInt(), 1);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(0, 3)), QVariant());

    QCOMPARE(model.data(model.index(1, 0)).toInt(), 2);
    QCOMPARE(model.data(model.index(1, 1)).toString(), QString("trond"));
    QCOMPARE(model.data(model.index(1, 2)).toInt(), 2);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(1, 3)), QVariant());

    QCOMPARE(model.data(model.index(2, 0)).toInt(), 3);
    QCOMPARE(model.data(model.index(2, 1)).toString(), QString("vohi"));
    QCOMPARE(model.data(model.index(2, 2)).toInt(), 3);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(2, 3)), QVariant());

    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 0)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 1)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 2)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 3)), QVariant());

    model.insertColumn(0);
    model.insertColumn(2);

    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.columnCount(), 5);

    QCOMPARE(columnNamesChangedSpy.size(), 2);
    QCOMPARE(columnCountChangedSpy.size(), 2);

    QCOMPARE(model.data(model.index(0, 0)), QVariant());
    QCOMPARE(model.data(model.index(0, 1)).toInt(), 1);
    QCOMPARE(model.data(model.index(0, 2)), QVariant());
    QCOMPARE(model.data(model.index(0, 3)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(0, 4)).toInt(), 1);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(0, 5)), QVariant());

    QCOMPARE(model.data(model.index(1, 0)), QVariant());
    QCOMPARE(model.data(model.index(1, 1)).toInt(), 2);
    QCOMPARE(model.data(model.index(1, 2)), QVariant());
    QCOMPARE(model.data(model.index(1, 3)).toString(), QString("trond"));
    QCOMPARE(model.data(model.index(1, 4)).toInt(), 2);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(1, 5)), QVariant());

    QCOMPARE(model.data(model.index(2, 0)), QVariant());
    QCOMPARE(model.data(model.index(2, 1)).toInt(), 3);
    QCOMPARE(model.data(model.index(2, 2)), QVariant());
    QCOMPARE(model.data(model.index(2, 3)).toString(), QString("vohi"));
    QCOMPARE(model.data(model.index(2, 4)).toInt(), 3);
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(2, 5)), QVariant());

    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 0)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 1)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 2)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 3)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 4)), QVariant());
    ignoreRowOutOfRangeWarning(-1);
    QCOMPARE(model.data(model.index(3, 5)), QVariant());
}

void tst_QSimpleTableModel::setData()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QModelIndex idx = model.index(0, 0);
    QVariant val = model.data(idx);
    QVERIFY(val == int(1));
    QVERIFY(!val.isNull());

    idx = model.index(0, 0);
    QVERIFY(model.setData(idx, int(0)));
    val = model.data(idx);
    QVERIFY(val == int(0));
    QVERIFY(!val.isNull());

    idx = model.index(0, 0);
    QVERIFY(model.setData(idx, QVariant(QMetaType(QMetaType::Int))));
    val = model.data(idx);
    QCOMPARE(val, QVariant(QMetaType(QMetaType::Int)));
    QVERIFY(val.isNull());

    idx = model.index(0, 0);
    QVERIFY(model.setData(idx, int(0)));
    val = model.data(idx);
    QVERIFY(val == int(0));
    QVERIFY(!val.isNull());
}

void tst_QSimpleTableModel::insertRow()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));

    QCOMPARE(model.data(model.index(0, 0)).toInt(), 1);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(0, 2)).toInt(), 1);
    QCOMPARE(model.data(model.index(1, 0)).toInt(), 2);
    QCOMPARE(model.data(model.index(1, 1)).toString(), QString("trond"));
    QCOMPARE(model.data(model.index(1, 2)).toInt(), 2);
    QCOMPARE(model.data(model.index(2, 0)).toInt(), 3);
    QCOMPARE(model.data(model.index(2, 1)).toString(), QString("vohi"));
    QCOMPARE(model.data(model.index(2, 2)).toInt(), 3);

    QVERIFY(model.insertRow(2));

    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);

    QCOMPARE(model.data(model.index(0, 0)).toInt(), 1);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(0, 2)).toInt(), 1);
    QCOMPARE(model.data(model.index(1, 0)).toInt(), 2);
    QCOMPARE(model.data(model.index(1, 1)).toString(), QString("trond"));
    QCOMPARE(model.data(model.index(1, 2)).toInt(), 2);
    QCOMPARE(model.data(model.index(2, 0)).toInt(), 0);
    QCOMPARE(model.data(model.index(2, 1)).toString(), QString());
    QCOMPARE(model.data(model.index(2, 2)).toInt(), 0);
    QCOMPARE(model.data(model.index(3, 0)).toInt(), 3);
    QCOMPARE(model.data(model.index(3, 1)).toString(), QString("vohi"));
    QCOMPARE(model.data(model.index(3, 2)).toInt(), 3);
}

void tst_QSimpleTableModel::removeRow()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));
    QCOMPARE(model.rowCount(), 3);

    QVERIFY(model.removeRow(1));
    QCOMPARE(model.rowCount(), 2);
    QCOMPARE(model.data(model.index(0, 0)).toInt(), 1);
    QCOMPARE(model.data(model.index(1, 0)).toInt(), 3);
    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);

    model.clear();
    model.setColumnNames(QStringList(testData()[0].size()));
    model.setRowData(testData());
    rowDataChangedSpy.clear();
    rowCountChangedSpy.clear();

    QCOMPARE(model.rowCount(), 3);

    QVERIFY(model.removeRow(1));

    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);
    QCOMPARE(model.rowCount(), 2);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(1, 1)).toString(), QString("vohi"));
}

void tst_QSimpleTableModel::removeRows()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QCOMPARE(model.rowCount(), 3);

    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));

    ignoreRowOutOfRangeWarning(-1);
    QVERIFY(!model.removeRows(-1, 1));
    ignoreRowOutOfRangeWarning(-1);
    QVERIFY(!model.removeRows(-1, 0));
    ignoreIncorrectRowCountWarning(0);
    QVERIFY(!model.removeRows(1, 0));
    ignoreRowOutOfRangeWarning(5);
    QVERIFY(!model.removeRows(5, 1));
    ignoreIncorrectRowCountWarning(0);
    QVERIFY(!model.removeRows(1, 0, model.index(2, 0)));

    QVERIFY(model.removeRows(0, 1));
    QVERIFY(model.removeRows(0, 1));
    QCOMPARE(rowDataChangedSpy.size(), 2);
    QCOMPARE(rowCountChangedSpy.size(), 2);

    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("vohi"));

    model.clear();
    model.setColumnNames(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QCOMPARE(model.rowCount(), 3);
    rowDataChangedSpy.clear();
    rowCountChangedSpy.clear();

    ignoreRowOutOfRangeWarning(-1);
    QVERIFY(!model.removeRows(-1,1));
    ignoreRowOutOfRangeWarning(-1);
    QVERIFY(!model.removeRows(-1, 0));
    ignoreIncorrectRowCountWarning(0);
    QVERIFY(!model.removeRows(1, 0));
    ignoreRowOutOfRangeWarning(5);
    QVERIFY(!model.removeRows(5, 1));
    ignoreIncorrectRowCountWarning(0);
    QVERIFY(!model.removeRows(1, 0, model.index(2, 0)));

    QVERIFY(model.removeRows(0, 2, QModelIndex()));
    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);
    QCOMPARE(model.rowCount(), 1);
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("vohi"));
}

class ModelThread : public QThread
{
public:
    ModelThread() : QThread() {}
    void run() override
    {
        QSimpleTableModel model({"1", "2", "3"});
        model.setRowData({
            {QVariant(1), QVariant("one"), QVariant(2)},
            {QVariant(2), QVariant("two"), QVariant(2)},
            {QVariant(3), QVariant("three"), QVariant(3)}
        });
        isDone = true;
    }
    bool isDone = false;
};

void tst_QSimpleTableModel::modelInAnotherThread()
{
    ModelThread t;
    t.start();
    QTRY_VERIFY(t.isDone);
    QVERIFY(t.isFinished());
}

void tst_QSimpleTableModel::removeColumnAndRow()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(model.columnCount(), 3);

    QVERIFY(model.removeColumn(0));
    QVERIFY(model.removeRow(0));

    QCOMPARE(model.rowCount(), 2);
    QCOMPARE(model.columnCount(), 2);
}

void tst_QSimpleTableModel::setHeaderData()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model has only the horizontal header"
    );
    QVERIFY(!model.setHeaderData(5, Qt::Vertical, "foo"));
    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model has only the horizontal header"
    );
    QVERIFY(!model.headerData(5, Qt::Vertical).isValid());

    qRegisterMetaType<Qt::Orientation>("Qt::Orientation");
    QSignalSpy spy(&model, SIGNAL(headerDataChanged(Qt::Orientation,int,int)));

    QVERIFY(model.setHeaderData(2, Qt::Horizontal, "bar"));
    QCOMPARE(model.headerData(2, Qt::Horizontal).toString(), QString("bar"));
    QCOMPARE(spy.size(), 1);
    QCOMPARE(qvariant_cast<Qt::Orientation>(spy.value(0).value(0)), Qt::Horizontal);
    QCOMPARE(spy.value(0).value(1).toInt(), 2);
    QCOMPARE(spy.value(0).value(2).toInt(), 2);

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model supports only DisplayRole"
    );
    QVERIFY(!model.setHeaderData(7, Qt::Horizontal, "foo", Qt::ToolTipRole));
    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model supports only DisplayRole"
    );
    QVERIFY(!model.headerData(7, Qt::Horizontal, Qt::ToolTipRole).isValid());
}

void tst_QSimpleTableModel::setHeaderDataWithProxyModel()
{
    QSimpleTableModel plainModel;
    QSortFilterProxyModel proxyModel;
    proxyModel.setSourceModel(&plainModel);
    ignoreSectionOutOfRangeWarning(0);
    QVERIFY(!plainModel.setHeaderData(0, Qt::Horizontal, QObject::tr("ID")));
}

void tst_QSimpleTableModel::insertRowData()
{
    QSimpleTableModel model;
    QSignalSpy rowDataChangedSpy(&model, SIGNAL(rowDataChanged()));
    QSignalSpy rowCountChangedSpy(&model, SIGNAL(rowCountChanged()));

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The model has no columns yet"
    );
    model.insertRowData(0, {{"one", 2}, {3, "four"}});
    QCOMPARE(model.rowCount(), 0);

    model.setColumnNames(QStringList(testData()[0].size()));
    model.setRowData(testData());

    QCOMPARE(model.columnCount(), 3);
    QCOMPARE(model.rowCount(), 3);
    QCOMPARE(rowDataChangedSpy.size(), 1);
    QCOMPARE(rowCountChangedSpy.size(), 1);

    model.insertRowData(1, {{"one", 2, 3}, {"four", 5, "six"}});

    QCOMPARE(model.rowCount(), 5);
    QCOMPARE(model.data(model.index(1, 0)).toString(), QString("one"));
    QCOMPARE(model.data(model.index(2, 2)).toString(), QString("six"));
    QCOMPARE(model.data(model.index(0, 1)).toString(), QString("harry"));
    QCOMPARE(model.data(model.index(3, 1)).toString(), QString("trond"));

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: The size of the row"
        " at index 0 doesn't match the size of the model's columns"
    );
    model.insertRowData(3, {{"one", 2}, {"four", 5, "six"}});
    QCOMPARE(model.rowCount(), 5);

    ignoreRowOutOfRangeWarning(6);
    model.insertRowData(6, {{"one", 2, 3}, {"four", 5, "six"}});
    QCOMPARE(model.rowCount(), 5);

    QTest::ignoreMessage(
        QtWarningMsg,
        "<Unknown File>: QML QSimpleTableModel: "
        "No rows to insert"
    );
    model.insertRowData(2, {});
}

void tst_QSimpleTableModel::appendRowData()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());
    QCOMPARE(model.rowCount(), 3);

    model.appendRowData({{"one", 2, 3}, {"four", 5, "six"}});
    QCOMPARE(model.rowCount(), 5);
    QCOMPARE(model.data(model.index(2, 1)).toString(), QString("vohi"));
    QCOMPARE(model.data(model.index(3, 0)).toString(), QString("one"));
    QCOMPARE(model.data(model.index(4, 2)).toString(), QString("six"));
}

void tst_QSimpleTableModel::prependRowData()
{
    QSimpleTableModel model(QStringList(testData()[0].size()));
    model.setRowData(testData());
    QCOMPARE(model.rowCount(), 3);

    model.prependRowData({{"one", 2, 3}, {"four", 5, "six"}});
    QCOMPARE(model.rowCount(), 5);
    QCOMPARE(model.data(model.index(0, 0)).toString(), QString("one"));
    QCOMPARE(model.data(model.index(1, 2)).toString(), QString("six"));
    QCOMPARE(model.data(model.index(2, 1)).toString(), QString("harry"));
}
