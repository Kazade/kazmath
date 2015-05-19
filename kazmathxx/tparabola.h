#ifndef _KAZMATH_TPARABOLA_H
#define _KAZMATH_TPARABOLA_H

#include "tquadratic.h"
#include "tline.h"
#include "vec2.h"
#include "tcurve2.h"

namespace km
{

class tparabola
{
public: 
    tline       xfunction;
    tquadratic  yfunction;

    tparabola(kmScalar xM, 
              kmScalar xC, 
              kmScalar yA,
              kmScalar yB,
              kmScalar yC) : xfunction(xM, xC),
                             yfunction(yA, yB, yC){};

    // return the number of points of intersection 
    int intersectsSegment(const boundvec2 &segment,
                          kmScalar &segmentT0, kmScalar &parabolaT0, vec2 &outPt0,
                          kmScalar &segmentT1, kmScalar &parabolaT1, vec2 &outPt1)
    {
        kmScalar pt0, pt1, rt0, rt1;
        int res = intersectline(segment, pt0, pt1, rt0, rt1);
        if(res > 0){
            int notinsegment = 0;
            if(rt0 < 0 || rt0 > 1.0){
                notinsegment++;
            }else{
                segmentT0 = rt0;
                parabolaT0 = pt0;
                outPt0 = segment.pos + rt0 * segment.vec;
            }
            
            if(res > 1){
                if(rt1 < 0.0 || rt1 > 1.0){
                    notinsegment++;
                }else{
                    if(notinsegment>0){
                        segmentT0 = rt1;
                        parabolaT0 = pt1;
                        outPt0 = segment.pos + rt1 * segment.vec;
                    }else{
                        segmentT1 = rt1;
                        parabolaT1 = pt1;
                        outPt1 = segment.pos + rt1 * segment.vec;
                    }
                }
            }
            res -= notinsegment;
        }
        return res;
    }

    int intersectline(const boundvec2 &bvec, 
                      kmScalar &outTParabola0,
                      kmScalar &outTParabola1,
                      kmScalar &outtline0,
                      kmScalar &outtline1)
    {
        kmScalar tmpA = yfunction.a * bvec.vec.x;
        kmScalar tmpB = yfunction.b * bvec.vec.x - xfunction.m * bvec.vec.y;
        kmScalar tmpC = bvec.vec.x * (yfunction.c - bvec.pos.y) - 
                        bvec.vec.y * (xfunction.c - bvec.pos.x);

        tquadratic tmp(tmpA, tmpB, tmpC);
        int res = tmp.solve(0.0f, outTParabola0, outTParabola1);
        if(res > 0){
            outtline0 = (xfunction.m * outTParabola0 + xfunction.c - bvec.pos.x) / bvec.vec.x;
            if(res > 1){
                outtline1 = (xfunction.m * outTParabola1 + xfunction.c - bvec.pos.x) / bvec.vec.x;
            }
        }
        return res;
    }
   
    vec2 value(const kmScalar t )
    {
        return vec2(xfunction.value(t), yfunction.value(t));
    }

    void sample(unsigned int nSamples, 
                const kmScalar tbegin,
                const kmScalar tstep,
                vec2 *output)
    {
        for(unsigned int i = 0; i < nSamples; ++i){
            output[i] =  value(tbegin + tstep * i);
        }
    }
};

// wrapper for the tparabola that implements the 
// tcurve2 interface
class tparabolacurve2 : tcurve2
{
public:
    tparabola   innerParabola;

    tparabolacurve2(kmScalar xM, 
                    kmScalar xC, 
                    kmScalar yA,
                    kmScalar yB,
                    kmScalar yC) : innerParabola(xM, xC, yA, yB, yC){};
    virtual vec2 value(const kmScalar t){
        return innerParabola.value(t);
    }
};

}

#endif //  _KAZMATH_TPARABOLA_H
