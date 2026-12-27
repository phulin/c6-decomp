#include "GameCore/GameSummary/Object.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "au/GameCore/GameSummary/Object.cpp.h"

#include <deque>

using SummaryList = std::deque<GameCore::GameSummary::Object>;

// Linux XP2 RVA 0x2a25ac0
template std::deque<GameCore::GameSummary::Object>::deque(const SummaryList&);
