#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/TechDiscovered.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d32070
TechDiscovered::TechDiscovered() {
    /* XP2 assembly
    0x2d32070: push   rbx
    0x2d32071: mov    rbx,rdi
    0x2d32074: mov    esi,0x715a6581
    0x2d32079: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d3207e: mov    rax,QWORD PTR [rip+0xdd81e3]        # 3b0a268 <vtable for GameCore::Reporting::Notification::TechDiscovered+0x13ad8>
    0x2d32085: add    rax,0x10
    0x2d32089: mov    QWORD PTR [rbx],rax
    0x2d3208c: pop    rbx
    0x2d3208d: ret
    */
    xp2::unimplemented(0x2d32070);
}

// Linux XP2 RVA 0x2d32100
Instance TechDiscovered::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    auto record = Instance::Create(pool, definition, player, true, request);
    record.duplicate_check = &IsDuplicate;
    return record;
}

// Linux XP2 RVA 0x2d32120
void TechDiscovered::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x715a6581});
}

// XP2 pending 0x2d321e0
TechDiscovered::~TechDiscovered() {
    /* XP2 assembly
    0x2d321e0: push   rbx
    0x2d321e1: mov    rbx,rdi
    0x2d321e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d321e9: mov    rdi,rbx
    0x2d321ec: pop    rbx
    0x2d321ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d321e0);
}

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Instance& candidate, const Instance& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace GameCore::Reporting::Notification
