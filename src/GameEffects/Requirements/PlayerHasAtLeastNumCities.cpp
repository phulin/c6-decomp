#include "GameEffects/Requirements/PlayerHasAtLeastNumCities.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasAtLeastNumCities.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc000
const char * PlayerHasAtLeastNumCities::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUMBER_CITIES"; }

// Linux XP2 RVA 0x23bc010
void PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bc020
bool PlayerHasAtLeastNumCities::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_iNumCities = arguments.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();

    auto & signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x2413a50
    const auto onCityOccupied = [this](GameCore::PlayerTypes oldOwner,
                                       const GameCore::City::Instance * city) {
        OnCityOccupied(oldOwner, city);
    };
    m_OnCityOccupiedHandle = signals.OnCityOccupied.Subscribe(onCityOccupied);
    m_OnLastCityOccupiedHandle = signals.OnLastCityOccupied.Subscribe(onCityOccupied);
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2413b30
        [this](GameCore::City::Instance * city, bool) {
            OnCityBuilt(city);
        });
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2413c10
        [this](GameCore::City::Instance * city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23bc420
void PlayerHasAtLeastNumCities::OnCityOccupied(
    GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city) {
    auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        const auto subjectId = subject->GetPlayerId();
        const auto cityOwner = city->GetOwner();
        if ((subjectId == oldOwner || subjectId == cityOwner) &&
            player->GetID() == oldOwner) {
            Invalidate();
        }
    }
}

// Linux XP2 RVA 0x23bc4c0
void PlayerHasAtLeastNumCities::OnCityBuilt(GameCore::City::Instance * city) {
    auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        if (context->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23bc520
void PlayerHasAtLeastNumCities::OnCityDestroyed(GameCore::City::Instance * city) {
    auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject) {
        auto * context = GetContext()->QueryInterface<IPlayerInterface>();
        auto * player = context->EditPlayer();
        player->GetDiplomacy();
        if (subject->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23bc2e0
// Linux XP2 RVA 0x23bc3b0
PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    m_OnCityOccupiedHandle.Unsubscribe();
    m_OnLastCityOccupiedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bc3d0
RequirementState PlayerHasAtLeastNumCities::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (view->GetPlayer()->GetStats().GetNumCities() >= m_iNumCities)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasAtLeastNumCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumCities>> autoregPlayerHasAtLeastNumCities;
}
