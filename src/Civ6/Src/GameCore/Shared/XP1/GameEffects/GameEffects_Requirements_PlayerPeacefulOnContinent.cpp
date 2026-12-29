#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerPeacefulOnContinent.h"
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
#include "au/GameEffects/Requirements/PlayerPeacefulOnContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c24e0
const char * PlayerPeacefulOnContinent::GetTypeName() { return "REQUIREMENT_PLAYER_PEACEFUL_ON_CONTINENT"; }

// Linux XP2 RVA 0x23c24f0
void PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c25b0
// Linux XP2 RVA 0x23c2610
PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2780
void PlayerPeacefulOnContinent::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23c2500
bool PlayerPeacefulOnContinent::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2416050
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    return true;
}

// Linux XP2 RVA 0x23c2630
RequirementState PlayerPeacefulOnContinent::Test() {
    const auto contextId = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& context = GameCore::Context::Globals::GetPlayer(contextId);
    const auto subjectId = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& subject = GameCore::Context::Globals::GetPlayer(subjectId);
    if (context.GetCapitalContinent() == GameCore::ContinentTypes::NO_CONTINENT ||
        subject.GetCapitalContinent() == GameCore::ContinentTypes::NO_CONTINENT ||
        context.GetCapitalContinent() != subject.GetCapitalContinent()) return RequirementState::NotMet;
    const auto& relations = GameCore::Game::DiplomaticRelations::Get();
    for (const auto& id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (!relations.StartedWarWith(subjectId, id)) continue;
        const auto& other = GameCore::Context::Globals::GetPlayer(id);
        if (context.GetCapitalContinent() == other.GetCapitalContinent()) return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerPeacefulOnContinent>> autoregPlayerPeacefulOnContinent;
}
