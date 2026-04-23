// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTAXIS_H
#define QABSTRACTAXIS_H

#include <items/qabstractrenderable.h>

QT_BEGIN_NAMESPACE

class QAbstractSeries;

class QAbstractAxisPrivate;

class QAbstractAxis : public QAbstractRenderable
{
    Q_OBJECT
    Q_PROPERTY(Qt::Alignment ticksAlignment READ ticksAlignment WRITE setTicksAlignment NOTIFY ticksAlignmentChanged)
    Q_PROPERTY(bool drawTicks READ drawTicks WRITE setDrawTicks NOTIFY drawTicksChanged)
    Q_PROPERTY(bool drawBorder READ drawBorder WRITE setDrawBorder NOTIFY drawBorderChanged)
    Q_PROPERTY(QColor ticksColor READ ticksColor WRITE setTicksColor NOTIFY ticksColorChanged)
    Q_PROPERTY(QColor tickLabelsColor READ tickLabelsColor WRITE setTickLabelsColor NOTIFY tickLabelsColorChanged)
    Q_PROPERTY(qreal ticksLength READ ticksLength WRITE setTicksLength NOTIFY ticksLengthChanged)
    Q_PROPERTY(qreal ticksWidth READ ticksWidth WRITE setTicksWidth NOTIFY ticksWidthChanged)
    Q_PROPERTY(Qt::PenCapStyle ticksCapStyle READ ticksCapStyle WRITE setTicksCapStyle)
    Q_PROPERTY(QColor borderColor READ borderColor WRITE setBorderColor NOTIFY borderColorChanged)
    Q_PROPERTY(qreal borderWidth READ borderWidth WRITE setBorderWidth NOTIFY borderWidthChanged)
    Q_PROPERTY(Qt::PenCapStyle borderCapStyle READ borderCapStyle WRITE setBorderCapStyle)
    Q_PROPERTY(QFont font READ font WRITE setFont NOTIFY fontChanged)
    Q_PROPERTY(QJSValue tickLabelFormatter READ tickLabelFormatter WRITE setTickLabelFormatter NOTIFY tickLabelFormatterChanged)
    Q_PROPERTY(qreal padding READ padding WRITE setPadding NOTIFY paddingChanged)
    Q_PROPERTY(qreal tickSpacing READ tickSpacing WRITE setTickSpacing NOTIFY tickSpacingChanged)
    Q_PROPERTY(QString localeName READ localeName WRITE setLocaleName NOTIFY localeNameChanged)
    Q_PROPERTY(QColor gridLinesColor READ gridLinesColor WRITE setGridLinesColor NOTIFY gridLinesColorChanged)
    Q_PROPERTY(qreal gridLinesWidth READ gridLinesWidth WRITE setGridLinesWidth NOTIFY gridLinesWidthChanged)
    Q_PROPERTY(qreal visibleLogicalMin READ visibleLogicalMin WRITE setVisibleLogicalMin NOTIFY visibleLogicalMinChanged)
    Q_PROPERTY(qreal visibleLogicalMax READ visibleLogicalMax WRITE setVisibleLogicalMax NOTIFY visibleLogicalMaxChanged)
    Q_DECLARE_PRIVATE(QAbstractAxis)

    QML_ANONYMOUS
public:
    Qt::Alignment ticksAlignment() const;
    void setTicksAlignment(Qt::Alignment value);

    bool drawTicks() const;
    void setDrawTicks(bool value);

    bool drawBorder() const;
    void setDrawBorder(bool value);

    QColor tickLabelsColor() const;
    void setTickLabelsColor(const QColor& value);

    QColor ticksColor() const;
    void setTicksColor(const QColor& value);

    qreal ticksWidth() const;
    void setTicksWidth(qreal value);

    qreal ticksLength() const;
    void setTicksLength(qreal value);

    qreal padding() const;
    void setPadding(qreal value);

    qreal tickSpacing() const;
    void setTickSpacing(qreal value);

    Qt::PenCapStyle ticksCapStyle() const;
    void setTicksCapStyle(Qt::PenCapStyle value);

    QColor borderColor() const;
    void setBorderColor(const QColor& value);

    qreal borderWidth() const;
    void setBorderWidth(qreal value);

    Qt::PenCapStyle borderCapStyle() const;
    void setBorderCapStyle(Qt::PenCapStyle value);

    QFont font() const;
    void setFont(const QFont& value);

    const QJSValue& tickLabelFormatter() const;
    void setTickLabelFormatter(const QJSValue& value);

    QString localeName() const;
    void setLocaleName(const QString& value);
    const QLocale& locale() const;

    QColor gridLinesColor() const;
    void setGridLinesColor(const QColor& value);

    qreal gridLinesWidth() const;
    void setGridLinesWidth(qreal value);

    virtual qreal visibleLogicalMin() const;
    virtual void setVisibleLogicalMin(qreal value);

    virtual qreal visibleLogicalMax() const;
    virtual void setVisibleLogicalMax(qreal value);

    Q_INVOKABLE virtual void setVisibleLogicalRange(qreal min, qreal max);

    Q_INVOKABLE virtual void pan(qreal offset);
    Q_INVOKABLE virtual void zoom(qreal scale, qreal position = qQNaN());

    Q_INVOKABLE virtual QString logicalToLabel(qreal logical) const = 0;

    Q_INVOKABLE virtual qreal logicalToCoordinate(qreal logical) const = 0;
    Q_INVOKABLE virtual qreal coordinateToLogical(qreal coordinate) const = 0;
signals:
    void ticksAlignmentChanged();
    void drawTicksChanged();
    void drawBorderChanged();
    void tickLabelsColorChanged();
    void ticksColorChanged();
    void ticksWidthChanged();
    void ticksLengthChanged();
    void ticksCapStyleChanged();
    void paddingChanged();
    void tickSpacingChanged();
    void borderColorChanged();
    void borderWidthChanged();
    void borderCapStyleChanged();
    void fontChanged();
    void tickLabelFormatterChanged();
    void localeNameChanged();
    void gridLinesColorChanged();
    void gridLinesWidthChanged();
    void visibleLogicalMinChanged();
    void visibleLogicalMaxChanged();
    void visibleLogicalRangeChanged();
    void visibleRangeChanged();

protected:
    QAbstractAxis(QAbstractAxisPrivate &d, QQuickItem* parent = nullptr);
    void onSeriesDataChanged(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    );
private:
    Q_DISABLE_COPY(QAbstractAxis)
};

QT_END_NAMESPACE

#endif // QABSTRACTAXIS_H
