#include "GameEffects/Requirements/PlayerMountainCities.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameEffects/Requirements/PlayerMountainCities.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c0e60
const char * PlayerMountainCities::GetTypeName() { return "REQUIREMENT_PLAYER_MOUNTAIN_CITIES"; }

// Linux XP2 RVA 0x23c0e70
void PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c0e80
bool PlayerMountainCities::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinimumCities = args.GetNumericValue("MinimumCities", FixedPointT<8>(1)).AsInt();
    m_iPercentage = args.GetNumericValue("Percentage", FixedPointT<8>(0)).AsInt();
    m_bBelowPercentage = args.GetBooleanValue("BelowPercentage", false);
    m_iDistanceToMountain = args.GetNumericValue("DistanceToMountain", FixedPointT<8>(2)).AsInt();

    auto & signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2415790
        [this](GameCore::City::Instance * const & city, bool) {
            OnCityBuilt(city);
        });
    // Linux XP2 RVA 0x2415870
    const auto changed = [this](GameCore::PlayerTypes player,
                                const GameCore::City::Instance * city) {
        OnCityConquered(player, city);
    };
    m_OnCityConqueredHandle = signals.OnCityOccupied.Subscribe(changed);
    m_OnLastCityConqueredHandle = signals.OnLastCityOccupied.Subscribe(changed);
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2415950
        [this](GameCore::City::Instance * const & city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23c1220
// Linux XP2 RVA 0x23c12f0
PlayerMountainCities::~PlayerMountainCities() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c15c0
void PlayerMountainCities::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1470
bool PlayerMountainCities::IsMountainWithinXTiles(const GameCore::Map::Plot::Instance * pkPlot, int iRange) {
    const auto* map = GameCore::Context::Globals::GetMap();
    if (-iRange > iRange) return false;
    for (int dx = -iRange; dx <= iRange; ++dx) {
        for (int dy = -iRange; dy <= iRange; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), dx, dy, iRange);
            if (plot && plot->IsMountain()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23c1310
RequirementState PlayerMountainCities::Test() {
    const auto owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(owner);
    const auto& player = GameCore::Context::Globals::GetPlayer(subject);
    const int total = static_cast<int>(player.GetCities().GetCount());
    if (total <= 0 || total < m_iMinimumCities) return RequirementState::NotMet;
    int count = 0;
    for (const auto& city : player.GetCities()) {
        if (IsMountainWithinXTiles(city.GetPlot(), m_iDistanceToMountain)) ++count;
    }
    const int percent = count * 100 / total;
    if (m_bBelowPercentage) {
        if (percent < m_iPercentage) return RequirementState::Met;
    } else if (percent > m_iPercentage) {
        return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerMountainCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMountainCities>> autoregPlayerMountainCities;
}
