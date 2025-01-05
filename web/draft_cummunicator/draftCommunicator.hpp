#pragma once

#include <iostream>

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

#include "../../enum/type_of_pick.h"

enum {

};

class DraftCommunicator {
public:

    static void Init(std::string jwt);
    static bool SendPick(const std::string& char_name, TypeOfPick type);
    static bool SendPing();

private:

    static std::string jwt;
};