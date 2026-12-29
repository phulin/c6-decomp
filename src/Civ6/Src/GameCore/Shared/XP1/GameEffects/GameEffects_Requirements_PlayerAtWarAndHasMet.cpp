#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAtWarAndHasMet.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Requirements/PlayerAtWarAndHaveMet.cpp.h"

namespace GameEffects::Requirements {

const int PlayerAtWarAndHaveMet::HAS_MET_AND_BEEN_TO_WAR =
    GameCore::Utilities::MakeHash("HAS_MET_AND_BEEN_TO_WAR");

// Linux XP2 RVA 0x23b7390
const char * PlayerAtWarAndHaveMet::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_AND_HAS_MET"; }

// Linux XP2 RVA 0x23b73a0
void PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b73b0
bool PlayerAtWarAndHaveMet::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    m_modifierId = HAS_MET_AND_BEEN_TO_WAR;

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x24118b0
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b,
               GameCore::WarTypes warType,
               bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2411990
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    m_OnPlayersMetHandle = signals.OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2411a70
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b) {
            OnPlayerMet(a, b);
        });
    return true;
}

// Linux XP2 RVA 0x23b7590
// Linux XP2 RVA 0x23b7640
PlayerAtWarAndHaveMet::~PlayerAtWarAndHaveMet() {
    m_OnPlayersMetHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnWarDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b7820
void PlayerAtWarAndHaveMet::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b7870
void PlayerAtWarAndHaveMet::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b7660
RequirementState PlayerAtWarAndHaveMet::Test() {
    const auto* const playerOpponent = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const GameCore::PlayerTypes opponentId = playerOpponent->GetID();
    auto* playerOwner = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto& ownerBlackboard = playerOwner->EditDiplomacy().EditBlackboard();
    if (ownerBlackboard.Get<bool>(m_modifierId, HAS_MET_AND_BEEN_TO_WAR, static_cast<int>(opponentId)))
        return RequirementState::AlwaysMet;
    const auto& gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    if (gameDiplomacy.HasMet(playerOwner->GetID(), opponentId)) {
        for (const auto& majorCivId : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (gameDiplomacy.IsAtWar(opponentId, majorCivId)) {
                ownerBlackboard.Get<bool>(m_modifierId, HAS_MET_AND_BEEN_TO_WAR, static_cast<int>(opponentId)) = true;
                return RequirementState::AlwaysMet;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b77a0
void PlayerAtWarAndHaveMet::OnPlayerMet(
    const GameEffects::PlayerReference& a,
    const GameEffects::PlayerReference& b) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((subject == a || subject == b) && (context == a || context == b))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarAndHaveMet>> autoregPlayerAtWarAndHaveMet;
}
