#include "GameCore/Definition/SecretSociety.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2217750
void SecretSociety::SetDescription(const char * description) {
    /* XP2 assembly
    0x2217750: add    rdi,0x58
    0x2217754: test   rsi,rsi
    0x2217757: je     221775e
    0x2217759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221775e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217750);
}

// XP2 pending 0x2217770
void SecretSociety::SetDiscoveryText(const char * discoveryText) {
    /* XP2 assembly
    0x2217770: add    rdi,0x60
    0x2217774: test   rsi,rsi
    0x2217777: je     221777e
    0x2217779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221777e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217770);
}

// XP2 pending 0x2217790
void SecretSociety::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x2217790: push   r14
    0x2217792: push   rbx
    0x2217793: push   rax
    0x2217794: mov    rbx,rdi
    0x2217797: test   rsi,rsi
    0x221779a: je     22177c6
    0x221779c: mov    r14,rsp
    0x221779f: mov    rdi,r14
    0x22177a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22177a7: add    rbx,0x48
    0x22177ab: mov    rdi,rbx
    0x22177ae: mov    rsi,r14
    0x22177b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22177b6: mov    rdi,rsp
    0x22177b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22177be: add    rsp,0x8
    0x22177c2: pop    rbx
    0x22177c3: pop    r14
    0x22177c5: ret
    0x22177c6: add    rbx,0x48
    0x22177ca: mov    rdi,rbx
    0x22177cd: add    rsp,0x8
    0x22177d1: pop    rbx
    0x22177d2: pop    r14
    0x22177d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22177d9: mov    rbx,rax
    0x22177dc: mov    rdi,rsp
    0x22177df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22177e4: mov    rdi,rbx
    0x22177e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217790);
}

// XP2 pending 0x22177f0
void SecretSociety::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x22177f0: add    rdi,0x30
    0x22177f4: test   rsi,rsi
    0x22177f7: je     22177fe
    0x22177f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22177fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22177f0);
}

// XP2 pending 0x2217810
void SecretSociety::SetMembershipText(const char * membershipText) {
    /* XP2 assembly
    0x2217810: add    rdi,0x68
    0x2217814: test   rsi,rsi
    0x2217817: je     221781e
    0x2217819: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221781e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217810);
}

// XP2 pending 0x2217830
void SecretSociety::SetName(const char * name) {
    /* XP2 assembly
    0x2217830: add    rdi,0x70
    0x2217834: test   rsi,rsi
    0x2217837: je     221783e
    0x2217839: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221783e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217830);
}

// XP2 pending 0x2217850
void SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
    /* XP2 assembly
    0x2217850: push   r14
    0x2217852: push   rbx
    0x2217853: push   rax
    0x2217854: mov    rbx,rsi
    0x2217857: mov    r14,rdi
    0x221785a: lea    rdi,[r14+0x38]
    0x221785e: test   rbx,rbx
    0x2217861: je     2217875
    0x2217863: mov    rsi,rbx
    0x2217866: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221786b: mov    rdi,rbx
    0x221786e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217873: jmp    221787c
    0x2217875: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221787a: xor    eax,eax
    0x221787c: mov    DWORD PTR [r14+0x18],eax
    0x2217880: add    rsp,0x8
    0x2217884: pop    rbx
    0x2217885: pop    r14
    0x2217887: ret
    */
    xp2::unimplemented(0x2217850);
}

// XP2 pending 0x2217890
void SecretSociety::SetSmallIcon(const char * smallIcon) {
    /* XP2 assembly
    0x2217890: add    rdi,0x40
    0x2217894: test   rsi,rsi
    0x2217897: je     221789e
    0x2217899: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221789e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217890);
}

// Linux XP2 RVA 0x226e250
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2280370
// Linux XP2 RVA 0x22803e0
SecretSociety::~SecretSociety() = default;

// XP2 pending 0x231e370
void SecretSociety::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e370: push   r14
    0x231e372: push   rbx
    0x231e373: push   rax
    0x231e374: mov    r14,rsi
    0x231e377: mov    rbx,rdi
    0x231e37a: call   1e52ba0 <GameCore::Definition::SecretSociety::GetTypeName() const@plt>
    0x231e37f: mov    rdi,rbx
    0x231e382: mov    rsi,r14
    0x231e385: mov    rdx,rax
    0x231e388: add    rsp,0x8
    0x231e38c: pop    rbx
    0x231e38d: pop    r14
    0x231e38f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e370);
}

// XP2 pending 0x231e3a0
const char * SecretSociety::GetTypeName() const {
    /* XP2 assembly
    0x231e3a0: add    rdi,0x38
    0x231e3a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e3a0);
}

// XP2 pending 0x295d800
const char * SecretSociety::GetName() const {
    /* XP2 assembly
    0x295d800: add    rdi,0x70
    0x295d804: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295d800);
}

} // namespace GameCore::Definition
