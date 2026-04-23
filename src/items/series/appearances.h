// Copyright (C) 2026 Alexander Mishurov
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only

#ifndef APPEARANCES_H
#define APPEARANCES_H

#include <QtQml/QtQml>
#include <QtQuick/QSGNode>

QT_BEGIN_NAMESPACE

class QStrokeConfiguration;
class QAbstractStrokeAppearancePrivate;
class QAbstractSeries;

class QAbstractStrokeAppearance : public QObject {
    Q_OBJECT
    Q_PROPERTY(QStrokeConfiguration* strokeConfiguration READ strokeConfiguration)
    Q_DECLARE_PRIVATE(QAbstractStrokeAppearance)

    QML_ANONYMOUS
public:
    virtual ~QAbstractStrokeAppearance();
    QStrokeConfiguration* strokeConfiguration();
    void setSeries(QAbstractSeries* series);
protected:
    QAbstractStrokeAppearance(
        QAbstractStrokeAppearancePrivate &d,
        QObject *parent = nullptr
    );
    QScopedPointer<QAbstractStrokeAppearancePrivate> d_ptr;

    virtual void onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit) = 0;

private:
    Q_DISABLE_COPY(QAbstractStrokeAppearance)
};


class QLineAppearancePrivate;

class QLineAppearance : public QAbstractStrokeAppearance {
    Q_OBJECT
    Q_PROPERTY(bool drawStroke READ drawStroke WRITE setDrawStroke NOTIFY drawStrokeChanged)
    Q_PROPERTY(QColor strokeColor READ strokeColor WRITE setStrokeColor NOTIFY strokeColorChanged)
    Q_PROPERTY(qreal strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)
    Q_PROPERTY(bool stepped READ stepped WRITE setStepped NOTIFY steppedChanged)
    Q_PROPERTY(bool smoothColors READ smoothColors WRITE setSmoothColors NOTIFY smoothColorsChanged)
    Q_DECLARE_PRIVATE(QLineAppearance)

    QML_ANONYMOUS
public:
    QLineAppearance(QObject *parent = nullptr);

    bool drawStroke() const;
    void setDrawStroke(bool value);

    QColor strokeColor() const;
    void setStrokeColor(const QColor& value);

    qreal strokeWidth() const;
    void setStrokeWidth(qreal value);

    bool stepped() const;
    virtual void setStepped(bool value);

    bool smoothColors() const;
    void setSmoothColors(bool value);

signals:
    void drawStrokeChanged();
    void strokeColorChanged();
    void strokeWidthChanged();
    void steppedChanged();
    void smoothColorsChanged();

protected:
    QLineAppearance(QLineAppearancePrivate &d, QObject *parent = nullptr);

    virtual void onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit) override;
private:
    Q_DISABLE_COPY(QLineAppearance)
};

class QAreaAppearancePrivate;

class QAreaAppearance : public QLineAppearance {
    Q_OBJECT
    Q_PROPERTY(bool drawFill READ drawFill WRITE setDrawFill NOTIFY drawFillChanged)
    Q_PROPERTY(QColor topColor READ topColor WRITE setTopColor NOTIFY topColorChanged)
    Q_PROPERTY(QColor baseColor READ baseColor WRITE setBaseColor NOTIFY baseColorChanged)
    Q_PROPERTY(QColor bottomStrokeColor READ bottomStrokeColor WRITE setBottomStrokeColor NOTIFY bottomStrokeColorChanged)
    Q_PROPERTY(QColor bottomBaseColor READ bottomBaseColor WRITE setBottomBaseColor NOTIFY bottomBaseColorChanged)
    Q_PROPERTY(QColor bottomColor READ bottomColor WRITE setBottomColor NOTIFY bottomColorChanged)
    Q_PROPERTY(qreal baseValue READ baseValue WRITE setBaseValue NOTIFY baseValueChanged)
    Q_DECLARE_PRIVATE(QAreaAppearance)

    QML_ANONYMOUS
public:
    QAreaAppearance(QObject *parent = nullptr);

    bool drawFill() const;
    void setDrawFill(bool value);

    QColor topColor() const;
    void setTopColor(const QColor& color);

    QColor baseColor() const;
    void setBaseColor(const QColor& color);

    QColor bottomStrokeColor() const;
    void setBottomStrokeColor(const QColor& color);

    QColor bottomBaseColor() const;
    void setBottomBaseColor(const QColor& color);
    QColor bottomColor() const;
    void setBottomColor(const QColor& color);

    qreal baseValue() const;
    void setBaseValue(qreal value);

signals:
    void drawFillChanged();
    void topColorChanged();
    void baseColorChanged();
    void bottomStrokeColorChanged();
    void bottomBaseColorChanged();
    void bottomColorChanged();
    void baseValueChanged();

private:
    Q_DISABLE_COPY(QAreaAppearance)
};

class QHistogramAppearancePrivate;

class QHistogramAppearance : public QAbstractStrokeAppearance {
    Q_OBJECT
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor NOTIFY fillColorChanged)
    Q_PROPERTY(QColor strokeColor READ strokeColor WRITE setStrokeColor NOTIFY strokeColorChanged)
    Q_PROPERTY(qreal strokeWidth READ strokeWidth WRITE setStrokeWidth NOTIFY strokeWidthChanged)
    Q_PROPERTY(qreal baseValue READ baseValue WRITE setBaseValue NOTIFY baseValueChanged)
    Q_PROPERTY(qreal barWidth READ barWidth WRITE setBarWidth NOTIFY barWidthChanged)
    Q_PROPERTY(qreal cornerRadius READ cornerRadius WRITE setCornerRadius NOTIFY cornerRadiusChanged)
    Q_PROPERTY(bool drawStroke READ drawStroke WRITE setDrawStroke NOTIFY drawStrokeChanged)
    Q_PROPERTY(bool drawFill READ drawFill WRITE setDrawFill NOTIFY drawFillChanged)
    Q_DECLARE_PRIVATE(QHistogramAppearance)

    QML_ANONYMOUS
public:
    QHistogramAppearance(QObject *parent = nullptr);

    QColor fillColor() const;
    void setFillColor(const QColor& value);

    QColor strokeColor() const;
    void setStrokeColor(const QColor& value);

    qreal strokeWidth() const;
    void setStrokeWidth(qreal value);

    qreal baseValue() const;
    void setBaseValue(qreal value);

    qreal barWidth() const;
    void setBarWidth(qreal value);

    qreal cornerRadius() const;
    void setCornerRadius(qreal value);

    bool drawStroke() const;
    void setDrawStroke(bool value);

    bool drawFill() const;
    void setDrawFill(bool value);

signals:
    void fillColorChanged();
    void strokeColorChanged();
    void strokeWidthChanged();
    void baseValueChanged();
    void barWidthChanged();
    void cornerRadiusChanged();
    void drawStrokeChanged();
    void drawFillChanged();

private:
    void onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit) override;

    Q_DISABLE_COPY(QHistogramAppearance)
};


class QCandlestickAppearancePrivate;

class QCandlestickAppearance : public QAbstractStrokeAppearance {
    Q_OBJECT
    Q_PROPERTY(QColor bodyUpColor READ bodyUpColor WRITE setBodyUpColor NOTIFY bodyUpColorChanged)
    Q_PROPERTY(QColor bodyDownColor READ bodyDownColor WRITE setBodyDownColor NOTIFY bodyDownColorChanged)
    Q_PROPERTY(QColor strokeUpColor READ strokeUpColor WRITE setStrokeUpColor NOTIFY strokeUpColorChanged)
    Q_PROPERTY(QColor strokeDownColor READ strokeDownColor WRITE setStrokeDownColor NOTIFY strokeDownColorChanged)
    Q_PROPERTY(QColor wickUpColor READ wickUpColor WRITE setWickUpColor NOTIFY wickUpColorChanged)
    Q_PROPERTY(QColor wickDownColor READ wickDownColor WRITE setWickDownColor NOTIFY wickDownColorChanged)
    Q_PROPERTY(QStrokeConfiguration* wickStrokeConfiguration READ wickStrokeConfiguration)
    Q_PROPERTY(qreal bodyWidth READ bodyWidth WRITE setBodyWidth NOTIFY bodyWidthChanged)
    Q_PROPERTY(qreal cornerRadius READ cornerRadius WRITE setCornerRadius NOTIFY cornerRadiusChanged)
    Q_PROPERTY(bool drawStroke READ drawStroke WRITE setDrawStroke NOTIFY drawStrokeChanged)
    Q_PROPERTY(bool drawBodies READ drawBodies WRITE setDrawBodies NOTIFY drawBodiesChanged)
    Q_DECLARE_PRIVATE(QCandlestickAppearance)

    QML_ANONYMOUS
signals:
    void bodyUpColorChanged();
    void bodyDownColorChanged();
    void strokeUpColorChanged();
    void strokeDownColorChanged();
    void wickUpColorChanged();
    void wickDownColorChanged();
    void bodyWidthChanged();
    void cornerRadiusChanged();
    void drawStrokeChanged();
    void drawBodiesChanged();

public:
    QCandlestickAppearance(QObject *parent = nullptr);

    QColor bodyUpColor() const;
    void setBodyUpColor(const QColor& color);

    QColor bodyDownColor() const;
    void setBodyDownColor(const QColor& color);

    QColor strokeUpColor() const;
    void setStrokeUpColor(const QColor& color);

    QColor strokeDownColor() const;
    void setStrokeDownColor(const QColor& color);

    QColor wickUpColor() const;
    void setWickUpColor(const QColor& color);

    QColor wickDownColor() const;
    void setWickDownColor(const QColor& color);

    QStrokeConfiguration* wickStrokeConfiguration();

    qreal bodyWidth() const;
    void setBodyWidth(qreal width);

    qreal cornerRadius() const;
    void setCornerRadius(qreal radius);

    bool drawStroke() const;
    void setDrawStroke(bool drawStroke);

    bool drawBodies() const;
    void setDrawBodies(bool drawBodies);

private:
    void onStrokeConfigurationDirty(QSGNode::DirtyStateBit bit) override;

    Q_DISABLE_COPY(QCandlestickAppearance)
};

QT_END_NAMESPACE

#endif // APPEARANCES_H
