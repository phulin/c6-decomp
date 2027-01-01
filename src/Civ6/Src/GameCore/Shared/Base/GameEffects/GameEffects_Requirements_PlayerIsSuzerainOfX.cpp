#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386cb0
const char* PlayerIsSuzerainOfX::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SUZERAIN_OF_X";
}

// Linux XP2 RVA 0x2386cc0
void PlayerIsSuzerainOfX::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386cd0
bool PlayerIsSuzerainOfX::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const auto leaderType = args.GetDefinitionIndex(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), UINT32_MAX);
    m_eLeaderType = GameCore::LeaderTypes(leaderType);
    auto& signals = parameters.GameEffects.GetSignals();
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

// Linux XP2 RVA 0x2386de0
// Linux XP2 RVA 0x2386e50
PlayerIsSuzerainOfX::~PlayerIsSuzerainOfX() {
    m_OnPlayerGaveInfluenceTokenEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386e70
RequirementState PlayerIsSuzerainOfX::Test() {
    const auto* subject = GetSubject()->TryQueryInterface<IPlayerInterface>();
    if (!subject) subject = GetContext()->TryQueryInterface<IPlayerInterface>();
    if (subject) {
        const auto* player = subject->GetPlayer();
        if (player) {
            const auto& minors = GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors();
            auto minor = minors.begin();
            const auto end = minors.end();
            for (; minor != end; ++minor) {
                if ((*minor)->GetInfluence().GetSuzerain() == player->GetID()) {
                    const auto& config = GameCore::Context::Globals::GetContext()->GetConfiguration();
                    const auto type = config.GetPlayerConfiguration(static_cast<unsigned>((*minor)->GetID())).GetLeaderTypeID();
                    const auto& leaderDefinitions = GameCore::Definitions::GetLeaderDefinitions();
                    const auto* leader = leaderDefinitions.Find(static_cast<unsigned>(type));
                    if (leader && leader->GetCollectionIndex() == static_cast<unsigned>(m_eLeaderType))
                        return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2386fa0
void PlayerIsSuzerainOfX::OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainOfX>> autoregPlayerIsSuzerainOfX;

} // namespace
