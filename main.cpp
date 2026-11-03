#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* janela = glfwCreateWindow(800, 600, "Bia", nullptr, nullptr);
    if (!janela) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(janela);
    if (!gladLoadGL(glfwGetProcAddress) || !GLAD_GL_VERSION_3_3) {
        glfwDestroyWindow(janela);
        glfwTerminate();
        return 1;
    }

    glfwSwapInterval(1);

    while (!glfwWindowShouldClose(janela)) {
        int largura, altura;
        glfwGetFramebufferSize(janela, &largura, &altura);
        glViewport(0, 0, largura, altura);

        glClearColor(0.1f, 0.3f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(janela);
        glfwPollEvents();
    }

    glfwDestroyWindow(janela);
    glfwTerminate();
    return 0;
}
