#include "input/InputManager.hpp"
#include "input/InputKeycodes.hpp"
#include "core/Settings.hpp"
#include "core/Log.hpp"
#include <fstream>

void from_json(const json& json, InputData& data) {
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

void InputManager::parseUserInput() {
    std::ifstream input("assets/json/input.json");
    if (!input.is_open()) {
        Log::Error("Failed to open user input file");
        return;
    }

    json data = json::parse(input, nullptr, false);
    if (data.is_discarded() || !data.is_object()) {
        Log::Error("Invalid user input JSON Syntax");
        return;
    }

    try {
        for (const auto& item : data) {
            if (!item.is_object() || !item.contains("onKey")) continue;

            m_Allocator.push_back(sizeof(InputData), alignof(InputData), m_inputdataArenaID, InputData{
                .name = item.value("name", "unamed"),
                .key = item.value("onKey", -1), // -1 is GLFW_KEY_UNKNOWN
                .xaxisChange = item.value("xaxisChange", 0.0f),
                .yaxisChange = item.value("yaxisChange", 0.0f),
                .zaxisChange = item.value("zaxisChange", 0.0f),
            });
        }
        Log::Info("Successfully Parsed User Input");
        Log::Info("Guys, this JSON guy is here again");
        return;
    } catch (const json::exception& exception) {
        Log::Error(exception.what());
        return;
    }
}
ArenaID InputManager::init(GLFWwindow* window) {
    if (!window) {
        Log::Fatal("There isn't a window to update input on");
    }
    glfwSetKeyCallback(window, keyCallback);
    m_KeyStates.reset();

    // 50 different input configurations, realistically won't need more
    m_inputdataArenaID = m_Allocator.createArena(sizeof(InputData) * maxInputConfigNum, ArenaLifetime::Scene);
    return m_inputdataArenaID;
}

bool InputManager::isKeyPressed(int keycode) {
    if (keycode < 0 || keycode > GLFW_KEY_LAST) return false;
    return m_KeyStates.test(keycode);
}

void InputManager::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key < 0 || key > GLFW_KEY_LAST) return;

    if (action == GLFW_PRESS) {
        m_KeyStates.set(key, true);
    } else if (action == GLFW_RELEASE) {
        m_KeyStates.set(key, false);
    }
}
