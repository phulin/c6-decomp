#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/EmergencyHappenings.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2c6d0
EmergencyHappenings::EmergencyHappenings() {
    /* XP2 assembly
    0x2d2c6d0: push   rbx
    0x2d2c6d1: mov    rbx,rdi
    0x2d2c6d4: mov    esi,0xcb8684ca
    0x2d2c6d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2c6de: mov    rax,QWORD PTR [rip+0xddc9fb]        # 3b090e0 <vtable for GameCore::Reporting::Notification::EmergencyHappenings+0x13530>
    0x2d2c6e5: add    rax,0x10
    0x2d2c6e9: mov    QWORD PTR [rbx],rax
    0x2d2c6ec: pop    rbx
    0x2d2c6ed: ret
    */
    xp2::unimplemented(0x2d2c6d0);
}

// Linux XP2 RVA 0x2d2c7b0
Instance EmergencyHappenings::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d2c7d0
void EmergencyHappenings::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xb5dc4ce3, 0x2ddcd4d1, 0x72845674, 0x8c168dfc});
}

// XP2 pending 0x2d2c8d0
EmergencyHappenings::~EmergencyHappenings() {
    /* XP2 assembly
    0x2d2c8d0: push   rbx
    0x2d2c8d1: mov    rbx,rdi
    0x2d2c8d4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2c8d9: mov    rdi,rbx
    0x2d2c8dc: pop    rbx
    0x2d2c8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2c8d0);
}

// Linux XP2 RVA 0x2d2c6f0
bool EmergencyHappenings::IsDuplicate(const Instance& candidate, const Instance& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace GameCore::Reporting::Notification
