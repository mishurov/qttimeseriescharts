// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef QTIMEAXIS_H
#define QTIMEAXIS_H

#include "qabstractaxis.h"

QT_BEGIN_NAMESPACE

class QTimeAxisPrivate;

class QTimeAxis : public QAbstractAxis
{
    Q_OBJECT
    Q_PROPERTY(qreal barSpacing READ barSpacing WRITE setBarSpacing NOTIFY barSpacingChanged)
    Q_PROPERTY(qreal minBarSpacing READ minBarSpacing WRITE setMinBarSpacing NOTIFY minBarSpacingChanged)
    Q_PROPERTY(qreal rightOffset READ rightOffset WRITE setRightOffset NOTIFY rightOffsetChanged)
    Q_PROPERTY(QByteArray timeZoneIANA READ timeZoneIANA WRITE setTimeZoneIANA NOTIFY timeZoneIANAChanged)
    Q_PROPERTY(qreal contentX READ contentX WRITE setContentX NOTIFY contentXChanged)
    Q_PROPERTY(qreal contentWidth READ contentWidth WRITE setContentWidth NOTIFY contentWidthChanged)
    Q_PROPERTY(QDateTime visibleDateTimeMin READ visibleDateTimeMin WRITE setVisibleDateTimeMin NOTIFY visibleDateTimeMinChanged)
    Q_PROPERTY(QDateTime visibleDateTimeMax READ visibleDateTimeMax WRITE setVisibleDateTimeMax NOTIFY visibleDateTimeMaxChanged)
    Q_DECLARE_PRIVATE(QTimeAxis)

    QML_NAMED_ELEMENT(TimeAxis)
public:
    enum TickLabelType {
        DateTime,
        Year,
        Month,
        DayOfMonth,
        Time,
        TimeWithSeconds,
        TimeWithMilliseconds,
    };
    Q_ENUM(TickLabelType)

    QTimeAxis(QQuickItem* parent = nullptr);
    void componentComplete() override;

    qreal barSpacing() const;
    void setBarSpacing(qreal value);

    qreal minBarSpacing() const;
    void setMinBarSpacing(qreal value);

    qreal rightOffset() const;
    void setRightOffset(qreal value);

    QByteArray timeZoneIANA() const;
    void setTimeZoneIANA(QByteArray value);
    const QTimeZone& timeZone() const;

    qreal contentX() const;
    void setContentX(qreal value);

    qreal contentWidth() const;
    void setContentWidth(qreal value);

    QDateTime visibleDateTimeMin() const;
    void setVisibleDateTimeMin(const QDateTime& value);

    QDateTime visibleDateTimeMax() const;
    void setVisibleDateTimeMax(const QDateTime& value);

    Q_INVOKABLE void setVisibleDateTimeRange(const QDateTime& from, const QDateTime& to);

    QString logicalToLabel(qreal logical) const override;

    qreal logicalToCoordinate(qreal logical) const override;
    qreal coordinateToLogical(qreal coordinate) const override;

signals:
    void barSpacingChanged();
    void minBarSpacingChanged();
    void rightOffsetChanged();
    void timeZoneIANAChanged();
    void contentXChanged();
    void contentWidthChanged();
    void visibleDateTimeMinChanged();
    void visibleDateTimeMaxChanged();

protected:
    void updateImplicitHeight();
    void markRendererDirty();

private:
    Q_DISABLE_COPY(QTimeAxis)
};

QT_END_NAMESPACE

#endif // QTIMEAXIS_H
