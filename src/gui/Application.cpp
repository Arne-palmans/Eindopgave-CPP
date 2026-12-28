#include "Application.h"

#include <QDir>
#include <QStandardPaths>
#include <QSurfaceFormat>

#include "GameWindow.h"

namespace dragonlair::gui {

Application::Application(int& argc, char** argv) : QApplication(argc, argv) {
    setApplicationName("DragonsLair");

    // Dit moet gebeuren voor het eerste OpenGL-venster gemaakt wordt.
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    setStyle("Fusion");
    setStyleSheet(styleSheetText());
}

int Application::run() {
    const QDir folder(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    const QString savePath = folder.filePath("savegame.json");

    GameWindow window(std::filesystem::path(savePath.toStdWString()));
    window.show();
    return exec();
}

const QString& Application::styleSheetText() {
    static const QString text = R"(
        QWidget { background: #17120f; color: #e9dcc3; font-size: 14px; }
        QLabel#title { font-size: 46px; font-weight: bold; color: #f0a23b; }
        QLabel#subtitle { font-size: 17px; color: #a8977b; }
        QLabel#ending { font-size: 40px; font-weight: bold; color: #f0a23b; }
        QLabel#oracle { color: #9fc7d8; }
        QLabel#heading { font-size: 18px; font-weight: bold; color: #f3e6cc; }
        QLineEdit, QPlainTextEdit { background: #0f0b09; border: 1px solid #4b3a2b;
            border-radius: 4px; padding: 6px; }
        QPushButton { background: #3a2a1e; border: 1px solid #6b4f36; border-radius: 4px;
            padding: 9px 14px; }
        QPushButton:hover { background: #523a28; }
        QPushButton:pressed { background: #2a1d14; }
        QPushButton:focus { border-color: #f0a23b; }
        QPushButton:disabled { color: #6f6353; background: #1f1814; border-color: #32271e; }
        QPushButton#primary, QPushButton#enterLair, QPushButton#attack { background: #9c3d1a; border-color: #d0662f; font-weight: bold; }
        QPushButton#primary:hover, QPushButton#enterLair:hover, QPushButton#attack:hover { background: #b84b22; }
        QPushButton#attack:disabled { color: #6f6353; background: #1f1814; border-color: #32271e; }
        QProgressBar { background: #0f0b09; border: 1px solid #4b3a2b; border-radius: 4px;
            text-align: center; min-height: 22px; font-weight: bold; }
        QProgressBar::chunk { background: #a3262a; border-radius: 3px; }
        QProgressBar#heroHealth::chunk { background: #3c7a3f; }
    )";
    return text;
}

} // namespace dragonlair::gui
