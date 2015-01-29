#ifndef _KAZMATHXX_TFUNCTION_H
#define _KAZMATHXX_TFUNCTION_H

#include "../kazmath/utility.h"
#include "vec2.h"

namespace km
{

class tfunction
{
public:
    virtual ~tfunction();
    virtual kmScalar value(const kmScalar t) = 0;
};

}

#endif // _KAZMATHXX_TFUNCTION_H