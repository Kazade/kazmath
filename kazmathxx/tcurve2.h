#ifndef _KAZMATH_TCURVE2_H
#define _KAZMATH_TCURVE2_H

#include "tfunction.h"

namespace km
{

class tcurve2
{

public:
    virtual ~tcurve2(){};
    virtual vec2 value(const kmScalar t) = 0;
    virtual void sample(unsigned int nSamples,
                        const kmScalar tbegin,
                        const kmScalar tstep,
                        vec2 *output)
    {
        for(unsigned int i=0; i < nSamples; ++i){
            output[i] = value(tbegin + tstep*i);
        }
    }
};

class tcurve2functions : public tcurve2
{
public:
    tfunction   *xfunc;
    tfunction   *yfunc;

    tcurve2functions(tfunction *xf,
                     tfunction *yf) : xfunc(xf), yfunc(yf){};

    virtual vec2 value(const kmScalar t){
        return vec2(xfunc->value(t), yfunc->value(t));
    }
}; 

}
#endif // _KAZMATH_TCURVE2_H