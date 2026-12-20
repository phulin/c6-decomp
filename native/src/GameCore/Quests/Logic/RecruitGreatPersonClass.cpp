#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96f90
void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97060
const char * RecruitGreatPersonClass::GetTypeName() const {
    return "QUEST_RECRUIT_GREAT_PERSON_CLASS";
}

} // namespace GameCore::Quests::Logic
