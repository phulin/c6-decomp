#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasHighestRankInAnyVictory.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include <climits>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bdd30
const char* PlayerHasHighestRankInAnyVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY";
}

// Linux XP2 RVA 0x23bdd40
void PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bdd50
bool PlayerHasHighestRankInAnyVictory::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x23bde00
// Linux XP2 RVA 0x23bde60
PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bde80
RequirementState PlayerHasHighestRankInAnyVictory::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& object = GetSubject();
        const auto* subject = object->QueryInterface<IPlayerInterface>();
        if (!subject) subject = object->QueryInterface<IPlayerInterface>();
        if (subject) {
            const auto id = subject->GetPlayerId();
            const auto* game = context->GetGame();
            if (game) {
                const auto& majors = game->GetPlayerManager().GetAliveMajors();
                for (const auto* victory : GameCore::Definitions::GetVictoryDefinitions()) {
                    const auto* player = game->GetPlayerManager().GetValidPlayer(id);
                    int current = 0, total = INT_MAX;
                    game->GetVictoryManager().GetVictoryProgress(player->GetTeam(), static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex()),
                                               current, total);
                    const float progress = static_cast<float>(current) / static_cast<float>(total);
                    bool bBest = true;
                    for (const auto* rival : majors) {
                        int other = 0, target = INT_MAX;
                        if (rival->GetTeam() != player->GetTeam()) {
                            game->GetVictoryManager().GetVictoryProgress(rival->GetTeam(),
                                static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex()), other, target);
                            if (static_cast<float>(other) / static_cast<float>(target) >= progress) {
                                bBest = false;
                                break;
                            }
                        }
                    }
                    if (bBest) return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>> autoregPlayerHasHighestRankInAnyVictory;

} // namespace
