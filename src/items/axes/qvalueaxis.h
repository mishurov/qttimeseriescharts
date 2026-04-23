// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QVALUEAXIS_H
#define QVALUEAXIS_H

#include "qabstractaxis.h"

QT_BEGIN_NAMESPACE

class QChartsAnimation;

class QAutoScalePrivate;

class QAutoScale : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(qreal marginTop READ marginTop WRITE setMarginTop NOTIFY marginTopChanged)
    Q_PROPERTY(qreal marginBottom READ marginBottom WRITE setMarginBottom NOTIFY marginBottomChanged)
    Q_PROPERTY(QChartsAnimation* animation READ animation NOTIFY animationChanged)
    Q_DECLARE_PRIVATE(QAutoScale)

    QML_ANONYMOUS
public:
    QAutoScale(QObject *parent = nullptr);
    virtual ~QAutoScale();

    bool enabled() const;
    void setEnabled(bool value);

    qreal marginTop() const;
    void setMarginTop(qreal value);

    qreal marginBottom() const;
    void setMarginBottom(qreal value);

    QChartsAnimation* animation();

    Q_INVOKABLE void scale(bool animate);
signals:
    void enabledChanged();
    void marginTopChanged();
    void marginBottomChanged();
    void animationChanged();

protected:
    QAutoScale(
        QAutoScalePrivate &d,
        QObject *parent = nullptr
    );
    QScopedPointer<QAutoScalePrivate> d_ptr;

private:
    Q_DISABLE_COPY(QAutoScale)
};


class QValueAxisPrivate;

class QValueAxis : public QAbstractAxis
{
    Q_OBJECT
    Q_PROPERTY(QAutoScale* autoScale READ autoScale NOTIFY autoScaleChanged)
    Q_PROPERTY(ScaleMode scaleMode READ scaleMode WRITE setScaleMode NOTIFY scaleModeChanged)
    Q_PROPERTY(bool inverted READ inverted WRITE setInverted NOTIFY invertedChanged)
    Q_PROPERTY(bool entireTextOnly READ entireTextOnly WRITE setEntireTextOnly NOTIFY entireTextOnlyChanged)
    Q_PROPERTY(qreal minimumWidth READ minimumWidth WRITE setMinimumWidth NOTIFY minimumWidthChanged)
    Q_PROPERTY(qreal maximumWidth READ maximumWidth WRITE setMaximumWidth NOTIFY maximumWidthChanged)
    Q_PROPERTY(qreal contentY READ contentY WRITE setContentY NOTIFY contentYChanged)
    Q_PROPERTY(qreal contentHeight READ contentHeight WRITE setContentHeight NOTIFY contentHeightChanged)
    Q_PROPERTY(int labelDecimalPlaces READ labelDecimalPlaces WRITE setLabelDecimalPlaces NOTIFY labelDecimalPlacesChanged)
    Q_PROPERTY(qreal minValue READ minValue NOTIFY minValueChanged)
    Q_PROPERTY(qreal maxValue READ maxValue NOTIFY maxValueChanged)
    Q_DECLARE_PRIVATE(QValueAxis)

    QML_NAMED_ELEMENT(ValueAxis)
public:
    enum ScaleMode {
        Normal,
        Logarithmic,
        Percentage,
        IndexedTo100,
    };
    Q_ENUM(ScaleMode)

    QValueAxis(QQuickItem* parent = nullptr);
    void componentComplete() override;

    QAutoScale* autoScale();

    ScaleMode scaleMode() const;
    void setScaleMode(ScaleMode value);

    bool inverted() const;
    void setInverted(bool value);

    bool entireTextOnly() const;
    void setEntireTextOnly(bool value);

    qreal marginTop() const;
    void setMarginTop(qreal value);

    qreal marginBottom() const;
    void setMarginBottom(qreal value);

    qreal minimumWidth() const;
    void setMinimumWidth(qreal value);

    qreal maximumWidth() const;
    void setMaximumWidth(qreal value);

    int labelDecimalPlaces() const;
    void setLabelDecimalPlaces(int value);

    qreal contentY() const;
    void setContentY(qreal value);

    qreal contentHeight() const;
    void setContentHeight(qreal value);

    qreal minValue() const;
    qreal maxValue() const;

    QString logicalToLabel(qreal coordinate) const override;

    qreal logicalToCoordinate(qreal logical) const override;
    qreal coordinateToLogical(qreal coordinate) const override;

signals:
    void scaleModeChanged();
    void autoScaleChanged();
    void invertedChanged();
    void entireTextOnlyChanged();
    void marginTopChanged();
    void marginBottomChanged();
    void minimumWidthChanged();
    void maximumWidthChanged();
    void visibleMinChanged();
    void visibleMaxChanged();
    void contentYChanged();
    void contentHeightChanged();
    void labelDecimalPlacesChanged();
    void minValueChanged();
    void maxValueChanged();

protected:
    void updateImplicitWidth();

private:
    Q_DISABLE_COPY(QValueAxis)
};

QT_END_NAMESPACE

#endif // QVALUEAXIS_H
