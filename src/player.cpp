# include "player.hpp"
# include <iostream>

Player::Player(void): _speed(350), _groud(400) {
  color = BLUE;
  _dir = {1, 0};
  _jumping = false;
  _jumpForce = -550.0f;
  hitbox.x = 100;
  hitbox.y = 100;
  _groudHitbox = {0, 0, BLOCK_SIZE - 6, 4};
  _wallHitbox  = {0, 0, 4, BLOCK_SIZE - 8};
  _colistionZone  = {0, 0, BLOCK_SIZE * 4, BLOCK_SIZE * 4};
  _dead = false;
  _showHitbox = true;
}

Player::~Player(void) {
}

bool Player::Jump(void) {
  if (!_jumping) {
    _dir.y = _jumpForce;
    _jumping = true;
  }
  return true;
}

static bool JumpKey(void) {
  return IsKeyDown(KEY_SPACE) + IsKeyDown(KEY_W)
  + IsMouseButtonDown(MOUSE_LEFT_BUTTON);
}

void Player::Spin(void) {
  static float role = 0;
  if (_jumping) { rotation += (180 * GetFrameTime()); }
  else {
    role += 90;
    if (role > 360) { role -= 360; }
    rotation = role;
  }
}

void Player::DrawHitbox(void) {
  const Color color = {255, 0, 0, 150};
  const Color color2 = {0, 0, 255, 150};
  if (_showHitbox) {
    DrawRectangleLinesEx(_groudHitbox, 3, color);
    DrawRectangleLinesEx(_wallHitbox, 3, color);
    DrawRectangleLinesEx(_colistionZone, 3, color2);
  }
}

bool Player::IsOnGroud(objecList& list) {
  objecList::iterator it = list.begin();
  for (; it != list.end(); it++) {
    if (CheckCollisionRecs(_colistionZone, it->hitbox)) {
      DrawRectangleLinesEx(it->hitbox, 0.8, ORANGE);
      if (CheckCollisionRecs(_groudHitbox, it->hitbox)) {
        hitbox.y = it->hitbox.y - (BLOCK_SIZE);
        _jumping = false;
        _dir.y = 0;
        return true;
      }
    }
  }
  _jumping = true;
  return false;
}

bool Player::HitWall(objecList& list) {
  objecList::iterator it = list.begin();
  for (; it != list.end(); it++) {
    if (CheckCollisionRecs(_wallHitbox, it->hitbox)) {
      _dead = true;
      return true;
    }
  }
  return false;
}

void  Player::SetHitbox(void) {
  _wallHitbox.y = hitbox.y;
  if (_dir.x > 0) { _wallHitbox.x = hitbox.x  + 50 - 4; }
  else { _wallHitbox.x = hitbox.x; }
  _groudHitbox.x = hitbox.x;
  _groudHitbox.y = hitbox.y + 50 - 3;
  //
  _colistionZone.x = hitbox.x - (BLOCK_SIZE) * 1.5;
  _colistionZone.y = hitbox.y - (BLOCK_SIZE) * 1.5;
}

void Player::SetSpeed(float speed) {
  _speed = speed;
}

#include <unistd.h>

void Player::Move(void) {
  const float time = GetFrameTime();
  if (JumpKey()) {
    Jump();
  }
  Spin();
  if (hitbox.x > 2500 || _dead) {
    hitbox.x = 0;
    _dead = false;
  }
  // moving
  hitbox.x += _dir.x * (_speed * time);
  // gravity
  hitbox.y += _dir.y * time;
  if (_jumping) { _dir.y += (2000 * time); }
  else { _dir.y = 0; }
  SetHitbox();
}