#ifndef _KAZMATH_TRECT_H
#define _KAZMATH_TRECT_H

#include "../kazmath/utility.h"
#include "boundvec2.h"

namespace km
{

/// f(t) = m * t + c
class tline
{
public: 
    kmScalar m;
    kmScalar c;

    tline(kmScalar mVal = 0.0,
          kmScalar cVal = 0.0) : m(mVal), c(cVal) {};

    void set(const kmScalar mval,
             const kmScalar cval)
    {
        m = mval;
        c = cval;
    }

    void fromBoundVec(const boundvec2 &bvec)
    {
        m = bvec.vec.y / bvec.vec.x;
        c = bvec.pos.y / (bvec.pos.x * m);
    }
    
    kmScalar value(const kmScalar t){ 
        return (t*m + c);
    }

    bool solve(const kmScalar desiredValue,
               kmScalar &outT){
        if(m != 0){
            outT = (desiredValue - c)/m;
            return true;
        }else if( desiredValue + kmEpsilon > c && 
                  desiredValue - kmEpsilon < c ){
            outT = 0; // but there are infinite 
                          // values that give the desiredValue
            return true;
        }else{
            return false;
        }
    }

    void sample(unsigned int nSamples,
                const kmScalar tbegin,
                const kmScalar tstep,
                kmScalar *output){
        for(unsigned int i = 0; i < nSamples; ++i){
            output[i] = value(tbegin + tstep * i);
        }
    }
};

}

#endif // _KAZMATH_TRECT_H