// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "bubblechart.h"
#include <QCanvasPainter>

#include <QQmlFile>

#include <QFile>
#include <QTextStream>
#include <algorithm>
#include <cmath>

using namespace Qt::StringLiterals;

//! [constructor]
BubbleSeries::BubbleSeries(QObject *parent)
    : QCustomSeries(parent)
{
    setCustomSeriesPainter(new BubbleChart());
    append();
}
//! [constructor]

BubbleSeries::~BubbleSeries() = default;

void BubbleSeries::updateRange()
{
    if (m_dataPoints.isEmpty())
        return;

    const auto xs = std::minmax_element(
        m_dataPoints.cbegin(), m_dataPoints.cend(), [](const DataPoint &a, const DataPoint &b) {
            return a.x < b.x;
        });
    const auto ys = std::minmax_element(
        m_dataPoints.cbegin(), m_dataPoints.cend(), [](const DataPoint &a, const DataPoint &b) {
            return a.y < b.y;
        });
    m_minX = xs.first->x;
    m_maxX = xs.second->x;
    m_minY = ys.first->y;
    m_maxY = ys.second->y;
    emit rangeChanged();
}

bool BubbleSeries::loadCsv(const QUrl &url)
{
    const QString path = QQmlFile::urlToLocalFileOrQrc(url);
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "BubbleSeries::loadCsv: cannot open" << path << file.errorString();
        return false;
    }

    QTextStream in(&file);
    const QStringList header = in.readLine().split(u',');
    const int countryCol = header.indexOf(u"country"_s);
    const int yearCol = header.indexOf(u"year"_s);
    const int gdpCol = header.indexOf(u"gdp_per_capita"_s);

    const int lifeCol = header.indexOf(u"life_expectancy"_s);
    const int popCol = header.indexOf(u"population"_s);
    if (countryCol < 0 || yearCol < 0 || gdpCol < 0 || lifeCol < 0 || popCol < 0) {
        qWarning() << "BubbleSeries::loadCsv: missing required columns in" << path;
        return false;
    }

    const int maxCol = std::max({countryCol, yearCol, gdpCol, lifeCol, popCol});

    // Bubbles are colored by country; colors are handed out in order of first appearance
    // and reused if there are more countries than colors.
    static const QColor palette[] = {
        QColor(0x4e79a7),
        QColor(0xf28e2b),
        QColor(0x59a14f),
        QColor(0xe15759),
        QColor(0x76b7b2),
        QColor(0xedc948),
        QColor(0xb07aa1),
        QColor(0xff9da7),
    };

    constexpr int paletteSize = int(std::size(palette));

    QList<DataPoint> points;
    int lineNumber = 1;

    QHash<QString, QColor> assignedColors;
    QStringList countries;

    while (!in.atEnd()) {
        ++lineNumber;
        const QString line = in.readLine();

        if (line.trimmed().isEmpty())
            continue;

        const QStringList fields = line.split(u',');
        bool yearOk = false, gdpOk = false, lifeOk = false, popOk = false;
        if (fields.size() > maxCol) {
            const int year = fields.at(yearCol).toInt(&yearOk);
            const qreal gdp = fields.at(gdpCol).toDouble(&gdpOk);
            const qreal life = fields.at(lifeCol).toDouble(&lifeOk);
            const qreal pop = fields.at(popCol).toDouble(&popOk);

            if (yearOk && gdpOk && lifeOk && popOk) {
                const QString country = fields.at(countryCol);
                auto it = assignedColors.find(country);
                if (it == assignedColors.end()) {
                    it = assignedColors.insert(country, palette[countries.size() % paletteSize]);
                    countries.append(country);
                }
                points.append({gdp, life, pop, it.value(), year, country});
                continue;
            }
        }
        qWarning() << "BubbleSeries::loadCsv: skipping malformed line" << lineNumber << "in"
                   << path;
    }

    if (points.isEmpty())
        return false;

    const auto years = std::minmax_element(
        points.cbegin(), points.cend(), [](const DataPoint &a, const DataPoint &b) {
            return a.year < b.year;
        });
    const int minYear = years.first->year;
    const int maxYear = years.second->year;

    m_dataPoints = std::move(points);
    m_countryColors = std::move(assignedColors);
    if (m_countries != countries) {
        m_countries = std::move(countries);
        emit countriesChanged();
    }
    if (m_minYear != minYear || m_maxYear != maxYear) {
        m_minYear = minYear;
        m_maxYear = maxYear;
        emit yearRangeChanged();
    }

    // Newly loaded data starts out unfiltered.
    if (m_yearFrom != m_minYear) {
        m_yearFrom = m_minYear;
        emit yearFromChanged();
    }
    if (m_yearTo != m_maxYear) {
        m_yearTo = m_maxYear;
        emit yearToChanged();
    }
    if (m_visibleCountries != m_countries) {
        m_visibleCountries = m_countries;
        emit visibleCountriesChanged();
    }

    updateRange();
    emit update();
    return true;
}

QColor BubbleSeries::getColor(const QString &country) const
{
    return m_countryColors.value(country);
}

void BubbleSeries::setYearFrom(int year)
{
    if (m_yearFrom == year)
        return;
    m_yearFrom = year;
    emit yearFromChanged();
    emit update();
}

void BubbleSeries::setYearTo(int year)
{
    if (m_yearTo == year)
        return;
    m_yearTo = year;
    emit yearToChanged();
    emit update();
}

void BubbleSeries::setVisibleCountries(const QStringList &countries)
{
    if (m_visibleCountries == countries)
        return;
    m_visibleCountries = countries;
    emit visibleCountriesChanged();
    emit update();
}

void BubbleSeries::setCountryVisible(const QString &country, bool visible)
{
    if (m_visibleCountries.contains(country) == visible)
        return;

    QStringList countries = m_visibleCountries;
    if (visible)
        countries.append(country);
    else
        countries.removeAll(country);
    setVisibleCountries(countries);
}

bool BubbleSeries::isPointVisible(const DataPoint &point) const
{
    // Points added with addPoint() have no country or year and are always shown.
    if (point.country.isEmpty())
        return true;
    return point.year >= m_yearFrom && point.year <= m_yearTo
           && m_visibleCountries.contains(point.country);
}

//! [synchronize]
void BubbleChart::synchronizeData(QCustomSeries *series, QCanvasPainterItem *item)
{
    Q_UNUSED(item);
    auto *bubbleSeries = qobject_cast<BubbleSeries *>(series);
    if (!bubbleSeries)
        return;

    const auto &dataPoints = bubbleSeries->dataPoints();

    // Bubble area is proportional to the value, with the largest bubble
    // getting maxRadius pixels. The scale uses all points, not just the
    // visible ones, so bubble sizes stay stable while filtering.
    constexpr qreal maxRadius = 40;
    qreal maxValue = 0;
    for (const auto &point : dataPoints)
        maxValue = std::max(maxValue, point.z);

    m_renderData.clear();
    m_renderData.reserve(dataPoints.size());
    for (const auto &point : dataPoints) {
        if (!bubbleSeries->isPointVisible(point))
            continue;
        const qreal x = bubbleSeries->mapX(point.x);
        const qreal y = bubbleSeries->mapY(point.y);
        const qreal r = maxValue > 0 ? maxRadius * std::sqrt(point.z / maxValue) : 0;
        m_renderData.append({x, y, r, point.color});
    }

    // Paint the biggest bubbles first so smaller ones are never hidden behind them.
    std::sort(m_renderData.begin(), m_renderData.end(), [](const RenderData &a, const RenderData &b) {
        return a.r > b.r;
    });
}
//! [synchronize]

//! [paint]
void BubbleChart::canvasPaint(QCanvasPainter *p)
{
    p->setLineWidth(1.5);
    for (const auto &data : std::as_const(m_renderData)) {
        QColor fill = data.color;
        fill.setAlphaF(0.65);

        p->beginPath();
        p->circle(data.x, data.y, data.r);
        p->setFillStyle(fill);
        p->fill();
        p->setStrokeStyle(data.color.darker(130));
        p->stroke();
    }
}
//! [paint]
