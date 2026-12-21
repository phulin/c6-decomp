#include "GameEffects/Requirements/PlayerCompetingMinors.hpp"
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
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8c20
const char * PlayerCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23b8c30
void PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b8d70
// Linux XP2 RVA 0x23b8dd0
PlayerCompetingMinors::~PlayerCompetingMinors() {
    m_OnPlayerGaveInfluenceToken.Unsubscribe();
}

// Linux XP2 RVA 0x23b8f20
void PlayerCompetingMinors::OnPlayerGaveInfluenceToken(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference &,
    int) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a) Invalidate();
}

// Linux XP2 RVA 0x23b8df0
RequirementState PlayerCompetingMinors::Test() {
    const auto observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(observer);
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(player);
    for (auto other : GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
        if (other == observer) continue;
        const auto& minor = GameCore::Context::Globals::GetPlayer(other);
        const int tokens = minor.GetInfluence().GetTokensReceived(observer);
        if (!tokens) continue;
        const int competing = minor.GetInfluence().GetTokensReceived(player);
        const int product = static_cast<int>(static_cast<unsigned>(tokens) * m_PercentCompeting);
        if (competing > product / 100) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
