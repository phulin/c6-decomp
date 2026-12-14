#include "xp2/GameCore/AI/Lists/Factory.hpp"

namespace xp2::GameCore::AI::Lists {

// XP2 pending 0x21c2b80
xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> Factory::MakeLeaderQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2b80: push   r15
    0x21c2b82: push   r14
    0x21c2b84: push   r13
    0x21c2b86: push   r12
    0x21c2b88: push   rbx
    0x21c2b89: sub    rsp,0x10
    0x21c2b8d: mov    r15,rcx
    0x21c2b90: mov    r12,rdx
    0x21c2b93: mov    rbx,rsi
    0x21c2b96: mov    r14,rdi
    0x21c2b99: lea    r13,[rsp+0x8]
    0x21c2b9e: mov    rdi,r13
    0x21c2ba1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2ba6: lea    rsi,[rip+0xc6faf2]        # 2e3269f <typeinfo name for GameCore::AI::UnitProduction+0x1f>
    0x21c2bad: xor    eax,eax
    0x21c2baf: mov    rdi,r13
    0x21c2bb2: mov    rdx,rbx
    0x21c2bb5: mov    rcx,r12
    0x21c2bb8: mov    r8,r15
    0x21c2bbb: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2bc0: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2bc5: mov    rdi,rax
    0x21c2bc8: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2bcd: mov    rbx,rax
    0x21c2bd0: mov    rax,QWORD PTR [rbx]
    0x21c2bd3: mov    r15,QWORD PTR [rax+0x18]
    0x21c2bd7: lea    rdi,[rsp+0x8]
    0x21c2bdc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2be1: mov    edx,0xffffffff
    0x21c2be6: mov    rdi,rbx
    0x21c2be9: mov    rsi,rax
    0x21c2bec: call   r15
    0x21c2bef: mov    QWORD PTR [r14],rax
    0x21c2bf2: lea    rdi,[rsp+0x8]
    0x21c2bf7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2bfc: mov    rax,r14
    0x21c2bff: add    rsp,0x10
    0x21c2c03: pop    rbx
    0x21c2c04: pop    r12
    0x21c2c06: pop    r13
    0x21c2c08: pop    r14
    0x21c2c0a: pop    r15
    0x21c2c0c: ret
    0x21c2c0d: jmp    21c2c0f
    0x21c2c0f: mov    rbx,rax
    0x21c2c12: lea    rdi,[rsp+0x8]
    0x21c2c17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2c1c: mov    rdi,rbx
    0x21c2c1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21c2b80);
}

// XP2 pending 0x21c2c30
xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> Factory::MakeCivilizationQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2c30: push   r15
    0x21c2c32: push   r14
    0x21c2c34: push   r13
    0x21c2c36: push   r12
    0x21c2c38: push   rbx
    0x21c2c39: sub    rsp,0x10
    0x21c2c3d: mov    r15,rcx
    0x21c2c40: mov    r12,rdx
    0x21c2c43: mov    rbx,rsi
    0x21c2c46: mov    r14,rdi
    0x21c2c49: lea    r13,[rsp+0x8]
    0x21c2c4e: mov    rdi,r13
    0x21c2c51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2c56: lea    rsi,[rip+0xc6fe70]        # 2e32acd <typeinfo name for GameCore::AI::UnitProduction+0x44d>
    0x21c2c5d: xor    eax,eax
    0x21c2c5f: mov    rdi,r13
    0x21c2c62: mov    rdx,rbx
    0x21c2c65: mov    rcx,r12
    0x21c2c68: mov    r8,r15
    0x21c2c6b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2c70: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2c75: mov    rdi,rax
    0x21c2c78: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2c7d: mov    rbx,rax
    0x21c2c80: mov    rax,QWORD PTR [rbx]
    0x21c2c83: mov    r15,QWORD PTR [rax+0x18]
    0x21c2c87: lea    rdi,[rsp+0x8]
    0x21c2c8c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2c91: mov    edx,0xffffffff
    0x21c2c96: mov    rdi,rbx
    0x21c2c99: mov    rsi,rax
    0x21c2c9c: call   r15
    0x21c2c9f: mov    QWORD PTR [r14],rax
    0x21c2ca2: lea    rdi,[rsp+0x8]
    0x21c2ca7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2cac: mov    rax,r14
    0x21c2caf: add    rsp,0x10
    0x21c2cb3: pop    rbx
    0x21c2cb4: pop    r12
    0x21c2cb6: pop    r13
    0x21c2cb8: pop    r14
    0x21c2cba: pop    r15
    0x21c2cbc: ret
    0x21c2cbd: jmp    21c2cbf
    0x21c2cbf: mov    rbx,rax
    0x21c2cc2: lea    rdi,[rsp+0x8]
    0x21c2cc7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2ccc: mov    rdi,rbx
    0x21c2ccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21c2c30);
}

// XP2 pending 0x21c2ce0
xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> Factory::MakeAgendaQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2ce0: push   r15
    0x21c2ce2: push   r14
    0x21c2ce4: push   r13
    0x21c2ce6: push   r12
    0x21c2ce8: push   rbx
    0x21c2ce9: sub    rsp,0x10
    0x21c2ced: mov    r15,rcx
    0x21c2cf0: mov    r12,rdx
    0x21c2cf3: mov    rbx,rsi
    0x21c2cf6: mov    r14,rdi
    0x21c2cf9: lea    r13,[rsp+0x8]
    0x21c2cfe: mov    rdi,r13
    0x21c2d01: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2d06: lea    rsi,[rip+0xc7000e]        # 2e32d1b <typeinfo name for GameCore::AI::UnitProduction+0x69b>
    0x21c2d0d: xor    eax,eax
    0x21c2d0f: mov    rdi,r13
    0x21c2d12: mov    rdx,rbx
    0x21c2d15: mov    rcx,r12
    0x21c2d18: mov    r8,r15
    0x21c2d1b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2d20: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2d25: mov    rdi,rax
    0x21c2d28: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2d2d: mov    rbx,rax
    0x21c2d30: mov    rax,QWORD PTR [rbx]
    0x21c2d33: mov    r15,QWORD PTR [rax+0x18]
    0x21c2d37: lea    rdi,[rsp+0x8]
    0x21c2d3c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2d41: mov    edx,0xffffffff
    0x21c2d46: mov    rdi,rbx
    0x21c2d49: mov    rsi,rax
    0x21c2d4c: call   r15
    0x21c2d4f: mov    QWORD PTR [r14],rax
    0x21c2d52: lea    rdi,[rsp+0x8]
    0x21c2d57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2d5c: mov    rax,r14
    0x21c2d5f: add    rsp,0x10
    0x21c2d63: pop    rbx
    0x21c2d64: pop    r12
    0x21c2d66: pop    r13
    0x21c2d68: pop    r14
    0x21c2d6a: pop    r15
    0x21c2d6c: ret
    0x21c2d6d: jmp    21c2d6f
    0x21c2d6f: mov    rbx,rax
    0x21c2d72: lea    rdi,[rsp+0x8]
    0x21c2d77: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2d7c: mov    rdi,rbx
    0x21c2d7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21c2ce0);
}

// XP2 pending 0x21c2d90
xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> Factory::MakeListQuery(const char * itemTable, const char * itemColumn, const char * systemName) {
    /* XP2 assembly
    0x21c2d90: push   r15
    0x21c2d92: push   r14
    0x21c2d94: push   r13
    0x21c2d96: push   r12
    0x21c2d98: push   rbx
    0x21c2d99: sub    rsp,0x10
    0x21c2d9d: mov    r15,rcx
    0x21c2da0: mov    r12,rdx
    0x21c2da3: mov    rbx,rsi
    0x21c2da6: mov    r14,rdi
    0x21c2da9: lea    r13,[rsp+0x8]
    0x21c2dae: mov    rdi,r13
    0x21c2db1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21c2db6: lea    rsi,[rip+0xc701a0]        # 2e32f5d <typeinfo name for GameCore::AI::UnitProduction+0x8dd>
    0x21c2dbd: xor    eax,eax
    0x21c2dbf: mov    rdi,r13
    0x21c2dc2: mov    rdx,rbx
    0x21c2dc5: mov    rcx,r12
    0x21c2dc8: mov    r8,r15
    0x21c2dcb: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21c2dd0: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x21c2dd5: mov    rdi,rax
    0x21c2dd8: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x21c2ddd: mov    rbx,rax
    0x21c2de0: mov    rax,QWORD PTR [rbx]
    0x21c2de3: mov    r15,QWORD PTR [rax+0x18]
    0x21c2de7: lea    rdi,[rsp+0x8]
    0x21c2dec: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21c2df1: mov    edx,0xffffffff
    0x21c2df6: mov    rdi,rbx
    0x21c2df9: mov    rsi,rax
    0x21c2dfc: call   r15
    0x21c2dff: mov    QWORD PTR [r14],rax
    0x21c2e02: lea    rdi,[rsp+0x8]
    0x21c2e07: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2e0c: mov    rax,r14
    0x21c2e0f: add    rsp,0x10
    0x21c2e13: pop    rbx
    0x21c2e14: pop    r12
    0x21c2e16: pop    r13
    0x21c2e18: pop    r14
    0x21c2e1a: pop    r15
    0x21c2e1c: ret
    0x21c2e1d: jmp    21c2e1f
    0x21c2e1f: mov    rbx,rax
    0x21c2e22: lea    rdi,[rsp+0x8]
    0x21c2e27: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21c2e2c: mov    rdi,rbx
    0x21c2e2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21c2d90);
}

} // namespace xp2::GameCore::AI::Lists
