#include "GameEffects/Requirements/UnitInFormation.hpp"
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
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397390
void UnitInFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397460
// Linux XP2 RVA 0x23974c0
UnitInFormation::~UnitInFormation() {
    m_OnUnitFormationChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397380
const char* UnitInFormation::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_FORMATION";
}

// Linux XP2 RVA 0x2397530
void UnitInFormation::OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
