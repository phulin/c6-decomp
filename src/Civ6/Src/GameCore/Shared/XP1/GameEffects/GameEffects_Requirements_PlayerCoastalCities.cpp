#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerCoastalCities.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8490
const char * PlayerCoastalCities::GetTypeName() { return "REQUIREMENT_PLAYER_COASTAL_CITIES"; }

// Linux XP2 RVA 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b84b0
bool PlayerCoastalCities::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinimumCities = args.GetNumericValue("MinimumCities", FixedPointT<8>(1)).AsInt();
    m_iPercentage = args.GetNumericValue("Percentage", FixedPointT<8>(0)).AsInt();
    m_bBelowPercentage = args.GetBooleanValue("BelowPercentage", false);

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2411fb0
        [this](GameCore::City::Instance * const & city, bool) {
            OnCityBuilt(city);
        });
    // Linux XP2 RVA 0x2412090
    const auto changed = [this](GameCore::PlayerTypes player,
                                const GameCore::City::Instance * city) {
        OnCityConquered(player, city);
    };
    m_OnCityConqueredHandle = signals.OnCityOccupied.Subscribe(changed);
    m_OnLastCityConqueredHandle = signals.OnLastCityOccupied.Subscribe(changed);
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2412170
        [this](GameCore::City::Instance * const & city) {
            OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23b87f0
// Linux XP2 RVA 0x23b88c0
PlayerCoastalCities::~PlayerCoastalCities() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnLastCityConqueredHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b88e0
RequirementState PlayerCoastalCities::Test() {
    const auto owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    GameCore::Context::Globals::GetPlayer(owner);
    const auto& player = GameCore::Context::Globals::GetPlayer(subject);
    const int total = static_cast<int>(player.GetCities().GetCount());
    if (total >= m_iMinimumCities && total > 0) {
        int count = 0;
        for (const auto& city : player.GetCities()) {
            const auto* plot = city.GetPlot();
#ifdef _MSC_VER
            if (plot && plot->IsCoastalLand(-1)) ++count;
#else
            if (plot->IsCoastalLand(-1)) ++count;
#endif
        }
        const int percent = count * 100 / total;
        if (m_bBelowPercentage && percent < m_iPercentage) return RequirementState::Met;
        if (!m_bBelowPercentage && percent > m_iPercentage) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b8a40
void PlayerCoastalCities::OnCityBuilt(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const GameEffects::CityReference & city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((context && context->GetID() == city->GetOwner()) ||
        (subject && subject->GetID() == city->GetOwner()))
        Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCoastalCities>> autoregPlayerCoastalCities;

} // namespace
