#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAtWarWithNeighbor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameEffects/Requirements/PlayerAtWarWithNeighbor.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7b80
const char * PlayerAtWarWithNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_NEIGHBOR"; }

// Linux XP2 RVA 0x23b7b90
void PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7ce0
// Linux XP2 RVA 0x23b7d60
PlayerAtWarWithNeighbor::~PlayerAtWarWithNeighbor() {
    m_onWarDeclaredHandle.Unsubscribe();
    m_onPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b7ba0
bool PlayerAtWarWithNeighbor::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_onWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2411c30
        [this](GameCore::Player::Instance* const& playerA, GameCore::Player::Instance* const& playerB, GameCore::WarTypes, bool) {
            OnWarStateChanged(playerA, playerB);
        });
    m_onPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2411d10
        [this](GameCore::Player::Instance* const& playerA, GameCore::Player::Instance* const& playerB) {
            OnWarStateChanged(playerA, playerB);
        });
    return true;
}

// Linux XP2 RVA 0x23b7ec0
void PlayerAtWarWithNeighbor::OnWarStateChanged(const PlayerReference playerA, const PlayerReference playerB) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == playerA || subject == playerB) Invalidate();
}

// Linux XP2 RVA 0x23b7d80
RequirementState PlayerAtWarWithNeighbor::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto& diplomacy = subject->GetDiplomacy();
    const auto& manager = GameCore::Emergency::Manager::Get();
    for (const auto& other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (!diplomacy.IsAtWarWith(other) || !diplomacy.AreAdjacentEmpires(other)) continue;
        const auto partner = diplomacy.IsFightingJointWarAgainst(other);
        if (partner == context->GetID()) continue;
        if (!manager.GetEmergency(other, GameCore::EmergencyTypes::NO_EMERGENCY) ||
            !manager.GetEmergency(other, GameCore::EmergencyTypes::NO_EMERGENCY)->ContainsPlayerID(context->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithNeighbor>> autoregPlayerAtWarWithNeighbor;
}
