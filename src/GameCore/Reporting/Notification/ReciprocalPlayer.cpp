#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ReciprocalPlayer.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d31e40
ReciprocalPlayer::ReciprocalPlayer() {
    /* XP2 assembly
    0x2d31e40: push   rbx
    0x2d31e41: mov    rbx,rdi
    0x2d31e44: mov    esi,0xcb8684ca
    0x2d31e49: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d31e4e: mov    rax,QWORD PTR [rip+0xdddc83]        # 3b0fad8 <vtable for GameCore::Reporting::Notification::ReciprocalPlayer+0x19418>
    0x2d31e55: add    rax,0x10
    0x2d31e59: mov    QWORD PTR [rbx],rax
    0x2d31e5c: pop    rbx
    0x2d31e5d: ret
    */
    xp2::unimplemented(0x2d31e40);
}

// Linux XP2 RVA 0x2d31f30
Instance ReciprocalPlayer::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d31f50
void ReciprocalPlayer::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x492b0432, 0x2e66c50c, 0xab7dbb2e, 0xb3eff359});
}

// XP2 pending 0x2d32050
ReciprocalPlayer::~ReciprocalPlayer() {
    /* XP2 assembly
    0x2d32050: push   rbx
    0x2d32051: mov    rbx,rdi
    0x2d32054: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d32059: mov    rdi,rbx
    0x2d3205c: pop    rbx
    0x2d3205d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d32050);
}

// Linux XP2 RVA 0x2d31e60
bool ReciprocalPlayer::IsDuplicate(const Instance& candidate, const Instance& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return (first == a && second == b) || (first == b && second == a);
}

} // namespace GameCore::Reporting::Notification
