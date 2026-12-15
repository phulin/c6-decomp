#include "GameCore/City/YieldPerTerrainType.hpp"

#include "AutoVariableString.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x289cb10
YieldPerTerrainType::YieldPerTerrainType() = default;

// XP2 pending 0x289cd50
AutoVariableString YieldPerTerrainType::toString() const {
    /* XP2 assembly
    0x289cd50: push   rbp
    0x289cd51: push   r15
    0x289cd53: push   r14
    0x289cd55: push   rbx
    0x289cd56: push   rax
    0x289cd57: mov    rbx,rsi
    0x289cd5a: mov    r14,rdi
    0x289cd5d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289cd62: mov    esi,0x100
    0x289cd67: mov    rdi,r14
    0x289cd6a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cd6f: mov    r15d,DWORD PTR [rbx]
    0x289cd72: mov    ebp,DWORD PTR [rbx+0x4]
    0x289cd75: add    rbx,0x8
    0x289cd79: mov    rdi,rbx
    0x289cd7c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x289cd81: mov    ebx,eax
    0x289cd83: lea    rsi,[rip+0x686bd0]        # 2f2395a <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xb4a>
    0x289cd8a: xor    eax,eax
    0x289cd8c: mov    rdi,r14
    0x289cd8f: mov    edx,r15d
    0x289cd92: mov    ecx,ebp
    0x289cd94: mov    r8d,ebx
    0x289cd97: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cd9c: mov    rax,r14
    0x289cd9f: add    rsp,0x8
    0x289cda3: pop    rbx
    0x289cda4: pop    r14
    0x289cda6: pop    r15
    0x289cda8: pop    rbp
    0x289cda9: ret
    0x289cdaa: mov    rbx,rax
    0x289cdad: mov    rdi,r14
    0x289cdb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cdb5: mov    rdi,rbx
    0x289cdb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289cd50);
}

// Linux XP2 RVA 0x289e660
YieldPerTerrainType& YieldPerTerrainType::operator=(const YieldPerTerrainType&) = default;

// Linux XP2 RVA 0x289e770
YieldPerTerrainType::YieldPerTerrainType(const YieldPerTerrainType&) = default;

// Linux XP2 RVA 0x28aa970
YieldPerTerrainType::YieldPerTerrainType(YieldPerTerrainType&&) noexcept = default;

// Linux XP2 RVA 0x28aaac0
YieldPerTerrainType& YieldPerTerrainType::operator=(YieldPerTerrainType&&) noexcept = default;

// Linux XP2 RVA 0x2899590
bool YieldPerTerrainType::Matches(TerrainTypes terrain, YieldTypes yield, FixedPoint amount) const {
    return m_eTerrainType == terrain && m_xAmount == amount && m_eYieldType == yield;
}

} // namespace GameCore::City
