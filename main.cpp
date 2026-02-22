#include <QApplication>
#include <QPushButton>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Moving button");
    window.resize(600, 400);
    QPushButton button("Press me", &window);
    button.setGeometry(50, 50, 100, 30);
    int dx = 10;
    int dy = 10;
    QObject::connect(&button, &QPushButton::clicked, [&]()
    {
        int x = button.x();
        int y = button.y();
        int newX = x + dx;
        int newY = y + dy;
        int windowWidth = window.width();
        int windowHeight = window.height();
        int buttonWidth = button.width();
        int buttonHeight = button.height();
        if (newX <= 0){
            dx = 10;
            newX = 0;
        }
        else if (newX + buttonWidth >= windowWidth)
        {
            dx = -10;
            newX = windowWidth - buttonWidth;
        }
        if (newY <= 0){
            dy = 10;
            newY = 0;
        }
        else if (newY + buttonHeight >= windowHeight){
            dy = -10;
            newY = windowHeight - buttonHeight;
        }
        button.move(newX, newY);
    });
    window.show();
    return app.exec();
}