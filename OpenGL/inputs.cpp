#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "inputs.h"
#include "point.h"
#include "calculations.h"


#include <vector>
#include <iostream>
#define M_PI 3.14159265358979323846

static bool menuOpened = false;
static bool popupJustOpened = false;
static float menuX = 0;
static float menuY = 0;








void processInput(GLFWwindow* window, std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack, Mode& currentDrawMode, bool& isDrawing)
{


    // CTRL
    bool isCTRLPressed = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);

    // ESC
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);

    }
    
    // CTRL Z 
    static bool wasZPressed = false;
    bool isZPressed = glfwGetKey(window, GLFW_KEY_Z);

    if (isCTRLPressed && isZPressed && !wasZPressed)
    {
		if(isDrawing) onUndoClick(points, undoStack, redoStack);
    }
    wasZPressed = isZPressed;

    // CTRL Y 
    static bool wasYPressed = false;
    bool isYPressed = glfwGetKey(window, GLFW_KEY_Y);

    if (isCTRLPressed && isYPressed && !wasYPressed)
    {
        if (isDrawing) onRedoClick(points, undoStack, redoStack);
    }
    wasYPressed = isYPressed;



    // ENTER 
    static bool wasEnterPressed = false;
    bool isEnterPressed = glfwGetKey(window, GLFW_KEY_ENTER);

    if (isEnterPressed && !wasEnterPressed)
    {
        OnEnterPressed(isDrawing);
    }
    wasEnterPressed = isEnterPressed;

	// BACKSPACE 
    static bool wasBackspacePressed = false;
    bool isBackspacePressed = glfwGetKey(window, GLFW_KEY_BACKSPACE);

    if (isBackspacePressed && !wasBackspacePressed)
    {
        OnBackspacePressed(isDrawing);
    }
    wasBackspacePressed = isBackspacePressed;
    
	// mouse position and normalization
    double x, y;
    glfwGetCursorPos(window, &x, &y);
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    float px, py;
    calculateNormalizedCoordinates(x, y, width, height, px, py);

	// LEFT CLICK
    static bool wasLeftClickPressed = false;
    bool isLeftClickPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
    if (isLeftClickPressed && !wasLeftClickPressed)
    {
        if (!menuOpened)
        {
            if (isDrawing) onLeftClick(window, points, currentDrawMode, px, py);
            if (isDrawing) redoStack.clear();
        }
    }
    if (!isLeftClickPressed && wasLeftClickPressed)
    {
        if (isDrawing) onLeftRelease();
    }
    wasLeftClickPressed = isLeftClickPressed;

    // RIGHT CLICK HANDLING
    static bool wasRightClickPressed = false;
    bool isRightClickPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT);
    if (isRightClickPressed && !wasRightClickPressed)
    {

        glfwGetCursorPos(window, &x, &y);

        menuX = (float)x;
        menuY = (float)y;
        onRightClick();
    }
    if (!isRightClickPressed && wasRightClickPressed)
    {
        onRightRelease();
    }
    wasRightClickPressed = isRightClickPressed;



	// Follow mouse
    if(!menuOpened) updateLastPoint(points, currentDrawMode, px, py);
    updateMenu();

   // IMGUI MENU
    renderMenu(currentDrawMode, points, undoStack, redoStack, isDrawing);
}

void renderMenu(Mode& currentDrawMode, std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack, bool& isDrawing)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (menuOpened)
    {
        ImGui::SetNextWindowPos(ImVec2(menuX, menuY));

        if (popupJustOpened)
        {
            ImGui::OpenPopup("ModePopup");
            popupJustOpened = false;
        }

        if (ImGui::BeginPopup("ModePopup"))
        {

            
            // close popup when clicking outside
            if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
                !ImGui::IsWindowHovered())
            {
                ImGui::CloseCurrentPopup();
                menuOpened = false;
            }

            if (ImGui::MenuItem("Line"))
            {
                currentDrawMode = LINE;

                ImGui::CloseCurrentPopup();
                menuOpened = false;
            }

            if (ImGui::MenuItem("Arc"))
            {
                currentDrawMode = ARC;

                ImGui::CloseCurrentPopup();
                menuOpened = false;
            }
            ImGui::Separator();


            ImGui::BeginDisabled(!isDrawing); 

            if (ImGui::MenuItem("Finish (Enter)"))
            {
				OnEnterPressed(isDrawing);
            }

            ImGui::EndDisabled();

            ImGui::BeginDisabled(isDrawing);

            if (ImGui::MenuItem("Continue (Backspace)"))
            {
                OnBackspacePressed(isDrawing);
            }

            ImGui::EndDisabled();


            ImGui::Separator();

            ImGui::BeginDisabled(!isDrawing);

            if (ImGui::MenuItem("Undo (Ctrl + Z)"))
            {
				onUndoClick(points, undoStack, redoStack);
                menuOpened = false;
            }

            ImGui::EndDisabled();


            ImGui::BeginDisabled(!isDrawing);

            if (ImGui::MenuItem("Redo (Ctrl + Y)"))
            {
                onRedoClick(points, undoStack, redoStack);
                menuOpened = false;
            }

            ImGui::EndDisabled();
            
            ImGui::EndPopup();
        }
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void updateLastPoint(std::vector<Point>& points, Mode& currentDrawMode, float  px, float py)
{
    if (points.empty() ) return;
    Point& last = points.back();
    last.setDrawMode(currentDrawMode);
    last.setX(px);
	last.setY(py);
}

void onLeftClick(GLFWwindow* window, std::vector<Point>& points, Mode& currentDrawMode, float px, float py)
{
    if (points.size() > 1)
    {

        if (points[points.size() - 1].getDrawMode() == LINE) 
        {
            float dx = points[points.size() - 1].getX() - points[points.size() - 2].getX();
            float dy = points[points.size() - 1].getY() - points[points.size() - 2].getY();
            points.pop_back();
            points.push_back(Point(px, py, currentDrawMode, { dx, dy }));
            points.push_back(Point(px, py, currentDrawMode, { 0.0f,0.0f }));
        }
        else if (points.back().getDrawMode() == ARC)
        {
            float dx_arc = 0.0f;
            float dy_arc = 0.0f;

            calculateDirectionVector(points, dx_arc, dy_arc);

            points.pop_back();

            Point arcPoint(px, py, currentDrawMode, { dx_arc, dy_arc });
            Point zeroPoint(px, py, currentDrawMode, { 0.0f, 0.0f });

            points.push_back(arcPoint);
            points.push_back(zeroPoint);
        }
    }
    else
    {
        if (!points.empty()) points.pop_back();
        points.push_back(Point(px, py, currentDrawMode, { 0.0f, 0.0f }));
        points.push_back(Point(px, py, currentDrawMode, { 0.0f,0.0f }));
    }
}

void onLeftRelease()
{
	//std::cout << "Left mouse button released\n";
}

void onRightClick()
{
    menuOpened = true;
    popupJustOpened = true;
}

void onUndoClick(std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack)
{
    if (!points.empty())
    {
        redoStack.push_back(points[points.size()-2]);
        points.pop_back();
    }
}

void onRedoClick(std::vector<Point>& points, std::vector<Point>& undoStack, std::vector<Point>& redoStack)
{
    if (!redoStack.empty())
    {
        points.push_back(redoStack.back());
        points.push_back(redoStack.back());
        points.erase(points.end() - 3);
        redoStack.pop_back();
    }
}

void onRightRelease()
{
    //std::cout << "Right mouse button released\n";
}

void OnEnterPressed(bool& isDrawing)
{
    isDrawing = false;
    menuOpened = false;
}

void OnBackspacePressed(bool& isDrawing)
{
    isDrawing = true;
    menuOpened = false;
}

void updateMenu()
{
    if (!menuOpened) return;
}
