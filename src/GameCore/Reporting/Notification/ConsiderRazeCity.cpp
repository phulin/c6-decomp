#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Reporting/Notification/ConsiderRazeCity.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2b710
ConsiderRazeCity::ConsiderRazeCity() {
    /* XP2 assembly
    0x2d2b710: push   rbx
    0x2d2b711: mov    rbx,rdi
    0x2d2b714: mov    esi,0xdac0133b
    0x2d2b719: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b71e: mov    rax,QWORD PTR [rip+0xdef65b]        # 3b1ad80 <vtable for GameCore::Reporting::Notification::ConsiderRazeCity+0x25440>
    0x2d2b725: add    rax,0x10
    0x2d2b729: mov    QWORD PTR [rbx],rax
    0x2d2b72c: pop    rbx
    0x2d2b72d: ret
    */
    xp2::unimplemented(0x2d2b710);
}

// Linux XP2 RVA 0x2d2b830
Instance ConsiderRazeCity::Create(const std::shared_ptr<PoolType>& pool,
    const Simulation::AutoDecision& definition, const Simulation::PlayerDecisions& player,
    const Simulation::NotificationRequest& request) {
    return Instance::Create(pool, definition, player, false, {.automatic = request.automatic});
}

// Linux XP2 RVA 0x2d2b850
void ConsiderRazeCity::Register(Manager& manager) {
    Simulation::Reporting::RegisterFactory(manager, &Create, {0xdac0133b});
}

// XP2 pending 0x2d2b910
ConsiderRazeCity::~ConsiderRazeCity() {
    /* XP2 assembly
    0x2d2b910: push   rbx
    0x2d2b911: mov    rbx,rdi
    0x2d2b914: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b919: mov    rdi,rbx
    0x2d2b91c: pop    rbx
    0x2d2b91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b910);
}

} // namespace GameCore::Reporting::Notification
