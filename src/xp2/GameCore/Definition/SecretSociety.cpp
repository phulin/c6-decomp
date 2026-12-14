#include "xp2/GameCore/Definition/SecretSociety.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2118ee0
uint32_t SecretSociety::GetCollectionIndex() const {
    /* XP2 assembly
    0x2118ee0: mov    eax,DWORD PTR [rdi+0x14]
    0x2118ee3: ret
    */
    xp2::unimplemented(0x2118ee0);
}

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

// XP2 pending 0x226e250
SecretSociety::SecretSociety() {
    /* XP2 assembly
    0x226e250: push   rbp
    0x226e251: push   r15
    0x226e253: push   r14
    0x226e255: push   r13
    0x226e257: push   r12
    0x226e259: push   rbx
    0x226e25a: sub    rsp,0x18
    0x226e25e: mov    rbx,rdi
    0x226e261: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e266: mov    rax,QWORD PTR [rip+0x18a7623]        # 3b15890 <vtable for GameCore::Definition::SecretSociety+0xee2a8>
    0x226e26d: add    rax,0x10
    0x226e271: mov    QWORD PTR [rbx],rax
    0x226e274: lea    r14,[rbx+0x30]
    0x226e278: mov    rdi,r14
    0x226e27b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e280: lea    rbp,[rbx+0x38]
    0x226e284: mov    rdi,rbp
    0x226e287: mov    QWORD PTR [rsp+0x10],r14
    0x226e28c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e291: lea    r12,[rbx+0x40]
    0x226e295: mov    rdi,r12
    0x226e298: mov    QWORD PTR [rsp+0x8],rbp
    0x226e29d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e2a2: lea    r13,[rbx+0x48]
    0x226e2a6: mov    rdi,r13
    0x226e2a9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226e2ae: lea    rbp,[rbx+0x58]
    0x226e2b2: mov    rdi,rbp
    0x226e2b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e2ba: lea    r14,[rbx+0x60]
    0x226e2be: mov    rdi,r14
    0x226e2c1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e2c6: lea    r15,[rbx+0x68]
    0x226e2ca: mov    rdi,r15
    0x226e2cd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e2d2: lea    rdi,[rbx+0x70]
    0x226e2d6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e2db: add    rsp,0x18
    0x226e2df: pop    rbx
    0x226e2e0: pop    r12
    0x226e2e2: pop    r13
    0x226e2e4: pop    r14
    0x226e2e6: pop    r15
    0x226e2e8: pop    rbp
    0x226e2e9: ret
    0x226e2ea: mov    QWORD PTR [rsp],rax
    0x226e2ee: mov    rdi,r15
    0x226e2f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e2f6: jmp    226e2fc
    0x226e2f8: mov    QWORD PTR [rsp],rax
    0x226e2fc: mov    rdi,r14
    0x226e2ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e304: jmp    226e30a
    0x226e306: mov    QWORD PTR [rsp],rax
    0x226e30a: mov    rdi,rbp
    0x226e30d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e312: jmp    226e318
    0x226e314: mov    QWORD PTR [rsp],rax
    0x226e318: mov    rdi,r13
    0x226e31b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226e320: jmp    226e326
    0x226e322: mov    QWORD PTR [rsp],rax
    0x226e326: mov    rdi,r12
    0x226e329: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e32e: mov    rdi,QWORD PTR [rsp+0x8]
    0x226e333: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e338: mov    rdi,QWORD PTR [rsp+0x10]
    0x226e33d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e342: mov    rdi,rbx
    0x226e345: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e34a: mov    rdi,QWORD PTR [rsp]
    0x226e34e: call   1f76d40 <_Unwind_Resume@plt>
    0x226e353: mov    QWORD PTR [rsp],rax
    0x226e357: jmp    226e32e
    0x226e359: mov    QWORD PTR [rsp],rax
    0x226e35d: jmp    226e338
    0x226e35f: mov    QWORD PTR [rsp],rax
    0x226e363: jmp    226e342
    */
    xp2::unimplemented(0x226e250);
}

// XP2 pending 0x226e370
void SecretSociety::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226e370: mov    DWORD PTR [rdi+0x10],esi
    0x226e373: ret
    */
    xp2::unimplemented(0x226e370);
}

// XP2 pending 0x226e380
void SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int32_t discoverAtBarbarianCampBaseChance) {
    /* XP2 assembly
    0x226e380: mov    DWORD PTR [rdi+0x1c],esi
    0x226e383: ret
    */
    xp2::unimplemented(0x226e380);
}

// XP2 pending 0x226e390
void SecretSociety::SetDiscoverAtCityStateBaseChance(int32_t discoverAtCityStateBaseChance) {
    /* XP2 assembly
    0x226e390: mov    DWORD PTR [rdi+0x20],esi
    0x226e393: ret
    */
    xp2::unimplemented(0x226e390);
}

// XP2 pending 0x226e3a0
void SecretSociety::SetDiscoverAtGoodyHutBaseChance(int32_t discoverAtGoodyHutBaseChance) {
    /* XP2 assembly
    0x226e3a0: mov    DWORD PTR [rdi+0x24],esi
    0x226e3a3: ret
    */
    xp2::unimplemented(0x226e3a0);
}

// XP2 pending 0x226e3b0
void SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int32_t discoverAtNaturalWonderBaseChance) {
    /* XP2 assembly
    0x226e3b0: mov    DWORD PTR [rdi+0x28],esi
    0x226e3b3: ret
    */
    xp2::unimplemented(0x226e3b0);
}

// XP2 pending 0x2280370
// XP2 pending 0x22803e0
SecretSociety::~SecretSociety() {
    /* XP2 assembly
    0x2280370: push   rbx
    0x2280371: mov    rbx,rdi
    0x2280374: mov    rax,QWORD PTR [rip+0x1895515]        # 3b15890 <vtable for GameCore::Definition::SecretSociety+0xee2a8>
    0x228037b: add    rax,0x10
    0x228037f: mov    QWORD PTR [rbx],rax
    0x2280382: lea    rdi,[rbx+0x70]
    0x2280386: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228038b: lea    rdi,[rbx+0x68]
    0x228038f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280394: lea    rdi,[rbx+0x60]
    0x2280398: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228039d: lea    rdi,[rbx+0x58]
    0x22803a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22803a6: lea    rdi,[rbx+0x48]
    0x22803aa: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22803af: lea    rdi,[rbx+0x40]
    0x22803b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22803b8: lea    rdi,[rbx+0x38]
    0x22803bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22803c1: lea    rdi,[rbx+0x30]
    0x22803c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22803ca: mov    rdi,rbx
    0x22803cd: pop    rbx
    0x22803ce: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22803e0: push   rbx
    0x22803e1: mov    rbx,rdi
    0x22803e4: call   1eec4a0 <GameCore::Definition::SecretSociety::~SecretSociety()@plt>
    0x22803e9: mov    rdi,rbx
    0x22803ec: pop    rbx
    0x22803ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280370);
}

// XP2 pending 0x2295350
int32_t SecretSociety::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295350: mov    eax,DWORD PTR [rdi+0x10]
    0x2295353: ret
    */
    xp2::unimplemented(0x2295350);
}

// XP2 pending 0x2304480
void SecretSociety::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2304480: mov    DWORD PTR [rdi+0x14],esi
    0x2304483: ret
    */
    xp2::unimplemented(0x2304480);
}

// XP2 pending 0x23049a0
uint32_t SecretSociety::GetTypeHash() const {
    /* XP2 assembly
    0x23049a0: mov    eax,DWORD PTR [rdi+0x18]
    0x23049a3: ret
    */
    xp2::unimplemented(0x23049a0);
}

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

// XP2 pending 0x2320f60
void SecretSociety::SetGovernorReference(const GameCore::Definition::Governor * governorReference) {
    /* XP2 assembly
    0x2320f60: mov    QWORD PTR [rdi+0x78],rsi
    0x2320f64: ret
    */
    xp2::unimplemented(0x2320f60);
}

// XP2 pending 0x295d800
const char * SecretSociety::GetName() const {
    /* XP2 assembly
    0x295d800: add    rdi,0x70
    0x295d804: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295d800);
}

// XP2 pending 0x2dceba0
const GameCore::Definition::Governor * SecretSociety::GetGovernorReference() const {
    /* XP2 assembly
    0x2dceba0: mov    rax,QWORD PTR [rdi+0x78]
    0x2dceba4: ret
    */
    xp2::unimplemented(0x2dceba0);
}

// XP2 pending 0x2dcec30
int32_t SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const {
    /* XP2 assembly
    0x2dcec30: mov    eax,DWORD PTR [rdi+0x28]
    0x2dcec33: ret
    */
    xp2::unimplemented(0x2dcec30);
}

// XP2 pending 0x2dcec40
int32_t SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const {
    /* XP2 assembly
    0x2dcec40: mov    eax,DWORD PTR [rdi+0x1c]
    0x2dcec43: ret
    */
    xp2::unimplemented(0x2dcec40);
}

// XP2 pending 0x2dcec50
int32_t SecretSociety::GetDiscoverAtCityStateBaseChance() const {
    /* XP2 assembly
    0x2dcec50: mov    eax,DWORD PTR [rdi+0x20]
    0x2dcec53: ret
    */
    xp2::unimplemented(0x2dcec50);
}

// XP2 pending 0x2dcec60
int32_t SecretSociety::GetDiscoverAtGoodyHutBaseChance() const {
    /* XP2 assembly
    0x2dcec60: mov    eax,DWORD PTR [rdi+0x24]
    0x2dcec63: ret
    */
    xp2::unimplemented(0x2dcec60);
}

} // namespace xp2::GameCore::Definition
