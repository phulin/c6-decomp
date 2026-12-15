#include "GameCore/Player/CapturedSpy.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4cd0
CapturedSpy::~CapturedSpy() = default;

// Linux XP2 RVA 0x2af72e0
CapturedSpy::CapturedSpy(CapturedSpy&&) noexcept = default;

// Linux XP2 RVA 0x2af7490
CapturedSpy& CapturedSpy::operator=(CapturedSpy&&) noexcept = default;

// Linux XP2 RVA 0x2afe230
CapturedSpy& CapturedSpy::operator=(const CapturedSpy&) = default;

// Linux XP2 RVA 0x2afe2f0
CapturedSpy::CapturedSpy(const CapturedSpy&) = default;

// Linux XP2 RVA 0x2af4c80
CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}

// XP2 pending 0x2af5290
AutoVariableString CapturedSpy::toString() const {
    /* XP2 assembly
    0x2af5290: push   r15
    0x2af5292: push   r14
    0x2af5294: push   r12
    0x2af5296: push   rbx
    0x2af5297: push   rax
    0x2af5298: mov    r15,rsi
    0x2af529b: mov    r14,rdi
    0x2af529e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2af52a3: mov    esi,0x100
    0x2af52a8: mov    rdi,r14
    0x2af52ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2af52b0: mov    edx,DWORD PTR [r15]
    0x2af52b3: mov    ecx,DWORD PTR [r15+0x4]
    0x2af52b7: mov    r8d,DWORD PTR [r15+0x8]
    0x2af52bb: mov    r9d,DWORD PTR [r15+0xc]
    0x2af52bf: lea    rsi,[rip+0x468e5c]        # 2f5e122 <GameCore::INVALID_ID+0x13e>
    0x2af52c6: xor    eax,eax
    0x2af52c8: mov    rdi,r14
    0x2af52cb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2af52d0: add    r15,0x18
    0x2af52d4: mov    rdi,r15
    0x2af52d7: call   1fb7610 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2af52dc: mov    rbx,rax
    0x2af52df: mov    rdi,r15
    0x2af52e2: call   1f6a4e0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2af52e7: mov    r15,rax
    0x2af52ea: cmp    rbx,r15
    0x2af52ed: je     2af5318
    0x2af52ef: lea    r12,[rip+0x468e70]        # 2f5e166 <GameCore::INVALID_ID+0x182>
    0x2af52f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2af5300: mov    edx,DWORD PTR [rbx]
    0x2af5302: xor    eax,eax
    0x2af5304: mov    rdi,r14
    0x2af5307: mov    rsi,r12
    0x2af530a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2af530f: add    rbx,0x4
    0x2af5313: cmp    r15,rbx
    0x2af5316: jne    2af5300
    0x2af5318: mov    rax,r14
    0x2af531b: add    rsp,0x8
    0x2af531f: pop    rbx
    0x2af5320: pop    r12
    0x2af5322: pop    r14
    0x2af5324: pop    r15
    0x2af5326: ret
    0x2af5327: jmp    2af532b
    0x2af5329: jmp    2af532b
    0x2af532b: mov    rbx,rax
    0x2af532e: mov    rdi,r14
    0x2af5331: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2af5336: mov    rdi,rbx
    0x2af5339: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2af5290);
}

} // namespace GameCore::Player
