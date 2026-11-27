#pragma once

struct Vector3
{
    float x;
    float y;
    float z;
};

float Length(Vector3 a);
Vector3 Normalize(Vector3 a);
Vector3 Add(Vector3 a, Vector3 b);
Vector3 Subtract(Vector3 a, Vector3 b);
Vector3 Multiply(Vector3 a, float scalar);
float Dot(Vector3 a, Vector3 b);
Vector3 Cross(Vector3 a, Vector3 b);
