// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
// Qt-Security score:significant reason:default

#include "softwareaxisgrid_p.h"

QT_BEGIN_NAMESPACE

SoftwareAxisGrid::SoftwareAxisGrid(QQuickItem *parent)
    : QQuickShape(parent)
    , m_grid(new QQuickShapePath(this))
    , m_subGrid(new QQuickShapePath(this))
    , m_mainLines(new QQuickPathMultiline(m_grid))
    , m_subLines(new QQuickPathMultiline(m_subGrid))
{
    m_grid->setStrokeColor(m_gridColor);
    m_grid->setStrokeWidth(m_gridLineWidth);
    m_grid->setFillColor(m_plotAreaBackgroundColor);
    m_subGrid->setStrokeColor(m_subGridColor);
    m_subGrid->setStrokeWidth(m_subGridLineWidth);

    setClip(true);

    // Attach once. Appending to a shape or path list requests a new polish, so doing this in
    // updatePolish() makes it run forever.
    auto mainElements = m_grid->pathElements();
    mainElements.append(&mainElements, m_mainLines);
    auto shapeData = data();
    shapeData.append(&shapeData, m_grid);

    auto subElements = m_subGrid->pathElements();
    subElements.append(&subElements, m_subLines);
    auto subShapeData = data();
    subShapeData.append(&subShapeData, m_subGrid);
}

SoftwareAxisGrid::~SoftwareAxisGrid() = default;

namespace {
// Positions of the major grid lines along one axis. A position t is a distance measured like the
// shaders' fragCoord: from the left (x) or bottom (y) edge, shifted by the grid movement.
QList<qreal> majorPositions(qreal spacing, qreal halfLine, qreal tMin, qreal tMax)
{
    QList<qreal> result;
    // Spacing below one pixel would produce an unreasonable number of lines
    if (!qIsFinite(spacing) || spacing < 1.0)
        return result;

    const int kMin = qFloor((tMin - halfLine) / spacing);
    const int kMax = qCeil((tMax - halfLine) / spacing);
    for (int k = kMin; k <= kMax; ++k)
        result.append(k * spacing + halfLine);
    return result;
}

// Positions of the sub grid lines along one axis, see majorPositions()
QList<qreal> subPositions(
    qreal spacing, qreal scale, bool logarithmic, qreal base, qreal halfLine, qreal tMin, qreal tMax)
{
    QList<qreal> result;
    if (!qIsFinite(spacing) || spacing < 1.0 || !qIsFinite(scale) || scale <= 0)
        return result;

    if (logarithmic) {
        const qreal realDivisions = 1.0 / scale;
        if (realDivisions < 1 || realDivisions > 1000 || !(base > 1))
            return result;

        const int divisions = qRound(realDivisions);
        const qreal logBase = qLn(base);

        QList<qreal> frac;
        qreal prev = 0.0;
        for (int j = 1; j < divisions; ++j) {
            const qreal f = qLn(1.0 + j * (base - 1.0) / divisions) / logBase;
            if ((f - prev) * spacing >= 1.0 && (1 - f) * spacing >= 1.0) {
                frac.append(f);
                prev = f;
            }
        }

        const int kMin = qFloor(tMin / spacing) - 1;
        const int kMax = qCeil(tMax / spacing);
        for (int k = kMin; k <= kMax; ++k) {
            for (qreal f : frac) {
                const qreal t = (k + f) * spacing;
                if (t > tMin && t < tMax)
                    result.append(t);
            }
        }
    } else {
        const qreal subSpacing = scale * spacing;
        if (subSpacing < 1.0)
            return result;

        // Like the shader, linear sub lines are offset by half the major line width
        const int iMin = qFloor((tMin - halfLine) / subSpacing);
        const int iMax = qCeil((tMax - halfLine) / subSpacing);
        for (int i = iMin; i <= iMax; ++i)
            result.append(i * subSpacing + halfLine);
    }
    return result;
}
} // namespace

qreal SoftwareAxisGrid::smoothing() const
{
    return m_smoothing;
}

void SoftwareAxisGrid::setSmoothing(qreal newValue)
{
    if (qFuzzyCompare(m_smoothing + 1.0, newValue + 1.0))
        return;
    m_smoothing = newValue;
    emit smoothingChanged();
}

QVector4D SoftwareAxisGrid::gridVisibility() const
{
    return m_gridVisibility;
}

void SoftwareAxisGrid::setGridVisibility(const QVector4D &newValue)
{
    if (m_gridVisibility == newValue)
        return;
    m_gridVisibility = newValue;
    emit gridVisibilityChanged();
    gridChanged();
}

qreal SoftwareAxisGrid::gridWidth() const
{
    return m_gridWidth;
}

void SoftwareAxisGrid::setGridWidth(qreal newValue)
{
    if (qFuzzyCompare(m_gridWidth + 1.0, newValue + 1.0))
        return;
    m_gridWidth = newValue;
    emit gridWidthChanged();
    gridChanged();
}

qreal SoftwareAxisGrid::gridHeight() const
{
    return m_gridHeight;
}

void SoftwareAxisGrid::setGridHeight(qreal newValue)
{
    if (qFuzzyCompare(m_gridHeight + 1.0, newValue + 1.0))
        return;
    m_gridHeight = newValue;
    emit gridHeightChanged();
    gridChanged();
}

QPointF SoftwareAxisGrid::gridMovement() const
{
    return m_gridMovement;
}

void SoftwareAxisGrid::setGridMovement(QPointF newValue)
{
    if (m_gridMovement == newValue)
        return;
    m_gridMovement = newValue;
    emit gridMovementChanged();
    gridChanged();
}

QColor SoftwareAxisGrid::subGridColor() const
{
    return m_subGridColor;
}

void SoftwareAxisGrid::setSubGridColor(QColor newValue)
{
    if (m_subGridColor == newValue)
        return;
    m_subGridColor = newValue;
    m_subGrid->setStrokeColor(m_subGridColor);
    emit subGridColorChanged();
}

QColor SoftwareAxisGrid::gridColor() const
{
    return m_gridColor;
}

void SoftwareAxisGrid::setGridColor(QColor newValue)
{
    if (m_gridColor == newValue)
        return;
    m_gridColor = newValue;
    m_grid->setStrokeColor(m_gridColor);
    emit gridColorChanged();
}

QColor SoftwareAxisGrid::plotAreaBackgroundColor() const
{
    return m_plotAreaBackgroundColor;
}

void SoftwareAxisGrid::setPlotAreaBackgroundColor(QColor newValue)
{
    if (m_plotAreaBackgroundColor == newValue)
        return;
    m_plotAreaBackgroundColor = newValue;
    m_grid->setFillColor(m_plotAreaBackgroundColor);
    emit plotAreaBackgroundColorChanged();
}

qreal SoftwareAxisGrid::subGridLineWidth() const
{
    return m_subGridLineWidth;
}

void SoftwareAxisGrid::setSubGridLineWidth(qreal newValue)
{
    if (qFuzzyCompare(m_subGridLineWidth + 1.0, newValue + 1.0))
        return;
    m_subGridLineWidth = newValue;
    m_subGrid->setStrokeWidth(m_subGridLineWidth);
    emit subGridLineWidthChanged();
    gridChanged();
}

qreal SoftwareAxisGrid::gridLineWidth() const
{
    return m_gridLineWidth;
}

void SoftwareAxisGrid::setGridLineWidth(qreal newValue)
{
    if (qFuzzyCompare(m_gridLineWidth + 1.0, newValue + 1.0))
        return;
    m_gridLineWidth = newValue;
    m_grid->setStrokeWidth(m_gridLineWidth);
    emit gridLineWidthChanged();
    gridChanged();
}

qreal SoftwareAxisGrid::verticalSubGridScale() const
{
    return m_verticalSubGridScale;
}

void SoftwareAxisGrid::setVerticalSubGridScale(qreal newValue)
{
    if (qFuzzyCompare(m_verticalSubGridScale + 1.0, newValue + 1.0))
        return;
    m_verticalSubGridScale = newValue;
    emit verticalSubGridScaleChanged();
    gridChanged();
}

qreal SoftwareAxisGrid::horizontalSubGridScale() const
{
    return m_horizontalSubGridScale;
}

void SoftwareAxisGrid::setHorizontalSubGridScale(qreal newValue)
{
    if (qFuzzyCompare(m_horizontalSubGridScale + 1.0, newValue + 1.0))
        return;
    m_horizontalSubGridScale = newValue;
    emit horizontalSubGridScaleChanged();
    gridChanged();
}

bool SoftwareAxisGrid::isVerticalLogarithmic() const
{
    return m_isVerticalLogarithmic;
}

void SoftwareAxisGrid::setVerticalLogarithmic(bool newValue)
{
    if (m_isVerticalLogarithmic == newValue)
        return;
    m_isVerticalLogarithmic = newValue;
    emit verticalLogarithmicChanged(newValue);
    gridChanged();
}

bool SoftwareAxisGrid::isHorizontalLogarithmic() const
{
    return m_isHorizontalLogarithmic;
}

void SoftwareAxisGrid::setHorizontalLogarithmic(bool newValue)
{
    if (m_isHorizontalLogarithmic == newValue)
        return;
    m_isHorizontalLogarithmic = newValue;
    emit horizontalLogarithmicChanged(newValue);
    gridChanged();
}

qreal SoftwareAxisGrid::verticalBase() const
{
    return m_verticalBase;
}

void SoftwareAxisGrid::setVerticalBase(qreal newValue)
{
    if (qFuzzyCompare(m_verticalBase + 1.0, newValue + 1.0))
        return;
    m_verticalBase = newValue;
    emit verticalBaseChanged(newValue);
    gridChanged();
}

qreal SoftwareAxisGrid::horizontalBase() const
{
    return m_horizontalBase;
}

void SoftwareAxisGrid::setHorizontalBase(qreal newValue)
{
    if (qFuzzyCompare(m_horizontalBase + 1.0, newValue + 1.0))
        return;
    m_horizontalBase = newValue;
    emit horizontalBaseChanged(newValue);
    gridChanged();
}

int SoftwareAxisGrid::origo() const
{
    return m_origo;
}

void SoftwareAxisGrid::setOrigo(int newValue)
{
    if (m_origo == newValue)
        return;
    m_origo = newValue;
    emit origoChanged();
    gridChanged();
}

QQuickItem *SoftwareAxisGrid::item()
{
    return this;
}

void SoftwareAxisGrid::completeItem() {}

// Rebuilding the paths from updatePolish() doesn't work: setPaths() requests a new polish. The
// paths are set from here instead, once per event loop pass however many setters ran.
void SoftwareAxisGrid::gridChanged()
{
    if (m_updateQueued)
        return;
    m_updateQueued = true;
    QMetaObject::invokeMethod(this, &SoftwareAxisGrid::updateLines, Qt::QueuedConnection);
}

void SoftwareAxisGrid::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    QQuickShape::geometryChange(newGeometry, oldGeometry);
    if (newGeometry.size() != oldGeometry.size())
        gridChanged();
}

void SoftwareAxisGrid::updateLines()
{
    m_updateQueued = false;

    if (m_origo != 0)
        return;

    const auto w = width();
    const auto h = height();

    if (w <= 0 || h <= 0)
        return;

    const qreal halfLine = m_gridLineWidth * 0.5;
    const qreal moveX = m_gridMovement.x();
    const qreal moveY = m_gridMovement.y();

    const qreal xMin = moveX - m_gridLineWidth;
    const qreal xMax = moveX + w + m_gridLineWidth;
    const qreal yMin = moveY - m_gridLineWidth;
    const qreal yMax = moveY + h + m_gridLineWidth;

    auto buildPath = [&](bool sub) {
        QList<QList<QPointF>> lines;
        const bool showX = sub ? m_gridVisibility.z() > 0 : m_gridVisibility.x() > 0;
        const bool showY = sub ? m_gridVisibility.w() > 0 : m_gridVisibility.y() > 0;

        if (showX) {
            const QList<qreal> positions = sub ? subPositions(
                                                     m_gridWidth,
                                                     m_horizontalSubGridScale,
                                                     m_isHorizontalLogarithmic,
                                                     m_horizontalBase,
                                                     halfLine,
                                                     xMin,
                                                     xMax)
                                               : majorPositions(m_gridWidth, halfLine, xMin, xMax);
            for (qreal pos : positions) {
                const qreal x = pos - moveX;
                // Keep lines inside the item: QQuickShape sizes itself from the path bounds until
                // an explicit size is set, so a line outside [0, w] makes the item grow forever.
                if (x < 0.0 || x > w)
                    continue;
                lines.append({QPointF(x, 0.0), QPointF(x, h)});
            }
        }

        if (showY) {
            const QList<qreal> positions = sub ? subPositions(
                                                     m_gridHeight,
                                                     m_verticalSubGridScale,
                                                     m_isVerticalLogarithmic,
                                                     m_verticalBase,
                                                     halfLine,
                                                     yMin,
                                                     yMax)
                                               : majorPositions(m_gridHeight, halfLine, yMin, yMax);
            for (qreal pos : positions) {
                const qreal y = h + moveY - pos;
                if (y < 0.0 || y > h)
                    continue;
                lines.append({QPointF(0.0, y), QPointF(w, y)});
            }
        }
        return lines;
    };

    const auto dbgSub = buildPath(true);
    const auto dbgMain = buildPath(false);

    m_subLines->setPaths(m_subGridLineWidth > 0 ? buildPath(true) : QList<QList<QPointF>>());
    m_mainLines->setPaths(m_gridLineWidth > 0 ? buildPath(false) : QList<QList<QPointF>>());

}

QT_END_NAMESPACE

#include "moc_softwareaxisgrid_p.cpp"

