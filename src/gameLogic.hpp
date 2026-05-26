#ifndef  __GAME__
# define __GAME__

# include "level.hpp"

class Game {
  public:
    Game();
    ~Game();
    //void SetLevel(void);
    //void unloadLevel(void);
    void render(void);
    void update(void);
  private:
    level  menu;
    level* current;
};

#endif