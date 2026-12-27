#include "GameCore/Quests/Logic/TrainUnitType.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "au/GameCore/Quests/Logic/TrainUnitTypeSelection.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c98350
void TrainUnitType::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes, GameCore::PlayerTypes eActor) {
    int selected = -1;
    Utilities::WeightedVector<UnitTypes, 1> candidates;
    FindValidUnits(eActor, candidates);
    if (candidates.size() > 0) {
        auto roll = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        selected = int(candidates.RemoveAtRandom(&roll, "Choosing random unit type for Train Unit quest"));
    }
    kQuestData.m_iPrimaryParameter = selected;
}

} // namespace GameCore::Quests::Logic
