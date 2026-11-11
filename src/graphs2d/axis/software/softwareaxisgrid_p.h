// Copyright (C) 2026 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
// Qt-Security score:significant reason:default

#ifndef SOFTWAREAXISGRID_H
#define SOFTWAREAXISGRID_H

//  W A R N I N G
//  -------------
//
// This file is not part of the QtGraphs API.  It exists purely as an
// implementation detail.  This header file may change from version to
// version without notice, or even be removed.
//
// We mean it.

#include <QtQuickShapes/private/qquickshape_p.h>
#include <QtCore/qpoint.h>
#include <QtGraphs/private/abstractaxisgrid_p.h>
#include <QtGui/qcolor.h>
#include <QtGui/qvector4d.h>

QT_BEGIN_NAMESPACE

class QQuickShapePath;

class SoftwareAxisGrid : public QQuickShape, public AbstractAxisGrid
{
    Q_OBJECT
    Q_PROPERTY(qreal smoothing READ smoothing WRITE setSmoothing NOTIFY smoothingChanged FINAL)
    Q_PROPERTY(int origo READ origo WRITE setOrigo NOTIFY origoChanged FINAL)
    Q_PROPERTY(
        QVector4D gridVisibility READ gridVisibility WRITE setGridVisibility NOTIFY
            gridVisibilityChanged FINAL)
    Q_PROPERTY(qreal gridWidth READ gridWidth WRITE setGridWidth NOTIFY gridWidthChanged FINAL)
    Q_PROPERTY(qreal gridHeight READ gridHeight WRITE setGridHeight NOTIFY gridHeightChanged FINAL)
    Q_PROPERTY(
        QPointF gridMovement READ gridMovement WRITE setGridMovement NOTIFY gridMovementChanged FINAL)
    Q_PROPERTY(
        QColor subGridColor READ subGridColor WRITE setSubGridColor NOTIFY subGridColorChanged FINAL)
    Q_PROPERTY(QColor gridColor READ gridColor WRITE setGridColor NOTIFY gridColorChanged FINAL)
    Q_PROPERTY(
        QColor plotAreaBackgroundColor READ plotAreaBackgroundColor WRITE setPlotAreaBackgroundColor
            NOTIFY plotAreaBackgroundColorChanged FINAL)
    Q_PROPERTY(
        qreal subGridLineWidth READ subGridLineWidth WRITE setSubGridLineWidth NOTIFY
            subGridLineWidthChanged FINAL)
    Q_PROPERTY(
        qreal gridLineWidth READ gridLineWidth WRITE setGridLineWidth NOTIFY gridLineWidthChanged
            FINAL)
    Q_PROPERTY(
        qreal verticalSubGridScale READ verticalSubGridScale WRITE setVerticalSubGridScale NOTIFY
            verticalSubGridScaleChanged FINAL)
    Q_PROPERTY(
        qreal horizontalSubGridScale READ horizontalSubGridScale WRITE setHorizontalSubGridScale
            NOTIFY horizontalSubGridScaleChanged FINAL)
    Q_PROPERTY(
        bool verticalLogarithmic READ isVerticalLogarithmic WRITE setVerticalLogarithmic NOTIFY
            verticalLogarithmicChanged FINAL)
    Q_PROPERTY(
        bool horizontalLogarithmic READ isHorizontalLogarithmic WRITE setHorizontalLogarithmic
            NOTIFY horizontalLogarithmicChanged FINAL)
    Q_PROPERTY(
        qreal verticalBase READ verticalBase WRITE setVerticalBase NOTIFY verticalBaseChanged FINAL)
    Q_PROPERTY(
        qreal horizontalBase READ horizontalBase WRITE setHorizontalBase NOTIFY
            horizontalBaseChanged FINAL)
public:
    explicit SoftwareAxisGrid(QQuickItem *parent = nullptr);
    ~SoftwareAxisGrid();

    qreal smoothing() const override;
    void setSmoothing(qreal newSmoothing) override;
    QVector4D gridVisibility() const override;
    void setGridVisibility(const QVector4D &newGridVisibility) override;
    qreal gridWidth() const override;
    void setGridWidth(qreal newGridWidth) override;
    qreal gridHeight() const override;
    void setGridHeight(qreal newGridHeight) override;
    QPointF gridMovement() const override;
    void setGridMovement(QPointF newGridMovement) override;
    QColor subGridColor() const override;
    void setSubGridColor(QColor newSubGridColor) override;
    QColor gridColor() const override;
    void setGridColor(QColor newGridColor) override;
    QColor plotAreaBackgroundColor() const override;
    void setPlotAreaBackgroundColor(QColor color) override;
    qreal subGridLineWidth() const override;
    void setSubGridLineWidth(qreal newSubGridLineWidth) override;
    qreal gridLineWidth() const override;
    void setGridLineWidth(qreal newGridLineWidth) override;
    qreal verticalSubGridScale() const override;
    void setVerticalSubGridScale(qreal newVerticalSubGridScale) override;
    qreal horizontalSubGridScale() const override;
    void setHorizontalSubGridScale(qreal newHorizontalSubGridScale) override;
    bool isVerticalLogarithmic() const override;
    void setVerticalLogarithmic(bool newLogarithmic) override;
    bool isHorizontalLogarithmic() const override;
    void setHorizontalLogarithmic(bool newLogarithmic) override;
    qreal verticalBase() const override;
    void setVerticalBase(qreal newBase) override;
    qreal horizontalBase() const override;
    void setHorizontalBase(qreal newBase) override;
    int origo() const override;
    void setOrigo(int newOrigo) override;
    QQuickItem *item() override;
    void completeItem() override;

protected:
    void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

Q_SIGNALS:
    void smoothingChanged();
    void origoChanged();
    void gridVisibilityChanged();
    void gridWidthChanged();
    void gridHeightChanged();
    void gridMovementChanged();
    void subGridColorChanged();
    void gridColorChanged();
    void plotAreaBackgroundColorChanged();
    void subGridLineWidthChanged();
    void gridLineWidthChanged();
    void verticalSubGridScaleChanged();
    void horizontalSubGridScaleChanged();
    void verticalLogarithmicChanged(bool logarithmic);
    void horizontalLogarithmicChanged(bool logarithmic);
    void verticalBaseChanged(qreal base);
    void horizontalBaseChanged(qreal base);


private:
    void gridChanged();
    void updateLines();

    bool m_updateQueued = false;
    QQuickShapePath *m_grid = nullptr;
    QQuickShapePath *m_subGrid = nullptr;
    QQuickPathMultiline *m_mainLines = nullptr;
    QQuickPathMultiline *m_subLines = nullptr;

    qreal m_smoothing = 1.0;
    int m_origo = 0;
    QVector4D m_gridVisibility = QVector4D(1, 1, 1, 1);
    qreal m_gridWidth = 100;
    qreal m_gridHeight = 100;
    QPointF m_gridMovement;
    QColor m_subGridColor = QColor(150, 150, 150);
    QColor m_gridColor = QColor(255, 255, 255);
    QColor m_plotAreaBackgroundColor = QColor(0, 0, 0, 0);
    qreal m_subGridLineWidth = 1.0;
    qreal m_gridLineWidth = 2.0;
    qreal m_verticalSubGridScale = 0.1;
    qreal m_horizontalSubGridScale = 0.1;
    bool m_isVerticalLogarithmic = false;
    bool m_isHorizontalLogarithmic = false;
    qreal m_verticalBase = 10.0;
    qreal m_horizontalBase = 10.0;

};

QT_END_NAMESPACE

#endif // SOFTWAREAXISGRID_H
