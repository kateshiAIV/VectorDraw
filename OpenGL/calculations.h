#pragma once
#include "inputs.h"
#include "point.h"
#include <vector>
#include <iostream>



void calculateDirectionVector(std::vector<Point>& points, float& dx_arc, float& dy_arc);
void calculateNormalizedCoordinates(double x, double y, int width, int height, float& px, float& py);