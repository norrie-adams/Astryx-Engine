#pragma once
#include <nlohmann/json.hpp>
#include <GLFW/glfw3.h>
#include <string>

using json = nlohmann::json; 

struct InputData {
    std::string name;
    int key;
    float xaxisChange = 0.0f;
    float yaxisChange = 0.0f;
    float zaxisChange = 0.0f;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(InputData, xaxisChange, yaxisChange, zaxisChange)

class InputManager {
    public:
        void from_json(const json& json, InputData& data);
        InputData parseUserInput();
};
