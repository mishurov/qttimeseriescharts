// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QGRIDLINES_H
#define QGRIDLINES_H

#include "qabstractrenderable.h"

QT_BEGIN_NAMESPACE

class QAbstractAxis;
class QGridLinesPrivate;

class QGridLines : public QAbstractRenderable
{
    Q_OBJECT
    Q_PROPERTY(QList<QAbstractAxis *> axes READ axes WRITE setAxes NOTIFY axesChanged)
    Q_PROPERTY(QColor horizontalLinesColor READ horizontalLinesColor WRITE setHorizontalLinesColor NOTIFY horizontalLinesColorChanged)
    Q_PROPERTY(QColor verticalLinesColor READ verticalLinesColor WRITE setVerticalLinesColor NOTIFY verticalLinesColorChanged)
    Q_PROPERTY(qreal horizontalLinesWidth READ horizontalLinesWidth WRITE setHorizontalLinesWidth NOTIFY horizontalLinesWidthChanged)
    Q_PROPERTY(qreal verticalLinesWidth READ verticalLinesWidth WRITE setVerticalLinesWidth NOTIFY verticalLinesWidthChanged)
    Q_DECLARE_PRIVATE(QGridLines)

    QML_NAMED_ELEMENT(GridLines)
public:
    QGridLines(QQuickItem* parent = nullptr);

    const QList<QAbstractAxis *>& axes() const;
    void setAxes(QList<QAbstractAxis *>& axes);

    Q_INVOKABLE void addAxis(QAbstractAxis *axis);
    Q_INVOKABLE void removeAxis(QAbstractAxis *axis);

    const QColor& horizontalLinesColor() const;
    void setHorizontalLinesColor(const QColor& color);

    const QColor& verticalLinesColor() const;
    void setVerticalLinesColor(const QColor& color);

    qreal horizontalLinesWidth() const;
    void setHorizontalLinesWidth(qreal width);

    qreal verticalLinesWidth() const;
    void setVerticalLinesWidth(qreal width);

signals:
    void axesChanged();
    void horizontalLinesColorChanged();
    void verticalLinesColorChanged();
    void horizontalLinesWidthChanged();
    void verticalLinesWidthChanged();


private:
    void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

    void updateDirtyGeometry();
    void updateDirtyMaterial();

    Q_DISABLE_COPY(QGridLines)
};

QT_END_NAMESPACE

#endif // QGRIDLINES_H
