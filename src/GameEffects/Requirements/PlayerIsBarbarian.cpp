#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385e90
const char* PlayerIsBarbarian::GetTypeName() { return "REQUIREMENT_PLAYER_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2385ea0
void PlayerIsBarbarian::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x252cd20
PlayerIsBarbarian::PlayerIsBarbarian(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435260
PlayerIsBarbarian::~PlayerIsBarbarian() = default;

// Linux XP2 RVA 0x2385eb0
bool PlayerIsBarbarian::OnInitialize(const Simulation::Requirements::Parameters&) {
    using Simulation::Modifiers::Events::PlayerInterface;
    auto* view = dynamic_cast<PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (!view) view = dynamic_cast<PlayerInterface*>(data_.Resolve(GetContext()).get());
    const auto* player = view ? view->GetPlayer() : nullptr;
    SetState(player && data_.Grants().game.IsBarbarian(player->GetID())
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
