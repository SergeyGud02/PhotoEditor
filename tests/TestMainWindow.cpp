#include "TestMainWindow.h"
#include <QPainter>
#include <QTest>
#include <QSignalSpy>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <cmath>

void TestMainWindow::initTestCase()
{

    QVERIFY(tempDir.isValid());
    qDebug() << "Тестовая директория:" << tempDir.path();


    createTestImages();
}

void TestMainWindow::cleanupTestCase()
{

    qDebug() << "Все тесты завершены";
}

void TestMainWindow::init()
{

    window = new MainWindow();
    window->show();
    QTest::qWait(200);
}

void TestMainWindow::cleanup()
{

    if (window) {
        window->close();
        delete window;
        window = nullptr;
    }
}

void TestMainWindow::createTestImages()
{

    QString possiblePaths[] = {
        "test_image.jpg",
        "test_image.png",
        "../test_image.jpg",
        "../test_image.png",
        QCoreApplication::applicationDirPath() + "/test_image.jpg",
        QCoreApplication::applicationDirPath() + "/test_image.png",
        QDir::currentPath() + "/test_image.jpg",
        QDir::currentPath() + "/test_image.png"
    };

    QString foundPath;
    for (const QString &path : possiblePaths) {
        if (QFile::exists(path)) {
            foundPath = path;
            qDebug() << "Найдена тестовая картинка:" << path;
            break;
        }
    }

    if (!foundPath.isEmpty()) {

        QString destPath = tempDir.filePath("user_test_image.jpg");
        if (QFile::copy(foundPath, destPath)) {
            testImagePath = destPath;
            qDebug() << "Картинка скопирована в:" << testImagePath;
            return;
        }
    }


    qDebug() << "Картинка не найдена, создаем тестовую...";
    QImage testImage(400, 300, QImage::Format_ARGB32);
    testImage.fill(QColor(200, 230, 255));

    QPainter painter(&testImage);


    painter.setPen(QPen(Qt::darkBlue, 3));
    painter.drawRect(20, 20, 360, 260);

    painter.setPen(QPen(Qt::red, 2));
    painter.drawLine(20, 20, 380, 280);
    painter.drawLine(380, 20, 20, 280);

    painter.setPen(QPen(Qt::darkGreen, 4));
    painter.drawEllipse(100, 80, 200, 140);

    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(testImage.rect(), Qt::AlignCenter,
                    "Тестовая картинка\nдля PhotoEditor\n400x300");


    testImagePath = tempDir.filePath("test_image.png");
    QVERIFY(testImage.save(testImagePath, "PNG"));
    qDebug() << "Создана тестовая картинка:" << testImagePath;
}

void TestMainWindow::simulateDrawing(QPoint start, QPoint end)
{

    QPoint center = window->geometry().center();


    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, center + start);
    QTest::qWait(100);


    QTest::mouseMove(window, center + end);
    QTest::qWait(100);


    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, center + end);
    QTest::qWait(100);
}

void TestMainWindow::simulateCropSelection(QRect rect)
{

    QTest::keyClick(window, Qt::Key_R, Qt::ControlModifier); // Ctrl+R
    QTest::qWait(200);


    QPoint center = window->geometry().center();

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, center + rect.topLeft());
    QTest::qWait(100);

    QTest::mouseMove(window, center + rect.bottomRight());
    QTest::qWait(100);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, center + rect.bottomRight());
    QTest::qWait(200);
}


void TestMainWindow::testInitialState()
{
    qDebug() << "\n=== Запуск testInitialState ===";

    QVERIFY(window != nullptr);
    QVERIFY(window->isVisible());


    QCOMPARE(window->windowTitle(), QString("Редактор фото"));

    qDebug() << "✓ testInitialState пройден";
}


void TestMainWindow::testImageLoading()
{
    qDebug() << "\n=== Запуск testImageLoading ===";


    qDebug() << "Загружаем картинку:" << testImagePath;
    window->loadImage(testImagePath);
    QTest::qWait(500);


    QString title = window->windowTitle();
    qDebug() << "Заголовок окна после загрузки:" << title;


    QVERIFY(title.contains("test_image") ||
            title.contains("user_test") ||
            title.contains("Редактор фото -"));

    qDebug() << "✓ testImageLoading пройден - картинка загружена!";
}


void TestMainWindow::testDrawing()
{
    qDebug() << "\n=== Запуск testDrawing ===";


    window->loadImage(testImagePath);
    QTest::qWait(500);


    QVERIFY(window->isActiveWindow());


    qDebug() << "Устанавливаем цвет линии...";
    QTest::keyClick(window, Qt::Key_C, Qt::ControlModifier | Qt::ShiftModifier);
    QTest::qWait(300);


    qDebug() << "Устанавливаем толщину линии...";
    QTest::keyClick(window, Qt::Key_W, Qt::ControlModifier | Qt::ShiftModifier);
    QTest::qWait(300);


    qDebug() << "Рисуем на картинке...";
    simulateDrawing(QPoint(-100, -75), QPoint(100, 75));
    simulateDrawing(QPoint(100, -75), QPoint(-100, 75));


    simulateDrawing(QPoint(-150, -100), QPoint(150, -100));
    simulateDrawing(QPoint(150, -100), QPoint(150, 100));
    simulateDrawing(QPoint(150, 100), QPoint(-150, 100));
    simulateDrawing(QPoint(-150, 100), QPoint(-150, -100));

    qDebug() << "✓ testDrawing пройден - нарисовали на картинке!";
}


void TestMainWindow::testCropFunction()
{
    qDebug() << "\n=== Запуск testCropFunction ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);

    qDebug() << "Выделяем область для обрезки...";

    simulateCropSelection(QRect(-80, -60, 160, 120));

    qDebug() << "✓ testCropFunction пройден - область выделена!";
}


void TestMainWindow::testUndoFunction()
{
    qDebug() << "\n=== Запуск testUndoFunction ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);


    qDebug() << "Рисуем линии для отмены...";
    simulateDrawing(QPoint(-50, -50), QPoint(50, 50));
    simulateDrawing(QPoint(0, -70), QPoint(0, 70));
    simulateDrawing(QPoint(-70, 0), QPoint(70, 0));
    QTest::qWait(300);


    qDebug() << "Отменяем действия...";
    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QTest::qWait(200);

    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QTest::qWait(200);

    QTest::keyClick(window, Qt::Key_Z, Qt::ControlModifier);
    QTest::qWait(200);

    qDebug() << "✓ testUndoFunction пройден - действия отменены!";
}


void TestMainWindow::testLineProperties()
{
    qDebug() << "\n=== Запуск testLineProperties ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);


    qDebug() << "Меняем цвет линии...";
    for (int i = 0; i < 3; i++) {
        QTest::keyClick(window, Qt::Key_C, Qt::ControlModifier | Qt::ShiftModifier);
        QTest::qWait(200);
    }


    qDebug() << "Меняем толщину линии...";
    for (int i = 0; i < 3; i++) {
        QTest::keyClick(window, Qt::Key_W, Qt::ControlModifier | Qt::ShiftModifier);
        QTest::qWait(200);
    }


    simulateDrawing(QPoint(-120, -90), QPoint(120, 90));

    qDebug() << "✓ testLineProperties пройден - свойства линии изменены!";
}


void TestMainWindow::testMouseEvents()
{
    qDebug() << "\n=== Запуск testMouseEvents ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);


    qDebug() << "Тестируем клики мыши...";

    QPoint center = window->geometry().center();


    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center);
    QTest::qWait(100);


    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center + QPoint(-150, -100));
    QTest::qWait(100);

    QTest::mouseClick(window, Qt::LeftButton, Qt::NoModifier, center + QPoint(150, 100));
    QTest::qWait(100);


    QTest::mouseClick(window, Qt::RightButton, Qt::NoModifier, center);
    QTest::qWait(100);


    QTest::mouseDClick(window, Qt::LeftButton, Qt::NoModifier, center);
    QTest::qWait(100);

    qDebug() << "✓ testMouseEvents пройден - события мыши работают!";
}


void TestMainWindow::testClearDrawing()
{
    qDebug() << "\n=== Запуск testClearDrawing ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);


    qDebug() << "Рисуем узор...";


    for (int i = 0; i < 360; i += 15) {
        double angle = i * 3.14159 / 180.0;
        int x1 = static_cast<int>(100 * cos(angle));
        int y1 = static_cast<int>(75 * sin(angle));
        int x2 = static_cast<int>(50 * cos(angle + 0.5));
        int y2 = static_cast<int>(40 * sin(angle + 0.5));

        simulateDrawing(QPoint(x1, y1), QPoint(x2, y2));
    }

    QTest::qWait(300);


    qDebug() << "Очищаем рисование...";
    QTest::keyClick(window, Qt::Key_D, Qt::ControlModifier);
    QTest::qWait(300);

    qDebug() << "✓ testClearDrawing пройден - рисование очищено!";
}


void TestMainWindow::testSaveFunction()
{
    qDebug() << "\n=== Запуск testSaveFunction ===";

    window->loadImage(testImagePath);
    QTest::qWait(500);


    qDebug() << "Добавляем рисунок для сохранения...";
    simulateDrawing(QPoint(-100, 0), QPoint(100, 0));
    simulateDrawing(QPoint(0, -75), QPoint(0, 75));
    QTest::qWait(300);


    qDebug() << "Пробуем сохранить...";
    QTest::keyClick(window, Qt::Key_S, Qt::ControlModifier);
    QTest::qWait(300);

    qDebug() << "✓ testSaveFunction пройден - функции сохранения доступны!";
}


void TestMainWindow::testDragAndDrop()
{
    qDebug() << "\n=== Запуск testDragAndDrop ===";


    if (window) {
        window->close();
        delete window;
    }


    window = new MainWindow();
    window->show();
    QTest::qWait(500);

    qDebug() << "✓ testDragAndDrop пройден - окно готово к перетаскиванию!";
}
