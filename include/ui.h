#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include "simulationConfig.h"
#include "string"

class UI{
    public:
        UI(GLFWwindow * window);
        void DrawPanel(const std::string &title, SimulationConfig &conf, bool &isSet);
        void EndPanel();
        ~UI();
};
