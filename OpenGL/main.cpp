#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>


#include <iostream>
#include <vector>




#include "inputs.h"
#include "drawMode.h"
#include "point.h"

void init();
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

using namespace std;

GLFWwindow* window;

int main()
{

    init();
    vector<Point> points;
    vector<Point> redoStack;
    vector<Point> undoStack;
	Mode currentDrawMode = LINE;
    bool isDrawing = true;


    while (!glfwWindowShouldClose(window))
    {

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);


        //input
        processInput(window, points, undoStack, redoStack, currentDrawMode, isDrawing);
        drawLine(points, isDrawing);
		
		glfwSwapBuffers(window);
		glfwPollEvents();
    }


	glfwTerminate();

    return 0;
}

void init()
{
    if (!glfwInit())
    {
        std::cerr << "GLFW init failed\n";
        exit(-1);
    }

    window = glfwCreateWindow(800, 600, "OpenGL", NULL, NULL);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!window)
    {
        std::cerr << "Window not created\n";
        exit(-1);
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        exit(-1);
    }

    glViewport(0, 0, 800, 600);


	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330 core");


}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}