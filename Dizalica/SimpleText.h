#ifndef SIMPLE_TEXT_H
#define SIMPLE_TEXT_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <cstring>

class SimpleText {
private:
    unsigned int VAO, VBO;
    unsigned int shaderProgram;

    // Jednostavan 8x8 bitmap font za osnovne karaktere
    static const int CHAR_WIDTH = 8;
    static const int CHAR_HEIGHT = 8;

    // Bitmap reprezentacija karaktere (8x8 piksela, svaki bit je jedan piksel)
    unsigned char fontData[128][8];

    void initFontData() {
        // Inicijalizujemo sve na 0
        memset(fontData, 0, sizeof(fontData));

        // Definišemo potrebne karaktere
        // Space
        memset(fontData[' '], 0, 8);

        // Slova A-Z
        unsigned char A[] = { 0x18, 0x24, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00 };
        memcpy(fontData['A'], A, 8);

        unsigned char B[] = { 0x7C, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x7C, 0x00 };
        memcpy(fontData['B'], B, 8);

        unsigned char C[] = { 0x3C, 0x42, 0x40, 0x40, 0x40, 0x42, 0x3C, 0x00 };
        memcpy(fontData['C'], C, 8);

        unsigned char D[] = { 0x78, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00 };
        memcpy(fontData['D'], D, 8);

        unsigned char E[] = { 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x7E, 0x00 };
        memcpy(fontData['E'], E, 8);

        unsigned char F[] = { 0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x40, 0x00 };
        memcpy(fontData['F'], F, 8);

        unsigned char G[] = { 0x3C, 0x42, 0x40, 0x4E, 0x42, 0x42, 0x3C, 0x00 };
        memcpy(fontData['G'], G, 8);

        unsigned char H[] = { 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00 };
        memcpy(fontData['H'], H, 8);

        unsigned char I[] = { 0x3E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x3E, 0x00 };
        memcpy(fontData['I'], I, 8);

        unsigned char J[] = { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x44, 0x38, 0x00 };
        memcpy(fontData['J'], J, 8);

        unsigned char K[] = { 0x42, 0x44, 0x48, 0x70, 0x48, 0x44, 0x42, 0x00 };
        memcpy(fontData['K'], K, 8);

        unsigned char L[] = { 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00 };
        memcpy(fontData['L'], L, 8);

        unsigned char M[] = { 0x42, 0x66, 0x5A, 0x42, 0x42, 0x42, 0x42, 0x00 };
        memcpy(fontData['M'], M, 8);

        unsigned char N[] = { 0x42, 0x62, 0x52, 0x4A, 0x46, 0x42, 0x42, 0x00 };
        memcpy(fontData['N'], N, 8);

        unsigned char O[] = { 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00 };
        memcpy(fontData['O'], O, 8);

        unsigned char P[] = { 0x7C, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x00 };
        memcpy(fontData['P'], P, 8);

        unsigned char Q[] = { 0x3C, 0x42, 0x42, 0x42, 0x4A, 0x44, 0x3A, 0x00 };
        memcpy(fontData['Q'], Q, 8);

        unsigned char R[] = { 0x7C, 0x42, 0x42, 0x7C, 0x48, 0x44, 0x42, 0x00 };
        memcpy(fontData['R'], R, 8);

        unsigned char S[] = { 0x3C, 0x42, 0x40, 0x3C, 0x02, 0x42, 0x3C, 0x00 };
        memcpy(fontData['S'], S, 8);

        unsigned char T[] = { 0x7F, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x00 };
        memcpy(fontData['T'], T, 8);

        unsigned char U[] = { 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00 };
        memcpy(fontData['U'], U, 8);

        unsigned char V[] = { 0x42, 0x42, 0x42, 0x42, 0x24, 0x18, 0x18, 0x00 };
        memcpy(fontData['V'], V, 8);

        unsigned char W[] = { 0x42, 0x42, 0x42, 0x42, 0x5A, 0x66, 0x42, 0x00 };
        memcpy(fontData['W'], W, 8);

        unsigned char X[] = { 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x42, 0x00 };
        memcpy(fontData['X'], X, 8);

        unsigned char Y[] = { 0x41, 0x22, 0x14, 0x08, 0x08, 0x08, 0x08, 0x00 };
        memcpy(fontData['Y'], Y, 8);

        unsigned char Z[] = { 0x7E, 0x04, 0x08, 0x10, 0x20, 0x40, 0x7E, 0x00 };
        memcpy(fontData['Z'], Z, 8);

        // Brojevi 0-9
        unsigned char digit0[] = { 0x3C, 0x46, 0x4A, 0x52, 0x62, 0x62, 0x3C, 0x00 };
        memcpy(fontData['0'], digit0, 8);

        unsigned char digit1[] = { 0x18, 0x28, 0x08, 0x08, 0x08, 0x08, 0x3E, 0x00 };
        memcpy(fontData['1'], digit1, 8);

        unsigned char digit2[] = { 0x3C, 0x42, 0x02, 0x0C, 0x30, 0x40, 0x7E, 0x00 };
        memcpy(fontData['2'], digit2, 8);

        unsigned char digit3[] = { 0x3C, 0x42, 0x02, 0x1C, 0x02, 0x42, 0x3C, 0x00 };
        memcpy(fontData['3'], digit3, 8);

        unsigned char digit4[] = { 0x08, 0x18, 0x28, 0x48, 0x7E, 0x08, 0x08, 0x00 };
        memcpy(fontData['4'], digit4, 8);

        unsigned char digit5[] = { 0x7E, 0x40, 0x7C, 0x02, 0x02, 0x42, 0x3C, 0x00 };
        memcpy(fontData['5'], digit5, 8);

        unsigned char digit6[] = { 0x3C, 0x40, 0x40, 0x7C, 0x42, 0x42, 0x3C, 0x00 };
        memcpy(fontData['6'], digit6, 8);

        unsigned char digit7[] = { 0x7E, 0x02, 0x04, 0x08, 0x10, 0x20, 0x20, 0x00 };
        memcpy(fontData['7'], digit7, 8);

        unsigned char digit8[] = { 0x3C, 0x42, 0x42, 0x3C, 0x42, 0x42, 0x3C, 0x00 };
        memcpy(fontData['8'], digit8, 8);

        unsigned char digit9[] = { 0x3C, 0x42, 0x42, 0x3E, 0x02, 0x02, 0x3C, 0x00 };
        memcpy(fontData['9'], digit9, 8);

        // Slash /
        unsigned char slash[] = { 0x00, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x00 };
        memcpy(fontData['/'], slash, 8);
    }

    unsigned int compileShader(GLenum type, const std::string& source) {
        unsigned int shader = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;
        }
        return shader;
    }

public:
    SimpleText() {
        // Inicijalizuj font podatke
        initFontData();

        // Kreiranje shadera direktno u kodu
        std::string vertexShaderSource = R"(
            #version 330 core
            layout (location = 0) in vec2 aPos;
            uniform mat4 projection;
            void main() {
                gl_Position = projection * vec4(aPos, 0.0, 1.0);
            }
        )";

        std::string fragmentShaderSource = R"(
            #version 330 core
            out vec4 FragColor;
            uniform vec3 textColor;
            void main() {
                FragColor = vec4(textColor, 1.0);
            }
        )";

        unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
        unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
    }

    ~SimpleText() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteProgram(shaderProgram);
    }

    void renderText(const std::string& text, float x, float y, float scale, glm::vec3 color, int screenWidth, int screenHeight) {
        glUseProgram(shaderProgram);

        glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight, -1.0f, 1.0f);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3f(glGetUniformLocation(shaderProgram, "textColor"), color.x, color.y, color.z);

        glBindVertexArray(VAO);

        float currentX = x;
        for (char c : text) {
            if (c >= 0 && c < 128) {
                renderCharacter(c, currentX, y, scale);
                currentX += CHAR_WIDTH * scale + 2 * scale; // spacing
            }
        }

        glBindVertexArray(0);
        glUseProgram(0);
    }

private:
    void renderCharacter(char c, float x, float y, float scale) {
        std::vector<float> vertices;

        for (int row = 0; row < CHAR_HEIGHT; row++) {
            unsigned char rowData = fontData[c][row];
            for (int col = 0; col < CHAR_WIDTH; col++) {
                if (rowData & (0x80 >> col)) { // Check if bit is set
                    float px = x + col * scale;
                    float py = y + (CHAR_HEIGHT - 1 - row) * scale;

                    // Create a small quad for each pixel
                    vertices.insert(vertices.end(), {
                        px, py,
                        px + scale, py,
                        px, py + scale,
                        px + scale, py,
                        px + scale, py + scale,
                        px, py + scale
                        });
                }
            }
        }

        if (!vertices.empty()) {
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

            glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 2);
        }
    }
};

#endif