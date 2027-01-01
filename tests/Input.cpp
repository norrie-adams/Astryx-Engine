#include "Input.hpp"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <glm/gtc/matrix_transform.hpp>

TEST_F(InputTest, ParseJSONAndPopulateStructCorrectly) {
    json j = {
        {"onKey", "w"},
        {"xaxisChange", 1.5f},
        {"yaxisChange", -2.0f},
        {"zaxisChange", 0.25f}
    };

    InputData data{};
    from_json(j, data);

    EXPECT_EQ(data.key, GLFW_KEY_W);
    EXPECT_FLOAT_EQ(data.xaxisChange, 1.5f);
    EXPECT_FLOAT_EQ(data.yaxisChange, -2.0f);
    EXPECT_FLOAT_EQ(data.zaxisChange, 0.25f);
}

TEST_F(InputTest, DefaultsAxisChangesToZeroWhenMissing) {
    json j = {
        {"onKey", "SPACE"}
    };

    InputData data{};
    from_json(j, data);

    EXPECT_EQ(data.key, GLFW_KEY_SPACE);
    EXPECT_FLOAT_EQ(data.xaxisChange, 0.0f);
    EXPECT_FLOAT_EQ(data.yaxisChange, 0.0f);
    EXPECT_FLOAT_EQ(data.zaxisChange, 0.0f);
}

TEST_F(InputTest, UpdateCameraPosition) {
    json j = {
        {"onKey", "w"},
        {"xaxisChange", 1.5f},
        {"yaxisChange", -2.0f},
        {"zaxisChange", 0.25f}
    };

    InputData data{};
    from_json(j, data);

    ASSERT_EQ(data.key, GLFW_KEY_W);
    ASSERT_FLOAT_EQ(data.xaxisChange, 1.5f);
    ASSERT_FLOAT_EQ(data.yaxisChange, -2.0f);
    ASSERT_FLOAT_EQ(data.zaxisChange, 0.25f);

    glm::vec3 right = glm::normalize(glm::cross(testCamera.front, testCamera.worldUp));
    testCamera.position += right * (data.xaxisChange * 5.0f);
    testCamera.position += testCamera.worldUp * (data.yaxisChange * 5.0f);
    testCamera.position += testCamera.front * (data.zaxisChange * 5.0f);

    EXPECT_FLOAT_EQ(testCamera.position.x, 7.5f);
    EXPECT_FLOAT_EQ(testCamera.position.y, -10.0f);
    EXPECT_FLOAT_EQ(testCamera.position.z, -1.25f);

}