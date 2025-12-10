#include "TestMainWindow.h"
#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("PhotoEditorTests");

    int result = 0;
    TestMainWindow testWindow;

    qDebug() << "=========================================";
    qDebug() << "Запуск тестов PhotoEditor";
    qDebug() << "=========================================";

    result = QTest::qExec(&testWindow, argc, argv);

    qDebug() << "=========================================";
    qDebug() << "Тесты завершены. Результат:" << (result == 0 ? "УСПЕХ" : "ОШИБКА");
    qDebug() << "=========================================";

    return result;
}
