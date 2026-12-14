#include "xp2/GameCore/Map/Feature/NaturalWonderVolcano.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9810
// XP2 pending 0x2dd9a60
NaturalWonderVolcano::~NaturalWonderVolcano() {
    /* XP2 assembly
    0x2dd9810: push   rbx
    0x2dd9811: mov    rbx,rdi
    0x2dd9814: mov    rax,QWORD PTR [rip+0xd313ed]        # 3b0ac08 <vtable for GameCore::Map::Feature::NaturalWonderVolcano+0x5f90>
    0x2dd981b: add    rax,0x10
    0x2dd981f: mov    QWORD PTR [rbx],rax
    0x2dd9822: lea    rdi,[rbx+0x30]
    0x2dd9826: call   1fa2e90 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::~vector()@plt>
    0x2dd982b: lea    rdi,[rbx+0x10]
    0x2dd982f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd9834: mov    rdi,rbx
    0x2dd9837: pop    rbx
    0x2dd9838: jmp    1eab700 <GameCore::Map::Feature::IVolcano::~IVolcano()@plt>
    */
    /* XP2 assembly
    0x2dd9a60: push   rbx
    0x2dd9a61: mov    rbx,rdi
    0x2dd9a64: call   1e80490 <GameCore::Map::Feature::NaturalWonderVolcano::~NaturalWonderVolcano()@plt>
    0x2dd9a69: mov    rdi,rbx
    0x2dd9a6c: pop    rbx
    0x2dd9a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dd9810);
}

// XP2 pending 0x2dd99d0
xp2::Type<"AutoVariableString"> NaturalWonderVolcano::toString() const {
    /* XP2 assembly
    0x2dd99d0: push   r14
    0x2dd99d2: push   rbx
    0x2dd99d3: push   rax
    0x2dd99d4: mov    r14,rsi
    0x2dd99d7: mov    rbx,rdi
    0x2dd99da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd99df: mov    esi,0x100
    0x2dd99e4: mov    rdi,rbx
    0x2dd99e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd99ec: mov    edx,DWORD PTR [r14+0x8]
    0x2dd99f0: lea    rsi,[rip+0x1c2ee0]        # 2f9c8d7 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x587>
    0x2dd99f7: xor    eax,eax
    0x2dd99f9: mov    rdi,rbx
    0x2dd99fc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd9a01: mov    rax,rbx
    0x2dd9a04: add    rsp,0x8
    0x2dd9a08: pop    rbx
    0x2dd9a09: pop    r14
    0x2dd9a0b: ret
    0x2dd9a0c: mov    r14,rax
    0x2dd9a0f: mov    rdi,rbx
    0x2dd9a12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd9a17: mov    rdi,r14
    0x2dd9a1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd99d0);
}

// XP2 pending 0x2dde7a0
GameCore::Map::Feature::NaturalWonderVolcano & NaturalWonderVolcano::operator=(GameCore::Map::Feature::NaturalWonderVolcano &&) {
    /* XP2 assembly
    0x2dde7a0: push   r14
    0x2dde7a2: push   rbx
    0x2dde7a3: push   rax
    0x2dde7a4: mov    rbx,rsi
    0x2dde7a7: mov    r14,rdi
    0x2dde7aa: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2dde7af: mov    eax,DWORD PTR [rbx+0x8]
    0x2dde7b2: mov    DWORD PTR [r14+0x8],eax
    0x2dde7b6: lea    rdi,[r14+0x10]
    0x2dde7ba: lea    rsi,[rbx+0x10]
    0x2dde7be: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2dde7c3: lea    rdi,[r14+0x30]
    0x2dde7c7: add    rbx,0x30
    0x2dde7cb: mov    rsi,rbx
    0x2dde7ce: call   1ec3490 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&&)@plt>
    0x2dde7d3: mov    rax,r14
    0x2dde7d6: add    rsp,0x8
    0x2dde7da: pop    rbx
    0x2dde7db: pop    r14
    0x2dde7dd: ret
    */
    xp2::unimplemented(0x2dde7a0);
}

// XP2 pending 0x2de22d0
GameCore::Map::Feature::NaturalWonderVolcano & NaturalWonderVolcano::operator=(const GameCore::Map::Feature::NaturalWonderVolcano &) {
    /* XP2 assembly
    0x2de22d0: push   r14
    0x2de22d2: push   rbx
    0x2de22d3: push   rax
    0x2de22d4: mov    rbx,rsi
    0x2de22d7: mov    r14,rdi
    0x2de22da: call   1e78920 <GameCore::Map::Feature::IVolcano::operator=(GameCore::Map::Feature::IVolcano const&)@plt>
    0x2de22df: mov    eax,DWORD PTR [rbx+0x8]
    0x2de22e2: mov    DWORD PTR [r14+0x8],eax
    0x2de22e6: lea    rdi,[r14+0x10]
    0x2de22ea: lea    rsi,[rbx+0x10]
    0x2de22ee: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de22f3: lea    rdi,[r14+0x30]
    0x2de22f7: add    rbx,0x30
    0x2de22fb: mov    rsi,rbx
    0x2de22fe: call   1f00df0 <eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>::operator=(eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&)@plt>
    0x2de2303: mov    rax,r14
    0x2de2306: add    rsp,0x8
    0x2de230a: pop    rbx
    0x2de230b: pop    r14
    0x2de230d: ret
    */
    xp2::unimplemented(0x2de22d0);
}

} // namespace xp2::GameCore::Map::Feature
