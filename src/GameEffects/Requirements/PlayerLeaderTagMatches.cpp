#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23870d0
const char* PlayerLeaderTagMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TAG_MATCHES"; }

// Linux XP2 RVA 0x23870e0
void PlayerLeaderTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Tag")
        .ArgumentType("text")
        .IsRequired();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

namespace scenario_events = Simulation::Modifiers::Events;

// Linux XP2 RVA 0x2531f40
PlayerLeaderTagMatches::PlayerLeaderTagMatches(Simulation::Requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x2435300
PlayerLeaderTagMatches::~PlayerLeaderTagMatches() = default;

// Linux XP2 RVA 0x2387110
bool PlayerLeaderTagMatches::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto value = args.GetStringValue("Tag", "");
    bool matches = false;
    if (!value.empty()) {
        if (auto* view = data_.Query<scenario_events::PlayerInterface>(GetSubject())) {
            const auto& slot = data_.Game().config.GetPlayerConfiguration(int(view->GetPlayerId()));
            const auto* leader = data_.leaders.Find(slot.GetLeaderTypeID());
            matches = leader && data_.tags.HasTag(leader->GetLeaderTypeHash(), value.c_str());
        }
    }
    SetState(matches ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
