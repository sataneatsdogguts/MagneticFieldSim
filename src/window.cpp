#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "window.h"

//CALLBACKS
void Window::error_callback(int error_code, const char* description){
        std::cout << "[GLFW error]" << error_code << "\n" << "Description: " << description << '\n';
}
void Window::window_close_callback(GLFWwindow * window){
        std::cout << "window has been closed!" << '\n';
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}
void Window::window_resize_callback(GLFWwindow * window, int width, int height){
        glViewport(0,0,width,height);
        Window* current_window = (Window*)glfwGetWindowUserPointer(window);
        current_window->setSize(width, height);
}

Window::Window(float width, float height,  const std::string title){
    glfwSetErrorCallback(error_callback);
    //GLWF инициализация
    if (!glfwInit()) throw std::runtime_error("failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    //window
    handle = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
     if (!handle){
        glfwTerminate();
        throw std::runtime_error("failed to create window");
    }
    
     //создание контекста (привязка вывода opengl к текущему окну)
    glfwMakeContextCurrent(handle);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        throw std::runtime_error("failed to initialize GLAD");
    }

    //привязка указателя на класс window к текущему окну
    glfwSetWindowUserPointer(handle, this);

    //коллбэки
    glfwSetWindowCloseCallback(handle, window_close_callback);
    glfwSetFramebufferSizeCallback(handle, window_resize_callback);
    
    setSize(width, height);

    //проверка глубины, чтобы более близкие к камере обьекты рисовались выше других
    glEnable(GL_DEPTH_TEST);
}

Window::~Window(){
    glfwDestroyWindow(handle);
    glfwTerminate();
}
void Window::setSize(int new_width, int new_height){
    width = new_width;
    height = new_height;
    if (height>0) aspectRatio = (float)width/height;
    glViewport(0,0, new_width, new_height);
}
GLFWwindow* Window::getHandle(){
    return handle;
}
float Window::getAspectRatio(){
    return aspectRatio;
}
float Window::getTime(){
    return glfwGetTime();
}
float Window::getDeltaTime(){
    float timeValue = getTime();
    float dTime = timeValue - lastTimeValue;
    lastTimeValue = timeValue;
    return dTime;
}
void Window::pollEvents(){
    glfwPollEvents();
}
void Window::clear(float r, float g, float b){
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Window::swapBuffers(){
    glfwSwapBuffers(handle);
}
