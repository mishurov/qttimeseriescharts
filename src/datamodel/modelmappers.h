// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef MODELMAPPERS_H
#define MODELMAPPERS_H

#include <exports.h>
#include <items/series/qabstractseries.h>
#include <QtCore/QAbstractItemModel>
#include <QtGui/QColor>

QT_BEGIN_NAMESPACE

class QAbstractModelMapperPrivate;

class Q_TIMESERIESCHARTS_EXPORT QAbstractModelMapper : public QObject {
    Q_OBJECT
    Q_PROPERTY(QAbstractItemModel* model READ model WRITE setModel NOTIFY modelChanged)
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY(int dateTimeIndex READ dateTimeIndex WRITE setDateTimeIndex NOTIFY dateTimeIndexChanged)
    Q_DECLARE_PRIVATE(QAbstractModelMapper)

    QML_ANONYMOUS
public:
    virtual ~QAbstractModelMapper();

    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model);

    void setSeries(QAbstractSeries* series);

    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation orientation);

    int dateTimeIndex() const;
    void setDateTimeIndex(int index);

    Q_INVOKABLE int size() const;
    bool empty() const;
    virtual bool isItemEmpty(int index) const;

    Q_INVOKABLE QDateTime dateTime(int index) const;

    virtual qreal value(int index) const = 0;

    void clearGhostData();
    bool dataGhosting() const;
    void setDataGhosting(bool value);

signals:
    void dataChanged(QAbstractSeries* series, int leftIndex, int rightIndex);
    void dataAboutToBeRemoved(QAbstractSeries* series, int leftIndex, int rightIndex);
    void modelChanged();
    void orientationChanged();
    void dateTimeIndexChanged();
    void modelAltered();

protected:
    QAbstractModelMapper(QAbstractModelMapperPrivate &d, QObject *parent = nullptr);
    QScopedPointer<QAbstractModelMapperPrivate> d_ptr;

    QModelIndex modelIndex(int dataIndex, int valueIndex) const;
    qreal modelValue(int dataIndex, int valueIndex) const;
    QVariant getData(int dataIndex, int valueIndex) const;

    void onDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight,
            const QList<int> &roles);

    void onColumnsInserted(const QModelIndex &parent, int first, int last);
    void onColumnsRemoved(const QModelIndex &parent, int first, int last);

    void onRowsInserted(const QModelIndex &parent, int first, int last);
    void onRowsRemoved(const QModelIndex &parent, int first, int last);

    void onColumnsAboutToBeRemoved(const QModelIndex &parent, int first, int last);
    void onRowsAboutToBeRemoved(const QModelIndex &parent, int first, int last);

    void onModelAmended();
    void onModelDestroyed();

    void fillGhostData(int first, int last);

private:
    Q_DISABLE_COPY(QAbstractModelMapper)
};

class QValueModelMapperPrivate;

class Q_TIMESERIESCHARTS_EXPORT QValueModelMapper : public QAbstractModelMapper {
    Q_OBJECT
    Q_PROPERTY(int valueIndex READ valueIndex WRITE setValueIndex NOTIFY valueIndexChanged)
    Q_DECLARE_PRIVATE(QValueModelMapper)

    QML_ANONYMOUS
public:
    QValueModelMapper(QObject *parent = nullptr);

    Q_INVOKABLE qreal value(int index) const override;

    int valueIndex() const;
    void setValueIndex(int index);

signals:
    void valueIndexChanged();

protected:
    QValueModelMapper(QValueModelMapperPrivate &d, QObject *parent = nullptr);

private:
    Q_DISABLE_COPY(QValueModelMapper)
};

class QColorModelMapperPrivate;

class Q_TIMESERIESCHARTS_EXPORT QColorModelMapper : public QValueModelMapper {
    Q_OBJECT
    Q_PROPERTY(int colorIndex READ colorIndex WRITE setColorIndex NOTIFY colorIndexChanged)
    Q_DECLARE_PRIVATE(QColorModelMapper)

    QML_ANONYMOUS
public:
    QColorModelMapper(QObject *parent = nullptr);

    Q_INVOKABLE QColor color(int index) const;

    int colorIndex() const;
    void setColorIndex(int index);

signals:
    void colorIndexChanged();

private:
    Q_DISABLE_COPY(QColorModelMapper)
};


class QBandModelMapperPrivate;

class Q_TIMESERIESCHARTS_EXPORT QBandModelMapper : public QAbstractModelMapper {
    Q_OBJECT
    Q_PROPERTY(int upperIndex READ upperIndex WRITE setUpperIndex NOTIFY upperIndexChanged)
    Q_PROPERTY(int lowerIndex READ lowerIndex WRITE setLowerIndex NOTIFY upperIndexChanged)
    Q_DECLARE_PRIVATE(QBandModelMapper)

    QML_ANONYMOUS
public:
    QBandModelMapper(QObject *parent = nullptr);

    Q_INVOKABLE qreal value(int index) const override;
    Q_INVOKABLE qreal upper(int index) const;
    Q_INVOKABLE qreal lower(int index) const;

    bool isItemEmpty(int index) const override;

    int upperIndex() const;
    void setUpperIndex(int index);

    int lowerIndex() const;
    void setLowerIndex(int index);

signals:
    void upperIndexChanged();
    void lowerIndexChanged();

private:
    Q_DISABLE_COPY(QBandModelMapper)
};

class QOhlcModelMapperPrivate;

class Q_TIMESERIESCHARTS_EXPORT QOhlcModelMapper : public QAbstractModelMapper {
    Q_OBJECT
    Q_PROPERTY(int openIndex READ openIndex WRITE setOpenIndex NOTIFY openIndexChanged)
    Q_PROPERTY(int highIndex READ highIndex WRITE setHighIndex NOTIFY highIndexChanged)
    Q_PROPERTY(int lowIndex READ lowIndex WRITE setLowIndex NOTIFY lowIndexChanged)
    Q_PROPERTY(int closeIndex READ closeIndex WRITE setCloseIndex NOTIFY closeIndexChanged)
    Q_DECLARE_PRIVATE(QOhlcModelMapper)

    QML_ANONYMOUS
public:
    QOhlcModelMapper(QObject *parent = nullptr);

    Q_INVOKABLE qreal value(int index) const override;
    Q_INVOKABLE qreal open(int index) const;
    Q_INVOKABLE qreal high(int index) const;
    Q_INVOKABLE qreal low(int index) const;
    Q_INVOKABLE qreal close(int index) const;

    bool isItemEmpty(int index) const override;

    int openIndex() const;
    void setOpenIndex(int index);
    int highIndex() const;
    void setHighIndex(int index);
    int lowIndex() const;
    void setLowIndex(int index);
    int closeIndex() const;
    void setCloseIndex(int index);

signals:
    void openIndexChanged();
    void highIndexChanged();
    void lowIndexChanged();
    void closeIndexChanged();

private:
    Q_DISABLE_COPY(QOhlcModelMapper)
};

QT_END_NAMESPACE

#endif // MODELMAPPERS_H
