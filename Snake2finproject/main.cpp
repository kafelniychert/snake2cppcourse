#include "raylib.h"
#include "gamemanager.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    GameManager manager;

    manager.init();
    manager.run();

    return 0;
}