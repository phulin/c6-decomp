#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerNotCompetingMinors.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerNotCompetingMinors>> autoregPlayerNotCompetingMinors;
}
