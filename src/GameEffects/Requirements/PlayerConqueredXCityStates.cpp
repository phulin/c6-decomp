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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerConqueredXCityStates.cpp.h"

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

// Linux XP2 RVA 0x237cd90
bool PlayerConqueredXCityStates::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_conqueredTriggerCount = args.GetNumericValue("CityStatesConquered", GameEffects::ArgumentNumeric(0));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals.OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x2400350
        [this](GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
            OnCityConquered(previousOwner, city);
        });
    return true;
}

// Linux XP2 RVA 0x237d020
void PlayerConqueredXCityStates::OnCityConquered(
    GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
    const auto& subject = GetSubject();
    auto* interface = subject->QueryInterface<IPlayerInterface>();
    if (!interface) interface = subject->QueryInterface<IPlayerInterface>();
    if (interface) {
        if (city->GetOwner() == interface->GetPlayerId() ||
            interface->GetPlayerId() == previousOwner) {
            const auto& originalOwner = GameCore::Context::Globals::GetPlayer(city->GetOriginalOwner());
            if (!originalOwner.IsMajor() && !originalOwner.IsBarbarian())
                Invalidate();
        }
    }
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


// Linux XP2 RVA 0x237cc70
void PlayerConqueredXCityStates::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* view = subject->QueryInterface<IPlayerInterface>();
    if (!view) view = subject->QueryInterface<IPlayerInterface>();
    if (!view) return;
    const auto* game = context->GetGame();
    if (!game) return;
    const auto* player = view->GetPlayer();
    player->GetID();
    const int captured = player->GetCities().GetNumCapturedCityStates();
    str.PushArgument(captured);
    str.NameArgument(str.GetArgumentCount(), "CurrentConquered");
    auto state = SubRequirementState::Failed;
    if (game->GetPlayerManager().GetWasEverAliveMinorsCount() > 0) {
        state = captured >= m_conqueredTriggerCount.AsInt() ? SubRequirementState::Completed : SubRequirementState::InProgress;
    }
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerConqueredXCityStates.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueredXCityStates>> autoregPlayerConqueredXCityStates;
}
