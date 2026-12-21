#include "GameEffects/Requirements/PlayerHasDarkAge.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bcaf0
const char * PlayerHasDarkAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DARK_AGE"; }

// Linux XP2 RVA 0x23bcb00
void PlayerHasDarkAge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bcbc0
// Linux XP2 RVA 0x23bcc20
PlayerHasDarkAge::~PlayerHasDarkAge() {
    m_OnPlayerDarkAgeChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23bcb10
bool PlayerHasDarkAge::OnInitialize(const RequirementParameters& parameters) {
    m_OnPlayerDarkAgeChanged = parameters.GameEffects.GetSignals().OnPlayerDarkAgeChanged.Subscribe(
        // Linux XP2 RVA 0x2413ec0
        [this](GameCore::PlayerTypes player, bool) {
            OnPlayerDarkAgeChanged(player, false);
        });
    return true;
}

// Linux XP2 RVA 0x23bcc40
RequirementState PlayerHasDarkAge::Test() {
    const auto* player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = GetContext()->QueryInterface<IGameInterface>();
    if (player) {
        if (game) {
            if (game->GetGame()) {
                if (GameCore::Game::Eras::Get().HasDarkAge(player->GetID()))
                    return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
