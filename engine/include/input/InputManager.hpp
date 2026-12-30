#pragma once
#include <nlohmann/json.hpp>
#include <GLFW/glfw3.h>
#include <string>
#include <bitset>
#include "memory/ArenaAllocator.hpp"

using json = nlohmann::json; 

struct InputData {
    std::string name;
    int key;
    float xaxisChange = 0.0f;
    float yaxisChange = 0.0f;
    float zaxisChange = 0.0f;
};

void from_json(const json& json, InputData& data);

class InputManager {
    public:
        InputManager(ArenaAllocator& allocator) : m_Allocator(allocator) {};
        InputData parseUserInput();
        bool init(GLFWwindow *window);
        static bool isKeyPressed(int keycode);
        static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

    private:
        inline static std::bitset<GLFW_KEY_LAST + 1> m_KeyStates;
        InputData* inputConfigurations = nullptr; 
        ArenaID m_inputdataArenaID; 
        ArenaAllocator& m_Allocator;
};
