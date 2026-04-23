// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QABSTRACTSERIES_H
#define QABSTRACTSERIES_H

#include <items/qabstractrenderable.h>

QT_BEGIN_NAMESPACE

class QTimeAxis;
class QValueAxis;
class QLineAppearance;
class QAreaAppearance;
class QHistogramAppearance;
class QChartsAnimation;
class QDataResizeAnimation;
class QAbstractModelMapper;

class QAbstractSeriesPrivate;

class QAbstractSeries : public QAbstractRenderable
{
    Q_OBJECT
    Q_PROPERTY(QTimeAxis* timeAxis READ timeAxis WRITE setTimeAxis NOTIFY timeAxisChanged)
    Q_PROPERTY(QValueAxis* valueAxis READ valueAxis WRITE setValueAxis NOTIFY valueAxisChanged)
    Q_PROPERTY(Representation representation READ representation WRITE setRepresentation NOTIFY representationChanged)
    Q_PROPERTY(QLineAppearance* lineAppearance READ lineAppearance NOTIFY lineAppearanceChanged)
    Q_PROPERTY(QAreaAppearance* areaAppearance READ areaAppearance NOTIFY areaAppearanceChanged)
    Q_PROPERTY(QHistogramAppearance* histogramAppearance READ histogramAppearance NOTIFY histogramAppearanceChanged)
    Q_PROPERTY(QChartsAnimation* autoScaleAnimation READ autoScaleAnimation NOTIFY autoScaleAnimationChanged)
    Q_PROPERTY(QDataResizeAnimation* dataResizeAnimation READ dataResizeAnimation NOTIFY dataResizeAnimationChanged)
    Q_PROPERTY(QChartsAnimation* lastValueAnimation READ lastValueAnimation NOTIFY lastValueAnimationChanged)
    Q_DECLARE_PRIVATE(QAbstractSeries)

    QML_ANONYMOUS
public:
    enum Representation {
        Line,
        Area,
        Histogram,
        Candlesticks,
    };
    Q_ENUM(Representation)

    virtual QAbstractModelMapper* modelMapper();
    virtual QAbstractModelMapper* modelMapper() const;

    QPointer<QTimeAxis> timeAxis() const;
    virtual void setTimeAxis(QPointer<QTimeAxis> axis);

    QPointer<QValueAxis> valueAxis() const;
    virtual void setValueAxis(QPointer<QValueAxis> axis);

    Representation representation() const;
    void setRepresentation(Representation value);

    QLineAppearance* lineAppearance();
    QAreaAppearance* areaAppearance();
    QHistogramAppearance* histogramAppearance();

    QChartsAnimation* autoScaleAnimation();
    QDataResizeAnimation* dataResizeAnimation();
    QChartsAnimation* lastValueAnimation();

    Q_INVOKABLE int indexToTimeIndex(int index) const;
    Q_INVOKABLE int timeIndexToIndex(int timeIndex) const;

    Q_INVOKABLE int firstVisibleIndex() const;
    Q_INVOKABLE qreal firstVisibleValue() const;

    Q_INVOKABLE int lastVisibleIndex() const;
    Q_INVOKABLE qreal lastVisibleValue() const;

    Q_INVOKABLE qreal valueToLogical(qreal value) const;

    void connectModelMapper();

signals:
    void timeAxisChanged();
    void valueAxisChanged();
    void representationChanged();
    void lineAppearanceChanged();
    void areaAppearanceChanged();
    void histogramAppearanceChanged();
    void autoScaleAnimationChanged();
    void dataResizeAnimationChanged();
    void lastValueAnimationChanged();

protected:
    QAbstractSeries(QAbstractSeriesPrivate &d, QQuickItem* parent = nullptr);

    virtual void onModelDataChanged(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    );
    void onModelDataAboutToBeRemoved(
        QAbstractSeries* series,
        int leftIndex,
        int rightIndex
    );
    virtual void markRenderersDirty();
private:
    Q_DISABLE_COPY(QAbstractSeries)
};

QT_END_NAMESPACE

#endif // QABSTRACTSERIES_H
