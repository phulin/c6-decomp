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
    m_OnCityChangesPantheonEventHandle = parameters.GameEffects.GetSignals().OnCityChangesPantheon.Subscribe(
        // Linux XP2 RVA 0x2403950
        [this](GameCore::City::Instance* city, GameCore::BeliefTypes eBefore, GameCore::BeliefTypes eAfter) {
            OnCityChangedPantheon(city, eBefore, eAfter);
        });
    return true;
}

} // namespace GameEffects::Requirements
