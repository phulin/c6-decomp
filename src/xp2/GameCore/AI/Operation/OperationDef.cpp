#include "xp2/GameCore/AI/Operation/OperationDef.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x21591e0
OperationDef::~OperationDef() {
    /* XP2 assembly
    0x21591e0: push   rbx
    0x21591e1: mov    rbx,rdi
    0x21591e4: lea    rdi,[rbx+0x48]
    0x21591e8: call   1e40e70 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21591ed: lea    rdi,[rbx+0x38]
    0x21591f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21591f6: lea    rdi,[rbx+0x18]
    0x21591fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21591ff: lea    rdi,[rbx+0x10]
    0x2159203: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2159208: lea    rdi,[rbx+0x8]
    0x215920c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2159211: mov    rdi,rbx
    0x2159214: pop    rbx
    0x2159215: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x21591e0);
}

// XP2 pending 0x215cbc0
xp2::Type<"AutoVariableString"> OperationDef::toString() const {
    /* XP2 assembly
    0x215cbc0: push   r14
    0x215cbc2: push   rbx
    0x215cbc3: push   rax
    0x215cbc4: mov    r14,rsi
    0x215cbc7: mov    rbx,rdi
    0x215cbca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cbcf: mov    esi,0x40
    0x215cbd4: mov    rdi,rbx
    0x215cbd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cbdc: mov    rdi,r14
    0x215cbdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215cbe4: mov    rcx,rax
    0x215cbe7: lea    rsi,[rip+0xccf8b4]        # 2e2c4a2 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x42>
    0x215cbee: xor    eax,eax
    0x215cbf0: mov    rdi,rbx
    0x215cbf3: mov    rdx,rcx
    0x215cbf6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cbfb: mov    rax,rbx
    0x215cbfe: add    rsp,0x8
    0x215cc02: pop    rbx
    0x215cc03: pop    r14
    0x215cc05: ret
    0x215cc06: mov    r14,rax
    0x215cc09: mov    rdi,rbx
    0x215cc0c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cc11: mov    rdi,r14
    0x215cc14: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cbc0);
}

// XP2 pending 0x215cec0
OperationDef::OperationDef() {
    /* XP2 assembly
    0x215cec0: push   rbp
    0x215cec1: push   r15
    0x215cec3: push   r14
    0x215cec5: push   r13
    0x215cec7: push   r12
    0x215cec9: push   rbx
    0x215ceca: push   rax
    0x215cecb: mov    rbx,rdi
    0x215cece: xor    esi,esi
    0x215ced0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215ced5: lea    r14,[rbx+0x8]
    0x215ced9: mov    rdi,r14
    0x215cedc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cee1: lea    r15,[rbx+0x10]
    0x215cee5: mov    rdi,r15
    0x215cee8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215ceed: lea    r12,[rbx+0x18]
    0x215cef1: mov    rdi,r12
    0x215cef4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cef9: movaps xmm0,XMMWORD PTR [rip+0xccf360]        # 2e2c260 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0x80>
    0x215cf00: movups XMMWORD PTR [rbx+0x20],xmm0
    0x215cf04: mov    BYTE PTR [rbx+0x30],0x1
    0x215cf08: lea    rbp,[rbx+0x38]
    0x215cf0c: xor    esi,esi
    0x215cf0e: mov    rdi,rbp
    0x215cf11: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215cf16: mov    DWORD PTR [rbx+0x40],0x3
    0x215cf1d: lea    rdi,[rbx+0x48]
    0x215cf21: call   1eedac0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215cf26: xorps  xmm0,xmm0
    0x215cf29: movups XMMWORD PTR [rbx+0x69],xmm0
    0x215cf2d: movups XMMWORD PTR [rbx+0x60],xmm0
    0x215cf31: add    rsp,0x8
    0x215cf35: pop    rbx
    0x215cf36: pop    r12
    0x215cf38: pop    r13
    0x215cf3a: pop    r14
    0x215cf3c: pop    r15
    0x215cf3e: pop    rbp
    0x215cf3f: ret
    0x215cf40: mov    r13,rax
    0x215cf43: mov    rdi,rbp
    0x215cf46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf4b: jmp    215cf50
    0x215cf4d: mov    r13,rax
    0x215cf50: mov    rdi,r12
    0x215cf53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf58: jmp    215cf5d
    0x215cf5a: mov    r13,rax
    0x215cf5d: mov    rdi,r15
    0x215cf60: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf65: jmp    215cf6a
    0x215cf67: mov    r13,rax
    0x215cf6a: mov    rdi,r14
    0x215cf6d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf72: jmp    215cf77
    0x215cf74: mov    r13,rax
    0x215cf77: mov    rdi,rbx
    0x215cf7a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215cf7f: mov    rdi,r13
    0x215cf82: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cec0);
}

// XP2 pending 0x215cf90
OperationDef::OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName) {
    /* XP2 assembly
    0x215cf90: push   rbp
    0x215cf91: push   r15
    0x215cf93: push   r14
    0x215cf95: push   r13
    0x215cf97: push   r12
    0x215cf99: push   rbx
    0x215cf9a: sub    rsp,0x18
    0x215cf9e: mov    r13,r8
    0x215cfa1: mov    r15d,ecx
    0x215cfa4: mov    r14d,edx
    0x215cfa7: mov    rbx,rdi
    0x215cfaa: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215cfaf: lea    rbp,[rbx+0x8]
    0x215cfb3: mov    rdi,rbp
    0x215cfb6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfbb: mov    QWORD PTR [rsp+0x10],rbp
    0x215cfc0: lea    rbp,[rbx+0x10]
    0x215cfc4: mov    rdi,rbp
    0x215cfc7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfcc: mov    QWORD PTR [rsp+0x8],rbp
    0x215cfd1: lea    r12,[rbx+0x18]
    0x215cfd5: mov    rdi,r12
    0x215cfd8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215cfdd: mov    DWORD PTR [rbx+0x20],r14d
    0x215cfe1: mov    DWORD PTR [rbx+0x24],0xffffffff
    0x215cfe8: mov    DWORD PTR [rbx+0x28],r15d
    0x215cfec: mov    DWORD PTR [rbx+0x2c],0x0
    0x215cff3: mov    BYTE PTR [rbx+0x30],0x1
    0x215cff7: lea    rbp,[rbx+0x38]
    0x215cffb: mov    rdi,rbp
    0x215cffe: mov    rsi,r13
    0x215d001: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x215d006: mov    DWORD PTR [rbx+0x40],0x3
    0x215d00d: lea    rdi,[rbx+0x48]
    0x215d011: call   1eedac0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215d016: xorps  xmm0,xmm0
    0x215d019: movups XMMWORD PTR [rbx+0x69],xmm0
    0x215d01d: movups XMMWORD PTR [rbx+0x60],xmm0
    0x215d021: add    rsp,0x18
    0x215d025: pop    rbx
    0x215d026: pop    r12
    0x215d028: pop    r13
    0x215d02a: pop    r14
    0x215d02c: pop    r15
    0x215d02e: pop    rbp
    0x215d02f: ret
    0x215d030: mov    r13,rax
    0x215d033: mov    rdi,rbp
    0x215d036: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d03b: jmp    215d040
    0x215d03d: mov    r13,rax
    0x215d040: mov    rdi,r12
    0x215d043: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d048: jmp    215d04d
    0x215d04a: mov    r13,rax
    0x215d04d: mov    rdi,QWORD PTR [rsp+0x8]
    0x215d052: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d057: jmp    215d05c
    0x215d059: mov    r13,rax
    0x215d05c: mov    rdi,QWORD PTR [rsp+0x10]
    0x215d061: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d066: jmp    215d06b
    0x215d068: mov    r13,rax
    0x215d06b: mov    rdi,rbx
    0x215d06e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d073: mov    rdi,r13
    0x215d076: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cf90);
}

// XP2 pending 0x215d080
OperationDef::OperationDef(const GameCore::AI::Operation::OperationDef & rhs) {
    /* XP2 assembly
    0x215d080: push   rbp
    0x215d081: push   r15
    0x215d083: push   r14
    0x215d085: push   r13
    0x215d087: push   r12
    0x215d089: push   rbx
    0x215d08a: push   rax
    0x215d08b: mov    rbx,rsi
    0x215d08e: mov    r12,rdi
    0x215d091: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215d096: lea    r14,[r12+0x8]
    0x215d09b: mov    rdi,r14
    0x215d09e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0a3: lea    r15,[r12+0x10]
    0x215d0a8: mov    rdi,r15
    0x215d0ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0b0: lea    r13,[r12+0x18]
    0x215d0b5: mov    rdi,r13
    0x215d0b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x215d0bd: mov    eax,DWORD PTR [rbx+0x20]
    0x215d0c0: mov    DWORD PTR [r12+0x20],eax
    0x215d0c5: mov    eax,DWORD PTR [rbx+0x24]
    0x215d0c8: mov    DWORD PTR [r12+0x24],eax
    0x215d0cd: mov    eax,DWORD PTR [rbx+0x28]
    0x215d0d0: mov    DWORD PTR [r12+0x28],eax
    0x215d0d5: mov    eax,DWORD PTR [rbx+0x2c]
    0x215d0d8: mov    DWORD PTR [r12+0x2c],eax
    0x215d0dd: mov    al,BYTE PTR [rbx+0x30]
    0x215d0e0: mov    BYTE PTR [r12+0x30],al
    0x215d0e5: lea    rbp,[r12+0x38]
    0x215d0ea: lea    rsi,[rbx+0x38]
    0x215d0ee: mov    rdi,rbp
    0x215d0f1: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215d0f6: mov    eax,DWORD PTR [rbx+0x40]
    0x215d0f9: mov    DWORD PTR [r12+0x40],eax
    0x215d0fe: lea    rdi,[r12+0x48]
    0x215d103: lea    rsi,[rbx+0x48]
    0x215d107: call   1ee4a80 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215d10c: mov    eax,DWORD PTR [rbx+0x60]
    0x215d10f: mov    DWORD PTR [r12+0x60],eax
    0x215d114: mov    eax,DWORD PTR [rbx+0x64]
    0x215d117: mov    DWORD PTR [r12+0x64],eax
    0x215d11c: mov    eax,DWORD PTR [rbx+0x68]
    0x215d11f: mov    DWORD PTR [r12+0x68],eax
    0x215d124: mov    eax,DWORD PTR [rbx+0x6c]
    0x215d127: mov    DWORD PTR [r12+0x6c],eax
    0x215d12c: mov    eax,DWORD PTR [rbx+0x70]
    0x215d12f: mov    DWORD PTR [r12+0x70],eax
    0x215d134: mov    eax,DWORD PTR [rbx+0x74]
    0x215d137: mov    DWORD PTR [r12+0x74],eax
    0x215d13c: mov    al,BYTE PTR [rbx+0x78]
    0x215d13f: mov    BYTE PTR [r12+0x78],al
    0x215d144: add    rsp,0x8
    0x215d148: pop    rbx
    0x215d149: pop    r12
    0x215d14b: pop    r13
    0x215d14d: pop    r14
    0x215d14f: pop    r15
    0x215d151: pop    rbp
    0x215d152: ret
    0x215d153: mov    rbx,rax
    0x215d156: mov    rdi,rbp
    0x215d159: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d15e: jmp    215d163
    0x215d160: mov    rbx,rax
    0x215d163: mov    rdi,r13
    0x215d166: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d16b: jmp    215d170
    0x215d16d: mov    rbx,rax
    0x215d170: mov    rdi,r15
    0x215d173: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d178: jmp    215d17d
    0x215d17a: mov    rbx,rax
    0x215d17d: mov    rdi,r14
    0x215d180: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d185: jmp    215d18a
    0x215d187: mov    rbx,rax
    0x215d18a: mov    rdi,r12
    0x215d18d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x215d192: mov    rdi,rbx
    0x215d195: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215d080);
}

// XP2 pending 0x2169ab0
GameCore::AI::Operation::OperationDef & OperationDef::operator=(const GameCore::AI::Operation::OperationDef &) {
    /* XP2 assembly
    0x2169ab0: push   r14
    0x2169ab2: push   rbx
    0x2169ab3: push   rax
    0x2169ab4: mov    r14,rsi
    0x2169ab7: mov    rbx,rdi
    0x2169aba: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169abf: lea    rdi,[rbx+0x8]
    0x2169ac3: lea    rsi,[r14+0x8]
    0x2169ac7: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169acc: lea    rdi,[rbx+0x10]
    0x2169ad0: lea    rsi,[r14+0x10]
    0x2169ad4: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169ad9: lea    rdi,[rbx+0x18]
    0x2169add: lea    rsi,[r14+0x18]
    0x2169ae1: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169ae6: movups xmm0,XMMWORD PTR [r14+0x20]
    0x2169aeb: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2169aef: mov    al,BYTE PTR [r14+0x30]
    0x2169af3: mov    BYTE PTR [rbx+0x30],al
    0x2169af6: lea    rdi,[rbx+0x38]
    0x2169afa: lea    rsi,[r14+0x38]
    0x2169afe: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2169b03: mov    eax,DWORD PTR [r14+0x40]
    0x2169b07: mov    DWORD PTR [rbx+0x40],eax
    0x2169b0a: lea    rdi,[rbx+0x48]
    0x2169b0e: lea    rsi,[r14+0x48]
    0x2169b12: call   1f416a0 <Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2169b17: movups xmm0,XMMWORD PTR [r14+0x60]
    0x2169b1c: movups xmm1,XMMWORD PTR [r14+0x70]
    0x2169b21: movups XMMWORD PTR [rbx+0x60],xmm0
    0x2169b25: movups XMMWORD PTR [rbx+0x70],xmm1
    0x2169b29: mov    rax,rbx
    0x2169b2c: add    rsp,0x8
    0x2169b30: pop    rbx
    0x2169b31: pop    r14
    0x2169b33: ret
    */
    xp2::unimplemented(0x2169ab0);
}

} // namespace xp2::GameCore::AI::Operation
