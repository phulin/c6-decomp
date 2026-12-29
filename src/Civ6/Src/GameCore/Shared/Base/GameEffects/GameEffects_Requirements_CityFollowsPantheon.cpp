#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityFollowsPantheon.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "au/GameEffects/Requirements/CityFollowsPantheon.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374b40
const char * CityFollowsPantheon::GetTypeName() { return "REQUIREMENT_CITY_FOLLOWS_PANTHEON"; }

// Linux XP2 RVA 0x2374b50
void CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2374c10
// Linux XP2 RVA 0x2374c70
CityFollowsPantheon::~CityFollowsPantheon() {
    m_OnCityChangesPantheonEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2374d10
void CityFollowsPantheon::OnCityChangedPantheon(
    const GameEffects::CityReference & city,
    const GameCore::BeliefTypes &,
    const GameCore::BeliefTypes &) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetID() == city->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2374b60
bool CityFollowsPantheon::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesPantheonEventHandle = signals.OnCityChangesPantheon.Subscribe(
        // Linux XP2 RVA 0x23fd840
        [this](GameCore::City::Instance* const& city, GameCore::BeliefTypes const& eBefore, GameCore::BeliefTypes const& eAfter) {
            OnCityChangedPantheon(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2374c90
RequirementState CityFollowsPantheon::Test() {
    const auto* belief = GetContext()->QueryInterface<IBeliefInterface>();
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (belief && view) {
        const auto type = std::get<0>(belief->GetBelief());
        const auto* subject = view->GetCity();
        if (subject && subject->GetReligion().GetActivePantheon() == type) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsPantheon>> autoregCityFollowsPantheon;
}
