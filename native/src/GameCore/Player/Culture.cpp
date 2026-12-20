#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/String.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2a71590
Culture::~Culture() = default;

} // namespace GameCore::Player
