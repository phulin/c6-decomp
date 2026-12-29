#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasPantheon.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasPantheon>> autoregPlayerHasPantheon;
}
