#include "GameCore/Map/Terrain/Desert.hpp"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df27f0
Desert::Desert() = default;

// Linux XP2 RVA 0x2df2830
Desert::~Desert() = default;

// XP2 pending 0x2df3110
AutoVariableString Desert::toString() const {
    /* XP2 assembly
    0x2df3110: push   rbp
    0x2df3111: push   r15
    0x2df3113: push   r14
    0x2df3115: push   r12
    0x2df3117: push   rbx
    0x2df3118: mov    rbp,rsi
    0x2df311b: mov    rbx,rdi
    0x2df311e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df3123: mov    esi,0x100
    0x2df3128: mov    rdi,rbx
    0x2df312b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df3130: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df3134: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df3138: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df313c: add    rbp,0x10
    0x2df3140: mov    rdi,rbp
    0x2df3143: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df3148: mov    rbp,rax
    0x2df314b: lea    rsi,[rip+0x1aa3fe]        # 2f9d550 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x320>
    0x2df3152: xor    eax,eax
    0x2df3154: mov    rdi,rbx
    0x2df3157: mov    edx,r14d
    0x2df315a: mov    ecx,r15d
    0x2df315d: mov    r8d,r12d
    0x2df3160: mov    r9,rbp
    0x2df3163: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df3168: mov    rax,rbx
    0x2df316b: pop    rbx
    0x2df316c: pop    r12
    0x2df316e: pop    r14
    0x2df3170: pop    r15
    0x2df3172: pop    rbp
    0x2df3173: ret
    0x2df3174: mov    rbp,rax
    0x2df3177: mov    rdi,rbx
    0x2df317a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df317f: mov    rdi,rbp
    0x2df3182: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df3110);
}

// Linux XP2 RVA 0x2df4910
Desert::Desert(Desert&&) = default;

// Linux XP2 RVA 0x2df4a70
Desert& Desert::operator=(Desert&&) = default;

// Linux XP2 RVA 0x2df7d00
Desert& Desert::operator=(const Desert&) = default;

// Linux XP2 RVA 0x2df7dc0
Desert::Desert(const Desert&) = default;

} // namespace GameCore::Map::Terrain
