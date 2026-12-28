#include "GameEffects/Requirements/PlayerHasGoldenAge.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasGoldenAge.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd540
const char * PlayerHasGoldenAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_AGE"; }

// Linux XP2 RVA 0x23bd550
void PlayerHasGoldenAge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bd610
// Linux XP2 RVA 0x23bd670
PlayerHasGoldenAge::~PlayerHasGoldenAge() {
    m_OnPlayerGoldenAgeChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23bd560
bool PlayerHasGoldenAge::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerGoldenAgeChanged = signals.OnPlayerGoldenAgeChanged.Subscribe(
        // Linux XP2 RVA 0x2414240
        [this](GameCore::PlayerTypes player, bool active) {
            OnPlayerGoldenAgeChanged(player, active);
        });
    return true;
}

// Linux XP2 RVA 0x23bd690
RequirementState PlayerHasGoldenAge::Test() {
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = GetContext()->QueryInterface<IGameInterface>();
    if (player && game) {
        if (game->GetGame() && GameCore::Game::Eras::Get().HasGoldenAge(player->GetID()))
            return RequirementState::Met;
        return RequirementState::NotMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd710
void PlayerHasGoldenAge::OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == player) || (subject && subject->GetID() == player))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasGoldenAge.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenAge>> autoregPlayerHasGoldenAge;
}
