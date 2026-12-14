#include "GameCore/City/BuildingName.hpp"

namespace GameCore::City {

// XP2 pending 0x28634a0
AutoVariableString BuildingName::toString() const {
    /* XP2 assembly
    0x28634a0: push   r14
    0x28634a2: push   rbx
    0x28634a3: push   rax
    0x28634a4: mov    r14,rsi
    0x28634a7: mov    rbx,rdi
    0x28634aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28634af: mov    esi,0x20
    0x28634b4: mov    rdi,rbx
    0x28634b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28634bc: mov    edx,DWORD PTR [r14]
    0x28634bf: lea    rsi,[rip+0x6bddac]        # 2f21272 <Serialization::CurrentVersion+0x82>
    0x28634c6: xor    eax,eax
    0x28634c8: mov    rdi,rbx
    0x28634cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28634d0: mov    rax,rbx
    0x28634d3: add    rsp,0x8
    0x28634d7: pop    rbx
    0x28634d8: pop    r14
    0x28634da: ret
    0x28634db: mov    r14,rax
    0x28634de: mov    rdi,rbx
    0x28634e1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28634e6: mov    rdi,r14
    0x28634e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28634a0);
}

// Linux XP2 RVA 0x2869ed0
BuildingName::BuildingName(const BuildingName&) = default;

// Linux XP2 RVA 0x2869ef0
BuildingName::~BuildingName() = default;

// Linux XP2 RVA 0x286a000
BuildingName::BuildingName() = default;

// Linux XP2 RVA 0x286b5d0
BuildingName::BuildingName(BuildingName&&) = default;

// Linux XP2 RVA 0x286b740
BuildingName& BuildingName::operator=(BuildingName&& other) {
    m_eBuilding = other.m_eBuilding;
    // XP2 calls the const-reference string assignment even on this path.
    m_sNameLocString = other.m_sNameLocString;
    return *this;
}

// Linux XP2 RVA 0x286bc60
BuildingName& BuildingName::operator=(const BuildingName&) = default;

} // namespace GameCore::City
