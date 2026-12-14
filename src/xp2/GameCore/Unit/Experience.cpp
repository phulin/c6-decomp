#include "xp2/GameCore/Unit/Experience.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x2c180e0
Experience::~Experience() {
    /* XP2 assembly
    0x2c180e0: push   rbx
    0x2c180e1: mov    rbx,rdi
    0x2c180e4: lea    rdi,[rbx+0x30]
    0x2c180e8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c180ed: lea    rdi,[rbx+0x20]
    0x2c180f1: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2c180f6: mov    rdi,rbx
    0x2c180f9: pop    rbx
    0x2c180fa: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x2c180e0);
}

// XP2 pending 0x2c18dd0
xp2::Type<"AutoVariableString"> Experience::toString() const {
    /* XP2 assembly
    0x2c18dd0: push   rbp
    0x2c18dd1: push   r15
    0x2c18dd3: push   r14
    0x2c18dd5: push   r13
    0x2c18dd7: push   r12
    0x2c18dd9: push   rbx
    0x2c18dda: sub    rsp,0x28
    0x2c18dde: mov    r15,rsi
    0x2c18de1: mov    r14,rdi
    0x2c18de4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c18de9: mov    esi,0x200
    0x2c18dee: mov    rdi,r14
    0x2c18df1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c18df6: movzx  eax,BYTE PTR [r15+0x8]
    0x2c18dfb: mov    DWORD PTR [rsp+0xc],eax
    0x2c18dff: movzx  eax,BYTE PTR [r15+0x9]
    0x2c18e04: mov    DWORD PTR [rsp+0x8],eax
    0x2c18e08: movzx  r13d,BYTE PTR [r15+0xa]
    0x2c18e0d: mov    ebp,DWORD PTR [r15+0xc]
    0x2c18e11: mov    eax,DWORD PTR [r15+0x10]
    0x2c18e15: mov    QWORD PTR [rsp+0x20],rax
    0x2c18e1a: mov    eax,DWORD PTR [r15+0x14]
    0x2c18e1e: mov    QWORD PTR [rsp+0x18],rax
    0x2c18e23: mov    eax,DWORD PTR [r15+0x18]
    0x2c18e27: mov    QWORD PTR [rsp+0x10],rax
    0x2c18e2c: lea    rdi,[r15+0x28]
    0x2c18e30: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2c18e35: movss  DWORD PTR [rsp+0x4],xmm0
    0x2c18e3b: lea    rdi,[r15+0x2c]
    0x2c18e3f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c18e44: mov    r12d,eax
    0x2c18e47: lea    rdi,[r15+0x20]
    0x2c18e4b: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2c18e50: mov    rbx,rax
    0x2c18e53: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2c18e59: cvtss2sd xmm0,xmm0
    0x2c18e5d: sub    rsp,0x8
    0x2c18e61: lea    rsi,[rip+0x35810c]        # 2f70f74 <Serialization::CurrentVersion+0x4>
    0x2c18e68: mov    al,0x1
    0x2c18e6a: mov    rdi,r14
    0x2c18e6d: mov    edx,DWORD PTR [rsp+0x14]
    0x2c18e71: mov    ecx,DWORD PTR [rsp+0x10]
    0x2c18e75: mov    r8d,r13d
    0x2c18e78: mov    r9d,ebp
    0x2c18e7b: push   rbx
    0x2c18e7c: push   r12
    0x2c18e7e: push   QWORD PTR [rsp+0x28]
    0x2c18e82: push   QWORD PTR [rsp+0x38]
    0x2c18e86: push   QWORD PTR [rsp+0x48]
    0x2c18e8a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c18e8f: add    rsp,0x30
    0x2c18e93: add    r15,0x30
    0x2c18e97: mov    rdi,r15
    0x2c18e9a: call   1e5cd30 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c18e9f: mov    rbx,rax
    0x2c18ea2: mov    rdi,r15
    0x2c18ea5: call   1e1da40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c18eaa: cmp    rbx,rax
    0x2c18ead: je     2c18ef9
    0x2c18eaf: lea    r12,[rip+0x2d3ff8]        # 2eeceae <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x64e>
    0x2c18eb6: lea    r13,[rip+0x2138a7]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2c18ebd: nop    DWORD PTR [rax]
    0x2c18ec0: mov    rdi,r15
    0x2c18ec3: call   1e5cd30 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c18ec8: cmp    rbx,rax
    0x2c18ecb: je     2c18ed8
    0x2c18ecd: mov    rdi,r14
    0x2c18ed0: mov    rsi,r13
    0x2c18ed3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2c18ed8: movzx  edx,BYTE PTR [rbx]
    0x2c18edb: xor    eax,eax
    0x2c18edd: mov    rdi,r14
    0x2c18ee0: mov    rsi,r12
    0x2c18ee3: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2c18ee8: add    rbx,0x1
    0x2c18eec: mov    rdi,r15
    0x2c18eef: call   1e1da40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c18ef4: cmp    rbx,rax
    0x2c18ef7: jne    2c18ec0
    0x2c18ef9: lea    rsi,[rip+0x27ceba]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2c18f00: mov    rdi,r14
    0x2c18f03: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2c18f08: mov    rax,r14
    0x2c18f0b: add    rsp,0x28
    0x2c18f0f: pop    rbx
    0x2c18f10: pop    r12
    0x2c18f12: pop    r13
    0x2c18f14: pop    r14
    0x2c18f16: pop    r15
    0x2c18f18: pop    rbp
    0x2c18f19: ret
    0x2c18f1a: jmp    2c18f1c
    0x2c18f1c: mov    rbx,rax
    0x2c18f1f: mov    rdi,r14
    0x2c18f22: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c18f27: mov    rdi,rbx
    0x2c18f2a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c18dd0);
}

// XP2 pending 0x2c3b410
GameCore::Unit::Experience & Experience::operator=(const GameCore::Unit::Experience &) {
    /* XP2 assembly
    0x2c3b410: push   r14
    0x2c3b412: push   rbx
    0x2c3b413: push   rax
    0x2c3b414: mov    r14,rsi
    0x2c3b417: mov    rbx,rdi
    0x2c3b41a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c3b41f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x2c3b424: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2c3b428: mov    eax,DWORD PTR [r14+0x18]
    0x2c3b42c: mov    DWORD PTR [rbx+0x18],eax
    0x2c3b42f: lea    rdi,[rbx+0x20]
    0x2c3b433: lea    rsi,[r14+0x20]
    0x2c3b437: call   1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2c3b43c: lea    rdi,[rbx+0x28]
    0x2c3b440: lea    rsi,[r14+0x28]
    0x2c3b444: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c3b449: lea    rdi,[rbx+0x2c]
    0x2c3b44d: lea    rsi,[r14+0x2c]
    0x2c3b451: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c3b456: lea    rdi,[rbx+0x30]
    0x2c3b45a: lea    rsi,[r14+0x30]
    0x2c3b45e: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c3b463: mov    eax,DWORD PTR [r14+0x48]
    0x2c3b467: mov    DWORD PTR [rbx+0x48],eax
    0x2c3b46a: mov    rax,rbx
    0x2c3b46d: add    rsp,0x8
    0x2c3b471: pop    rbx
    0x2c3b472: pop    r14
    0x2c3b474: ret
    */
    xp2::unimplemented(0x2c3b410);
}

} // namespace xp2::GameCore::Unit
