#include "GameEffects/Requirements/PlayerNotCompetingMinors.hpp"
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
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameEffects/Requirements/PlayerNotCompetingMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c1700
const char * PlayerNotCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23c1710
void PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c17d0
// Linux XP2 RVA 0x23c1830
PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23c1980
void PlayerNotCompetingMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23c1720
bool PlayerNotCompetingMinors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x2415a30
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

// Linux XP2 RVA 0x23c1850
RequirementState PlayerNotCompetingMinors::Test() {
    const auto owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(owner);
    const auto subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(subject);
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        const auto& player = GameCore::Context::Globals::GetPlayer(id);
        if (player.IsMajor() || player.IsBarbarian()) continue;
        if (player.GetInfluence().GetTokensReceived(owner) != 0 &&
            player.GetInfluence().GetTokensReceived(subject) > 0)
            return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerNotCompetingMinors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotCompetingMinors>> autoregPlayerNotCompetingMinors;
}
