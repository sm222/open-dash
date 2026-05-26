#ifndef  __PLAYER__
# define __PLAYER__

# include "object.hpp"

class Player : public Objec {
  public:
    Player(void);
    ~Player(void);
    void  move(void);
    void  drawHitbox(void);
    bool  IsOnGroud(objecList& list);
  private:
    bool         jump(void);
    void         spin(void);
    Vector2     _dir;
    float       _speed;
    const float _groud;
    bool        _jumping;
    float       _jumpForce;
    Rectangle   _colision;
};




#endif