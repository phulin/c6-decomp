#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c984a0
void TrainUnitType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c986e0
const char * TrainUnitType::GetTypeName() const {
    return "QUEST_TRAIN_UNIT_TYPE";
}

} // namespace GameCore::Quests::Logic
