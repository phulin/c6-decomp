#include "GameEffects/Requirements/UnitDomainMatches.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23968c0
const char * UnitDomainMatches::GetTypeName() { return "REQUIREMENT_UNIT_DOMAIN_MATCHES"; }

// Linux XP2 RVA 0x23968d0
void UnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23968e0
bool UnitDomainMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    const auto domain = arguments.GetStringValue("UnitDomain", "");
    const auto * view = GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    const auto * unit = view ? view->GetUnit() : nullptr;
    const auto * definition = unit
        ? GameCore::Definitions::GetUnitDefinitions().At(
              static_cast<uint32_t>(unit->GetType()))
        : nullptr;
    const auto * actualDomain = definition ? definition->GetDomain() : nullptr;
    SetState(actualDomain && domain == actualDomain
        ? GameEffects::RequirementState::AlwaysMet
        : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
