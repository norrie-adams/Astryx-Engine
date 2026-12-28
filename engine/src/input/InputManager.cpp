#include "input/InputManager.hpp"
#include "input/InputKeycodes.hpp"
#include "core/Log.hpp"
#include <fstream>

void InputManager::from_json(const json& json, InputData& data) {
    data.xaxisChange = json.value("xaxisChange", 0.0f);
    data.yaxisChange = json.value("yaxisChange", 0.0f);
    data.zaxisChange = json.value("zaxisChange", 0.0f);

    if (json.contains("onKey") && json["onKey"].is_string()) {
        std::string stringKey = json["onKey"].get<std::string>();
        if (auto it = InputKeycodes::glfwKeyMaps.find(stringKey); it != InputKeycodes::glfwKeyMaps.end()) {
            data.key = it->second;
        }
    }
}

InputData InputManager::parseUserInput() {
    std::ifstream input("assets/json/input.json");
    if (!input.is_open()) {
        Log::Error("Failed to open user input file");
        return InputData{};
    }

    json data = json::parse(input, nullptr, false);
    if (data.is_discarded() || !data.is_object()) {
        Log::Error("Invalid user input JSON Syntax");
        return InputData{}; 
    }

    try {
        Log::Info("Successfully Parsed User Input");
        Log::Info("Guys, this JSON guy is here again");
        return data.get<InputData>();
    } catch (const json::exception&) {
        return InputData{}; 
    }
}