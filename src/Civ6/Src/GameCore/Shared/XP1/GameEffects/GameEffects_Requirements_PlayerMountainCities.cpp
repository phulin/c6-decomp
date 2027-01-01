#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerMountainCities.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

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

    auto& signals = parameters.GameEffects.GetSignals();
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

// Linux XP2 RVA 0x23c1310
RequirementState PlayerMountainCities::Test() {
    const auto owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(owner);
    const auto& player = GameCore::Context::Globals::GetPlayer(subject);
    const int total = static_cast<int>(player.GetCities().GetCount());
    if (total >= m_iMinimumCities && total > 0) {
        int count = 0;
        for (const auto& city : player.GetCities()) {
            if (IsMountainWithinXTiles(city.GetPlot(), m_iDistanceToMountain)) ++count;
        }
        const int percent = count * 100 / total;
        if (m_bBelowPercentage && percent < m_iPercentage) return RequirementState::Met;
        if (!m_bBelowPercentage && percent > m_iPercentage) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const GameEffects::CityReference & city) {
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

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23c1470
bool PlayerMountainCities::IsMountainWithinXTiles(const GameCore::Map::Plot::Instance * pkPlot, int iRange) {
#ifdef _MSC_VER
    if (pkPlot) {
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    for (int iDX = -iRange; iDX <= iRange; ++iDX) {
        for (int iDY = -iRange; iDY <= iRange; ++iDY) {
            const auto* pLoopPlot = pkMap->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, iRange);
            if (pLoopPlot && pLoopPlot->IsMountain()) {
                return true;
            }
        }
    }
    }
    return false;
#else
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    for (int iDX = -iRange; iDX <= iRange; ++iDX) {
        for (int iDY = -iRange; iDY <= iRange; ++iDY) {
            const auto* pLoopPlot = pkMap->GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), iDX, iDY, iRange);
            if (pLoopPlot && pLoopPlot->IsMountain()) {
                return true;
            }
        }
    }
    return false;
#endif
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMountainCities>> autoregPlayerMountainCities;

} // namespace
