#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include "point.h"

void processInput(GLFWwindow* window, std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack, Mode& currentDrawMode, bool& isDrawing);

void updateLastPoint(std::vector<Point>& points, Mode& currentDrawMode, float  px, float py);

void updateMenu();
void renderMenu(Mode& currentDrawMode, std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack, bool& isDrawing);

void onLeftClick(GLFWwindow* window, std::vector<Point>& points, Mode& currentDrawMode, float  px, float py);
void onLeftRelease();
void onRightClick();
void onRightRelease();
void onUndoClick(std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack);
void onRedoClick(std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack);

void OnEnterPressed(bool& isDrawing);
void OnBackspacePressed(bool& isDrawing);