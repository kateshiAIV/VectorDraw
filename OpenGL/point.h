#pragma once
#include "mode.h"


struct vector2f
{
	float dx;
	float dy;
};


class Point
{   
private:
    float x;
    float y;
	Mode drawMode;
	vector2f directionVector;
	
public:
	Point() : x(0.0f), y(0.0f), drawMode(LINE), directionVector({0.0f,0.0f}) {}
	Point(float x, float y, Mode drawMode, vector2f directionVector) : x(x), y(y), drawMode(drawMode), directionVector(directionVector) {}
    void setX(float x) { this->x = x; }
    void setY(float y) { this->y = y; }
	void setDrawMode(Mode drawMode) { this->drawMode = drawMode; }
	void setDirectionVector(vector2f directionVector) { this->directionVector = directionVector; }
    float getX() const { return x; }
    float getY() const { return y; }
	Mode getDrawMode() const { return drawMode; }
	vector2f getDirectionVector() const { return directionVector; }
};