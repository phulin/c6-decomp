#include "GameEffects/Requirements/CityHasGovernor.hpp"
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
#include "au/GameEffects/Requirements/CityHasGovernor.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1140
void CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b1360
// Linux XP2 RVA 0x23b1410
CityHasGovernor::~CityHasGovernor() {
    m_OnGovernorEstablished.Unsubscribe();
    m_OnGovernorAssigned.Unsubscribe();
    m_OnGovernorRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x23b1130
const char* CityHasGovernor::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR";
}

// Linux XP2 RVA 0x23b1150
bool CityHasGovernor::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Established = args.GetBooleanValue("Established", true);
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnGovernorEstablished = signals.OnGovernorEstablished.Subscribe(
        // Linux XP2 RVA 0x240f930
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorEstablished(governor, city);
        });
    m_OnGovernorAssigned = signals.OnGovernorAssignedToCity.Subscribe(
        // Linux XP2 RVA 0x240fa10
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorAssigned(governor, city);
        });
    m_OnGovernorRemoved = signals.OnGovernorRemovedFromCity.Subscribe(
        // Linux XP2 RVA 0x240faf0
        [this](const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city) {
            OnGovernorRemoved(governor, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b14c0
void CityHasGovernor::OnGovernorEstablished(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1540
void CityHasGovernor::OnGovernorAssigned(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b15c0
void CityHasGovernor::OnGovernorRemoved(
    const GameCore::Governor::Instance *,
    const GameCore::City::Instance * city) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23b1430
RequirementState CityHasGovernor::Test() {
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    if (view) {
        auto* city = view->EditCity();
        if (city) {
            const auto& owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(city);
            if (governor) {
                if (governor->IsEstablished()) return RequirementState::Met;
                if (!m_Established) return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasGovernor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernor>> autoregCityHasGovernor;
}
