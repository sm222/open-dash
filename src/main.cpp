# include <iostream>
# include "../thirdParty/raylib/src/raylib.h"
# include "gameLogic.hpp"

int main(void) {
  std::cout << "hello world!" << std::endl;
  InitWindow(1080, 720, "openDash");
  SetTargetFPS(350);
  Game   game;
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(WHITE);
    DrawFPS(1, 1);
    game.update();
    game.render();
    EndDrawing();
  }
  CloseWindow();
  return 0;
}