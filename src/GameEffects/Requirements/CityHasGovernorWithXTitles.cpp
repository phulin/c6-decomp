#include "GameEffects/Requirements/CityHasGovernorWithXTitles.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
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
    auto & signals = parameters.GameEffects.GetSignals();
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasGovernorWithXTitles.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernorWithXTitles>> autoregCityHasGovernorWithXTitles;
}
