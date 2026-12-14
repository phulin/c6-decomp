#include "GameCore/Map/Terrain/MountainRange.hpp"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2790
MountainRange::MountainRange() = default;

// Linux XP2 RVA 0x2df27d0
MountainRange::~MountainRange() = default;

// XP2 pending 0x2df3190
AutoVariableString MountainRange::toString() const {
    /* XP2 assembly
    0x2df3190: push   rbp
    0x2df3191: push   r15
    0x2df3193: push   r14
    0x2df3195: push   r12
    0x2df3197: push   rbx
    0x2df3198: mov    rbp,rsi
    0x2df319b: mov    rbx,rdi
    0x2df319e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df31a3: mov    esi,0x100
    0x2df31a8: mov    rdi,rbx
    0x2df31ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df31b0: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df31b4: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df31b8: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df31bc: add    rbp,0x10
    0x2df31c0: mov    rdi,rbp
    0x2df31c3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df31c8: mov    rbp,rax
    0x2df31cb: lea    rsi,[rip+0x1aa3ca]        # 2f9d59c <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x36c>
    0x2df31d2: xor    eax,eax
    0x2df31d4: mov    rdi,rbx
    0x2df31d7: mov    edx,r14d
    0x2df31da: mov    ecx,r15d
    0x2df31dd: mov    r8d,r12d
    0x2df31e0: mov    r9,rbp
    0x2df31e3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df31e8: mov    rax,rbx
    0x2df31eb: pop    rbx
    0x2df31ec: pop    r12
    0x2df31ee: pop    r14
    0x2df31f0: pop    r15
    0x2df31f2: pop    rbp
    0x2df31f3: ret
    0x2df31f4: mov    rbp,rax
    0x2df31f7: mov    rdi,rbx
    0x2df31fa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df31ff: mov    rdi,rbp
    0x2df3202: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2df3190);
}

// Linux XP2 RVA 0x2df5e60
MountainRange::MountainRange(MountainRange&&) = default;

// Linux XP2 RVA 0x2df5fc0
MountainRange& MountainRange::operator=(MountainRange&&) = default;

// Linux XP2 RVA 0x2df8090
MountainRange& MountainRange::operator=(const MountainRange&) = default;

// Linux XP2 RVA 0x2df8150
MountainRange::MountainRange(const MountainRange&) = default;

} // namespace GameCore::Map::Terrain
