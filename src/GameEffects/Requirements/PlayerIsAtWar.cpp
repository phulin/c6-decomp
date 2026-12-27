#include "GameEffects/Requirements/PlayerIsAtWar.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerIsAtWar.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf000
const char * PlayerIsAtWar::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_WAR"; }

// Linux XP2 RVA 0x23bf010
void PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf020
bool PlayerIsAtWar::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    m_Player = subject ? subject->GetPlayerId() : GameCore::PlayerTypes(-1);

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2414da0
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b,
               GameCore::WarTypes,
               bool) {
            OnWar(a, b);
        });
    // Linux XP2 RVA 0x2414e80
    const auto changed = [this](GameCore::Player::Instance* const& a,
                                GameCore::Player::Instance* const& b) {
        OnWar(a, b);
    };
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23bf1a0
// Linux XP2 RVA 0x23bf220
PlayerIsAtWar::~PlayerIsAtWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf240
RequirementState PlayerIsAtWar::Test() {
    return GameCore::Context::Globals::GetPlayer(m_Player).GetDiplomacy().IsAtWarWithAnyMajorCiv()
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf270
void PlayerIsAtWar::OnWar(const PlayerReference& a, const PlayerReference& b) {
    if (a->GetID() == m_Player || b->GetID() == m_Player) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsAtWar.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtWar>> autoregPlayerIsAtWar;
}
