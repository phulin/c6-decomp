#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Requirements {
namespace ev = Simulation::Modifiers::Events;

// Linux XP2 RVA 0x2386400
const char* PlayerIsMajor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MAJOR"; }

// Linux XP2 RVA 0x2386410
void PlayerIsMajor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x252e540
PlayerIsMajor::PlayerIsMajor(ev::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x2435280
PlayerIsMajor::~PlayerIsMajor() = default;

// Linux XP2 RVA 0x2386420
bool PlayerIsMajor::OnInitialize(const Simulation::Requirements::Parameters&) {
    const auto* interface = dynamic_cast<const ev::PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (!interface) interface = dynamic_cast<const ev::PlayerInterface*>(data_.Resolve(GetContext()).get());
    const auto* player = interface ? interface->GetPlayer() : nullptr;
    SetState(player && data_.objects.world.grants.game.IsMajor(player->GetID()) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
