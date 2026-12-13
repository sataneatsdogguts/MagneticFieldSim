#include <GLFW/glfw3.h>
// #include <functional>
#include <string>

enum class Key {
    W = GLFW_KEY_W,
    S = GLFW_KEY_S,
    A = GLFW_KEY_A,
    esc = GLFW_KEY_ESCAPE,
    space = GLFW_KEY_SPACE,
    D = GLFW_KEY_D,
    X = GLFW_KEY_X,
    Y = GLFW_KEY_Y,
    Z = GLFW_KEY_Z,
    V = GLFW_KEY_V,
};

class Window{
    GLFWwindow * handle;
    float width;
    float height;
    float aspectRatio;
    // std::function<void(float ratio)> updateAR;

    static void error_callback(int error_code, const char* description);
    static void window_close_callback(GLFWwindow * window);
    static void window_resize_callback(GLFWwindow * window, int width, int height);

public:
    Window(float width, float height, const std::string title);
    ~Window();
    GLFWwindow* getHandle();
    float getAspectRatio();
    float getTime();
    bool shouldClose() {return glfwWindowShouldClose(handle);}
    bool isKeyPressed(Key key) {return glfwGetKey(handle, static_cast<int>(key)) == GLFW_PRESS;}
    // void setUpdateARCallback(const std::function<void(float ratio)>& func) {updateAR = func;}
    void pollEvents();
    void setSize(int new_width, int new_height);
    float getWidth(){return width;}
    float getHeight(){return height;}
};

