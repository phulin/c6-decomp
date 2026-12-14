#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385e90
const char* PlayerIsBarbarian::GetTypeName() { return "REQUIREMENT_PLAYER_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2385ea0
void PlayerIsBarbarian::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x252cd20
PlayerIsBarbarian::PlayerIsBarbarian(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435260
PlayerIsBarbarian::~PlayerIsBarbarian() = default;

// Linux XP2 RVA 0x2385eb0
bool PlayerIsBarbarian::OnInitialize(const c6::requirements::Parameters&) {
    using c6::modifiers::events::PlayerInterface;
    auto* view = dynamic_cast<PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (!view) view = dynamic_cast<PlayerInterface*>(data_.Resolve(GetContext()).get());
    const auto* player = view ? view->GetPlayer() : nullptr;
    SetState(player && data_.Grants().game.IsBarbarian(player->GetID())
        ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
