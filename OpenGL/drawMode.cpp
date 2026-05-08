#include "drawMode.h"
#include "point.h"
#include <cmath>
#include <vector>
#include <windows.h>
#include <GL/gl.h>
#include <iostream>

#define M_PI 3.14159265358979323846

using namespace std;


void drawLine(const vector<Point>& points, bool isDrawing)
{
    if (points.size() < 2)
        return;

    for (size_t i = 1; i < points.size(); i++)
    {
        if (!isDrawing && i == points.size() - 1) return;

        Mode mode = points[i].getDrawMode();

        // NORMAL LINE
        if (mode == LINE)
        {
            glBegin(GL_LINES);

            glVertex2f(points[i - 1].getX(), points[i - 1].getY());
            glVertex2f(points[i].getX(), points[i].getY());

            glEnd();
        }

        // SMOOTH ARC https://www.youtube.com/watch?v=ETpra739SXw
        else if (mode == ARC || mode == APPROX_ARC)
        {
            if (i >= 2)
            {
                Point p1 = points[i - 1];
                Point p2 = points[i];

                // tangent at p1 (p0 -> p1)
				float dx = p1.getDirectionVector().dx;
                float dy = p1.getDirectionVector().dy;

                float len = sqrt(dx * dx + dy * dy);
                if (len == 0) continue;

                dx /= len;
                dy /= len;

                // perpendicular
                float nx = -dy;
                float ny = dx;

                float ex = p2.getX() - p1.getX();
                float ey = p2.getY() - p1.getY();

                float denom = 2 * (ex * nx + ey * ny);
                if (fabs(denom) < 1e-6) continue;

                float num = ex * ex + ey * ey;
                float t = num / denom;

                // initial center
                float cx = p1.getX() + t * nx;
                float cy = p1.getY() + t * ny;

                // ---- FIX: choose correct arc side ----
                float vx = ex;
                float vy = ey;

                float cross = dx * vy - dy * vx;



                float r = sqrt((cx - p1.getX()) * (cx - p1.getX()) +
                    (cy - p1.getY()) * (cy - p1.getY()));


                float midX;
                float midY;

                if (cross < 0) 
                {

                    glBegin(GL_LINE_STRIP);

                    float startAngle = atan2(p2.getY() - cy, p2.getX() - cx);
                    float endAngle = atan2(p1.getY() - cy, p1.getX() - cx);
                    // normalize direction
                    if (endAngle < startAngle)
                        endAngle += 2 * M_PI;

                    int segments = 20;


                    for (int j = 0; j <= segments; j++)
                    {
                        float a = startAngle + (endAngle - startAngle) * j / segments;

                        glVertex2f(
                            cx + cos(a) * r,
                            cy + sin(a) * r
                        );

                        if (j == segments / 2)
                        {
                            
                            midX = cx + cos(a) * r;
                            midY = cy + sin(a)*r;
  
                        }
                    }
                    glEnd();

                }else
                {
                    glBegin(GL_LINE_STRIP);

                    float startAngle2 = atan2(p1.getY() - cy, p1.getX() - cx);
                    float endAngle2 = atan2(p2.getY() - cy, p2.getX() - cx);
                    // normalize direction
                    if (endAngle2 < startAngle2)
                        endAngle2 += 2 * M_PI;

                    int segments2 = 20;

                    for (int j = 0; j <= segments2; j++)
                    {
                        float a2 = startAngle2 + (endAngle2 - startAngle2) * j / segments2;

                        glVertex2f(
                            cx + cos(a2) * r,
                            cy + sin(a2) * r
                        );

                        if (j == segments2 / 2)
                        {

                            midX = cx + cos(a2) * r;
                            midY = cy + sin(a2) * r;

                        }
                    }
                    glEnd();

                }

                glPointSize(8.0f);
                glBegin(GL_POINTS);
                glVertex2f(midX, midY);
                glEnd();

            }
        }
    }
}





