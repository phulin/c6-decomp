#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerConqueredXCityStates.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerConqueredXCityStates>> autoregPlayerConqueredXCityStates;
}
