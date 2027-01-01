#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GameHasCivilizationOrLeaderTrait.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5550
const char * GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5560
void GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5570
void GameHasCivilizationOrLeaderTrait::PushTextArguments(LocalizedString&) const {}

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    // XP2 stores the temporary's buffer and destroys the string immediately.
    // The pointer is dangling when Test later hashes it.
    m_szTrait = args.GetStringValue("TraitType", "").c_str();
    return true;
}

// Linux XP2 RVA 0x23b5610
GameHasCivilizationOrLeaderTrait::~GameHasCivilizationOrLeaderTrait() {}

// Linux XP2 RVA 0x23b5630
GameEffects::RequirementState GameHasCivilizationOrLeaderTrait::Test() {
    const auto * gameInterface = GetSubject()->QueryInterface<GameEffects::IGameInterface>();
    if (gameInterface && gameInterface->GetGame()) {
        for (const auto * player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (player) {
                const auto civilizationId = player->GetConfiguration().GetCivilizationTypeID();
                const auto& civilizations = GameCore::Definitions::GetCivilizationDefinitions();
                const auto * civilization = civilizations.Find(
                    static_cast<unsigned>(civilizationId));
                const auto leaderId = player->GetConfiguration().GetLeaderTypeID();
                const auto& leaders = GameCore::Definitions::GetLeaderDefinitions();
                const auto * leader = leaders.Find(
                    static_cast<unsigned>(leaderId));
                const auto traitHash = GameCore::Utilities::MakeHash(m_szTrait);
                const auto& traits = GameCore::Definitions::GetTraitDefinitions();
                const auto * trait = traits.Find(traitHash);
                if (trait) {
                    if (civilization && civilization->GetTraitCollection().Contains(trait))
                        return GameEffects::RequirementState::Met;
                    if (leader && leader->GetTraitCollection().Contains(trait))
                        return GameEffects::RequirementState::Met;
                }
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>> autoregGameHasCivilizationOrLeaderTrait;

} // namespace
