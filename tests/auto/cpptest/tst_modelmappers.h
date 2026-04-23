// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: GPL-3.0-only

#ifndef TST_MODELMAPPERS_H
#define TST_MODELMAPPERS_H

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlQueryModel>
#include <datamodel/qsimpletablemodel.h>
#include <datamodel/modelmappers_p.h>

class tst_QModelMappers : public QObject
{
    Q_OBJECT

public slots:
    void initTestCase();
    void cleanupTestCase();
private slots:
    void setValueIndices();
    void setColorIndices();
    void setOhlcIndices();
    void setOrientation();
    void setModel();
    void modelSize();
    void ghostData();
    void ohlcValuesEdgeCases();
    void ohlcValues_data();
    void ohlcValues();
    void dateValues();
    void proxyModels();

private:
    void ignoreSetIndexWarningValue(const QString& indexName, int index);
    void ignoreSetIndexWarningColor(const QString& indexName, int index);
    void ignoreSetIndexWarningOhlc(const QString& indexName, int index);
    void ignoreIndexRangeWarning(int index);

    // members for ohlcValues()
    void initOhlcValuesTestCase();
    void cleanupOhlcValuesTestCase();
    QList<QList<QVariant>> m_ohlcVData;
    QList<QList<QVariant>> m_ohlcHData;
    QSqlDatabase m_db;
    QSqlQueryModel m_ohlcSqlModel;
    QSimpleTableModel m_ohlcVSimpleModel;
    QSimpleTableModel m_ohlcHSimpleModel;
    QOhlcModelMapper m_ohlcMapper;
    QValueModelMapperPrivate* m_valueMapperPrivate;
    QColorModelMapperPrivate* m_colorMapperPrivate;
    QOhlcModelMapperPrivate* m_ohlcMapperPrivate;
};

#endif // TST_MODELMAPPERS_H
