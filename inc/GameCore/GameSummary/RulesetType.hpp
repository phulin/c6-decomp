#pragma once

#include "Libraries.hpp"

#include "GameCore/GameSummary/InternedString.hpp"

namespace GameCore::GameSummary {

class RulesetType {
public:
    GameCore::GameSummary::InternedString Type;
    GameCore::GameSummary::InternedString Kind;
    GameCore::GameSummary::InternedString Name;
    GameCore::GameSummary::InternedString Icon;
};

} // namespace GameCore::GameSummary
