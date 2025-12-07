#pragma once
#include <string>
#include <vector>
#include <iostream>

struct Recipe {
    std::string name;
    std::vector<std::string> ingredients;
    std::string instructions;
};

struct MatchResult {
    const Recipe* recipe;
    int matchedCount;
    int totalIngredients;
    double matchPercentage;
    std::vector<std::string> missingIngredients;
};