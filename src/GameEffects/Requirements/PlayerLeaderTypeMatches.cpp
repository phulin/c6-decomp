#include "GameEffects/Requirements/PlayerLeaderTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Requirements/Scenario.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387250
const char* PlayerLeaderTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2387260
void PlayerLeaderTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("LeaderType")
        .DatabaseKind("KIND_LEADER")
        .IsRequired();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x2532730
PlayerLeaderTypeMatches::PlayerLeaderTypeMatches(c6::requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x2435320
PlayerLeaderTypeMatches::~PlayerLeaderTypeMatches() = default;

// Linux XP2 RVA 0x2387290
bool PlayerLeaderTypeMatches::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto value = args.GetStringValue("LeaderType", "");
    bool matches = false;
    if (!value.empty()) {
        if (auto* view = data_.Query<scenario_events::PlayerInterface>(GetSubject())) {
            const auto& slot = data_.Game().config.GetPlayerConfiguration(view->GetPlayerId());
            const auto* leader = slot.GetLeaderTypeName(false);
            matches = leader && value == leader;
        }
    }
    SetState(matches ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
