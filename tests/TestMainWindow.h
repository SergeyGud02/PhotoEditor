#ifndef TESTMAINWINDOW_H
#define TESTMAINWINDOW_H

#include <QtTest/QtTest>
#include <QObject>
#include "../mainwindow.h"
#include <QTemporaryDir>

class TestMainWindow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // Основные тесты
    void testInitialState();
    void testImageLoading();
    void testDrawing();
    void testCropFunction();
    void testUndoFunction();
    void testLineProperties();
    void testMouseEvents();
    void testClearDrawing();


    void testSaveFunction();
    void testDragAndDrop();

private:
    MainWindow* window;
    QTemporaryDir tempDir;
    QString testImagePath;

    void createTestImages();
    void simulateDrawing(QPoint start, QPoint end);
    void simulateCropSelection(QRect rect);
};

#endif
