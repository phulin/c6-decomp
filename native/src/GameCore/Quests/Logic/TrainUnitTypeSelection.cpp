#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/FastDelegate2.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x203b980
template<class MethodType, class ObjectType, class A, class B, class R>
FastDelegate2<A, B, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B)) {
    return FastDelegate2<A, B, R>(object, method);
}

} // namespace fastdelegate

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
