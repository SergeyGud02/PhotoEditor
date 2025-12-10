#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QPainter>
#include <QMouseEvent>
#include <QColorDialog>
#include <QFileDialog>
#include <QInputDialog>
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDropEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // ПУБЛИЧНЫЙ метод для загрузки изображений
    void loadImage(const QString &fileName);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private slots:
    void on_actionOpen_triggered();
    void on_actionSave_triggered();
    void on_actionSave_As_triggered();
    void on_actionCrop_triggered();
    void on_actionSet_Line_Color_triggered();
    void on_actionSet_Line_Width_triggered();
    void on_actionClear_Drawing_triggered();
    void on_actionUndo_triggered();
    void on_actionExit_triggered();

private:
    Ui::MainWindow *ui;
    QImage originalImage;
    QImage displayImage;
    QImage drawingLayer;
    QVector<QImage> undoStack;

    bool isDrawing;
    bool isSelectingCrop;
    QPoint lastPoint;
    QPoint cropStart;
    QRect cropRect;
    QColor lineColor;
    int lineWidth;

    void updateDisplay();
    void saveToUndoStack();
    void applyDrawingToImage();
    void scaleImageToFit();
};

#endif // MAINWINDOW_H
