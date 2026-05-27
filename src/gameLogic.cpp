# include "gameLogic.hpp"
# include <iostream>
# include "../thirdParty/raylib/src/raymath.h"

Game::Game(void) {
  current = nullptr;
  Objec block;
  objecList list;

  menu.player.hitbox = {0, 0, 50, 50};
  block.hitbox.y = 400;
  for (unsigned int x  = 0; x < BLOCK_SIZE; x++) {
    block.hitbox.x = (x * BLOCK_SIZE);
    block.color.g += 5;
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
  block.hitbox.x = (6 * BLOCK_SIZE) + 600;
  list.push_back(block);
  block.hitbox.x = (9 * BLOCK_SIZE) + 600;
  list.push_back(block);
  block.hitbox.x = (11 * BLOCK_SIZE) + 600;
  block.hitbox.y -= BLOCK_SIZE;
  list.push_back(block);
  menu.layer.push_back(list);
}


void Game::update(void) {
  static int targetFps = 360;
  int mouse = GetMouseWheelMove();
  if (mouse) {
    targetFps += mouse * 10;
    targetFps = Clamp(targetFps, 60, 500);
    SetTargetFPS(targetFps);
  }
  menu.player.Move();
  menu.player.HitWall(menu.layer[0]);
}

void Game::render(void) {
  const Vector2 window = {(float)GetRenderWidth(),  (float)GetRenderHeight()};
  const Camera2D cam = \
    {{(window.x / 2) - (BLOCK_SIZE * 3), window.y / 2},
    {menu.player.hitbox.x, menu.player.hitbox.y}, 0, 1};
  const Rectangle  _renderZone = 
    {menu.player.hitbox.x - window.x / 2, menu.player.hitbox.y - window.y / 2, 
    window.x, window.y};
  BeginMode2D(cam);
  const Vector2 x = {25, 25};
  for (layerIt it = menu.layer.begin(); it != menu.layer.end(); it++) {
    for (objecIt objIt = it->begin(); objIt != it->end(); objIt++) {
      Objec obj = *objIt;
      if (CheckCollisionRecs(_renderZone, obj.hitbox)) {
        obj.hitbox.x += (int)(BLOCK_SIZE / 2);
        obj.hitbox.y += (int)(BLOCK_SIZE / 2);
        DrawRectanglePro(obj.hitbox, x, obj.rotation, obj.color);
      }
    }
  }
  Objec obj = menu.player;
  menu.player.IsOnGroud(menu.layer[0]);
  DrawRectangleLinesEx(menu.player.hitbox, 2, PURPLE);
  obj.hitbox.x += (int)(BLOCK_SIZE / 2);
  obj.hitbox.y += (int)(BLOCK_SIZE / 2);
  DrawRectanglePro(obj.hitbox, x, obj.rotation, obj.color);
  menu.player.DrawHitbox();
  const Color a = {25, 55, 90, 150};
  DrawRectangleLinesEx(_renderZone, 2, a);
  EndMode2D();
}

Game::~Game(void) {
}