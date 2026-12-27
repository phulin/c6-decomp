#include "GameEffects/Requirements/PlayerIsSuzerainXType.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlayerIsSuzerainXType.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0b00
const char * PlayerIsSuzerainXType::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_X_TYPE"; }

// Linux XP2 RVA 0x23c0b10
void PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0b20
bool PlayerIsSuzerainXType::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eLeaderType = GameCore::LeaderTypes(args.GetDefinitionIndex(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), UINT32_MAX));
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x24156b0
        [this](GameCore::Player::Instance * const & givingPlayer,
            GameCore::Player::Instance * const & recipientPlayer,
            int,
            GameCore::PlayerTypes,
            bool) {
            OnPlayerGaveInfluenceToken(givingPlayer, recipientPlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23c0c90
// Linux XP2 RVA 0x23c0d00
PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c0e50
void PlayerIsSuzerainXType::OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &) {
    Invalidate();
}

// Linux XP2 RVA 0x23c0d20
RequirementState PlayerIsSuzerainXType::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject) {
        const auto* player = subject->GetPlayer();
        if (player) {
            int count = 0;
            const auto& minors = GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors();
            auto minor = minors.begin();
            const auto end = minors.end();
            for (; minor != end; ++minor) {
                if ((*minor)->GetInfluence().GetSuzerain() == player->GetID()) {
                    const auto& config = GameCore::Context::Globals::GetContext()->GetConfiguration();
                    const auto type = config.GetPlayerConfiguration(static_cast<unsigned>((*minor)->GetID())).GetLeaderTypeID();
                    const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(type));
                    if (leader && leader->GetInheritLeaderReference()->GetCollectionIndex() == static_cast<unsigned>(m_eLeaderType))
                        ++count;
                    if (count >= m_iAmount) return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsSuzerainXType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainXType>> autoregPlayerIsSuzerainXType;
}
