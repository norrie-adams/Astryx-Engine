#include "AstryxTest.hpp"
#include "rendering/Camera.hpp"
#include <glm/glm.hpp>

class TestCamera {
    public:
        glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);;
        glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
};

class InputTest : public AstryxTest {
    public:
        TestCamera testCamera;
};