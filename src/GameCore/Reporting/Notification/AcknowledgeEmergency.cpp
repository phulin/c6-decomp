#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/AcknowledgeEmergency.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d28e10
AcknowledgeEmergency::AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28e10: push   rbx
    0x2d28e11: mov    rbx,rdi
    0x2d28e14: mov    esi,0x7dc3b971
    0x2d28e19: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d28e1e: mov    rax,QWORD PTR [rip+0xde060b]        # 3b09430 <vtable for GameCore::Reporting::Notification::AcknowledgeEmergency+0x14cd0>
    0x2d28e25: add    rax,0x10
    0x2d28e29: mov    QWORD PTR [rbx],rax
    0x2d28e2c: pop    rbx
    0x2d28e2d: ret
    */
    xp2::unimplemented(0x2d28e10);
}

// Linux XP2 RVA 0x2d28eb0
Instance AcknowledgeEmergency::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d28ed0
void AcknowledgeEmergency::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0x7dc3b971});
}

// XP2 pending 0x2d28fc0
AcknowledgeEmergency::~AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28fc0: push   rbx
    0x2d28fc1: mov    rbx,rdi
    0x2d28fc4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d28fc9: mov    rdi,rbx
    0x2d28fcc: pop    rbx
    0x2d28fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d28fc0);
}

} // namespace GameCore::Reporting::Notification
