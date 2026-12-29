#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAttackedContinent.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAttackedContinent>> autoregPlayerAttackedContinent;
}
