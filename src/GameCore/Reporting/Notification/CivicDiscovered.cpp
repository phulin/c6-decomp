#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/CivicDiscovered.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2a680
CivicDiscovered::CivicDiscovered() {
    /* XP2 assembly
    0x2d2a680: push   rbx
    0x2d2a681: mov    rbx,rdi
    0x2d2a684: mov    esi,0xb73826b0
    0x2d2a689: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a68e: mov    rax,QWORD PTR [rip+0xded1a3]        # 3b17838 <vtable for GameCore::Reporting::Notification::CivicDiscovered+0x22648>
    0x2d2a695: add    rax,0x10
    0x2d2a699: mov    QWORD PTR [rbx],rax
    0x2d2a69c: pop    rbx
    0x2d2a69d: ret
    */
    xp2::unimplemented(0x2d2a680);
}

// Linux XP2 RVA 0x2d2a710
Instance CivicDiscovered::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d2a730
void CivicDiscovered::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xb73826b0});
}

// XP2 pending 0x2d2a7f0
CivicDiscovered::~CivicDiscovered() {
    /* XP2 assembly
    0x2d2a7f0: push   rbx
    0x2d2a7f1: mov    rbx,rdi
    0x2d2a7f4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a7f9: mov    rdi,rbx
    0x2d2a7fc: pop    rbx
    0x2d2a7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a7f0);
}

// Linux XP2 RVA 0x2d2a6a0
bool CivicDiscovered::IsDuplicate(const Instance& candidate, const Instance& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace GameCore::Reporting::Notification
