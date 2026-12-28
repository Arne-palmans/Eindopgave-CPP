#ifndef DRAGONLAIR_APPLICATION_H
#define DRAGONLAIR_APPLICATION_H

#include <QApplication>

namespace dragonlair::gui {

// Start Qt met de juiste OpenGL-instellingen en stijl, en toont het venster.
class Application : public QApplication {
    Q_OBJECT

public:
    Application(int& argc, char** argv);

    // Geeft de exitcode van het programma terug.
    int run();

    static const QString& styleSheetText();
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_APPLICATION_H
