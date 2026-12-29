#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasGovernorWithXTitles.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "au/GameEffects/Requirements/CityHasGovernorWithXTitles.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1650
void CityHasGovernorWithXTitles::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b18e0
// Linux XP2 RVA 0x23b1990
CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
    m_OnGovernorPromoted.Unsubscribe();
}

// Linux XP2 RVA 0x23b1640
const char* CityHasGovernorWithXTitles::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES";
}

// Linux XP2 RVA 0x23b1660
bool CityHasGovernorWithXTitles::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Established = args.GetBooleanValue("Established", true);
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGovernorEstablished = signals.OnGovernorEstablished.Subscribe(
        // Linux XP2 RVA 0x240fbd0
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorEstablished(governor, city);
        });
    m_OnGovernorRemoved = signals.OnGovernorRemovedFromCity.Subscribe(
        // Linux XP2 RVA 0x240fcb0
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorRemoved(governor, city);
        });
    m_OnGovernorPromoted = signals.OnGovernorPromoted.Subscribe(
        // Linux XP2 RVA 0x240fd90
        [this](const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes promotion) {
            OnGovernorPromoted(governor, promotion);
        });
    return true;
}

// Linux XP2 RVA 0x23b1b50
void CityHasGovernorWithXTitles::OnGovernorPromoted(const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes) {
    Invalidate();
}

// Linux XP2 RVA 0x23b1a50
void CityHasGovernorWithXTitles::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1ad0
void CityHasGovernorWithXTitles::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b19b0
RequirementState CityHasGovernorWithXTitles::Test() {
    auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    auto* city = view ? view->EditCity() : nullptr;
    if (!city) goto not_met;
    {
        const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
        const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(city);
        if (!governor) goto not_met;
        if (!governor->IsEstablished() && m_Established) goto not_met;
        if (governor->GetNumTitles() >= m_Amount) return RequirementState::Met;
    }
not_met:
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernorWithXTitles>> autoregCityHasGovernorWithXTitles;
}
