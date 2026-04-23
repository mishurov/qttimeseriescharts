// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#include "tst_modelmappers.h"
#include <QtTest/QSignalSpy>
#include <QtTest/QTest>

void tst_QModelMappers::initTestCase()
{
}

void tst_QModelMappers::cleanupTestCase()
{
    if (!m_db.isOpen()) {
            m_db.close();
    }
}

void tst_QModelMappers::ignoreSetIndexWarningValue(const QString& indexName, int index)
{
    QTest::ignoreMessage(
        QtWarningMsg,
        QString("<Unknown File>: QML QValueModelMapper: %1").arg(
            m_valueMapperPrivate->indexWarning(indexName, index)
        ).toStdString().c_str()
    );
}

void tst_QModelMappers::ignoreSetIndexWarningColor(const QString& indexName, int index)
{
    QTest::ignoreMessage(
        QtWarningMsg,
        QString("<Unknown File>: QML QColorModelMapper: %1").arg(
            m_colorMapperPrivate->indexWarning(indexName, index)
        ).toStdString().c_str()
    );
}

void tst_QModelMappers::ignoreSetIndexWarningOhlc(const QString& indexName, int index)
{
    QTest::ignoreMessage(
        QtWarningMsg,
        QString("<Unknown File>: QML QOhlcModelMapper: %1").arg(
            m_ohlcMapperPrivate->indexWarning(indexName, index)
        ).toStdString().c_str()
    );
}

void tst_QModelMappers::ignoreIndexRangeWarning(int index)
{
    QTest::ignoreMessage(QtWarningMsg,
            QString(
                    "<Unknown File>: QML QOhlcModelMapper: index %1 is out of range"
            ).arg(index).toStdString().c_str());
}

void tst_QModelMappers::setValueIndices()
{
    QValueModelMapper valueMapper;
    QSignalSpy dateTimeIndexChangedSpy(&valueMapper, SIGNAL(dateTimeIndexChanged()));
    QSignalSpy valueIndexChangedSpy(&valueMapper, SIGNAL(valueIndexChanged()));

    valueMapper.setDateTimeIndex(0);
    QCOMPARE(valueMapper.dateTimeIndex(), 0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);
    ignoreSetIndexWarningValue("dateTimeIndex", 0);
    valueMapper.setDateTimeIndex(0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);

    valueMapper.setValueIndex(1);
    QCOMPARE(valueMapper.valueIndex(), 1);
    QCOMPARE(valueIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningValue("valueIndex", 1);
    valueMapper.setValueIndex(1);
    QCOMPARE(valueMapper.valueIndex(), 1);
    QCOMPARE(valueIndexChangedSpy.size(), 1);
}

void tst_QModelMappers::setColorIndices()
{
    QColorModelMapper colorMapper;
    QSignalSpy dateTimeIndexChangedSpy(&colorMapper, SIGNAL(dateTimeIndexChanged()));
    QSignalSpy valueIndexChangedSpy(&colorMapper, SIGNAL(valueIndexChanged()));
    QSignalSpy colorIndexChangedSpy(&colorMapper, SIGNAL(colorIndexChanged()));

    colorMapper.setDateTimeIndex(0);
    QCOMPARE(colorMapper.dateTimeIndex(), 0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);
    ignoreSetIndexWarningColor("dateTimeIndex", 0);
    colorMapper.setDateTimeIndex(0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);

    colorMapper.setValueIndex(1);
    QCOMPARE(colorMapper.valueIndex(), 1);
    QCOMPARE(valueIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningColor("dateTimeIndex", 0);
    colorMapper.setValueIndex(0);
    QCOMPARE(colorMapper.valueIndex(), 1);
    QCOMPARE(valueIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningColor("valueIndex", 1);
    colorMapper.setColorIndex(1);
    QCOMPARE(colorMapper.colorIndex(), -1);
    QCOMPARE(colorIndexChangedSpy.size(), 0);

    colorMapper.setColorIndex(2);
    QCOMPARE(colorMapper.colorIndex(), 2);
    QCOMPARE(colorIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningColor("colorIndex", 2);
    colorMapper.setColorIndex(2);
    QCOMPARE(colorMapper.colorIndex(), 2);
    QCOMPARE(colorIndexChangedSpy.size(), 1);
}

void tst_QModelMappers::setOhlcIndices()
{
    QOhlcModelMapper ohlcMapper;
    QSignalSpy dateTimeIndexChangedSpy(&ohlcMapper, SIGNAL(dateTimeIndexChanged()));
    QSignalSpy openIndexChangedSpy(&ohlcMapper, SIGNAL(openIndexChanged()));
    QSignalSpy highIndexChangedSpy(&ohlcMapper, SIGNAL(highIndexChanged()));
    QSignalSpy lowIndexChangedSpy(&ohlcMapper, SIGNAL(lowIndexChanged()));
    QSignalSpy closeIndexChangedSpy(&ohlcMapper, SIGNAL(closeIndexChanged()));

    ohlcMapper.setDateTimeIndex(0);
    QCOMPARE(ohlcMapper.dateTimeIndex(), 0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);
    ignoreSetIndexWarningOhlc("dateTimeIndex", 0);
    ohlcMapper.setDateTimeIndex(0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);

    ohlcMapper.setOpenIndex(1);
    QCOMPARE(ohlcMapper.openIndex(), 1);
    QCOMPARE(openIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningOhlc("dateTimeIndex", 0);
    ohlcMapper.setOpenIndex(0);
    QCOMPARE(ohlcMapper.openIndex(), 1);
    QCOMPARE(openIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningOhlc("openIndex", 1);
    ohlcMapper.setDateTimeIndex(1);
    QCOMPARE(ohlcMapper.dateTimeIndex(), 0);
    QCOMPARE(dateTimeIndexChangedSpy.size(), 1);

    ohlcMapper.setHighIndex(2);
    QCOMPARE(ohlcMapper.highIndex(), 2);
    QCOMPARE(highIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningOhlc("openIndex", 1);
    ohlcMapper.setHighIndex(1);
    QCOMPARE(ohlcMapper.highIndex(), 2);
    QCOMPARE(highIndexChangedSpy.size(), 1);

    ohlcMapper.setLowIndex(3);
    QCOMPARE(ohlcMapper.lowIndex(), 3);
    QCOMPARE(lowIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningOhlc("highIndex", 2);
    ohlcMapper.setLowIndex(2);
    QCOMPARE(ohlcMapper.lowIndex(), 3);
    QCOMPARE(lowIndexChangedSpy.size(), 1);

    ohlcMapper.setCloseIndex(4);
    QCOMPARE(ohlcMapper.closeIndex(), 4);
    QCOMPARE(closeIndexChangedSpy.size(), 1);

    ignoreSetIndexWarningOhlc("lowIndex", 3);
    ohlcMapper.setCloseIndex(3);
    QCOMPARE(ohlcMapper.closeIndex(), 4);
    QCOMPARE(closeIndexChangedSpy.size(), 1);
}

void tst_QModelMappers::setOrientation()
{
    QOhlcModelMapper ohlcMapper;
    QSignalSpy orientationChangedSpy(&ohlcMapper, SIGNAL(orientationChanged()));

    QCOMPARE(ohlcMapper.orientation(), Qt::Vertical);
    ohlcMapper.setOrientation(Qt::Vertical);
    QCOMPARE(ohlcMapper.orientation(), Qt::Vertical);
    QCOMPARE(orientationChangedSpy.size(), 1);

    ohlcMapper.setOrientation(Qt::Horizontal);
    QCOMPARE(ohlcMapper.orientation(), Qt::Horizontal);
    QCOMPARE(orientationChangedSpy.size(), 2);
}

void tst_QModelMappers::setModel()
{
    QOhlcModelMapper ohlcMapper;
    QSignalSpy modelChangedSpy(&ohlcMapper, SIGNAL(modelChanged()));

    QCOMPARE(ohlcMapper.model(), nullptr);
    QSimpleTableModel model;
    ohlcMapper.setModel(&model);
    QCOMPARE(ohlcMapper.model(), &model);
    QCOMPARE(modelChangedSpy.size(), 1);
    ohlcMapper.setModel(&model);
    QCOMPARE(ohlcMapper.model(), &model);
    QCOMPARE(modelChangedSpy.size(), 2);

    ohlcMapper.setModel(&m_ohlcSqlModel);
    QCOMPARE(ohlcMapper.model(), &m_ohlcSqlModel);
    QCOMPARE(modelChangedSpy.size(), 3);

    ohlcMapper.setModel(&model);
}

void tst_QModelMappers::modelSize()
{
    QOhlcModelMapper ohlcMapper;
    ohlcMapper.setDataGhosting(false);
    auto ohlcMapperPrivate = QOhlcModelMapperPrivate::get(&ohlcMapper);

    QSignalSpy modelAlteredSpy(&ohlcMapper, SIGNAL(modelAltered()));
    QSignalSpy dataChangedSpy(
        &ohlcMapper,
        SIGNAL(dataChanged(QAbstractSeries*, int, int))
    );
    QSignalSpy dataAboutToBeRemovedSpy(
        &ohlcMapper,
        SIGNAL(dataAboutToBeRemoved(QAbstractSeries*, int, int))
    );

    QCOMPARE(ohlcMapperPrivate->recordCount(), 0);
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 0);

    QSimpleTableModel simpleModel({"one", "two", "three"});
    ohlcMapper.setModel(&simpleModel);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 0);
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 3);
    simpleModel.setColumnNames({"one", "two"});
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 0);
    QCOMPARE(modelAlteredSpy.size(), 1);

    simpleModel.setRowData({{1, 2}, {3, 4}});
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 2);
    QCOMPARE(dataChangedSpy.size(), 1);
    QCOMPARE(dataChangedSpy.at(0).at(1), 0);
    QCOMPARE(dataChangedSpy.at(0).at(2), 1);

    simpleModel.appendRowData({{1, 2}, {3, 4}});
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 4);
    QCOMPARE(dataChangedSpy.size(), 2);
    QCOMPARE(dataChangedSpy.at(1).at(1), 2);
    QCOMPARE(dataChangedSpy.at(1).at(2), 3);

    simpleModel.removeRows(0, 2);
    QCOMPARE(dataAboutToBeRemovedSpy.size(), 1);
    QCOMPARE(dataAboutToBeRemovedSpy.at(0).at(1), 0);
    QCOMPARE(dataAboutToBeRemovedSpy.at(0).at(2), 1);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 2);

    ohlcMapper.setOrientation(Qt::Horizontal);
    QCOMPARE(modelAlteredSpy.size(), 2);
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 2);
    simpleModel.setColumnNames({"one", "two", "three"});
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 3);
    simpleModel.setRowData({{1, 2, 3}, {4, 5, 6}});
    QCOMPARE(modelAlteredSpy.size(), 3);
    QCOMPARE(ohlcMapperPrivate->fieldCount(), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 3);

    simpleModel.removeColumns(2, 1);
    QCOMPARE(dataAboutToBeRemovedSpy.size(), 2);
    QCOMPARE(dataAboutToBeRemovedSpy.at(1).at(1), 2);
    QCOMPARE(dataAboutToBeRemovedSpy.at(1).at(2), 2);
    QCOMPARE(ohlcMapperPrivate->recordCount(), 2);
}


void tst_QModelMappers::ghostData()
{
    QOhlcModelMapper ohlcMapper;
    auto ohlcMapperPrivate = QOhlcModelMapperPrivate::get(&ohlcMapper);
    QSignalSpy dataAboutToBeRemovedSpy(
        &ohlcMapper,
        SIGNAL(dataAboutToBeRemoved(QAbstractSeries*, int, int))
    );

    for (int i = 0; i < 2; i++) {
        QSimpleTableModel simpleModel({"one", "two", "three"});
        simpleModel.setRowData({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
        ohlcMapper.setModel(&simpleModel);

        ohlcMapper.setOrientation(i == 0 ? Qt::Vertical : Qt::Horizontal);
        ohlcMapper.setDataGhosting(false);
        dataAboutToBeRemovedSpy.clear();

        QCOMPARE(ohlcMapperPrivate->recordCount(), 3);
        if (i == 0)
            simpleModel.removeRows(2, 1);
        else
            simpleModel.removeColumns(2, 1);

        QCOMPARE(dataAboutToBeRemovedSpy.size(), 1);
        QCOMPARE(dataAboutToBeRemovedSpy.at(0).at(1), 2);
        QCOMPARE(dataAboutToBeRemovedSpy.at(0).at(2), 2);
        QCOMPARE(ohlcMapperPrivate->recordCount(), 2);

        ohlcMapper.setDataGhosting(true);
        if (i == 0)
            simpleModel.removeRows(1, 1);
        else
            simpleModel.removeColumns(1, 1);
        QCOMPARE(ohlcMapperPrivate->recordCount(), 2);
        QCOMPARE(dataAboutToBeRemovedSpy.size(), 2);
        QCOMPARE(dataAboutToBeRemovedSpy.at(1).at(1), 1);
        QCOMPARE(dataAboutToBeRemovedSpy.at(1).at(2), 1);

        ohlcMapper.clearGhostData();
        QCOMPARE(ohlcMapperPrivate->recordCount(), 1);
    }
}

void tst_QModelMappers::ohlcValuesEdgeCases()
{
    QOhlcModelMapper ohlcMapper;

    QTest::ignoreMessage(QtWarningMsg, "<Unknown File>: QML QOhlcModelMapper: "
            "the mapper has no model assigned to it");
    auto dateTime = ohlcMapper.dateTime(0);

    QSimpleTableModel simpleModel;
    ohlcMapper.setModel(&simpleModel);
    ignoreIndexRangeWarning(0);
    dateTime = ohlcMapper.dateTime(0);

    simpleModel.setColumnNames({"one", "two", "three"});
    simpleModel.setRowData({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});

    ignoreIndexRangeWarning(-1);
    dateTime = ohlcMapper.dateTime(-1);
    ignoreIndexRangeWarning(3);
    auto value = ohlcMapper.value(3);

    ohlcMapper.setDateTimeIndex(0);
    ohlcMapper.setCloseIndex(1);
    dateTime = ohlcMapper.dateTime(2);
    value = ohlcMapper.value(2);
    QCOMPARE(dateTime.toMSecsSinceEpoch(), 7);
    QCOMPARE(value, 8);

    //TODO: it doesn't return ghost data
    ohlcMapper.setDataGhosting(true);
    simpleModel.removeRows(2, 1);
    dateTime = ohlcMapper.dateTime(1);
    value = ohlcMapper.value(1);
    QCOMPARE(dateTime.toMSecsSinceEpoch(), 4);
    QCOMPARE(value, 5);
    ohlcMapper.clearGhostData();

    ignoreIndexRangeWarning(2);
    value = ohlcMapper.value(2);

    ohlcMapper.setModel(nullptr);
}

void tst_QModelMappers::initOhlcValuesTestCase()
{
    // TODO: document this
    // QVariant(QMetaType(QMetaType::Double), nullptr)
    // QVariant(QMetaType(QMetaType::Double))
    // creates the variant that is valid but null
    // for intentionally items set to empty

    m_ohlcVData = {
        {1234.0, 57, 40.1, 10, 39},
        {1236, 56, 69.3, 14, qQNaN()},
        {1237.3, 76.5, -80, 30, 59},
        {1238, 86, 33, 20, 39},
        {1, 56.3, 44, 64, 79}, // first should've been qQNaN()
        {1239, 22, qInf(), 22, 59},
    };

    m_ohlcHData.resize(m_ohlcVData[0].size());
    for (int i = 0; i < m_ohlcVData[0].size(); i++)
        m_ohlcHData[i].resize(m_ohlcVData.size());

    for (int i = 0; i < m_ohlcVData.size(); i++) {
        for (int j = 0; j < m_ohlcVData[i].size(); j++) {
            m_ohlcHData[j][i] = m_ohlcVData[i][j];
        }
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(":memory:");
    if (!m_db.open()) {
        QFAIL("Database connection failed.");
    }

    QSqlQuery query;
    query.exec(
        "CREATE TABLE ohlcVertical ("
            "time  REAL PRIMARY KEY,"
            "open  REAL,"
            "high  REAL,"
            "low   REAL,"
            "close REAL"
        ");"
    );

    QString insert = "INSERT INTO ohlcVertical VALUES ";
    for (int i = 0; i < m_ohlcVData.size(); i++) {
        insert += "(";
        for (int j = 0; j < m_ohlcVData[i].size(); j++) {
            auto variant = m_ohlcVData[i][j];
            QString value = !variant.isNull() && !qIsNaN(variant.toDouble())
                ? "'" + QString::number(variant.toDouble()) + "'"
                : "NULL";
            insert += value;
            insert += j < m_ohlcVData[i].size() - 1 ? "," : "";
        }
        insert += i < m_ohlcVData.size() - 1 ? ")," : ");";
    }

    query.exec(insert);
    m_ohlcSqlModel.setQuery("SELECT * FROM ohlcVertical");

    m_ohlcVSimpleModel.setColumnNames({"time", "open", "high", "low", "close"});
    m_ohlcVSimpleModel.setRowData(m_ohlcVData);

    //m_ohlcHSimpleModel.setColumnNames({"one", "two", "three", "four", "five"});
    //m_ohlcHSimpleModel.setRowData(m_ohlcHData);

    // Self Test
    for (int i = 0; i < m_ohlcVData.size(); i++) {
        for (int j = 0; j < m_ohlcVData[0].size(); j++) {
            auto dataVar = m_ohlcVData[i][j];
            auto sqlVar = m_ohlcSqlModel.data(m_ohlcSqlModel.index(i, j));
            auto simpleVar = m_ohlcVSimpleModel.data(m_ohlcVSimpleModel.index(i, j));
            bool isDataVarNull = dataVar.isNull() || qIsNaN(dataVar.toDouble());
            bool isSimpleVarNull = simpleVar.isNull() || qIsNaN(simpleVar.toDouble());
            if (dataVar.isValid() && isDataVarNull
                && sqlVar.isValid() && sqlVar.isNull()
                && simpleVar.isValid() && isSimpleVarNull
            ) {
                continue;
            }
            if (dataVar.toDouble() != sqlVar.toDouble()
                || dataVar.toDouble() != simpleVar.toDouble()
            ) {
                QFAIL("Models for tests were incorrectly configured.");
            }
        }
    }

    m_ohlcMapper.setDateTimeIndex(0);
    m_ohlcMapper.setOpenIndex(1);
    m_ohlcMapper.setHighIndex(2);
    m_ohlcMapper.setLowIndex(3);
    m_ohlcMapper.setCloseIndex(4);

    m_ohlcMapperPrivate = QOhlcModelMapperPrivate::get(&m_ohlcMapper);
}

void tst_QModelMappers::ohlcValues_data()
{
    initOhlcValuesTestCase();

    QTest::addColumn<int>("index");
    QTest::addColumn<qreal>("dateTime");
    QTest::addColumn<qreal>("open");
    QTest::addColumn<qreal>("high");
    QTest::addColumn<qreal>("low");
    QTest::addColumn<qreal>("close");
    QStringList testNames = {
        "valid-data", "null-close", "negative-high",
        "invalid-color", "nan-ordinal", "inf-high",
    };

    for (int i = 0; i < m_ohlcVData.size(); i++) {
        auto item = m_ohlcVData.at(i);
        QTest::newRow(testNames.at(i).toStdString().c_str())
            << i
            << item[0].toDouble()
            << item[1].toDouble()
            << item[2].toDouble()
            << item[3].toDouble()
            << item[4].toDouble();
    }
}

void tst_QModelMappers::ohlcValues()
{
    QList<QAbstractTableModel *> models = {
        &m_ohlcSqlModel,
        &m_ohlcVSimpleModel,
        //&m_ohlcHSimpleModel
    };

    for (auto model : models) {
        m_ohlcMapper.setModel(model);
        m_ohlcMapper.setOrientation(
                model == &m_ohlcHSimpleModel ? Qt::Horizontal : Qt::Vertical);

        QFETCH(int, index);
        QFETCH(qreal, dateTime);
        QFETCH(qreal, close);

        auto mapperDateTime = m_ohlcMapper.dateTime(index);

        if (index == 1 && m_ohlcMapper.model() == &m_ohlcSqlModel) {
            QTest::ignoreMessage(
                QtWarningMsg, "<Unknown File>: "
                "QML QOhlcModelMapper: Can't convert data to qreal at 1, 4 for series 0x0"
            );
        }
        auto value = m_ohlcMapper.close(index);

        QCOMPARE(mapperDateTime.toMSecsSinceEpoch(), qRound(dateTime));
        QCOMPARE(value, close);

        QFETCH(qreal, open);
        // TODO warn about negative values in OHLC mapper
        QFETCH(qreal, high);
        QFETCH(qreal, low);

        auto mapperOpen = m_ohlcMapper.open(index);
        auto mapperHigh = m_ohlcMapper.high(index);
        auto mapperLow = m_ohlcMapper.low(index);
        if (index == 1 && m_ohlcMapper.model() == &m_ohlcSqlModel) {
            QTest::ignoreMessage(
                QtWarningMsg, "<Unknown File>: "
                "QML QOhlcModelMapper: Can't convert data to qreal at 1, 4 for series 0x0"
            );
        }
        auto mapperClose = m_ohlcMapper.close(index);

        QCOMPARE(mapperOpen, open);
        QCOMPARE(mapperHigh, high);
        QCOMPARE(mapperLow, low);
        QCOMPARE(mapperClose, close);
    }

    m_ohlcMapper.setModel(nullptr);
}

void tst_QModelMappers::dateValues()
{
    QValueModelMapper valueMapper;

    auto date = QDateTime::fromString("2011-10-05T14:48:00.000Z", Qt::ISODate);

    QSimpleTableModel simpleModel;
    simpleModel.setColumnNames({"date", "value"});
    simpleModel.setRowData({
            {date.toString(Qt::ISODate), 100500.0},
            {date, 100500.0},
    });
    valueMapper.setModel(&simpleModel);
    valueMapper.setDateTimeIndex(0);
    valueMapper.setValueIndex(1);

    auto date1 = valueMapper.dateTime(0);
    QCOMPARE(date.toSecsSinceEpoch(), date1.toSecsSinceEpoch());

    auto date2 = valueMapper.dateTime(1);
    QCOMPARE(date.toSecsSinceEpoch(), date2.toSecsSinceEpoch());
}

void tst_QModelMappers::proxyModels()
{
    QValueModelMapper valueMapper;
    valueMapper.setDataGhosting(false);
    auto valueMapperPrivate = QValueModelMapperPrivate::get(&valueMapper);
    QSignalSpy modelAlteredSpy(&valueMapper, SIGNAL(modelAltered()));
    QSignalSpy dataAboutToBeRemovedSpy(
        &valueMapper,
        SIGNAL(dataAboutToBeRemoved(QAbstractSeries*, int, int))
    );

    QSimpleTableModel simpleModel;
    simpleModel.setColumnNames({"date", "value"});
    simpleModel.setRowData({
            {"2011-10-05", 200},
            {"2012-10-05", 100}
    });
    QSortFilterProxyModel proxyModel;
    proxyModel.setSourceModel(&simpleModel);

    valueMapper.setModel(&proxyModel);
    valueMapper.setDateTimeIndex(0);
    valueMapper.setValueIndex(1);

    auto value = valueMapper.value(0);
    QCOMPARE(modelAlteredSpy.size(), 0);
    QCOMPARE(value, 200);

    proxyModel.sort(1, Qt::AscendingOrder);
    value = valueMapper.value(0);
    QCOMPARE(modelAlteredSpy.size(), 0);
    QCOMPARE(value, 100);

    QCOMPARE(dataAboutToBeRemovedSpy.size(), 0);
    QCOMPARE(valueMapperPrivate->recordCount(), 2);

    proxyModel.setFilterFixedString("2012-10-05");
    proxyModel.setFilterKeyColumn(0);
    QCOMPARE(dataAboutToBeRemovedSpy.size(), 1);
    QCOMPARE(valueMapperPrivate->recordCount(), 1);
}
