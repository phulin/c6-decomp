#include "GameEffects/Requirements/PlayerAtWarWithNeighbor.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Emergency/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerAtWarWithNeighbor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithNeighbor>> autoregPlayerAtWarWithNeighbor;
}
