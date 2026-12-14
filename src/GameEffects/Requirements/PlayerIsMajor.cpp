#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "c6/initialization/player_events.hpp"

namespace GameEffects::Requirements {
namespace ev = c6::modifiers::events;

// Linux XP2 RVA 0x2386400
const char* PlayerIsMajor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MAJOR"; }

// Linux XP2 RVA 0x2386410
void PlayerIsMajor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x252e540
PlayerIsMajor::PlayerIsMajor(ev::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x2435280
PlayerIsMajor::~PlayerIsMajor() = default;

// Linux XP2 RVA 0x2386420
bool PlayerIsMajor::OnInitialize(const c6::requirements::Parameters&) {
    const auto* interface = dynamic_cast<const ev::PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (!interface) interface = dynamic_cast<const ev::PlayerInterface*>(data_.Resolve(GetContext()).get());
    const auto* player = interface ? interface->GetPlayer() : nullptr;
    SetState(player && data_.objects.world.grants.game.IsMajor(player->GetID()) ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
