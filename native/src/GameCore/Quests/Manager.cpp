#include "GameCore/Quests/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a7710
void Manager::DoTurn() {
    CleanupFinishedQuests();
}

} // namespace GameCore::Quests
