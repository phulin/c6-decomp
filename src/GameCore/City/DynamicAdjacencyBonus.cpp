#include "GameCore/City/DynamicAdjacencyBonus.hpp"

#include "AutoVariableString.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x289c9e0
DynamicAdjacencyBonus::DynamicAdjacencyBonus() = default;

// Linux XP2 RVA 0x289ca20
DynamicAdjacencyBonus::~DynamicAdjacencyBonus() = default;

// XP2 pending 0x289ccd0
AutoVariableString DynamicAdjacencyBonus::toString() const {
    /* XP2 assembly
    0x289ccd0: push   r14
    0x289ccd2: push   rbx
    0x289ccd3: push   rax
    0x289ccd4: mov    rbx,rsi
    0x289ccd7: mov    r14,rdi
    0x289ccda: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ccdf: mov    esi,0x100
    0x289cce4: mov    rdi,r14
    0x289cce7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ccec: mov    edx,DWORD PTR [rbx]
    0x289ccee: mov    ecx,DWORD PTR [rbx+0x4]
    0x289ccf1: mov    r8d,DWORD PTR [rbx+0x8]
    0x289ccf5: movzx  r9d,BYTE PTR [rbx+0x11]
    0x289ccfa: mov    r10d,DWORD PTR [rbx+0x18]
    0x289ccfe: mov    r11d,DWORD PTR [rbx+0x1c]
    0x289cd02: mov    ebx,DWORD PTR [rbx+0x20]
    0x289cd05: sub    rsp,0x8
    0x289cd09: lea    rsi,[rip+0x686bca]        # 2f238da <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xaca>
    0x289cd10: mov    eax,0x0
    0x289cd15: mov    rdi,r14
    0x289cd18: push   rbx
    0x289cd19: push   r11
    0x289cd1b: push   r10
    0x289cd1d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cd22: add    rsp,0x20
    0x289cd26: mov    rax,r14
    0x289cd29: add    rsp,0x8
    0x289cd2d: pop    rbx
    0x289cd2e: pop    r14
    0x289cd30: ret
    0x289cd31: mov    rbx,rax
    0x289cd34: mov    rdi,r14
    0x289cd37: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cd3c: mov    rdi,rbx
    0x289cd3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289ccd0);
}

// Linux XP2 RVA 0x28a9560
DynamicAdjacencyBonus::DynamicAdjacencyBonus(DynamicAdjacencyBonus&&) noexcept = default;

// Linux XP2 RVA 0x28a96d0
DynamicAdjacencyBonus& DynamicAdjacencyBonus::operator=(DynamicAdjacencyBonus&&) noexcept = default;

// Linux XP2 RVA 0x28b8f90
DynamicAdjacencyBonus::DynamicAdjacencyBonus(const DynamicAdjacencyBonus&) = default;

// Linux XP2 RVA 0x28b90e0
DynamicAdjacencyBonus& DynamicAdjacencyBonus::operator=(const DynamicAdjacencyBonus&) = default;

// Linux XP2 RVA 0x2899520
bool DynamicAdjacencyBonus::MatchesDynamic(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
    bool river, int appeal, bool adjacentDistrict, YieldTypes yield) const {
    return m_eDistrict == district && m_eFeatureType == feature && m_eTerrainType == terrain
        && m_bRiver == river && m_iAppeal == appeal && m_bAdjacentDistrict == adjacentDistrict && m_eYield == yield;
}

// Linux XP2 RVA 0x2899570
bool DynamicAdjacencyBonus::MatchesImprovement(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield) const {
    return m_eDistrict == district && m_eImprovementType == improvement && m_eYield == yield;
}

} // namespace GameCore::City
