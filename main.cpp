// C++ includes
#include <iostream>
#include <cmath>

// linux includes
#include <unistd.h>

// local includes
#include "t3d.h"
#include "model.h"

Point Project(Point3D point)
{
    return
    {
        point.x / point.z,
        point.y / point.z
    };
}

Point Translate(Point point, int width, int height)
{
    return
    {
        (point.x + 1)/2*width,
        (point.y + 1)/2*height
    };
}
// sauce: https://stackoverflow.com/questions/14607640/rotating-a-vector-in-3d-space
Point3D RotateAroundZ(Point3D point, float angle)
{
     //|cos θ   −sin θ   0| |x|   |x cos θ − y sin θ|   |x'|
     //|sin θ    cos θ   0| |y| = |x sin θ + y cos θ| = |y'|
     //|  0       0      1| |z|   |        z        |   |z'|

     return
     {
         .x = point.x*cosf(angle) - point.y*sinf(angle),
         .y = point.x*sinf(angle) + point.y*cosf(angle),
         .z = point.z
     };
}

Point3D RotateAroundY(Point3D point, Point3D center, float angle)
{
    //| cos θ    0   sin θ| |x|   | x cos θ + z sin θ|   |x'|
    //|   0      1       0| |y| = |         y        | = |y'|
    //|−sin θ    0   cos θ| |z|   |−x sin θ + z cos θ|   |z'|

    point.x -= center.x;
    point.z -= center.z;

    return
    {
        .x = point.x*cosf(angle) + point.z*sinf(angle) + center.x,
        .y = point.y,
        .z = -point.x*sinf(angle) + point.z*cosf(angle) + center.z
    };
}

Point3D RotateAroundX(Point3D point, Point3D center, float angle)
{
    //|1     0           0| |x|   |        x        |   |x'|
    //|0   cos θ    −sin θ| |y| = |y cos θ − z sin θ| = |y'|
    //|0   sin θ     cos θ| |z|   |y sin θ + z cos θ|   |z'|

    point.y -= center.y;
    point.z -= center.z;

    return
    {
        .x = point.x,
        .y = point.y*cosf(angle) - point.z*sinf(angle) + center.y,
        .z = point.y*sinf(angle) + point.z*cosf(angle) + center.z
    };
}

int main()
{
    int height = 120;
    int width  = height * 2.3f;
    std::cout << "width : " << width << " height: " << height << '\n';
    InitCanvas(width, height);

    float offset = .9f;
    float size   = .5f;
    Point3D cube[8] =
    {
        // Front face
        {-size, -size, -size + offset},
        { size, -size, -size + offset},
        { size,  size, -size + offset},
        {-size,  size, -size + offset},

        // Back face
        {-size, -size, size + offset},
        { size, -size, size + offset},
        { size,  size, size + offset},
        {-size,  size, size + offset}
    };

    int edges[12][2] =
    {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    //get model center
    Point3D center = {.0f, .0f, .0f};
    for(int i = 0; i < 324; i++)
    {
        //flip and push back
        vs[i].y = -vs[i].y;
        vs[i].z += offset;

        center.x += vs[i].x;
        center.y += vs[i].y;
        center.z += vs[i].z;
    }
    center.x /= 324;
    center.y /= 324;
    center.z /= 324;

    float hue = 0.0f;
    while(true)
    {
        //rotate
        for(int i = 0; i < 324; i++)
        {
            Point result = Translate(Project(vs[i]), width, height);
            vs[i] = RotateAroundY(vs[i], center, 0.02f);
        }

        ClearBackground();

        SetColor({0, 200, 0});
        //top wall
        DrawLine(0, 0, width, 0, '-');
        //bottom wall
        DrawLine(0, height, width, height, '-');
        //left wall
        DrawLine(0, 0, 0, height, '|');
        //right wall
        DrawLine(width, 0, width, height, '|');

        // connect together
        for(int i = 0; i < 624; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                Point3D p1 = vs[fs[i][j]];
                Point3D p2 = vs[fs[i][(j + 1)%3]];
                Point r1   = Translate(Project(p1), width, height);
                Point r2   = Translate(Project(p2), width, height);

                DrawLine(r1.x, r1.y, r2.x, r2.y, '.');
            }
        }

        hue += 1.f;

        //~60 fps
        usleep(16 * 1000);
    }
    MoveCursorToRelative(width, height);
}
