#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json; 

struct InputData {
    float xaxisChange = 0.0f;
    float yaxisChange = 0.0f;
    float zaxisChange = 0.0f;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(InputData, xaxisChange, yaxisChange, zaxisChange)

class InputManager {
    public:
        InputData parseUserInput();
};
