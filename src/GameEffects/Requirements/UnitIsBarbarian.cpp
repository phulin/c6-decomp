#include "GameEffects/Requirements/UnitIsBarbarian.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameEffects/Requirements/UnitIsBarbarian.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397900
const char * UnitIsBarbarian::GetTypeName() { return "REQUIREMENT_UNIT_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2397910
void UnitIsBarbarian::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397920
bool UnitIsBarbarian::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    bool met = false;
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (view) {
        const auto* unit = view->GetUnit();
        met = unit && unit->IsBarbarian();
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitIsBarbarian.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitIsBarbarian>> autoregUnitIsBarbarian;
}
