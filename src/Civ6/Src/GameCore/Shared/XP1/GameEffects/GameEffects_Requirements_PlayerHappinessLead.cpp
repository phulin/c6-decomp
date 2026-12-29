#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHappinessLead.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerHappinessLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bb420
const char * PlayerHappinessLead::GetTypeName() { return "REQUIREMENT_PLAYER_HAPPINESS_LEAD"; }

// Linux XP2 RVA 0x23bb430
void PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bb440
bool PlayerHappinessLead::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(2)).AsInt());
    m_HappinessRatio = args.GetNumericValue(
        "HappinessRatio", GameEffects::ArgumentNumeric(0)).AsFloat();

    // Linux XP2 RVA 0x24133b0
    auto changed = [this](GameCore::City::Instance* city, GameCore::BuildingTypes, int, bool) {
        if (city) OnCityChanged(city);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(changed);
    m_OnBuildingDestroyedHandle = signals.OnBuildingDestroyed.Subscribe(changed);
    // Linux XP2 RVA 0x2413490
    m_OnBuildingPillagedHandle = signals.OnBuildingPillageChanged.Subscribe(
        [this](const GameCore::City::Instance* city, GameCore::BuildingTypes, bool) {
            if (city) OnCityChanged(city);
        });
    // Linux XP2 RVA 0x2413570
    m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
        [this](GameCore::District::Instance* district, bool) {
            if (district) OnCityChanged(district->GetCity());
        });
    // Linux XP2 RVA 0x2413660
    m_OnDistrictDestroyedHandle = signals.OnDistrictDestroyed.Subscribe(
        [this](GameCore::District::Instance* district) {
            if (district) OnCityChanged(district->GetCity());
        });
    return true;
}

// Linux XP2 RVA 0x23bb7f0
// Linux XP2 RVA 0x23bb8e0
PlayerHappinessLead::~PlayerHappinessLead() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb900
RequirementState PlayerHappinessLead::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (!context->GetStats().GetNumCities() || !subject->GetStats().GetNumCities())
        return RequirementState::NotMet;
    const auto a = GameCore::FixedPoint(context->GetStats().GetOverallHappiness()) /
                   GameCore::FixedPoint(context->GetStats().GetNumCities());
    const auto b = GameCore::FixedPoint(subject->GetStats().GetOverallHappiness()) /
                   GameCore::FixedPoint(subject->GetStats().GetNumCities());
    if ((a > GameCore::FixedPoint(0) || b > GameCore::FixedPoint(0)) &&
        std::abs((a - b).AsInt()) >= m_MinimumDelta) {
        if (m_HappinessRatio > 0) {
            if (b >= a * GameCore::FixedPoint(m_HappinessRatio))
                return RequirementState::Met;
        } else if (a >= b * GameCore::FixedPoint(-m_HappinessRatio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bbb20
void PlayerHappinessLead::OnCityChanged(const GameCore::City::Instance* city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == city->GetOwner() || subject->GetID() == city->GetOwner())
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHappinessLead>> autoregPlayerHappinessLead;
}
