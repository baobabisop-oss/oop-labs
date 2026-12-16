#include "AppManager.h"
#include <windows.h>

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    AppManager app;
    return app.run(argc, argv);
}
