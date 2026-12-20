#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c960f0
void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2c96120
void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96350
const char * ClearBarbarianCamp::GetTypeName() const {
    return "QUEST_CLEAR_BARBARIAN_CAMP";
}

// Linux XP2 RVA 0x2c96360
void ClearBarbarianCamp::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96370
void ClearBarbarianCamp::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}

} // namespace GameCore::Quests::Logic
