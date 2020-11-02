#ifndef _KAZMATH_TCUBIC_H
#define _KAZMATH_TCUBIC_H

#include "../kazmath/utility.h"
#include "tquadratic.h"

namespace km
{

/// f(t) = a*t^3 + b*t^2 + c*t + d
class tcubic
{
public:
    kmScalar a; // term for t^0
    kmScalar b; // term for t^1
    kmScalar c; // term for t^2
    kmScalar d; // term for t^3

    tcubic(kmScalar aval = 0.0,
           kmScalar bval = 0.0,
           kmScalar cval = 0.0,
           kmScalar dval = 0.0 ) : a(aval), b(bval), c(cval){};

    void set(kmScalar aval = 0.0,
             kmScalar bval = 0.0,
             kmScalar cval = 0.0,
             kmScalar dval = 0.0 )
    {
        a = aval;
        b = bval;
        c = cval;
        d = dval;
    };

    kmScalar value(const kmScalar t){
        kmScalar t2 = t * t;
        kmScalar t3 = t * t * t;
        return (a * t3 + b*t2 + c*t + d);
    }

    void derive(tquadratic &outQuadratic){
        outQuadratic.set(3*a, 2*b, c);
    }

    void sample(int nSamples,
                const kmScalar begin,
                const kmScalar step,
                kmScalar *output)
    {
        kmScalar t = begin;
        for(int i=0; i < nSamples; ++i){
            output[i] = value(t);
            t += step;
        }
    }
};

}

#endif // _KAZMATH_TCUBIC_H
