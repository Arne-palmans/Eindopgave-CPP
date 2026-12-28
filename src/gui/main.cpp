#include "Application.h"

// Ook deze main() start enkel een klasse, zie vereiste 11 in src/console/main.cpp.
int main(int argc, char* argv[]) {
    dragonlair::gui::Application application(argc, argv);
    return application.run();
}
