#include "xp2/GameCore/Unit/Operations/XP2/BuildImprovement.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc2090
GameCore::UnitOperationTypes BuildImprovement::GetOperationType() {
    /* XP2 assembly
    0x2dc2090: push   r14
    0x2dc2092: push   rbx
    0x2dc2093: push   rax
    0x2dc2094: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc2099: mov    rbx,rax
    0x2dc209c: mov    rax,QWORD PTR [rbx]
    0x2dc209f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc20a6: call   1ec20d0 <GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash()@plt>
    0x2dc20ab: mov    rdi,rbx
    0x2dc20ae: mov    esi,eax
    0x2dc20b0: mov    rax,r14
    0x2dc20b3: add    rsp,0x8
    0x2dc20b7: pop    rbx
    0x2dc20b8: pop    r14
    0x2dc20ba: jmp    rax
    */
    xp2::unimplemented(0x2dc2090);
}

// XP2 pending 0x2dc3a10
BuildImprovement::~BuildImprovement() {
    /* XP2 assembly
    0x2dc3a10: push   rbx
    0x2dc3a11: mov    rbx,rdi
    0x2dc3a14: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc3a19: mov    rdi,rbx
    0x2dc3a1c: pop    rbx
    0x2dc3a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc3a10);
}

// XP2 pending 0x2dc2180
bool BuildImprovement::ClassParameters::Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const {
    /* XP2 assembly
    0x2dc2180: push   rax
    0x2dc2181: mov    rax,rsi
    0x2dc2184: mov    rcx,QWORD PTR [rax]
    0x2dc2187: mov    edx,DWORD PTR [rdi+0xc]
    0x2dc218a: mov    esi,0xcbcb6fb5
    0x2dc218f: mov    rdi,rax
    0x2dc2192: call   QWORD PTR [rcx+0x98]
    0x2dc2198: mov    al,0x1
    0x2dc219a: pop    rcx
    0x2dc219b: ret
    */
    xp2::unimplemented(0x2dc2180);
}

// XP2 pending 0x2dc21a0
xp2::Type<"AutoVariableString"> BuildImprovement::ClassParameters::toString() const {
    /* XP2 assembly
    0x2dc21a0: push   rbp
    0x2dc21a1: push   r14
    0x2dc21a3: push   rbx
    0x2dc21a4: mov    r14,rsi
    0x2dc21a7: mov    rbx,rdi
    0x2dc21aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dc21af: mov    esi,0x80
    0x2dc21b4: mov    rdi,rbx
    0x2dc21b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dc21bc: mov    ebp,DWORD PTR [r14+0xc]
    0x2dc21c0: mov    edi,ebp
    0x2dc21c2: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2dc21c7: mov    rcx,rax
    0x2dc21ca: mov    r8d,DWORD PTR [r14+0x8]
    0x2dc21ce: lea    rsi,[rip+0x1d2d8e]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2dc21d5: xor    eax,eax
    0x2dc21d7: mov    rdi,rbx
    0x2dc21da: mov    edx,ebp
    0x2dc21dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dc21e1: mov    rax,rbx
    0x2dc21e4: pop    rbx
    0x2dc21e5: pop    r14
    0x2dc21e7: pop    rbp
    0x2dc21e8: ret
    0x2dc21e9: mov    rbp,rax
    0x2dc21ec: mov    rdi,rbx
    0x2dc21ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dc21f4: mov    rdi,rbp
    0x2dc21f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dc21a0);
}

// XP2 pending 0x2dc3960
BuildImprovement::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2dc3960: push   rbx
    0x2dc3961: mov    rbx,rdi
    0x2dc3964: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2dc3969: mov    rax,QWORD PTR [rip+0xd5afe8]        # 3b1e958 <vtable for GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters+0x1b548>
    0x2dc3970: add    rax,0x10
    0x2dc3974: mov    QWORD PTR [rbx],rax
    0x2dc3977: pop    rbx
    0x2dc3978: ret
    */
    xp2::unimplemented(0x2dc3960);
}

// XP2 pending 0x2dc39f0
BuildImprovement::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2dc39f0: push   rbx
    0x2dc39f1: mov    rbx,rdi
    0x2dc39f4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2dc39f9: mov    rdi,rbx
    0x2dc39fc: pop    rbx
    0x2dc39fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc39f0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
