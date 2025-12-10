#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QMouseEvent>
#include <QColorDialog>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QFileInfo>
#include <QDir>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , isDrawing(false)
    , isSelectingCrop(false)
    , lineColor(Qt::red)
    , lineWidth(3)
{
    ui->setupUi(this);


    setAcceptDrops(true);


    setMinimumSize(800, 600);


    drawingLayer = QImage(800, 600, QImage::Format_ARGB32);
    drawingLayer.fill(Qt::transparent);

    updateDisplay();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.fillRect(rect(), QColor(240, 240, 240));

    if (!displayImage.isNull()) {
        int x = (width() - displayImage.width()) / 2;
        int y = (height() - displayImage.height()) / 2;

        painter.fillRect(x - 5, y - 5,
                        displayImage.width() + 10,
                        displayImage.height() + 10,
                        Qt::white);

        painter.drawImage(x, y, displayImage);

        if (!drawingLayer.isNull()) {
            painter.drawImage(x, y, drawingLayer);
        }

        if (isSelectingCrop && !cropRect.isNull()) {
            painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
            painter.setBrush(QColor(0, 0, 255, 30));
            painter.drawRect(x + cropRect.x(), y + cropRect.y(),
                           cropRect.width(), cropRect.height());
        }
    } else {
        painter.setPen(Qt::darkGray);
        QFont font = painter.font();
        font.setPointSize(12);
        painter.setFont(font);

        painter.drawText(rect(), Qt::AlignCenter,
                        "Откройте изображение (Файл → Открыть)\nили перетащите файл сюда");
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (originalImage.isNull()) return;

    int imgX = (width() - displayImage.width()) / 2;
    int imgY = (height() - displayImage.height()) / 2;

    QPoint imgPos = event->pos() - QPoint(imgX, imgY);
    if (imgPos.x() < 0 || imgPos.y() < 0 ||
        imgPos.x() >= displayImage.width() || imgPos.y() >= displayImage.height()) {
        return;
    }

    if (event->button() == Qt::LeftButton) {
        if (isSelectingCrop) {
            cropStart = imgPos;
            cropRect.setTopLeft(imgPos);
            cropRect.setBottomRight(imgPos);
        } else {
            isDrawing = true;
            lastPoint = imgPos;

            QPainter painter(&drawingLayer);
            painter.setPen(QPen(lineColor, lineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter.drawPoint(imgPos);
            update();
        }
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (originalImage.isNull()) return;

    int imgX = (width() - displayImage.width()) / 2;
    int imgY = (height() - displayImage.height()) / 2;

    QPoint imgPos = event->pos() - QPoint(imgX, imgY);

    if (isSelectingCrop && (event->buttons() & Qt::LeftButton)) {
        cropRect.setBottomRight(imgPos);
        update();
    } else if (isDrawing && (event->buttons() & Qt::LeftButton)) {
        QPainter painter(&drawingLayer);
        painter.setPen(QPen(lineColor, lineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(lastPoint, imgPos);

        lastPoint = imgPos;
        update();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (isSelectingCrop) {
            isSelectingCrop = false;
            setCursor(Qt::ArrowCursor);

            if (cropRect.width() > 10 && cropRect.height() > 10) {
                double scaleX = (double)originalImage.width() / displayImage.width();
                double scaleY = (double)originalImage.height() / displayImage.height();

                QRect originalCropRect(
                    cropRect.x() * scaleX,
                    cropRect.y() * scaleY,
                    cropRect.width() * scaleX,
                    cropRect.height() * scaleY
                );

                originalImage = originalImage.copy(originalCropRect);
                drawingLayer = QImage(originalImage.size(), QImage::Format_ARGB32);
                drawingLayer.fill(Qt::transparent);

                updateDisplay();
                statusBar()->showMessage("Изображение обрезано");
            }
            cropRect = QRect();
        }
        isDrawing = false;
    }
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent *event)
{
    const QMimeData *mimeData = event->mimeData();

    if (mimeData->hasUrls()) {
        QList<QUrl> urlList = mimeData->urls();

        if (!urlList.isEmpty()) {
            QString fileName = urlList.first().toLocalFile();
            QFileInfo fileInfo(fileName);

            QStringList imageExtensions = {"png", "jpg", "jpeg", "bmp", "gif", "tiff", "tif"};
            if (imageExtensions.contains(fileInfo.suffix().toLower())) {
                loadImage(fileName);
            } else {
                QMessageBox::warning(this, "Ошибка",
                    "Поддерживаются только изображения: PNG, JPG, JPEG, BMP, GIF, TIFF");
            }
        }
    }
}

void MainWindow::loadImage(const QString &fileName)
{
    saveToUndoStack();

    if (originalImage.load(fileName)) {
        drawingLayer = QImage(originalImage.size(), QImage::Format_ARGB32);
        drawingLayer.fill(Qt::transparent);

        updateDisplay();
        setWindowTitle(QString("Редактор фото - %1").arg(QFileInfo(fileName).fileName()));
        statusBar()->showMessage(QString("Загружено: %1 (%2x%3)")
            .arg(QFileInfo(fileName).fileName())
            .arg(originalImage.width())
            .arg(originalImage.height()));
    } else {
        QMessageBox::warning(this, "Ошибка",
            QString("Не удалось загрузить изображение:\n%1").arg(fileName));
    }
}

void MainWindow::on_actionOpen_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Открыть изображение", QDir::homePath(),
        "Images (*.png *.jpg *.jpeg *.bmp *.gif *.tiff *.tif);;All Files (*)");

    if (!fileName.isEmpty()) {
        loadImage(fileName);
    }
}

void MainWindow::on_actionSave_triggered()
{
    if (originalImage.isNull()) {
        QMessageBox::warning(this, "Ошибка", "Нет изображения для сохранения");
        return;
    }

    applyDrawingToImage();

    QString fileName = QFileDialog::getSaveFileName(this,
        "Сохранить изображение", QDir::homePath() + "/untitled.png",
        "PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp);;All Files (*)");

    if (!fileName.isEmpty()) {
        QString extension = QFileInfo(fileName).suffix().toLower();
        bool success = false;

        if (extension == "jpg" || extension == "jpeg") {
            success = originalImage.save(fileName, "JPEG", 90);
        } else if (extension == "bmp") {
            success = originalImage.save(fileName, "BMP");
        } else {
            if (extension != "png") {
                fileName += ".png";
            }
            success = originalImage.save(fileName, "PNG");
        }

        if (success) {
            statusBar()->showMessage(QString("Изображение сохранено: %1").arg(fileName));
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить изображение");
        }
    }
}

void MainWindow::on_actionSave_As_triggered()
{
    on_actionSave_triggered();
}

void MainWindow::on_actionCrop_triggered()
{
    if (originalImage.isNull()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте изображение");
        return;
    }

    isSelectingCrop = true;
    setCursor(Qt::CrossCursor);
    statusBar()->showMessage("Выделите область для обрезки. Отпустите кнопку мыши для применения.");
}

void MainWindow::on_actionSet_Line_Color_triggered()
{
    QColor newColor = QColorDialog::getColor(lineColor, this, "Выберите цвет линии");
    if (newColor.isValid()) {
        lineColor = newColor;
        statusBar()->showMessage(QString("Цвет линии изменен на RGB(%1, %2, %3)")
            .arg(lineColor.red()).arg(lineColor.green()).arg(lineColor.blue()));
    }
}

void MainWindow::on_actionSet_Line_Width_triggered()
{
    bool ok;
    int newWidth = QInputDialog::getInt(this, "Толщина линии",
        "Введите толщину линии (1-50):", lineWidth, 1, 50, 1, &ok);

    if (ok) {
        lineWidth = newWidth;
        statusBar()->showMessage(QString("Толщина линии изменена на %1").arg(lineWidth));
    }
}

void MainWindow::on_actionClear_Drawing_triggered()
{
    if (drawingLayer.isNull()) return;

    saveToUndoStack();
    drawingLayer.fill(Qt::transparent);
    update();
    statusBar()->showMessage("Рисование очищено");
}

void MainWindow::on_actionUndo_triggered()
{
    if (undoStack.isEmpty()) {
        statusBar()->showMessage("Нечего отменять");
        return;
    }

    originalImage = undoStack.takeLast();
    drawingLayer = QImage(originalImage.size(), QImage::Format_ARGB32);
    drawingLayer.fill(Qt::transparent);

    updateDisplay();
    statusBar()->showMessage("Действие отменено");
}

void MainWindow::on_actionExit_triggered()
{
    close();
}

void MainWindow::updateDisplay()
{
    if (originalImage.isNull()) {
        displayImage = QImage();
    } else {
        scaleImageToFit();
    }
    update();
}

void MainWindow::saveToUndoStack()
{
    if (!originalImage.isNull()) {
        QImage imageWithDrawing = originalImage.copy();
        QPainter painter(&imageWithDrawing);
        painter.drawImage(0, 0, drawingLayer);

        undoStack.append(imageWithDrawing);

        if (undoStack.size() > 10) {
            undoStack.removeFirst();
        }
    }
}

void MainWindow::applyDrawingToImage()
{
    if (originalImage.isNull() || drawingLayer.isNull()) return;

    saveToUndoStack();

    QImage combinedImage = originalImage.copy();
    QPainter painter(&combinedImage);
    painter.drawImage(0, 0, drawingLayer);

    originalImage = combinedImage;
    drawingLayer.fill(Qt::transparent);

    updateDisplay();
}

void MainWindow::scaleImageToFit()
{
    if (originalImage.isNull()) return;

    QSize widgetSize = size() - QSize(40, 100);
    QSize imageSize = originalImage.size();

    imageSize.scale(widgetSize, Qt::KeepAspectRatio);
    displayImage = originalImage.scaled(imageSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    if (!drawingLayer.isNull()) {
        QImage scaledDrawingLayer = drawingLayer.scaled(imageSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        drawingLayer = QImage(imageSize, QImage::Format_ARGB32);
        drawingLayer.fill(Qt::transparent);

        QPainter painter(&drawingLayer);
        painter.drawImage(0, 0, scaledDrawingLayer);
    }
}
