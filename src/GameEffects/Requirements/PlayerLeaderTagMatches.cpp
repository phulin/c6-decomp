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

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x2531f40
PlayerLeaderTagMatches::PlayerLeaderTagMatches(c6::requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x2435300
PlayerLeaderTagMatches::~PlayerLeaderTagMatches() = default;

// Linux XP2 RVA 0x2387110
bool PlayerLeaderTagMatches::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto value = args.GetStringValue("Tag", "");
    bool matches = false;
    if (!value.empty()) {
        if (auto* view = data_.Query<scenario_events::PlayerInterface>(GetSubject())) {
            const auto& slot = data_.Game().config.GetPlayerConfiguration(view->GetPlayerId());
            const auto* leader = data_.leaders.Find(slot.GetLeaderTypeID());
            matches = leader && data_.tags.HasTag(leader->GetLeaderTypeHash(), value.c_str());
        }
    }
    SetState(matches ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
