// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QCONSTANTLINE_H
#define QCONSTANTLINE_H

#include "qabstractrenderable.h"

QT_BEGIN_NAMESPACE

class QConstantLinePrivate;

class QConstantLine : public QAbstractRenderable
{
    Q_OBJECT
    Q_PROPERTY(Qt::Orientations orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(QList<qreal> dashPattern READ dashPattern WRITE setDashPattern NOTIFY dashPatternChanged)
    Q_PROPERTY(Qt::PenCapStyle capStyle READ capStyle WRITE setCapStyle NOTIFY capStyleChanged)
    Q_DECLARE_PRIVATE(QConstantLine)

    QML_NAMED_ELEMENT(ConstantLine)
public:
    QConstantLine(QQuickItem* parent = nullptr);

    Qt::Orientations orientation() const;
    void setOrientation(Qt::Orientations value);

    QColor color() const;
    void setColor(const QColor& value);

    QList<qreal> dashPattern() const;
    void setDashPattern(const QList<qreal>& value);

    Qt::PenCapStyle capStyle() const;
    void setCapStyle(Qt::PenCapStyle value);

signals:
    void orientationChanged();
    void colorChanged();
    void dashPatternChanged();
    void capStyleChanged();

private:
    void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

    Q_DISABLE_COPY(QConstantLine)
};

QT_END_NAMESPACE

#endif // QCONSTANTLINE_H
