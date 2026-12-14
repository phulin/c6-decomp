#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/GameSummary/DataPoint.hpp"
#include "GameCore/GameSummary/Object.hpp"
#include "GameCore/GameSummary/RulesetType.hpp"

#include <stdexcept>

using namespace GameCore::GameSummary;

static_assert(sizeof(InternedString) == 8 && sizeof(DataPoint) == 40);
static_assert(sizeof(Object) == 56 && sizeof(RulesetType) == 32);

int main() {
    for (const auto token : {InternedString(), InternedString(nullptr), InternedString("")}) {
        if (token.c_str() || !token.empty() || !token.matches(nullptr) || !token.matches("") ||
            token.matches("a"))
            throw std::runtime_error("empty string normalization");
    }

    char text[] = "Gold";
    const InternedString token(text);
    if (token.empty() || token.c_str() != text || !token.matches("Gold") || token.matches("gold") ||
        token.matches(nullptr) || token.matches("") || token.matches("Gol"))
        throw std::runtime_error("nonempty string comparison");
    text[0] = '\0';
    if (token.empty() || token.matches("") || token.matches(nullptr))
        throw std::runtime_error("emptiness depends on the stored pointer");
}
