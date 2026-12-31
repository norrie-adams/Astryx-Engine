#pragma once
#include <GLFW/glfw3.h>
#include <bitset>
#include <unordered_map>
#include <string>

class InputKeycodes {
    public:
        static const std::unordered_map<std::string, int> glfwKeyMaps;
};
