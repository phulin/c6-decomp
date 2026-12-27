#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Stats.hpp"
#include "au/GameEffects/Requirements/PlayerDistrictThreshold.cpp.h"

#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b9b10
void PlayerDistrictThreshold::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ba390
// Linux XP2 RVA 0x23ba460
PlayerDistrictThreshold::~PlayerDistrictThreshold() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
    m_OnCityPopulationChanged.Unsubscribe();
    m_OnDistrictConstructed.Unsubscribe();
}

// Linux XP2 RVA 0x23b9b00
const char* PlayerDistrictThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_DISTRICT_THRESHOLD";
}

// Linux XP2 RVA 0x23ba540
void PlayerDistrictThreshold::OnCityBuilt(GameCore::City::Instance * city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23ba590
void PlayerDistrictThreshold::OnCityDestroyed(const GameCore::City::Instance * city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23ba5e0
void PlayerDistrictThreshold::OnCityPopulationChanged(const GameCore::City::Instance * city, int) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23b9b20
bool PlayerDistrictThreshold::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_iDistrictPercentThreshold = args.GetNumericValue(
        "DistrictPercentThreshold", FixedPointT<8>(0)).AsInt();
    m_bAboveThreshold = args.GetBooleanValue("AboveThreshold", true);
    m_iMinNumberDistricts = args.GetNumericValue(
        "MinDistrictsNeeded", FixedPointT<8>(3)).AsInt();

    auto & signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlayerDistrictThreshold> city_built_weak =
        std::static_pointer_cast<PlayerDistrictThreshold>(shared_from_this());
    auto city_built = [city_built_weak](GameCore::City::Instance * city, bool) {
        if (auto self = city_built_weak.lock()) self->OnCityBuilt(city);
    };
    m_OnCityBuilt = signals.OnCityBuilt.Subscribe(city_built);

    std::weak_ptr<PlayerDistrictThreshold> city_destroyed_weak =
        std::static_pointer_cast<PlayerDistrictThreshold>(shared_from_this());
    auto city_destroyed = [city_destroyed_weak](const GameCore::City::Instance * city) {
        if (auto self = city_destroyed_weak.lock()) if (city) self->OnCityDestroyed(city);
    };
    m_OnCityDestroyed = signals.OnCityDestroyed.Subscribe(city_destroyed);

    std::weak_ptr<PlayerDistrictThreshold> city_population_changed_weak =
        std::static_pointer_cast<PlayerDistrictThreshold>(shared_from_this());
    auto city_population_changed =
        [city_population_changed_weak](const GameCore::City::Instance * city, int change) {
            if (auto self = city_population_changed_weak.lock()) if (city)
                self->OnCityPopulationChanged(city, change);
        };
    m_OnCityPopulationChanged = signals.OnCityPopulationChanged.Subscribe(
        city_population_changed);

    std::weak_ptr<PlayerDistrictThreshold> district_constructed_weak =
        std::static_pointer_cast<PlayerDistrictThreshold>(shared_from_this());
    auto district_constructed =
        [district_constructed_weak](const GameEffects::DistrictReference & district, bool) {
            if (auto self = district_constructed_weak.lock()) self->OnDistrictConstructed(district);
        };
    m_OnDistrictConstructed = signals.OnDistrictConstructed.Subscribe(district_constructed);
    return true;
}

// Linux XP2 RVA 0x23ba480
RequirementState PlayerDistrictThreshold::Test() {
    const auto* playerOwner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* playerOpponent = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();

    int iOpponentDistricts = playerOpponent->GetStats().GetNumDistrictsCompleted(true, true);
    int iTotalPossible = std::max(1, playerOpponent->GetStats().GetNumDistrictsPossible());

    if (iTotalPossible >= m_iMinNumberDistricts) {
        if (m_bAboveThreshold) {
            if (static_cast<int>(iOpponentDistricts * 100u) / iTotalPossible > m_iDistrictPercentThreshold)
                return RequirementState::Met;
        } else {
            if (static_cast<int>(iOpponentDistricts * 100u) / iTotalPossible < m_iDistrictPercentThreshold)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23ba630
void PlayerDistrictThreshold::OnDistrictConstructed(const GameEffects::DistrictReference & district) {
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == district->GetCity()->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDistrictThreshold>> autoregPlayerDistrictThreshold;
}
