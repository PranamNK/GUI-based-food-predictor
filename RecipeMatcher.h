#pragma once
#include "Recipe.h"
#include "RecipeDatabase.h"
#include <unordered_set>
#include <algorithm>
#include <cmath>

class RecipeMatcher {
public:
    static std::vector<MatchResult> findMatches(
        const RecipeDatabase& db, 
        const std::vector<std::string>& userIngredients
    ) {
        std::vector<MatchResult> results;
        std::unordered_set<std::string> pantrySet;
        
        // Normalize user input
        for (const auto& ing : userIngredients) {
            std::string clean = ing;
            clean.erase(0, clean.find_first_not_of(" \t\r\n"));
            clean.erase(clean.find_last_not_of(" \t\r\n") + 1);
            std::transform(clean.begin(), clean.end(), clean.begin(), ::tolower);
            pantrySet.insert(clean);
        }

        for (const auto& recipe : db.getAllRecipes()) {
            int matches = 0;
            std::vector<std::string> missing;

            for (const auto& ing : recipe.ingredients) {
                if (pantrySet.find(ing) != pantrySet.end()) {
                    matches++;
                } else {
                    missing.push_back(ing);
                }
            }

            if (matches > 0) {
                double pct = (double)matches / recipe.ingredients.size();
                results.push_back({&recipe, matches, (int)recipe.ingredients.size(), pct, missing});
            }
        }

        // Sort by Percentage DESC, then Count DESC
        std::sort(results.begin(), results.end(), [](const MatchResult& a, const MatchResult& b) {
            if (std::abs(a.matchPercentage - b.matchPercentage) > 0.001) {
                return a.matchPercentage > b.matchPercentage;
            }
            return a.matchedCount > b.matchedCount;
        });

        return results;
    }
};