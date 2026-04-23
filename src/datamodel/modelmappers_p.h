// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef MODELMAPPERS_P_H
#define MODELMAPPERS_P_H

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

#include "modelmappers.h"

QT_BEGIN_NAMESPACE

class QAbstractModelMapperPrivate
{
    Q_DECLARE_PUBLIC(QAbstractModelMapper)

public:
    QAbstractModelMapperPrivate(QAbstractModelMapper *q);
    virtual ~QAbstractModelMapperPrivate() = default;
    QAbstractModelMapper *q_ptr;

    QString indexWarning(const QString& indexName, int index) const;
    virtual bool validateIndex(int newIndex, int currentIndex) const;

    int recordCount() const;
    int fieldCount() const;
    bool validateModelAccess(int recordIndex) const;
    bool validateFieldIndex(int fieldIndex) const;

    QAbstractItemModel* model;
    QAbstractSeries* series;

    Qt::Orientation orientation;
    int dateTimeIndex;

    QMap<int, QVariantList> ghostData;
    int ghostLeftIndex;
    int ghostRightIndex;
    bool dataGhosting;
};

class QValueModelMapperPrivate : public QAbstractModelMapperPrivate
{
    Q_DECLARE_PUBLIC(QValueModelMapper)

public:
    QValueModelMapperPrivate(QValueModelMapper* q);
    static QValueModelMapperPrivate* get(QValueModelMapper *item) { return item->d_func(); }

    virtual bool validateIndex(int newIndex, int currentIndex) const override;

    int valueIndex;
};

class QColorModelMapperPrivate : public QValueModelMapperPrivate
{
    Q_DECLARE_PUBLIC(QColorModelMapper)

public:
    QColorModelMapperPrivate(QColorModelMapper* q);
    static QColorModelMapperPrivate* get(QColorModelMapper *item) { return item->d_func(); }

    bool validateIndex(int newIndex, int currentIndex) const override;

    int colorIndex;
};

class QBandModelMapperPrivate : public QAbstractModelMapperPrivate
{
    Q_DECLARE_PUBLIC(QBandModelMapper)

public:
    QBandModelMapperPrivate(QBandModelMapper* q);
    static QBandModelMapperPrivate* get(QBandModelMapper *item) { return item->d_func(); }

    bool validateIndex(int newIndex, int currentIndex) const override;

    int upperIndex;
    int lowerIndex;
};

class QOhlcModelMapperPrivate : public QAbstractModelMapperPrivate
{
    Q_DECLARE_PUBLIC(QOhlcModelMapper)

public:
    QOhlcModelMapperPrivate(QOhlcModelMapper* q);
    static QOhlcModelMapperPrivate* get(QOhlcModelMapper *item) { return item->d_func(); }

    bool validateIndex(int newIndex, int currentIndex) const override;

    int openIndex;
    int highIndex;
    int lowIndex;
    int closeIndex;
};

QT_END_NAMESPACE

#endif // MODELMAPPERS_P_H
