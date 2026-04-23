// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QSTROKECONFIGURATION_H
#define QSTROKECONFIGURATION_H

#include <QtGui/QPen>
#include <QtQuick/QSGNode>
#include <QtQuick/QQuickPaintedItem>

QT_BEGIN_NAMESPACE

class QStrokeConfiguration : public QObject {
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY widthChanged)
    Q_PROPERTY(qreal miterLimit READ miterLimit WRITE setMiterLimit NOTIFY miterLimitChanged)
    Q_PROPERTY(Qt::PenCapStyle capStyle READ capStyle WRITE setCapStyle NOTIFY capStyleChanged)
    Q_PROPERTY(Qt::PenJoinStyle joinStyle READ joinStyle WRITE setJoinStyle NOTIFY joinStyleChanged)
    Q_PROPERTY(QList<qreal> dashPattern READ dashPattern WRITE setDashPattern NOTIFY dashPatternChanged)

    QML_ANONYMOUS
public:
    QStrokeConfiguration(QObject *parent = nullptr);

    QColor color() const;
    void setColor(const QColor& value);

    qreal width() const;
    void setWidth(qreal value);

    qreal miterLimit() const;
    void setMiterLimit(qreal value);

    Qt::PenCapStyle capStyle() const;
    void setCapStyle(Qt::PenCapStyle value);

    Qt::PenJoinStyle joinStyle() const;
    void setJoinStyle(Qt::PenJoinStyle value);

    QList<qreal> dashPattern();
    void setDashPattern(const QList<qreal>& value);

    QPen pen() const;

signals:
    void strokeConfigurationDirty(QSGNode::DirtyStateBit bit);
    void colorChanged();
    void widthChanged();
    void miterLimitChanged();
    void capStyleChanged();
    void joinStyleChanged();
    void dashPatternChanged();

private:
    QPen m_pen;

};

QT_END_NAMESPACE

#endif // QSTROKECONFIGURATION_H
