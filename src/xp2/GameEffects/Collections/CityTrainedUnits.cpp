#include "xp2/GameEffects/Collections/CityTrainedUnits.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239b6f0
// XP2 pending 0x239b750
CityTrainedUnits::~CityTrainedUnits() {
    /* XP2 assembly
    0x239b6f0: push   r15
    0x239b6f2: push   r14
    0x239b6f4: push   rbx
    0x239b6f5: mov    rbx,rdi
    0x239b6f8: mov    rax,QWORD PTR [rip+0x1772cf9]        # 3b0e3f8 <vtable for GameEffects::Collections::CityTrainedUnits+0xdd7f8>
    0x239b6ff: add    rax,0x10
    0x239b703: mov    QWORD PTR [rbx],rax
    0x239b706: lea    r14,[rbx+0x58]
    0x239b70a: mov    rdi,r14
    0x239b70d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239b712: mov    rdi,r14
    0x239b715: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b71a: mov    rdi,rbx
    0x239b71d: pop    rbx
    0x239b71e: pop    r14
    0x239b720: pop    r15
    0x239b722: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b727: mov    r15,rax
    0x239b72a: mov    rdi,r14
    0x239b72d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239b732: mov    rdi,rbx
    0x239b735: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239b73a: mov    rdi,r15
    0x239b73d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239b750: push   rbx
    0x239b751: mov    rbx,rdi
    0x239b754: call   1e4c640 <GameEffects::Collections::CityTrainedUnits::~CityTrainedUnits()@plt>
    0x239b759: mov    rdi,rbx
    0x239b75c: pop    rbx
    0x239b75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239b6f0);
}

// XP2 pending 0x239b780
void CityTrainedUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239b780: ret
    */
    xp2::unimplemented(0x239b780);
}

// XP2 pending 0x2566960
CityTrainedUnits::CityTrainedUnits() {
    /* XP2 assembly
    0x2566960: push   r14
    0x2566962: push   rbx
    0x2566963: push   rax
    0x2566964: mov    rbx,rdi
    0x2566967: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x256696c: mov    rax,QWORD PTR [rip+0x15a7a85]        # 3b0e3f8 <vtable for GameEffects::Collections::CityTrainedUnits+0xdd7f8>
    0x2566973: add    rax,0x10
    0x2566977: mov    QWORD PTR [rbx],rax
    0x256697a: lea    rdi,[rbx+0x58]
    0x256697e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2566983: add    rsp,0x8
    0x2566987: pop    rbx
    0x2566988: pop    r14
    0x256698a: ret
    0x256698b: mov    r14,rax
    0x256698e: mov    rdi,rbx
    0x2566991: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2566996: mov    rdi,r14
    0x2566999: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2566960);
}

} // namespace xp2::GameEffects::Collections
