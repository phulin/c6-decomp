#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CombatResultsDefenderIsDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_CombatResults.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatResultsDefenderIsDistrict>> autoregCombatResultsDefenderIsDistrict;
}
