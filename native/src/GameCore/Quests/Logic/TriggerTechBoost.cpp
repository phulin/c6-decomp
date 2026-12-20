#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99d00
void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c99da0
const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}

} // namespace GameCore::Quests::Logic
