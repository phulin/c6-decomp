#include "GameEffects/Requirements/PlayerConqueredXCityStates.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "FixedPointT.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237cc60
void PlayerConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237cec0
// Linux XP2 RVA 0x237cf30
PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237cc50
const char* PlayerConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x237cf50
RequirementState PlayerConqueredXCityStates::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& subject = GetSubject();
        auto* interface = subject->QueryInterface<IPlayerInterface>();
        if (!interface) interface = subject->QueryInterface<IPlayerInterface>();
        if (interface) {
            const auto* game = context->GetGame();
            if (game) {
                if (game->GetPlayerManager().GetWasEverAliveMinorsCount() <= 0)
                    return RequirementState::NeverMet;
                const auto* player = interface->GetPlayer();
                player->GetID();
                const int captured = player->GetCities().GetNumCapturedCityStates();
                if (captured >= m_conqueredTriggerCount.AsInt())
                    return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
