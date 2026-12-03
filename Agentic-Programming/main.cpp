#include "TaskManager.h"
#include "TaskUI.h"

int main() {
    TaskManager taskManager;
    TaskUI taskUI(taskManager, taskManager);
    taskUI.run();
    return 0;
}
