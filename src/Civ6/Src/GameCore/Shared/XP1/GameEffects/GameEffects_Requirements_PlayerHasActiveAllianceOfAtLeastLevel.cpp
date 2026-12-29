#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasActiveAllianceOfAtLeastLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "au/GameEffects/Requirements/PlayerHasActiveAllianceOfAtLeastLevel.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bbca0
bool PlayerHasActiveAllianceOfAtLeastLevel::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Level = arguments.GetNumericValue("Level", FixedPointT<8>(0)).AsInt();

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnAllianceEndedHandle = signals.OnAllianceEnded.Subscribe(
        // Linux XP2 RVA 0x2413750
        [this](const GameCore::Player::Instance * player,
               const GameCore::Player::Instance * otherPlayer,
               GameCore::AllianceTypes) {
            OnAllianceUpdated(player->GetID(), otherPlayer->GetID());
        });
    m_OnAllianceDeclaredHandle = signals.OnAllianceDeclared.Subscribe(
        // Linux XP2 RVA 0x2413850
        [this](const GameCore::Player::Instance * player,
               const GameCore::Player::Instance * otherPlayer,
               GameCore::AllianceTypes) {
            OnAllianceUpdated(player->GetID(), otherPlayer->GetID());
        });
    m_OnAllianceLeveledHandle = signals.OnAllianceLeveled.Subscribe(
        // Linux XP2 RVA 0x2413950
        [this](GameCore::Player::Instance & player,
               GameCore::Player::Instance & otherPlayer,
               int) {
            OnAllianceUpdated(player.GetID(), otherPlayer.GetID());
        });
    return true;
}

// Linux XP2 RVA 0x23bbc80
const char * PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ACTIVE_ALLIANCE_OF_AT_LEAST_LEVEL"; }

// Linux XP2 RVA 0x23bbc90
void PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bbbb0
// Linux XP2 RVA 0x23bbc60
PlayerHasActiveAllianceOfAtLeastLevel::~PlayerHasActiveAllianceOfAtLeastLevel() {
    m_OnAllianceEndedHandle.Unsubscribe();
    m_OnAllianceDeclaredHandle.Unsubscribe();
    m_OnAllianceLeveledHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bbef0
RequirementState PlayerHasActiveAllianceOfAtLeastLevel::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (subject->GetDiplomacy().GetAllianceLevelWithPlayer(id) >= m_Level) {
            if (subject->GetDiplomacy().HasAllied(id)) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bbfb0
void PlayerHasActiveAllianceOfAtLeastLevel::OnAllianceUpdated(
    GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) {
    const auto * player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto playerId = player->GetID();
    if (playerId != ePlayer1 && playerId != ePlayer2) return;
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>> autoregPlayerHasActiveAllianceOfAtLeastLevel;
}
