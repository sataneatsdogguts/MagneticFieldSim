#include "ui.h"
#include "imgui.h"
#include "physics.h"
#include "simulationConfig.h"

UI::UI(GLFWwindow * window){
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; 
        ImGui::StyleColorsDark();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330");
}
void UI::DrawPanel(const std::string &title, SimulationConfig &conf, bool &isSet){
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
// ImGui::SetNextWindowSize(ImVec2(300, 150), ImGuiCond_FirstUseEver);
        ImGui::Begin(title.c_str());
        ImGui::SliderFloat("charge", &conf.charge, -5.0f, 5.0f);
        ImGui::SliderFloat("mass", &conf.mass, 1, 5.0f);

        ImGui::Text("start coords");
        ImGui::SliderFloat("x0", &conf.st_x, -20.0f, 20.0f);
        ImGui::SliderFloat("y0", &conf.st_y, -20.0f, 20.0f);
        ImGui::SliderFloat("z0", &conf.st_z, -20.0f, 20.0f);

        ImGui::Text("start velocity");
        ImGui::SliderFloat("vx0", &conf.st_vx, -50000.0f, 50000);
        ImGui::SliderFloat("vy0", &conf.st_vy, -50000.0f, 50000);
        ImGui::SliderFloat("vz0", &conf.st_vz, -50000.0f, 50000);

        ImGui::Text("magnetic field");
        if (conf.magnetic_field_type == MagneticFieldType::Const){
            if (ImGui::Button("hyperbolic magnetic field")) {
                conf.magnetic_field_type = MagneticFieldType::Hyperbolic;
                isSet = 1;
            };
            ImGui::SliderFloat("mgX", &conf.magnetic_x, -3.0f, 3.0f);
            ImGui::SliderFloat("mgY", &conf.magnetic_y, -3.0f, 3.0f);
            ImGui::SliderFloat("mgZ", &conf.magnetic_z, -3.0f, 3.0f);
        }
        else{
            if (ImGui::Button("constant magnetic field")) {
                conf.magnetic_field_type = MagneticFieldType::Const;
                isSet = 1;
            };
            ImGui::SliderFloat("magnetic gradient", &conf.magnetic_gradient, -1.0f, 1.0f);
        }

        ImGui::Text("simulation");
        ImGui::SliderInt("anim. speed", &conf.animSpeed, 1, 10);

        if (ImGui::Button("accept")) isSet = 1;
        ImGui::SameLine();
        if (ImGui::Button("reset")){ conf.resetToDefaults(); isSet = 1;}
        ImGui::SameLine();
        if (ImGui::Button("start")) conf.isRunning = 1;
        ImGui::SameLine();
        if (ImGui::Button("stop")) conf.isRunning = 0;

        if(ImGui::Button("XY")) conf.setProjXY();
        ImGui::SameLine();
        if(ImGui::Button("XZ")) conf.setProjXZ();
        ImGui::SameLine();
        if(ImGui::Button("YZ")) conf.setProjYZ();
        ImGui::SameLine();
        if(ImGui::Button("3D")) conf.setAllProj();

        ImGui::Text("tests");
        if(ImGui::Button("proton")) {conf.TestProton(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("neutron")) {conf.TestNeutron(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("zero velocity")) {conf.TestNullVelocity(); isSet = 1;}
        if(ImGui::Button("negativ charge")) {conf.TestNegativCharge(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("zero magnetic vector")) {conf.TestNullMagneticVector(); isSet = 1;}
        ImGui::Text("const magnetic field");
        if(ImGui::Button("circular motion")) {conf.TestCircularMotion(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("parallel motion")) {conf.TestParallelMotion(); isSet = 1;}
        ImGui::Text("hypervbolic magnetic field");
        if(ImGui::Button("general test")) {conf.TestHyperbolic(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("motion along Z axis")) {conf.TestHyperbolicAxisMotion(); isSet = 1;}
        if(ImGui::Button("motion along diagonal")) {conf.TestHyperbolicFieldLineMotion(); isSet = 1;}
        ImGui::SameLine();
        if(ImGui::Button("multi loop")) {conf.TestHyperbolicMultiLoopMotion(); isSet = 1;}

    }
void UI::EndPanel(){
        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
UI::~UI(){
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
