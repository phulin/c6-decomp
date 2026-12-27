#include "GameEffects/Requirements/UnitDamageMinimum.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/UnitDamageMinimum.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23961b0
const char * UnitDamageMinimum::GetTypeName() { return "REQUIREMENT_UNIT_DAMAGE_MINIMUM"; }

// Linux XP2 RVA 0x23961c0
void UnitDamageMinimum::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23961d0
bool UnitDamageMinimum::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    const auto minimumAmount = args.GetNumericValue("MinimumAmount", ArgumentNumeric(0)).AsInt();
    auto state = RequirementState::NeverMet;
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (combatInterface) {
        const auto* unit = combatInterface->GetCombat()->DefendingUnit;
        if (unit) {
            const int damage = unit->GetDamage();
            if (minimumAmount <= damage) {
                state = RequirementState::AlwaysMet;
            }
            SetState(state);
            return true;
        } else {
            SetState(state);
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitDamageMinimum.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDamageMinimum>> autoregUnitDamageMinimum;
}
