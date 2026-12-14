#include "xp2/GameCore/Map/Feature/FeatureYields.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9890
xp2::Type<"AutoVariableString"> FeatureYields::toString() const {
    /* XP2 assembly
    0x2dd9890: push   r14
    0x2dd9892: push   rbx
    0x2dd9893: push   rax
    0x2dd9894: mov    r14,rsi
    0x2dd9897: mov    rbx,rdi
    0x2dd989a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd989f: mov    esi,0x100
    0x2dd98a4: mov    rdi,rbx
    0x2dd98a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd98ac: mov    edx,DWORD PTR [r14]
    0x2dd98af: lea    rsi,[rip+0x140589]        # 2f19e3f <typeinfo name for std::__1::__function::__base<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>+0x2cf>
    0x2dd98b6: xor    eax,eax
    0x2dd98b8: mov    rdi,rbx
    0x2dd98bb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd98c0: mov    rax,rbx
    0x2dd98c3: add    rsp,0x8
    0x2dd98c7: pop    rbx
    0x2dd98c8: pop    r14
    0x2dd98ca: ret
    0x2dd98cb: mov    r14,rax
    0x2dd98ce: mov    rdi,rbx
    0x2dd98d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd98d6: mov    rdi,r14
    0x2dd98d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd9890);
}

// XP2 pending 0x2de1480
FeatureYields::~FeatureYields() {
    /* XP2 assembly
    0x2de1480: add    rdi,0x8
    0x2de1484: jmp    1f7bab0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2de1480);
}

// XP2 pending 0x2de18c0
FeatureYields::FeatureYields(GameCore::Map::Feature::FeatureYields &&) {
    /* XP2 assembly
    0x2de18c0: mov    eax,DWORD PTR [rsi]
    0x2de18c2: mov    DWORD PTR [rdi],eax
    0x2de18c4: add    rdi,0x8
    0x2de18c8: add    rsi,0x8
    0x2de18cc: jmp    1e55700 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::vector(eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&&)@plt>
    */
    xp2::unimplemented(0x2de18c0);
}

// XP2 pending 0x2de1b30
FeatureYields::FeatureYields() {
    /* XP2 assembly
    0x2de1b30: add    rdi,0x8
    0x2de1b34: jmp    1f578b0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x2de1b30);
}

// XP2 pending 0x2de1c80
GameCore::Map::Feature::FeatureYields & FeatureYields::operator=(GameCore::Map::Feature::FeatureYields &&) {
    /* XP2 assembly
    0x2de1c80: push   rbx
    0x2de1c81: mov    rbx,rdi
    0x2de1c84: mov    eax,DWORD PTR [rsi]
    0x2de1c86: mov    DWORD PTR [rbx],eax
    0x2de1c88: lea    rdi,[rbx+0x8]
    0x2de1c8c: add    rsi,0x8
    0x2de1c90: call   1f85b40 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&&)@plt>
    0x2de1c95: mov    rax,rbx
    0x2de1c98: pop    rbx
    0x2de1c99: ret
    */
    xp2::unimplemented(0x2de1c80);
}

} // namespace xp2::GameCore::Map::Feature
