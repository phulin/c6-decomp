#include "GameCore/Map/Terrain/CoastalLowland.hpp"

namespace GameCore::Map::Terrain {

// XP2 pending 0x2df30a0
AutoVariableString CoastalLowland::toString() const {
    /* XP2 assembly
    0x2df30a0: push   r14
    0x2df30a2: push   rbx
    0x2df30a3: push   rax
    0x2df30a4: mov    rbx,rsi
    0x2df30a7: mov    r14,rdi
    0x2df30aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df30af: mov    esi,0x100
    0x2df30b4: mov    rdi,r14
    0x2df30b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df30bc: mov    edx,DWORD PTR [rbx]
    0x2df30be: mov    ecx,DWORD PTR [rbx+0x4]
    0x2df30c1: movzx  r8d,BYTE PTR [rbx+0x1a]
    0x2df30c6: movzx  r9d,BYTE PTR [rbx+0x1b]
    0x2df30cb: movzx  eax,BYTE PTR [rbx+0x1c]
    0x2df30cf: mov    DWORD PTR [rsp],eax
    0x2df30d2: lea    rsi,[rip+0x1aa427]        # 2f9d500 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x2d0>
    0x2df30d9: xor    eax,eax
    0x2df30db: mov    rdi,r14
    0x2df30de: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df30e3: mov    rax,r14
    0x2df30e6: add    rsp,0x8
    0x2df30ea: pop    rbx
    0x2df30eb: pop    r14
    0x2df30ed: ret
    0x2df30ee: mov    rbx,rax
    0x2df30f1: mov    rdi,r14
    0x2df30f4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df30f9: mov    rdi,rbx
    0x2df30fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df30a0);
}

CoastalLowland::CoastalLowland(int kind, int index, bool flood, bool submerge, bool protect)
    : CoastalLowLand1{CoastalLowlandTypes(kind), index, TerrainTypes(-1), {}, flood, submerge, protect} {}

} // namespace GameCore::Map::Terrain
