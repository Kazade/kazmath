#ifndef _KAZMATH_TQUADRATIC_H
#define _KAZMATH_TQUADRATIC_H

#include "../kazmath/utility.h"
#include "tline.h"

namespace km
{

/// f(t) = a*t^2 + b*t + c
class tquadratic
{
public:
    kmScalar a; // term for t^2
    kmScalar b; // term for t^1
    kmScalar c; // term for t^0

    tquadratic(kmScalar aval = 0.0,
               kmScalar bval = 0.0,
               kmScalar cval = 0.0 ) : a(aval), b(bval), c(cval) {};
        
    void set(const kmScalar aval,
             const kmScalar bval,
             const kmScalar cval)
    {
        a = aval;
        b = bval;
        c = cval;
    }

    kmScalar value(const kmScalar t){
        kmScalar t2 = t * t;
        return (a*t2 + b*t + c);
    }
  
    // return the number of solutions : 0, 1 or 2 
    int solve(const kmScalar desiredValue, 
              kmScalar &solutionA,
              kmScalar &solutionB){
        kmScalar dc = c - desiredValue;
        if(a != 0){
            kmScalar delta = b*b - 4 * a * dc;
            if(delta < .0f){
                return 0;
            }else if(delta == .0f){
                solutionA = (-b * 0.5f) / a; 
                return 1;
            }else{
                kmScalar sd = sqrt(delta); 
                solutionA = 0.5f * (-b - sd) / a;
                solutionB = 0.5f * (-b + sd) / a; 
                return 2;
            }
        }else{
            if(b == 0){
                if(desiredValue == c){
                    solutionA = desiredValue;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                solutionA = -dc / b;
                return 1;
            }
        }
    }
    
    void derive(tline &outLine){
        outLine.set(2*a, b);
    }

    void sample(int nSamples, 
                const kmScalar begin,
                const kmScalar step,
                kmScalar *output){
        kmScalar t = begin;
        for(int i=0; i < nSamples; ++i){
            output[i] = value(t);
            t += step;
        }
    }
};

}

#endif // _KAZMATH_TQUADRATIC_H