#include "GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380270
const char * PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380320
PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    // GetStringValue returns a temporary. Borrow the same value from the retained definition.
    m_szTrait = "";
    for (const auto& argument : parameters.Definition->GetArguments()) {
        if (argument.Name == "TraitType") {
            m_szTrait = argument.Value.c_str();
            break;
        }
    }
    return true;
}

} // namespace GameEffects::Requirements
