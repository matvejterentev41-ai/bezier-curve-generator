#include <math.h>
#include <stdio.h>

#define IMAGE_HEIGHT 200
#define IMAGE_WIDTH 200

struct point_f
{
    float x_;
    float y_;
};

struct color
{
    float r_, g_, b_;
};

struct cube_bezier_curve
{
    struct color curve_color_;
    struct point_f point_[4];
};

struct point_f get_bezier_point(float t, const struct cube_bezier_curve *curve);
struct color get_color(const struct point_f *point,
                       const struct point_f bezier_curve_points[],
                       const struct color *bezier_curve_color,
                       int segments);

float distance(const struct point_f *point_u,
               const struct point_f *point_v);

int main()
{
    const int SEGMENTS = 100;
    struct point_f bezier_curve_point_segments[100];

    
    struct cube_bezier_curve curve =
    {
        {0.8f, 0.2f, 1.0f}, 

        {
            {0.0f, 0.8f},
            {0.1f, 0.2f},
            {0.6f, 1.0f},
            {1.0f, 0.1f}
        }
    };

    for (int i = 0; i < SEGMENTS; ++i)
    {
        float t = (float)i / (SEGMENTS - 1);
        bezier_curve_point_segments[i] =
            get_bezier_point(t, &curve);
    }

    FILE *f = fopen("render.ppm", "w");

    if (f == NULL)
    {
        printf("Ошибка создания файла\n");
        return 1;
    }

    fprintf(f, "P3\n%d %d\n255\n",
            IMAGE_WIDTH,
            IMAGE_HEIGHT);

    for (int j = 0; j < IMAGE_HEIGHT; ++j)
    {
        for (int i = 0; i < IMAGE_WIDTH; ++i)
        {
            struct point_f point =
            {
                (float)i / IMAGE_WIDTH,
                (float)j / IMAGE_HEIGHT
            };

            struct color pixel_color =
                get_color(
                    &point,
                    bezier_curve_point_segments,
                    &curve.curve_color_,
                    SEGMENTS
                );

            int ri = (int)(pixel_color.r_ * 255.999f);
            int gi = (int)(pixel_color.g_ * 255.999f);
            int bi = (int)(pixel_color.b_ * 255.999f);

            
            if (ri > 255) ri = 255; if (ri < 0) ri = 0;
            if (gi > 255) gi = 255; if (gi < 0) gi = 0;
            if (bi > 255) bi = 255; if (bi < 0) bi = 0;

            fprintf(f,
                    "%d %d %d\n",
                    ri,
                    gi,
                    bi);
        }
    }

    fclose(f);

    printf("Файл render.ppm успешно создан!\n");

    return 0;
}

struct point_f get_bezier_point(float t,
                                const struct cube_bezier_curve *curve)
{
    float a = 1.0f - t;

    float a2 = a * a;
    float a3 = a2 * a;

    float t2 = t * t;
    float t3 = t2 * t;

    struct point_f point;

    point.x_ =
        a3 * curve->point_[0].x_ +
        3 * a2 * t * curve->point_[1].x_ +
        3 * a * t2 * curve->point_[2].x_ +
        t3 * curve->point_[3].x_;

    point.y_ =
        a3 * curve->point_[0].y_ +
        3 * a2 * t * curve->point_[1].y_ +
        3 * a * t2 * curve->point_[2].y_ +
        t3 * curve->point_[3].y_;

    return point;
}

float distance(const struct point_f *point_u,
               const struct point_f *point_v)
{
    float dx = point_u->x_ - point_v->x_;
    float dy = point_u->y_ - point_v->y_;

    return sqrtf(dx * dx + dy * dy);
}

struct color get_color(
    const struct point_f *point,
    const struct point_f bezier_curve_points[],
    const struct color *bezier_curve_color,
    int segments)
{
    float dist = 1.0f;

    for (int i = 0; i < segments; ++i)
    {
        float d =
            distance(point,
                     &bezier_curve_points[i]);

        if (d < dist)
            dist = d;
    }

    
    struct color background =
    {
        0.05f, 
        0.02f, 
        0.12f  
    };

    float sigma = 0.25f;

    float weight =
        expf(-(dist * dist) /
        (2.0f * sigma * sigma));

    struct color pixel_color =
    {
        background.r_ * (1 - weight) +
        bezier_curve_color->r_ * weight,

        background.g_ * (1 - weight) +
        bezier_curve_color->g_ * weight,

        background.b_ * (1 - weight) +
        bezier_curve_color->b_ * weight
    };

    return pixel_color;
}