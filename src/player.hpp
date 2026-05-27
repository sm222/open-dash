#ifndef  __PLAYER__
# define __PLAYER__

# include "object.hpp"

class Player : public Objec {
  public:
    Player(void);
    ~Player(void);
    void  Move(void);
    void  DrawHitbox(void);
    bool  IsOnGroud(objecList& list);
    bool  HitWall(objecList& list);
    void  SetSpeed(float speed);
  private:
    bool         Jump(void);
    void         Spin(void);
    void         SetHitbox(void);
    //
    Vector2     _dir;
    float       _speed;
    const float _groud;
    bool        _jumping;
    float       _jumpForce;
    Rectangle   _groudHitbox;
    Rectangle   _wallHitbox;
    bool        _dead;
    bool        _showHitbox;
    //
    Rectangle   _colistionZone;
};




#endif