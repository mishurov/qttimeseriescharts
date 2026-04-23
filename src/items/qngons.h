// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QNGONS_H
#define QNGONS_H

#include "qabstractrenderable.h"
#include "qstrokeconfiguration.h"

QT_BEGIN_NAMESPACE

class QNGonsPrivate;

class QNGons : public QAbstractRenderable
{
    Q_OBJECT
    Q_PROPERTY(QStrokeConfiguration* strokeConfiguration READ strokeConfiguration)
    Q_PROPERTY(int sideCount READ sideCount WRITE setSideCount NOTIFY sideCountChanged)
    Q_PROPERTY(qreal cornerRadius READ cornerRadius WRITE setCornerRadius NOTIFY cornerRadiusChanged)
    Q_PROPERTY(QList<QPointF> coordinates READ coordinates WRITE setCoordinates NOTIFY coordinatesChanged)
    Q_PROPERTY(QList<qreal> radiuses READ radiuses WRITE setRadiuses NOTIFY radiusesChanged)
    Q_PROPERTY(QList<QColor> fillColors READ fillColors WRITE setFillColors NOTIFY fillColorsChanged)
    Q_PROPERTY(QColor strokeColor READ strokeColor WRITE setStrokeColor NOTIFY strokeColorChanged)
    Q_PROPERTY(qreal strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)
    Q_DECLARE_PRIVATE(QNGons)

    QML_NAMED_ELEMENT(NGons)
public:
    QNGons(QQuickItem *parent = nullptr);

    QStrokeConfiguration* strokeConfiguration();

    int sideCount() const;
    void setSideCount(int value);

    qreal cornerRadius() const;
    void setCornerRadius(qreal value);

    QList<QPointF> coordinates() const;
    void setCoordinates(const QList<QPointF>& value);

    QList<qreal> radiuses() const;
    void setRadiuses(const QList<qreal>& value);

    QList<QColor> fillColors() const;
    void setFillColors(const QList<QColor>& value);

    QColor strokeColor() const;
    void setStrokeColor(const QColor& value);

    qreal strokeWidth() const;
    void setStrokeWidth(qreal value);

signals:
    void sideCountChanged();
    void cornerRadiusChanged();
    void coordinatesChanged();
    void radiusesChanged();
    void fillColorsChanged();
    void strokeColorChanged();
    void strokeWidthChanged();

private:
    void updateImplicitSize();
    void onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit);

    Q_DISABLE_COPY(QNGons)
};

QT_END_NAMESPACE

#endif // QNGONS_H
