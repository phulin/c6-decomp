#include "GameEffects/Requirements/CombatVersusTypeMatches.hpp"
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
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CombatVersusTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b4c70
const char * CombatVersusTypeMatches::GetTypeName() {
    return "REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23b4c80
void CombatVersusTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4c90
bool CombatVersusTypeMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    auto eCombatVsType = static_cast<GameCore::CombatVersusTypes>(
        GameCore::Utilities::MakeHash(args.GetStringValue("CombatVersusType", "").c_str()));
    RequirementState state = RequirementState::NeverMet;
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (combatInterface) {
        const auto* combat = combatInterface->GetCombat();
        if (combat->GetVersusType() == eCombatVsType) {
            state = RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CombatVersusTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CombatVersusTypeMatches>> autoregCombatVersusTypeMatches;
}
