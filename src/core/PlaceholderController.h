#pragma once
#include "IController.h"
#include <iostream>
#include <string>

class PlaceholderController : public IController {
    std::string name;
public:
    explicit PlaceholderController(const std::string& name) : name(name) {}
    void run() override {
        std::cout << "\n" << name << " module is not ready yet.\n";
    }
};
