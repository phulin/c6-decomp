#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerCompetingMinors.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerCompetingMinors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8c20
const char * PlayerCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23b8c30
void PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b8c40
bool PlayerCompetingMinors::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_PercentCompeting = args.GetNumericValue("PercentCompeting", 0).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x2412250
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
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCompetingMinors>> autoregPlayerCompetingMinors;
}
