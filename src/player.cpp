# include "player.hpp"

# include <iostream>

Player::Player(void): _speed(200), _groud(400) {
  this->color = BLUE;
  _dir = {1,0};
  _jumping = false;
  _jumpForce = -500.0f;
  hitbox.x = 100;
  hitbox.y = 100;
  _colision = {0, 0, BLOCK_SIZE - 6, 10};
}

Player::~Player(void) {

}



bool Player::jump(void) {
  if (!_jumping) {
    _dir.y = _jumpForce;
    _jumping = true;
  }
  return true;
}

static bool jumpKey(void) {
  return IsKeyDown(KEY_SPACE) + IsKeyDown(KEY_W)
  + IsMouseButtonDown(MOUSE_LEFT_BUTTON);
}

void Player::spin(void) {
  static float role = 0;
  if (_jumping) { rotation += ((180 + _dir.y) * GetFrameTime()); }
  else {
    role += 90;
    rotation = role;
  }
}

void Player::drawHitbox(void) {
  const Color color = {255, 0, 0, 150};
  DrawRectangleLinesEx(_colision, 3, color);

}

bool Player::IsOnGroud(objecList& list) {
  objecList::iterator it = list.begin();
  for (; it != list.end(); it++) {
    Rectangle a = GetCollisionRec(_colision, it->hitbox);
    DrawRectangleLinesEx(it->hitbox, 0.8, ORANGE);
    if (CheckCollisionRecs(_colision, it->hitbox)) {
      _jumping = false;
      _dir.y = 0;
      return true;
    }
  }
  _jumping = true;
  return false;
}

void Player::move(void) {
  const float time = GetFrameTime();
  if (jumpKey()) {
    jump();
  }
  spin();
  if (hitbox.x > 1200)
    hitbox.x = 0;
  hitbox.x += _dir.x * (_speed * time);
  hitbox.y += _dir.y * time;
  if (hitbox.y < _groud + 10) {
    _dir.y += (2000 * time);
  }
  else {
    _dir.y = 0;
  }
  _colision.x = hitbox.x + 3;
  _colision.y = hitbox.y + 20;
}