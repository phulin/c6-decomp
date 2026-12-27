#include "GameEffects/Requirements/UnitDomainMatches.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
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
#include "au/GameEffects/Requirements/UnitDomainMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23968c0
const char * UnitDomainMatches::GetTypeName() { return "REQUIREMENT_UNIT_DOMAIN_MATCHES"; }

// Linux XP2 RVA 0x23968d0
void UnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23968e0
bool UnitDomainMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    auto strUnitDomain = args.GetStringValue("UnitDomain", "");
    auto state = GameEffects::RequirementState::NeverMet;
    auto * unitInterface =
        GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface) {
        const auto * unit = unitInterface->GetUnit();
        if (unit) {
            const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
            const auto * definition = unitDefinitions.At(static_cast<uint32_t>(unit->GetType()));
            if (definition) {
                const auto * szDomain = definition->GetDomain();
                if (szDomain) {
                    state = strUnitDomain == szDomain
                        ? GameEffects::RequirementState::AlwaysMet
                        : GameEffects::RequirementState::NeverMet;
                }
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDomainMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDomainMatches>> autoregUnitDomainMatches;
}
