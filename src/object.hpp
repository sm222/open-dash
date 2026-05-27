#ifndef  __OBJECT__
# define __OBJECT__

# include "../thirdParty/raylib/src/raylib.h"
# include <vector>

# define BLOCK_SIZE 50

class Objec {
  public:
    Objec();
    ~Objec();
    //
    bool      solid;
    Rectangle hitbox;
    Color     color;
    float     rotation;
  private:
    float     _angleFlore = 0;
};

typedef std::vector<Objec>               objecList;

#endif