// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef BUBBLECHART_H
#define BUBBLECHART_H

#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>
#include <QUrl>

#include <QCustomSeries>
#include <QCustomSeriesCanvasRenderer>

#include <QColor>

#include <qqmlregistration.h>

struct DataPoint
{
    qreal x;
    qreal y;
    qreal z;
    QColor color;
    int year = 0;
    QString country;
};

class BubbleSeries : public QCustomSeries
{
    Q_OBJECT
    QML_NAMED_ELEMENT(BubbleSeries)
    Q_PROPERTY(qreal minX READ minX NOTIFY rangeChanged)
    Q_PROPERTY(qreal maxX READ maxX NOTIFY rangeChanged)
    Q_PROPERTY(qreal minY READ minY NOTIFY rangeChanged)
    Q_PROPERTY(qreal maxY READ maxY NOTIFY rangeChanged)
    Q_PROPERTY(QStringList countries READ countries NOTIFY countriesChanged)
    Q_PROPERTY(int minYear READ minYear NOTIFY yearRangeChanged)
    Q_PROPERTY(int maxYear READ maxYear NOTIFY yearRangeChanged)
    Q_PROPERTY(int yearFrom READ yearFrom WRITE setYearFrom NOTIFY yearFromChanged)
    Q_PROPERTY(int yearTo READ yearTo WRITE setYearTo NOTIFY yearToChanged)
    Q_PROPERTY(
        QStringList visibleCountries READ visibleCountries WRITE setVisibleCountries NOTIFY
            visibleCountriesChanged)

public:
    explicit BubbleSeries(QObject *parent = nullptr);
    ~BubbleSeries() override;

    Q_INVOKABLE bool loadCsv(const QUrl &url);
    Q_INVOKABLE QColor getColor(const QString &country) const;
    const QList<DataPoint> &dataPoints() const { return m_dataPoints; }

    // Countries in order of first appearance in the loaded data.
    const QStringList &countries() const { return m_countries; }

    qreal minX() const { return m_minX; }
    qreal maxX() const { return m_maxX; }
    qreal minY() const { return m_minY; }
    qreal maxY() const { return m_maxY; }

    int minYear() const { return m_minYear; }
    int maxYear() const { return m_maxYear; }

    // Filtering: only points within [yearFrom, yearTo] whose country is in
    // visibleCountries are rendered.
    int yearFrom() const { return m_yearFrom; }
    void setYearFrom(int year);
    int yearTo() const { return m_yearTo; }
    void setYearTo(int year);
    const QStringList &visibleCountries() const { return m_visibleCountries; }
    void setVisibleCountries(const QStringList &countries);
    Q_INVOKABLE void setCountryVisible(const QString &country, bool visible);
    bool isPointVisible(const DataPoint &point) const;

Q_SIGNALS:
    void rangeChanged();
    void countriesChanged();
    void yearRangeChanged();
    void yearFromChanged();
    void yearToChanged();
    void visibleCountriesChanged();

private:
    void updateRange();

    QList<DataPoint> m_dataPoints;
    QHash<QString, QColor> m_countryColors;
    QStringList m_countries;
    QStringList m_visibleCountries;
    int m_minYear = 0;
    int m_maxYear = 0;
    int m_yearFrom = 0;
    int m_yearTo = 0;
    qreal m_minX = 0;
    qreal m_maxX = 1;
    qreal m_minY = 0;
    qreal m_maxY = 1;
};

// Draws the bubbles on the render thread. Everything needed for painting is
// copied from the series in synchronizeData().
//! [renderer-class]
class BubbleChart : public QCustomSeriesCanvasRenderer
{
public:
    void synchronizeData(QCustomSeries *series, QCanvasPainterItem *item) override;
    void canvasPaint(QCanvasPainter *p) override;

private:
    struct RenderData
    {
        qreal x;
        qreal y;
        qreal r;
        QColor color;
    };

    QList<RenderData> m_renderData;
};
//! [renderer-class]

#endif // BUBBLECHART_H
