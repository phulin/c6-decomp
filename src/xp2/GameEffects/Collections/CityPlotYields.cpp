#include "xp2/GameEffects/Collections/CityPlotYields.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x233f7b0
// XP2 pending 0x233f810
CityPlotYields::~CityPlotYields() {
    /* XP2 assembly
    0x233f7b0: push   r15
    0x233f7b2: push   r14
    0x233f7b4: push   rbx
    0x233f7b5: mov    rbx,rdi
    0x233f7b8: mov    rax,QWORD PTR [rip+0x17c8e41]        # 3b08600 <vtable for GameEffects::Collections::CityPlotYields+0xdf558>
    0x233f7bf: add    rax,0x10
    0x233f7c3: mov    QWORD PTR [rbx],rax
    0x233f7c6: lea    r14,[rbx+0x68]
    0x233f7ca: mov    rdi,r14
    0x233f7cd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x233f7d2: mov    rdi,r14
    0x233f7d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f7da: mov    rdi,rbx
    0x233f7dd: pop    rbx
    0x233f7de: pop    r14
    0x233f7e0: pop    r15
    0x233f7e2: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f7e7: mov    r15,rax
    0x233f7ea: mov    rdi,r14
    0x233f7ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x233f7f2: mov    rdi,rbx
    0x233f7f5: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x233f7fa: mov    rdi,r15
    0x233f7fd: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x233f810: push   rbx
    0x233f811: mov    rbx,rdi
    0x233f814: call   1f578e0 <GameEffects::Collections::CityPlotYields::~CityPlotYields()@plt>
    0x233f819: mov    rdi,rbx
    0x233f81c: pop    rbx
    0x233f81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x233f7b0);
}

// XP2 pending 0x233f830
const char * CityPlotYields::GetTypeName() {
    /* XP2 assembly
    0x233f830: lea    rax,[rip+0xad448f]        # 2e13cc6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2216>
    0x233f837: ret
    */
    xp2::unimplemented(0x233f830);
}

// XP2 pending 0x233f840
void CityPlotYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x233f840: ret
    */
    xp2::unimplemented(0x233f840);
}

// XP2 pending 0x245c440
CityPlotYields::CityPlotYields() {
    /* XP2 assembly
    0x245c440: push   r14
    0x245c442: push   rbx
    0x245c443: push   rax
    0x245c444: mov    rbx,rdi
    0x245c447: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x245c44c: mov    rax,QWORD PTR [rip+0x16ac1ad]        # 3b08600 <vtable for GameEffects::Collections::CityPlotYields+0xdf558>
    0x245c453: add    rax,0x10
    0x245c457: mov    QWORD PTR [rbx],rax
    0x245c45a: lea    rdi,[rbx+0x60]
    0x245c45e: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x245c463: lea    rdi,[rbx+0x68]
    0x245c467: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x245c46c: add    rsp,0x8
    0x245c470: pop    rbx
    0x245c471: pop    r14
    0x245c473: ret
    0x245c474: mov    r14,rax
    0x245c477: mov    rdi,rbx
    0x245c47a: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x245c47f: mov    rdi,r14
    0x245c482: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x245c440);
}

} // namespace xp2::GameEffects::Collections
