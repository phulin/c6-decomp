#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "au/GameCore/GameSummary/Object.cpp.h"

#include <deque>

using SummaryList = std::deque<GameCore::GameSummary::Object>;

// Linux XP2 RVA 0x2a25ac0
template std::deque<GameCore::GameSummary::Object>::deque(const SummaryList&);
