#include "GameEffects/Requirements/PlayerAttackedContinent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameEffects/Requirements/PlayerAttackedContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7f10
const char * PlayerAttackedContinent::GetTypeName() { return "REQUIREMENT_PLAYER_ATTACKED_CONTINENT"; }

// Linux XP2 RVA 0x23b7f20
void PlayerAttackedContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7fe0
// Linux XP2 RVA 0x23b8040
PlayerAttackedContinent::~PlayerAttackedContinent() {
    m_OnWarDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b81d0
void PlayerAttackedContinent::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b7f30
bool PlayerAttackedContinent::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2411df0
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    return true;
}

// Linux XP2 RVA 0x23b8060
RequirementState PlayerAttackedContinent::Test() {
    const auto observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& context = GameCore::Context::Globals::GetPlayer(observer);
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    if (player == observer) return RequirementState::NeverMet;
    const auto& relations = GameCore::Game::DiplomaticRelations::Get();
    for (const auto& other : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (player == other || !relations.StartedWarWith(player, other)) continue;
        if (relations.GetJointWarTarget(player, observer) == other) continue;
        if (relations.GetWarType(player, other) == GameCore::WarTypes::DEFENSIVE_PACT ||
            relations.GetWarType(player, other) == GameCore::WarTypes::EMERGENCY_WAR) continue;
        const auto& target = GameCore::Context::Globals::GetPlayer(other);
        const auto continent = context.GetCapitalContinent();
        if (continent == target.GetCapitalContinent()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerAttackedContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAttackedContinent>> autoregPlayerAttackedContinent;
}
