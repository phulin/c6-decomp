#include "xp2/GameEffects/Requirements/CityHasXPopulation.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b2830
const char * CityHasXPopulation::GetTypeName() {
    /* XP2 assembly
    0x23b2830: lea    rax,[rip+0xa61795]        # 2e13fcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x251c>
    0x23b2837: ret
    */
    xp2::unimplemented(0x23b2830);
}

// XP2 pending 0x23b2840
void CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b2840: ret
    */
    xp2::unimplemented(0x23b2840);
}

// XP2 pending 0x23b2980
// XP2 pending 0x23b29e0
CityHasXPopulation::~CityHasXPopulation() {
    /* XP2 assembly
    0x23b2980: push   r15
    0x23b2982: push   r14
    0x23b2984: push   rbx
    0x23b2985: mov    rbx,rdi
    0x23b2988: mov    rax,QWORD PTR [rip+0x17574f1]        # 3b09e80 <vtable for GameEffects::Requirements::CityHasXPopulation+0xd7e50>
    0x23b298f: add    rax,0x10
    0x23b2993: mov    QWORD PTR [rbx],rax
    0x23b2996: lea    r14,[rbx+0x90]
    0x23b299d: mov    rdi,r14
    0x23b29a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b29a5: mov    rdi,r14
    0x23b29a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b29ad: mov    rdi,rbx
    0x23b29b0: pop    rbx
    0x23b29b1: pop    r14
    0x23b29b3: pop    r15
    0x23b29b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b29ba: mov    r15,rax
    0x23b29bd: mov    rdi,r14
    0x23b29c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b29c5: mov    rdi,rbx
    0x23b29c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b29cd: mov    rdi,r15
    0x23b29d0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b29e0: push   rbx
    0x23b29e1: mov    rbx,rdi
    0x23b29e4: call   1e63d50 <GameEffects::Requirements::CityHasXPopulation::~CityHasXPopulation()@plt>
    0x23b29e9: mov    rdi,rbx
    0x23b29ec: pop    rbx
    0x23b29ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b2980);
}

} // namespace xp2::GameEffects::Requirements
