#include "GameEffects/Requirements/PlayerConqueringAllyingMinors.hpp"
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
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "au/GameEffects/Requirements/PlayerConqueringAllyingMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8f60
const char * PlayerConqueringAllyingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_CONQUERING_ALLYING_MINORS"; }

// Linux XP2 RVA 0x23b8f70
void PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b9150
// Linux XP2 RVA 0x23b9200
PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23b9340
void PlayerConqueringAllyingMinors::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b9390
void PlayerConqueringAllyingMinors::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23b93e0
void PlayerConqueringAllyingMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23b8f80
bool PlayerConqueringAllyingMinors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2412330
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x2412410
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
            OnPeaceDeclared(a, b);
        });
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x24124f0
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

// Linux XP2 RVA 0x23b9220
RequirementState PlayerConqueringAllyingMinors::Test() {
    const auto observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(observer);
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& subject = GameCore::Context::Globals::GetPlayer(player);
    if (subject.GetDiplomacy().HasActiveDOWOnMinor() || subject.GetDiplomacy().HasConqueredMinor())
        return RequirementState::Met;
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        const auto& other = GameCore::Context::Globals::GetPlayer(id);
        if (!other.IsMajor() && !other.IsBarbarian() && other.GetInfluence().GetSuzerain() == player)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerConqueringAllyingMinors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueringAllyingMinors>> autoregPlayerConqueringAllyingMinors;
}
