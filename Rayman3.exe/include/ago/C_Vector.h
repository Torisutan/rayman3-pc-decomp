#ifndef __C_VECTOR_H__
#define __C_VECTOR_H__

struct C_Vector
{
    float Vector[4];

    C_Vector(void) {}
    ~C_Vector(void) {}

    C_Vector& operator=(const C_Vector& rstVector)
    {
        Vector[0] = rstVector.Vector[0];
        Vector[1] = rstVector.Vector[1];
        Vector[2] = rstVector.Vector[2];
        Vector[3] = rstVector.Vector[3];
        return *this;
    }
    C_Vector& operator=(const MTH3D_tdstVector_& rstVector)
    {
        Vector[0] = rstVector.xX;
        Vector[1] = rstVector.xY;
        Vector[2] = rstVector.xZ;
        Vector[3] = 1.0f;
        return *this;
    }

    float& operator[](int i) { return Vector[i]; }
    C_Vector& operator*=(float xScale)
    {
        Vector[0] *= xScale;
        Vector[1] *= xScale;
        Vector[2] *= xScale;
        return *this;
    }
    C_Vector& operator+=(const C_Vector& rstVector)
    {
        Vector[0] += rstVector.Vector[0];
        Vector[1] += rstVector.Vector[1];
        Vector[2] += rstVector.Vector[2];
        return *this;
    }
    void Normalize(void)
    {
        float xNorm = (float)sqrt(Vector[0] * Vector[0] + Vector[1] * Vector[1] + Vector[2] * Vector[2]);
        float xInvNorm = (float)(1.0 / xNorm);

        *this *= xInvNorm;
    }
};

#endif
