#ifndef  __LEVEL__
# define __LEVEL__

# include "object.hpp"
# include "player.hpp"


typedef objecList::iterator              objecIt;
typedef std::vector<objecList>::iterator layerIt;

class level {
  public:
    level();
    ~level();
    std::vector<objecList> layer;
    Player                 player;
  private:
};

#endif