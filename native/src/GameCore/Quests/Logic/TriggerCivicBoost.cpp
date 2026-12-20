#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c993a0
void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c99440
const char * TriggerCivicBoost::GetTypeName() const {
    return "QUEST_TRIGGER_CIVIC_BOOST";
}

} // namespace GameCore::Quests::Logic
