#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasGovernor.h"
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
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasGovernor>> autoregCityHasGovernor;
}
