#include "GameEffects/Requirements/PlayerHasPantheon.hpp"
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
#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "au/GameEffects/Requirements/PlayerHasPantheon.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384c80
const char * PlayerHasPantheon::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_PANTHEON"; }

// Linux XP2 RVA 0x2384d70
// Linux XP2 RVA 0x2384dd0
PlayerHasPantheon::~PlayerHasPantheon() {
    m_OnCityChangesPantheonEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2384c90
void PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Player has Pantheon");
    info.Description("Does the player (subject) have the belief (context) as its pantheon?");
    info.ContextInterface<GameEffects::IBeliefInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2384cc0
bool PlayerHasPantheon::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesPantheonEventHandle = signals.OnCityChangesPantheon.Subscribe(
        // Linux XP2 RVA 0x2403950
        [this](GameCore::City::Instance* const& city, GameCore::BeliefTypes const& eBefore, GameCore::BeliefTypes const& eAfter) {
            OnCityChangedPantheon(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x2384df0
RequirementState PlayerHasPantheon::Test() {
    const auto* belief = GetContext()->QueryInterface<IBeliefInterface>();
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (belief && view) {
        const auto type = std::get<0>(belief->GetBelief());
        if (const auto* subject = view->GetPlayer()) {
            if (subject->GetReligion().GetPantheon() == type)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2384e70
void PlayerHasPantheon::OnCityChangedPantheon(
    const GameEffects::CityReference & city,
    const GameCore::BeliefTypes &,
    const GameCore::BeliefTypes &) {
    const auto * view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && city->GetOwner() == view->GetPlayerId()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasPantheon.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasPantheon>> autoregPlayerHasPantheon;
}
