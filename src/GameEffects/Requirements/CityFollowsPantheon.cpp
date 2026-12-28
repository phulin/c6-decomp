#include "GameEffects/Requirements/CityFollowsPantheon.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IBeliefInterface.hpp"
#include "GameCore/City/Religion.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityFollowsPantheon.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityFollowsPantheon>> autoregCityFollowsPantheon;
}
