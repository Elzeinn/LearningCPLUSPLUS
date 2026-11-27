#include "Vector3.h"
#include <cmath>

float Length(Vector3 a)
{
    float sum = (a.x * a.x) +
                (a.y * a.y) +
                (a.z * a.z);
    return std::sqrt(sum);
}

Vector3 Add(Vector3 a, Vector3 b)
{
    Vector3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return result;
}

Vector3 Subtract(Vector3 a, Vector3 b)
{
    Vector3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    return result;
}

Vector3 Multiply(Vector3 a, float scalar)
{
    Vector3 result;
    result.x = a.x * scalar;
    result.y = a.y * scalar;
    result.z = a.z * scalar;
    return result;
}

Vector3 Normalize(Vector3 a)
{
    float length = Length(a);
    if (length == 0.0f)
    {
        return {0.0f, 0.0f, 0.0f};
    }

    Vector3 result;

    result.x = a.x / length;
    result.y = a.y / length;
    result.z = a.z / length;

    return result;
}

float Dot(Vector3 a, Vector3 b)
{
    float result;
    result = a.x * b.x +
             a.y * b.y + a.z * b.z;

    return result;
}

Vector3 Cross(Vector3 a, Vector3 b)
{
    Vector3 result;

    result.x = (a.y * b.z) - (a.z * b.y);
    result.y = (a.z * b.x) - (a.x * b.z);
    result.z = (a.x * b.y) - (a.y * b.x);

    return result;
}
