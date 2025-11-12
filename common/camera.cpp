#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

using namespace glm;

Camera::Camera(GLFWwindow* window) : window(window)
{
    position = glm::vec3(0, 0, 5);
    horizontalAngle = 0.0f;
    verticalAngle = 0.0f;
    FoV = 45.0f;
    speed = 3.0f;
    mouseSpeed = 0.001f;
    fovSpeed = 2.0f;
}

void Camera::update()
{
    static double lastTime = glfwGetTime();
    double currentTime = glfwGetTime();
    float deltaTime = float(currentTime - lastTime);

    double xPos, yPos;
    glfwGetCursorPos(window, &xPos, &yPos);
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    glfwSetCursorPos(window, width / 2, height / 2);

    // Ενημέρωση γωνιών κάμερας με βάση το ποντίκι
    horizontalAngle += mouseSpeed * float(xPos - width / 2);
    verticalAngle   -= mouseSpeed * float(yPos - height / 2);

    // Περιορισμός της κάθετης γωνίας (να μην "αναποδογυρίζει" η κάμερα)
    if (verticalAngle > glm::radians(89.0f)) verticalAngle = glm::radians(89.0f);
    if (verticalAngle < glm::radians(-89.0f)) verticalAngle = glm::radians(-89.0f);

    // Κατεύθυνση της κάμερας
    vec3 direction(
        cos(verticalAngle) * sin(horizontalAngle),
        sin(verticalAngle),
        -cos(verticalAngle) * cos(horizontalAngle)
    );

    // Δεξιά και πάνω διανύσματα
    vec3 right = cross(direction, vec3(0.0f, 1.0f, 0.0f));
    vec3 up = cross(right, direction);

    // Tilt κάμερας 
    static float rollAngle = 0.0f;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        rollAngle -= 1.5f * deltaTime; // tilt left
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        rollAngle += 1.5f * deltaTime; // tilt right

    // Υπολογισμός up vector με βάση rollAngle
    mat4 rollRotation = rotate(mat4(1.0f), rollAngle, direction);
    up = vec3(rollRotation * vec4(up, 0.0f));

    // --- Κίνηση κάμερας ---
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        position += speed * deltaTime * direction;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        position -= speed * deltaTime * direction;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        position += speed * deltaTime * right;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        position -= speed * deltaTime * right;

    // Κίνηση πάνω/κάτω στον άξονα της κάμερας (space / ctrl)
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        position += speed * deltaTime * up;
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        position -= speed * deltaTime * up;

    // Zoom in/out
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        FoV -= fovSpeed * deltaTime * 20.0f;
        if (FoV < 20.0f) FoV = 20.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        FoV += fovSpeed * deltaTime * 20.0f;
        if (FoV > 80.0f) FoV = 80.0f;
    }

    // Τελική ενημέρωση view matrix
    viewMatrix = lookAt(position, position + direction, up);
    projectionMatrix = perspective(radians(FoV), 4.0f / 3.0f, 0.1f, 100.0f);
    lastTime = currentTime;
}
