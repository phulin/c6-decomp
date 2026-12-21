#include "GameEffects/Requirements/GameHasCivilizationOrLeaderTrait.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5550
const char * GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5560
void GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5610
GameHasCivilizationOrLeaderTrait::~GameHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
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
