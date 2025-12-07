#pragma once
#include "Recipe.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <vector>

class RecipeDatabase {
private:
    std::vector<Recipe> recipes;

    std::string normalize(const std::string& str) {
        std::string out = str;
        out.erase(0, out.find_first_not_of(" \t\r\n"));
        out.erase(out.find_last_not_of(" \t\r\n") + 1);
        std::transform(out.begin(), out.end(), out.begin(), ::tolower);
        return out;
    }

public:
    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            std::stringstream ss(line);
            std::string segment;
            std::vector<std::string> segments;

            while (std::getline(ss, segment, '|')) {
                segments.push_back(segment);
            }

            if (segments.size() < 3) continue;

            Recipe r;
            r.name = segments[0];
            r.instructions = segments[2];

            std::stringstream ssIng(segments[1]);
            std::string ing;
            while (std::getline(ssIng, ing, ',')) {
                r.ingredients.push_back(normalize(ing));
            }
            recipes.push_back(r);
        }
        return true;
    }

    const std::vector<Recipe>& getAllRecipes() const { return recipes; }
};