#include "GameEffects/Requirements/UnitInOwnerTerritory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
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

// Linux XP2 RVA 0x23975b0
void UnitInOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397720
// Linux XP2 RVA 0x23977a0
UnitInOwnerTerritory::~UnitInOwnerTerritory() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_PlotAnnexedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23975a0
const char* UnitInOwnerTerritory::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_OWNER_TERRITORY";
}

// Linux XP2 RVA 0x2397840
void UnitInOwnerTerritory::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
