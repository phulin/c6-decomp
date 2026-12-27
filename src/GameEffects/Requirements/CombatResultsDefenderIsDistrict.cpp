#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Combat/Results.hpp"
#include "au/GameEffects/Requirements/CombatResultsDefenderIsDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377fd0
const char * CombatResultsDefenderIsDistrict::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_DEFENDER_IS_DISTRICT"; }

// Linux XP2 RVA 0x2377fe0
void CombatResultsDefenderIsDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377ff0
bool CombatResultsDefenderIsDistrict::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor argumentProcessor(parameters);
    RequirementState state = RequirementState::NeverMet;
    if (const auto* combatResults = GetSubject()->QueryInterface<ICombatResultsInterface>()) {
        const auto* results = combatResults->GetCombatResults();
        state = results->GetDistrict(GameCore::Combat::MEMBER_DEFENDER)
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
#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsDefenderIsDistrict>> autoregCombatResultsDefenderIsDistrict;
}
