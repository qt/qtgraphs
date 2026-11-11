// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
// Qt-Security score:significant reason:default

#include "softwareaxisline_p.h"

#include <QtCore/qline.h>
#include <QtGraphs/qabstractaxis.h>
#include <QtGui/qpainter.h>
#include <QtGui/qpen.h>

QT_BEGIN_NAMESPACE

SoftwareAxisLine::SoftwareAxisLine(QQuickItem *parent)
    : QQuickPaintedItem(parent)
{}

void SoftwareAxisLine::componentComplete()
{
    QQuickPaintedItem::componentComplete();
}

void SoftwareAxisLine::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    m_iResolution = QVector3D(newGeometry.width(), newGeometry.height(), 1.0);
    emit iResolutionChanged();

    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
}

QVector3D SoftwareAxisLine::iResolution() const
{
    return m_iResolution;
}

qreal SoftwareAxisLine::smoothing() const
{
    return m_smoothing;
}

void SoftwareAxisLine::setSmoothing(qreal newSmoothing)
{
    if (QtPrivate::fuzzyCompare(m_smoothing, newSmoothing)) {
        qCDebug(lcAxis2D) << "SoftwareAxisLine::setSmoothing. value is already set to:"
                          << newSmoothing;
        return;
    }
    m_smoothing = newSmoothing;
    emit smoothingChanged();
    update();
}

QColor SoftwareAxisLine::color() const
{
    return m_color;
}

void SoftwareAxisLine::setColor(QColor newColor)
{
    if (m_color == newColor) {
        qCDebug(lcAxis2D) << "SoftwareAxisLine::setColor. value is already set to:" << newColor;
        return;
    }
    m_color = newColor;
    emit colorChanged();
    update();
}

qreal SoftwareAxisLine::lineWidth() const
{
    return m_lineWidth;
}

void SoftwareAxisLine::setLineWidth(qreal newLineWidth)
{
    if (QtPrivate::fuzzyCompare(m_lineWidth, newLineWidth)) {
        qCDebug(lcAxis2D) << "SoftwareAxisLine::setLineWidth. value is already set to:"
                          << newLineWidth;
        return;
    }
    m_lineWidth = newLineWidth;
    emit lineWidthChanged();
    update();
}

bool SoftwareAxisLine::isHorizontal() const
{
    return m_isHorizontal;
}

void SoftwareAxisLine::setIsHorizontal(bool newIsHorizontal)
{
    if (m_isHorizontal == newIsHorizontal) {
        qCDebug(lcAxis2D) << "SoftwareAxisLine::setIsHorizontal. value is already set to:"
                          << newIsHorizontal;
        return;
    }
    m_isHorizontal = newIsHorizontal;
    emit isHorizontalChanged();
    update();
}

void SoftwareAxisLine::paint(QPainter *painter)
{
    // A pen width of 0 would be drawn as a 1px cosmetic line
    if (m_lineWidth <= 0)
        return;

    // The item is thin: the line runs along the long axis and is centred across the short one.
    // Horizontal: item is axis length wide, lineWidth + smoothing tall.
    // Vertical: item is lineWidth + smoothing wide, axis length tall.
    QLineF line;
    if (m_isHorizontal)
        line = QLineF(0.0, height() * 0.5, width(), height() * 0.5);
    else
        line = QLineF(width() * 0.5, 0.0, width() * 0.5, height());

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(m_color, m_lineWidth, Qt::SolidLine, Qt::FlatCap));
    painter->drawLine(line);
    painter->restore();
}

QQuickItem *SoftwareAxisLine::item()
{
    return this;
}

void SoftwareAxisLine::completeItem() {}

QT_END_NAMESPACE

#include "moc_softwareaxisline_p.cpp"
