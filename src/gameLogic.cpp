# include "gameLogic.hpp"
# include <iostream>

Game::Game(void) {
  current = nullptr;
  Objec block;
  objecList list;

  menu.player.hitbox = {0, 0, 50, 50};
  block.hitbox.y = 400;
  for (unsigned int x  = 0; x < BLOCK_SIZE; x++) {
    block.hitbox.x = (x * BLOCK_SIZE);
    block.color.g += 10;
    list.push_back(block);
  }
  block.hitbox.y = 350;
  for (unsigned int x  = 0; x < 8; x++) {
    block.hitbox.x = (x * BLOCK_SIZE) + 400;
    block.color.b += 10;
    list.push_back(block);
  }
  block.hitbox.y = 300;
  block.color.g = 0;
  for (unsigned int x  = 0; x < 6; x++) {
    block.hitbox.x = (x * BLOCK_SIZE) + 500;
    block.color.r += 30;
    list.push_back(block);
  }
  menu.layer.push_back(list);
}


void Game::update(void) {
  static int targetFps = 360;
  int mouse = GetMouseWheelMove();
  if (mouse) {
    targetFps += mouse * 10;
    SetTargetFPS(targetFps);
  }
  menu.player.move();
}

void Game::render(void) {
  const Vector2 x = {25, 25};
  for (layerIt it = menu.layer.begin(); it != menu.layer.end(); it++) {
    for (objecIt objIt = it->begin(); objIt != it->end(); objIt++) {
      Objec obj = *objIt;
      obj.hitbox.x += (BLOCK_SIZE / 2);
      obj.hitbox.y += (BLOCK_SIZE / 2);
      DrawRectanglePro(obj.hitbox, x, obj.rotation, obj.color);
    }
  }
  Objec obj = menu.player;
  menu.player.IsOnGroud(menu.layer[0]);
  obj.hitbox.x += (BLOCK_SIZE / 2);
  DrawRectanglePro(obj.hitbox, x, obj.rotation, obj.color);
  menu.player.drawHitbox();
}

Game::~Game(void) {
}