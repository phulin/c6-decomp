#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerIsSuzerainOfX.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386cc0
void PlayerIsSuzerainOfX::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386de0
// Linux XP2 RVA 0x2386e50
PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386cb0
const char* PlayerIsSuzerainOfX::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X";
}

// Linux XP2 RVA 0x2386cd0
bool PlayerIsSuzerainOfX::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const auto leaderType = args.GetDefinitionIndex(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), UINT32_MAX);
    m_eLeaderType = GameCore::LeaderTypes(leaderType);
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x24047a0
        [this](GameCore::Player::Instance * const & givingPlayer,
            GameCore::Player::Instance * const & recipientPlayer,
            int,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(givingPlayer, recipientPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x2386fa0
void PlayerIsSuzerainOfX::OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &) {
    Invalidate();
}

// Linux XP2 RVA 0x2386e70
RequirementState PlayerIsSuzerainOfX::Test() {
    const auto* subject = GetSubject()->TryQueryInterface<IPlayerInterface>();
    if (!subject) subject = GetContext()->TryQueryInterface<IPlayerInterface>();
    if (!subject) return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    if (!player) return RequirementState::NotMet;
    const auto& minors = GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors();
    auto minor = minors.begin();
    const auto end = minors.end();
    for (; minor != end; ++minor) {
        if ((*minor)->GetInfluence().GetSuzerain() == player->GetID()) {
            const auto& config = GameCore::Context::Globals::GetContext()->GetConfiguration();
            const auto type = config.GetPlayerConfiguration(static_cast<unsigned>((*minor)->GetID())).GetLeaderTypeID();
            const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(type));
            if (leader && leader->GetCollectionIndex() == static_cast<unsigned>(m_eLeaderType))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainOfX>> autoregPlayerIsSuzerainOfX;
}
