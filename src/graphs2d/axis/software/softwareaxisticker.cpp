// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
// Qt-Security score:significant reason:default

#include "softwareaxisticker_p.h"

#include <QtCore/qline.h>
#include <QtCore/qmath.h>
#include <QtGraphs/qabstractaxis.h>
#include <QtGui/qpainter.h>
#include <QtGui/qpen.h>

QT_BEGIN_NAMESPACE

SoftwareAxisTicker::SoftwareAxisTicker(QQuickItem *parent)
    : QQuickPaintedItem(parent)
{}

void SoftwareAxisTicker::componentComplete()
{
    QQuickPaintedItem::componentComplete();
}

void SoftwareAxisTicker::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    m_iResolution = QVector3D(newGeometry.width(), newGeometry.height(), 1.0);
    emit iResolutionChanged();

    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
}

QVector3D SoftwareAxisTicker::iResolution() const
{
    return m_iResolution;
}

qreal SoftwareAxisTicker::smoothing() const
{
    return m_smoothing;
}

void SoftwareAxisTicker::setSmoothing(qreal newSmoothing)
{
    if (QtPrivate::fuzzyCompare(m_smoothing, newSmoothing)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSmoothing. value is already set to:"
                          << newSmoothing;
        return;
    }
    m_smoothing = newSmoothing;
    emit smoothingChanged();
    update();
}

int SoftwareAxisTicker::origo() const
{
    return m_origo;
}

void SoftwareAxisTicker::setOrigo(int newOrigo)
{
    if (m_origo == newOrigo) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setOrigo. value is already set to:" << newOrigo;
        return;
    }
    m_origo = newOrigo;
    emit origoChanged();
    update();
}

bool SoftwareAxisTicker::subTicksVisible() const
{
    return m_subTicksVisible;
}

void SoftwareAxisTicker::setSubTicksVisible(bool newSubTicksVisible)
{
    if (m_subTicksVisible == newSubTicksVisible) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSubTicksVisible. value is already set to:"
                          << newSubTicksVisible;
        return;
    }
    m_subTicksVisible = newSubTicksVisible;
    emit subTicksVisibleChanged();
    update();
}

qreal SoftwareAxisTicker::spacing() const
{
    return m_spacing;
}

void SoftwareAxisTicker::setSpacing(qreal newSpacing)
{
    if (QtPrivate::fuzzyCompare(m_spacing, newSpacing)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSpacing. value is already set to:"
                          << newSpacing;
        return;
    }
    m_spacing = newSpacing;
    emit spacingChanged();
    update();
}

qreal SoftwareAxisTicker::displacement() const
{
    return m_displacement;
}

void SoftwareAxisTicker::setDisplacement(qreal newDisplacement)
{
    if (QtPrivate::fuzzyCompare(m_displacement, newDisplacement)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setDisplacement. value is already set to:"
                          << newDisplacement;
        return;
    }
    m_displacement = newDisplacement;
    emit displacementChanged();
    update();
}

QColor SoftwareAxisTicker::subTickColor() const
{
    return m_subTickColor;
}

void SoftwareAxisTicker::setSubTickColor(QColor newSubTickColor)
{
    if (m_subTickColor == newSubTickColor) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSubTickColor. value is already set to:"
                          << newSubTickColor;
        return;
    }
    m_subTickColor = newSubTickColor;
    emit subTickColorChanged();
    update();
}

QColor SoftwareAxisTicker::tickColor() const
{
    return m_tickColor;
}

void SoftwareAxisTicker::setTickColor(QColor newTickColor)
{
    if (m_tickColor == newTickColor) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setTickColor. value is already set to:"
                          << newTickColor;
        return;
    }
    m_tickColor = newTickColor;
    emit tickColorChanged();
    update();
}

qreal SoftwareAxisTicker::subTickLineWidth() const
{
    return m_subTickLineWidth;
}

void SoftwareAxisTicker::setSubTickLineWidth(qreal newSubTickLineWidth)
{
    if (QtPrivate::fuzzyCompare(m_subTickLineWidth, newSubTickLineWidth)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSubTickLineWidth. value is already set to:"
                          << newSubTickLineWidth;
        return;
    }
    m_subTickLineWidth = newSubTickLineWidth;
    emit subTickLineWidthChanged();
    update();
}

qreal SoftwareAxisTicker::tickLineWidth() const
{
    return m_tickLineWidth;
}

void SoftwareAxisTicker::setTickLineWidth(qreal newTickLineWidth)
{
    if (QtPrivate::fuzzyCompare(m_tickLineWidth, newTickLineWidth)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setTickLineWidth. value is already set to:"
                          << newTickLineWidth;
        return;
    }
    m_tickLineWidth = newTickLineWidth;
    emit tickLineWidthChanged();
    update();
}

qreal SoftwareAxisTicker::subTickScale() const
{
    return m_subTickScale;
}

void SoftwareAxisTicker::setSubTickScale(qreal newSubTickScale)
{
    if (QtPrivate::fuzzyCompare(m_subTickScale, newSubTickScale)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSubTickScale. value is already set to:"
                          << newSubTickScale;
        return;
    }
    m_subTickScale = newSubTickScale;
    emit subTickScaleChanged();
    update();
}

qreal SoftwareAxisTicker::subTickLength() const
{
    return m_subTickLength;
}

void SoftwareAxisTicker::setSubTickLength(qreal newSubTickLength)
{
    if (QtPrivate::fuzzyCompare(m_subTickLength, newSubTickLength)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setSubTickLength. value is already set to:"
                          << newSubTickLength;
        return;
    }
    m_subTickLength = newSubTickLength;
    emit subTickLengthChanged();
    update();
}

bool SoftwareAxisTicker::isHorizontal() const
{
    return m_isHorizontal;
}

void SoftwareAxisTicker::setIsHorizontal(bool newIsHorizontal)
{
    if (m_isHorizontal == newIsHorizontal) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setIsHorizontal. value is already set to:"
                          << newIsHorizontal;
        return;
    }
    m_isHorizontal = newIsHorizontal;
    emit isHorizontalChanged();
    update();
}

bool SoftwareAxisTicker::isFlipped() const
{
    return m_flipped;
}

void SoftwareAxisTicker::setFlipped(bool newFlipped)
{
    if (m_flipped == newFlipped) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setFlipped. value is already set to:"
                          << newFlipped;
        return;
    }
    m_flipped = newFlipped;
    emit flippedChanged();
    update();
}

bool SoftwareAxisTicker::isLogarithmic() const
{
    return m_isLogarithmic;
}

void SoftwareAxisTicker::setLogarithmic(bool newLogarithmic)
{
    if (m_isLogarithmic == newLogarithmic) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setLogarithmic. value is already set to:"
                          << newLogarithmic;
        return;
    }

    m_isLogarithmic = newLogarithmic;
    emit logarithmicChanged();
    update();
}

qreal SoftwareAxisTicker::base() const
{
    return m_base;
}

void SoftwareAxisTicker::setBase(qreal newBase)
{
    if (qFuzzyCompare(m_base, newBase)) {
        qCDebug(lcAxis2D) << "SoftwareAxisTicker::setBase. value is already set to:" << newBase;
        return;
    }

    m_base = newBase;
    emit baseChanged();
    update();
}

void SoftwareAxisTicker::paint(QPainter *painter)
{
    if (m_origo != 0)
        return;

    const qreal w = width();
    const qreal h = height();

    if (w <= 0 || h <= 0 || m_spacing < 1.0 || !qIsFinite(m_spacing)
        || !qIsFinite(m_displacement)) {
        return;
    }

    const qreal alongLength = m_isHorizontal ? w : h;
    const qreal crossLength = m_isHorizontal ? h : w;

    auto lineAt = [&](qreal t, qreal from, qreal to) {
        if (m_isHorizontal) {
            const qreal x = t - m_displacement;
            return (QLineF(x, from, x, to));
        }
        const qreal y = h + m_displacement - t;
        return QLineF(from, y, to, y);
    };

    const qreal halfLine = m_tickLineWidth * 0.5;

    const qreal tMin = m_displacement - m_tickLineWidth;
    const qreal tMax = m_displacement + alongLength + m_tickLineWidth;

    const qreal subLength = crossLength * m_subTickLength;

    const bool subAtEnd = m_isHorizontal ? m_flipped : !m_flipped;
    const qreal subFrom = subAtEnd ? crossLength - subLength : 0.0;
    const qreal subTo = subAtEnd ? crossLength : subLength;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    if (m_subTicksVisible && m_subTickScale > 0 && m_subTickLineWidth > 0) {
        QList<QLineF> subTicks;
        if (m_isLogarithmic) {
            const qreal realDivisions = 1.0 / m_subTickScale;
            if (m_base > 1.0 && qIsFinite(m_base) && realDivisions >= 2.0
                && realDivisions <= 1000) {
                const int divisions = qRound(realDivisions);
                const qreal logBase = qLn(m_base);
                QList<qreal> frac;
                qreal prev = 0.0;
                for (int j = 1; j < divisions; ++j) {
                    qreal f = qLn(1.0 + j * (m_base - 1) / divisions) / logBase;
                    if ((f - prev) * m_spacing >= 1.0 && (1 - f) * m_spacing >= 1.0)
                        frac.append(f);
                    prev = f;
                }

                const int kMin = qFloor(tMin / m_spacing) - 1;
                const int kMax = qCeil(tMax / m_spacing);
                for (int k = kMin; k <= kMax; ++k) {
                    for (qreal f : frac)
                        subTicks.append(lineAt((k + f) * m_spacing, subFrom, subTo));
                }
            }
        } else {
            const qreal subSpacing = m_spacing * m_subTickScale;

            if (subSpacing >= 1.0) {
                const int iMin = qFloor((tMin - halfLine) / subSpacing);
                const int iMax = qCeil((tMax - halfLine) / subSpacing);

                for (int i = iMin; i <= iMax; ++i)
                    subTicks.append(lineAt(i * subSpacing + halfLine, subFrom, subTo));
            }
        }
        painter->setPen(QPen(m_subTickColor, m_subTickLineWidth, Qt::SolidLine, Qt::FlatCap));
        painter->drawLines(subTicks);
    }

    if (m_tickLineWidth > 0) {
        QList<QLineF> majorTicks;
        const int kMin = qFloor((tMin - halfLine) / m_spacing);
        const int kMax = qCeil((tMax - halfLine) / m_spacing);

        for (int k = kMin; k <= kMax; ++k)
            majorTicks.append(lineAt(k * m_spacing + halfLine, 0, crossLength));
        painter->setPen(QPen(m_tickColor, m_tickLineWidth, Qt::SolidLine, Qt::FlatCap));
        painter->drawLines(majorTicks);
    }
    painter->restore();
}

QQuickItem *SoftwareAxisTicker::item()
{
    return this;
}

void SoftwareAxisTicker::completeItem() {}

QT_END_NAMESPACE

#include "moc_softwareaxisticker_p.cpp"
