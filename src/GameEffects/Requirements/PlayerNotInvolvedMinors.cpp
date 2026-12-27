#include "GameEffects/Requirements/PlayerNotInvolvedMinors.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "au/GameEffects/Requirements/PlayerNotInvolvedMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c19c0
const char * PlayerNotInvolvedMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_INVOLVED_MINORS"; }

// Linux XP2 RVA 0x23c19d0
void PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c1bb0
// Linux XP2 RVA 0x23c1c60
PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23c1d90
void PlayerNotInvolvedMinors::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23c1de0
void PlayerNotInvolvedMinors::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23c1e30
void PlayerNotInvolvedMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23c19e0
bool PlayerNotInvolvedMinors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2415b10
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2415bf0
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x2415cd0
        [this](
            GameCore::Player::Instance* const& a,
            GameCore::Player::Instance* const& b,
            int iTokensReceived,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(a, b, iTokensReceived);
        });
    return true;
}

// Linux XP2 RVA 0x23c1c80
RequirementState PlayerNotInvolvedMinors::Test() {
    GameCore::Context::Globals::GetPlayer(GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID());
    const auto subjectId = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& subject = GameCore::Context::Globals::GetPlayer(subjectId);
    if (subject.GetDiplomacy().HasActiveDOWOnMinor() || subject.GetDiplomacy().HasConqueredMinor())
        return RequirementState::NotMet;
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        const auto& player = GameCore::Context::Globals::GetPlayer(id);
        if (!player.IsMajor() && !player.IsBarbarian() && player.GetInfluence().GetSuzerain() == subjectId)
            return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerNotInvolvedMinors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotInvolvedMinors>> autoregPlayerNotInvolvedMinors;
}
