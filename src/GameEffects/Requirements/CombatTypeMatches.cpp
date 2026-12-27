#include "GameEffects/Requirements/CombatTypeMatches.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
#include "GameEffects/IProposedCombatInterface.hpp"
#include "au/GameEffects/Requirements/CombatTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378070
const char * CombatTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x2378080
void CombatTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378090
bool CombatTypeMatches::OnInitialize(const RequirementParameters & parameters) {
    const ArgumentProcessor arguments(parameters);
    const auto combatType = static_cast<GameCore::CombatTypes>(
        GameCore::Utilities::MakeHash(arguments.GetStringValue("CombatType", "").c_str()));
    RequirementState state = RequirementState::NeverMet;
    if (const auto * subject = GetSubject()->QueryInterface<IProposedCombatInterface>()) {
        state = subject->GetCombat()->CombatType == combatType
            ? RequirementState::AlwaysMet
            : RequirementState::NeverMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatTypeMatches>> autoregCombatTypeMatches;
}
