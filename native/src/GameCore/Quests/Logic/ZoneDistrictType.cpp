#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c9a540
void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c9a640
const char * ZoneDistrictType::GetTypeName() const {
    return "QUEST_ZONE_DISTRICT_TYPE";
}

} // namespace GameCore::Quests::Logic
