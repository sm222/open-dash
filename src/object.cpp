# include "object.hpp"

Objec::Objec() {
  solid = true;
  hitbox = {0,0 ,BLOCK_SIZE ,BLOCK_SIZE};
  color = BLACK;
  rotation = 0;
}

Objec::~Objec() {}