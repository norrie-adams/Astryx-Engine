#include "AstryxTest.hpp"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <string>
#include "core/Log.hpp"

class LogTest : public AstryxTest {
    public:
        std::string infoMessage = "This message will show when testing logging with the INFO tag";
        std::string warnMessage = "This message will show when testing logging with the WARN tag";
        std::string errorMessage = "This message will show when testing logging with the ERROR tag";
        std::string fatalMessage = "This message will show when testing logging with the FATAL tag";

};