// Autor: adaptirano za Dizalica + Phong osvetljenje
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <sstream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

// GLM biblioteke
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Dodajemo SimpleText klasu umesto Text
#include "SimpleText.h"
// stb_image za učitavanje pozadinskih slika
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <chrono>
#include <thread>
using namespace std::chrono;

unsigned int compileShader(GLenum type, const char* source);
unsigned int createShader(const char* vsSource, const char* fsSource);

// --- helper: create cube VAO/EBO/VBO ---
unsigned int cubeVAO = 0, cubeVBO = 0, cubeEBO = 0;
void createCube()
{
    if (cubeVAO != 0) return;

    float vertices[] = {
        // Front face (z = 0.5)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

        // Back face (z = -0.5)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

        // Left face (x = -0.5)
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,

        // Right face (x = 0.5)
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,

         // Bottom face (y = -0.5)
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,

         // Top face (y = 0.5)
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f
    };

    unsigned int indices[] = {
        // Front face
        0, 1, 2,  2, 3, 0,
        // Back face
        4, 6, 5,  6, 4, 7,
        // Left face
        8, 9, 10,  10, 11, 8,
        // Right face
        12, 14, 13,  14, 12, 15,
        // Bottom face
        16, 17, 18,  18, 19, 16,
        // Top face
        20, 22, 21,  22, 20, 23
    };

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);

    glBindVertexArray(cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void drawCube()
{
    glBindVertexArray(cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// Pomoćna funkcija za crtanje kocke sa specifičnom model matricom
void drawCubeWithMatrix(const glm::mat4& modelMatrix, unsigned int modelLoc, unsigned int normalMatrixLoc)
{
    // Pošaljemo model matricu
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    // Izračunamo i pošaljemo normal matricu
    glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(modelMatrix)));
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

    drawCube();
}

// ---------- background quad ----------
unsigned int bgVAO, bgVBO;
void createBackgroundQuad()
{
    float quadVertices[] = {
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };
    glGenVertexArrays(1, &bgVAO);
    glGenBuffers(1, &bgVBO);
    glBindVertexArray(bgVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bgVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

int main(void)
{
    if (!glfwInit())
    {
        std::cout << "GLFW Biblioteka se nije ucitala! :(\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window;
    unsigned int wWidth = 800;
    unsigned int wHeight = 600;
    window = glfwCreateWindow(wWidth, wHeight, "[Dizalica - Projekat]", NULL, NULL);

    if (window == NULL)
    {
        std::cout << "Prozor nije napravljen! :(\n";
        glfwTerminate();
        return 2;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    if (glewInit() != GLEW_OK)
    {
        std::cout << "GLEW nije mogao da se ucita! :'(\n";
        return 3;
    }

    // shader
    unsigned int unifiedShader = createShader("basic.vert", "basic.frag");
    unsigned int bgShader = createShader("background.vert", "background.frag");

    if (!unifiedShader) { std::cout << "Shader program nije kreiran!\n"; return 4; }

    createCube();
    createBackgroundQuad();

    // Kreiramo SimpleText renderer - bez potrebe za font fajlovima
    SimpleText textRenderer;

    // uniform lokacije
    unsigned int modelLoc = glGetUniformLocation(unifiedShader, "uM");
    unsigned int viewLoc = glGetUniformLocation(unifiedShader, "uV");
    unsigned int projLoc = glGetUniformLocation(unifiedShader, "uP");
    unsigned int normalMatrixLoc = glGetUniformLocation(unifiedShader, "uNormalMatrix");
    unsigned int objColorLoc = glGetUniformLocation(unifiedShader, "objectColor");
    unsigned int lightColorLoc = glGetUniformLocation(unifiedShader, "lightColor");
    unsigned int lightPosLoc = glGetUniformLocation(unifiedShader, "lightPos");
    unsigned int viewPosLoc = glGetUniformLocation(unifiedShader, "viewPos");

    glm::vec3 camPos(3.0f, 3.0f, 3.0f);
    glm::mat4 view = glm::lookAt(camPos, glm::vec3(0.0f, 0.8f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    float aspect = (float)wWidth / (float)wHeight;
    float fov = 45.0f;
    glm::mat4 projectionP = glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
    glm::mat4 projectionO = glm::ortho(-2.0f * aspect, 2.0f * aspect, -2.0f, 3.0f, 0.1f, 100.0f);

    bool usePerspective = true;
    float upperRotation = 0.0f;
    float hookOffset = -0.5f;
    float hookMin = -1.5f, hookMax = 0.0f;

    glClearColor(0.6f, 0.7f, 0.8f, 1.0f);
    // --- učitavanje pozadinske teksture ---
    int bgWidth, bgHeight, bgChannels;
    stbi_set_flip_vertically_on_load(true); // dodaj pre stbi_load
    unsigned char* bgData = stbi_load("gradiliste.jpg", &bgWidth, &bgHeight, &bgChannels, 0);
    if (!bgData) { std::cout << "Ne mogu da ucitam pozadinsku sliku!\n"; }
    unsigned int bgTexture;
    glGenTextures(1, &bgTexture);
    glBindTexture(GL_TEXTURE_2D, bgTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, (bgChannels == 4) ? GL_RGBA : GL_RGB, bgWidth, bgHeight, 0, (bgChannels == 4) ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, bgData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(bgData);

    const float targetFPS = 60.0f;
    const float frameTime = 1.0f / targetFPS;
    while (!glfwWindowShouldClose(window))
    {
        auto frameStart = high_resolution_clock::now();

        // --- Input ---
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, GL_TRUE);
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) usePerspective = true;
        if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) usePerspective = false;
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) { fov -= 0.5f; if (fov < 10.0f) fov = 10.0f; }
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) { fov += 0.5f; if (fov > 90.0f) fov = 90.0f; }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { upperRotation += 0.8f; }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { upperRotation -= 0.8f; }
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { hookOffset += 0.01f; if (hookOffset > hookMax) hookOffset = hookMax; }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { hookOffset -= 0.01f; if (hookOffset < hookMin) hookOffset = hookMin; }

        projectionP = glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);

        // --- Render ---
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Pozadinska slika
        glDisable(GL_DEPTH_TEST);
        glUseProgram(bgShader);
        glBindVertexArray(bgVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, bgTexture);
        glUniform1i(glGetUniformLocation(bgShader, "bgTexture"), 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glEnable(GL_DEPTH_TEST);

        // 3D scena
        glUseProgram(unifiedShader);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        if (usePerspective)
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projectionP));
        else
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projectionO));

        glUniform3f(lightPosLoc, 0.0f, 6.0f, 3.0f);
        glUniform3f(viewPosLoc, camPos.x, camPos.y, camPos.z);
        glUniform3f(lightColorLoc, 1.0f, 1.0f, 1.0f);

        glm::mat4 model = glm::mat4(1.0f);

        // ----- Baza (stub) -----
        glUniform3f(objColorLoc, 1.0f, 1.0f, 0.0f);
        int baseHeight = 4;
        for (int i = 0; i < baseHeight; ++i) {
            glm::mat4 m = glm::translate(model, glm::vec3(0.0f, -0.5f + i * 0.5f, 0.0f));
            m = glm::scale(m, glm::vec3(0.5f, 0.5f, 0.5f));
            drawCubeWithMatrix(m, modelLoc, normalMatrixLoc);
        }

        // ----- Pivot / gornji deo -----
        float cubeHeight = 0.5f;
        float pivotY = -0.5f + (baseHeight - 1) * cubeHeight + cubeHeight / 2.0f;
        glm::mat4 pivot = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, pivotY, 0.0f));
        pivot = glm::rotate(pivot, glm::radians(upperRotation), glm::vec3(0.0f, 1.0f, 0.0f));

        glUniform3f(objColorLoc, 1.0f, 1.0f, 0.0f);
        glm::mat4 m = pivot;
        m = glm::translate(m, glm::vec3(0.0f, 0.1f, 0.0f));
        m = glm::scale(m, glm::vec3(0.6f, 0.2f, 0.6f));
        drawCubeWithMatrix(m, modelLoc, normalMatrixLoc);

        // ----- Ruka -----
        glm::mat4 arm = glm::translate(pivot, glm::vec3(1.4f, 0.2f, 0.0f));
        arm = glm::scale(arm, glm::vec3(2.8f, 0.1f, 0.2f));
        drawCubeWithMatrix(arm, modelLoc, normalMatrixLoc);

        // ----- End joint -----
        glm::mat4 endJoint = glm::translate(pivot, glm::vec3(2.8f, 0.15f, 0.0f));
        endJoint = glm::scale(endJoint, glm::vec3(0.2f, 0.2f, 0.2f));
        drawCubeWithMatrix(endJoint, modelLoc, normalMatrixLoc);

        // ----- Sajla -----
        glUniform3f(objColorLoc, 0.1f, 0.1f, 0.1f);
        glm::mat4 cable = glm::translate(pivot, glm::vec3(2.8f, -0.15f + hookOffset / 2.0f, 0.0f));
        float cableLen = 0.6f + (-hookOffset);
        cable = glm::scale(cable, glm::vec3(0.05f, cableLen, 0.05f));
        drawCubeWithMatrix(cable, modelLoc, normalMatrixLoc);

        // ----- Kuka -----
        glm::mat4 hook = glm::translate(pivot, glm::vec3(2.8f, -0.45f + hookOffset, 0.0f));
        hook = glm::scale(hook, glm::vec3(0.15f, 0.15f, 0.15f));
        drawCubeWithMatrix(hook, modelLoc, normalMatrixLoc);

        // --- Tekst ---
        glDisable(GL_DEPTH_TEST);
        float textX = wWidth - 400.0f;
        float textY = 30.0f;
        textRenderer.renderText("ALEKSANDAR CVIJETIC", textX, textY, 2.0f, glm::vec3(0.0f), wWidth, wHeight);
        textRenderer.renderText("RA 140/2021", textX, 10.0f, 2.0f, glm::vec3(0.0f), wWidth, wHeight);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();

        // --- Ograničenje FPS ---
        auto frameEnd = high_resolution_clock::now();
        duration<float> elapsed = frameEnd - frameStart;
        if (elapsed.count() < frameTime)
            std::this_thread::sleep_for(duration<float>(frameTime - elapsed.count()));
    }

    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeEBO);
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteProgram(unifiedShader);

    glfwTerminate();
    return 0;
}

// ---------- shader helpers (isto kao pre) ----------
unsigned int compileShader(GLenum type, const char* source)
{
    std::ifstream file(source);
    std::stringstream ss;
    if (file.is_open())
    {
        ss << file.rdbuf();
        file.close();
        std::cout << "Uspesno procitao fajl: " << source << std::endl;
    }
    else
        std::cout << "Greska pri citanju fajla: " << source << std::endl;

    std::string temp = ss.str();
    const char* sourceCode = temp.c_str();

    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &sourceCode, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << ((type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT") << " shader greska: " << infoLog << std::endl;
    }
    return shader;
}

unsigned int createShader(const char* vsSource, const char* fsSource)
{
    unsigned int program = glCreateProgram();
    unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vsSource);
    unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fsSource);

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);
    glValidateProgram(program);

    glDetachShader(program, vertexShader);
    glDeleteShader(vertexShader);
    glDetachShader(program, fragmentShader);
    glDeleteShader(fragmentShader);

    return program;
}