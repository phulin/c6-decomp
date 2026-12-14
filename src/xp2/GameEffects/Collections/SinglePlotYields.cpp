#include "xp2/GameEffects/Collections/SinglePlotYields.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2342310
// XP2 pending 0x2342370
SinglePlotYields::~SinglePlotYields() {
    /* XP2 assembly
    0x2342310: push   r15
    0x2342312: push   r14
    0x2342314: push   rbx
    0x2342315: mov    rbx,rdi
    0x2342318: mov    rax,QWORD PTR [rip+0x17cb3a9]        # 3b0d6c8 <vtable for GameEffects::Collections::SinglePlotYields+0xe3ff0>
    0x234231f: add    rax,0x10
    0x2342323: mov    QWORD PTR [rbx],rax
    0x2342326: lea    r14,[rbx+0x68]
    0x234232a: mov    rdi,r14
    0x234232d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2342332: mov    rdi,r14
    0x2342335: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234233a: mov    rdi,rbx
    0x234233d: pop    rbx
    0x234233e: pop    r14
    0x2342340: pop    r15
    0x2342342: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2342347: mov    r15,rax
    0x234234a: mov    rdi,r14
    0x234234d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2342352: mov    rdi,rbx
    0x2342355: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234235a: mov    rdi,r15
    0x234235d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2342370: push   rbx
    0x2342371: mov    rbx,rdi
    0x2342374: call   1f47990 <GameEffects::Collections::SinglePlotYields::~SinglePlotYields()@plt>
    0x2342379: mov    rdi,rbx
    0x234237c: pop    rbx
    0x234237d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2342310);
}

// XP2 pending 0x2342390
const char * SinglePlotYields::GetTypeName() {
    /* XP2 assembly
    0x2342390: lea    rax,[rip+0xad1a79]        # 2e13e10 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2360>
    0x2342397: ret
    */
    xp2::unimplemented(0x2342390);
}

// XP2 pending 0x23423a0
void SinglePlotYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23423a0: ret
    */
    xp2::unimplemented(0x23423a0);
}

// XP2 pending 0x2465240
SinglePlotYields::SinglePlotYields() {
    /* XP2 assembly
    0x2465240: push   r14
    0x2465242: push   rbx
    0x2465243: push   rax
    0x2465244: mov    rbx,rdi
    0x2465247: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246524c: mov    rax,QWORD PTR [rip+0x16a8475]        # 3b0d6c8 <vtable for GameEffects::Collections::SinglePlotYields+0xe3ff0>
    0x2465253: add    rax,0x10
    0x2465257: mov    QWORD PTR [rbx],rax
    0x246525a: lea    rdi,[rbx+0x68]
    0x246525e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2465263: add    rsp,0x8
    0x2465267: pop    rbx
    0x2465268: pop    r14
    0x246526a: ret
    0x246526b: mov    r14,rax
    0x246526e: mov    rdi,rbx
    0x2465271: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2465276: mov    rdi,r14
    0x2465279: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2465240);
}

} // namespace xp2::GameEffects::Collections
