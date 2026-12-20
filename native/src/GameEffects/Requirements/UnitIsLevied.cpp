#include "GameEffects/Requirements/UnitIsLevied.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f4380
void UnitIsLevied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f4450
// Linux XP2 RVA 0x23f44b0
UnitIsLevied::~UnitIsLevied() {
    m_OnUnitLeviedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f4370
const char* UnitIsLevied::GetTypeName() {
    return "REQUIREMENT_UNIT_IS_LEVIED";
}

// Linux XP2 RVA 0x23f4510
void UnitIsLevied::OnUnitChanged(GameCore::Unit::Instance *) {
    Invalidate();
}

} // namespace GameEffects::Requirements
