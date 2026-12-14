#include "c6/requirements/requirements_plot_near_capital.hpp"
#include "GameEffects/type_info.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x238e890
void PlotNearCapital::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if distance between plot and capital is within a certain hex range.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Argument("MinDistance")
        .ArgumentType("int")
        .DefaultValue("0")
        .IsRequired();
    info.Argument("MaxDistance")
        .ArgumentType("int")
        .DefaultValue("999")
        .IsRequired();
}

// XP2 pending 0x238e930
// XP2 pending 0x238e990
void PlotNearCapital::Destruct() {
    /* XP2 assembly
    0x238e930: push   r15
    0x238e932: push   r14
    0x238e934: push   rbx
    0x238e935: mov    rbx,rdi
    0x238e938: mov    rax,QWORD PTR [rip+0x1792dc9]        # 3b21708 <vtable for GameEffects::Requirements::PlotNearCapital+0xf28a8>
    0x238e93f: add    rax,0x10
    0x238e943: mov    QWORD PTR [rbx],rax
    0x238e946: lea    r14,[rbx+0xa8]
    0x238e94d: mov    rdi,r14
    0x238e950: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e955: mov    rdi,r14
    0x238e958: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e95d: mov    rdi,rbx
    0x238e960: pop    rbx
    0x238e961: pop    r14
    0x238e963: pop    r15
    0x238e965: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e96a: mov    r15,rax
    0x238e96d: mov    rdi,r14
    0x238e970: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e975: mov    rdi,rbx
    0x238e978: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e97d: mov    rdi,r15
    0x238e980: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238e990: push   rbx
    0x238e991: mov    rbx,rdi
    0x238e994: call   1f08bd0 <GameEffects::Requirements::PlotNearCapital::~PlotNearCapital()@plt>
    0x238e999: mov    rdi,rbx
    0x238e99c: pop    rbx
    0x238e99d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x238e930);
}

} // namespace c6::requirements
