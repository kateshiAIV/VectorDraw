#include "calculations.h"
#define M_PI 3.14159265358979323846;


void calculateDirectionVector(std::vector<Point>& points, float& dx_arc, float& dy_arc)
{

    Point p1 = points[points.size() - 2];
    Point p2 = points[points.size() - 1];

    // tangent at p1 (p0 -> p1)
    float dx = p1.getDirectionVector().dx;
    float dy = p1.getDirectionVector().dy;

    float len = sqrt(dx * dx + dy * dy);
    if (len == 0) return;

    dx /= len;
    dy /= len;

    // perpendicular
    float nx = -dy;
    float ny = dx;

    float ex = p2.getX() - p1.getX();
    float ey = p2.getY() - p1.getY();

    float denom = 2.0f * (ex * nx + ey * ny);
    if (fabs(denom) < 1e-6f) return;

    float num = ex * ex + ey * ey;
    float t = num / denom;

    float cx = p1.getX() + t * nx;
    float cy = p1.getY() + t * ny;

    float r = sqrt((cx - p1.getX()) * (cx - p1.getX()) +
        (cy - p1.getY()) * (cy - p1.getY()));

    // cross product to decide arc direction
    float cross = dx * ey - dy * ex;

    auto computeDir = [&](float a0, float a1)
        {
            if (a1 < a0) a1 += 2.0f * M_PI;

            int segments = 20;

            float a19 = a0 + (a1 - a0) * 19.0f / segments;
            float a20 = a0 + (a1 - a0) * 20.0f / segments;

            float x19 = cx + cos(a19) * r;
            float y19 = cy + sin(a19) * r;

            float x20 = cx + cos(a20) * r;
            float y20 = cy + sin(a20) * r;

            return std::pair<float, float>(x20 - x19, y20 - y19);
        };



    if (cross < 0)
    {
        float startAngle = atan2(p1.getY() - cy, p1.getX() - cx);
        float endAngle = atan2(p2.getY() - cy, p2.getX() - cx);

        auto [dx1, dy1] = computeDir(startAngle, endAngle);
        dx_arc = -dx1;
        dy_arc = -dy1;
    }
    else
    {
        float startAngle = atan2(p1.getY() - cy, p1.getX() - cx);
        float endAngle = atan2(p2.getY() - cy, p2.getX() - cx);

        auto [dx1, dy1] = computeDir(startAngle, endAngle);
        dx_arc = dx1;
        dy_arc = dy1;
    }

}



void calculateNormalizedCoordinates(double x, double y, int width, int height, float& px, float& py)
{
    px = static_cast<float>(x) / width * 2.0f - 1.0f;
    py = 1.0f - static_cast<float>(y) / height * 2.0f;
}