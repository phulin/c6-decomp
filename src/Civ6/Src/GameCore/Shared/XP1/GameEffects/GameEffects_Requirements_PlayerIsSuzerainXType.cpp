#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSuzerainXType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsSuzerainXType>> autoregPlayerIsSuzerainXType;
}
