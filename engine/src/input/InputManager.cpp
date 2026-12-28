#include "input/InputManager.hpp"
#include "core/Log.hpp"
#include <fstream>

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