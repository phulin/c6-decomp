
#if 0 // XP2 scaffold
// GameCore::Definition::SecretSociety
// XP2 pending 0x226e250
GameCore::Definition::SecretSociety::SecretSociety() {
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
    throw "TODO: reconstruct 0x226e250";
}
// XP2 pending 0x2280370
GameCore::Definition::SecretSociety::~SecretSociety() {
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
    throw "TODO: reconstruct 0x2280370";
}
// XP2 pending 0x22803e0
GameCore::Definition::SecretSociety::~SecretSociety() {
    /* XP2 assembly
    0x22803e0: push   rbx
    0x22803e1: mov    rbx,rdi
    0x22803e4: call   1eec4a0 <GameCore::Definition::SecretSociety::~SecretSociety()@plt>
    0x22803e9: mov    rdi,rbx
    0x22803ec: pop    rbx
    0x22803ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22803e0";
}
// XP2 pending 0x2295350
int32 GameCore::Definition::SecretSociety::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295350: mov    eax,DWORD PTR [rdi+0x10]
    0x2295353: ret
    */
    throw "TODO: reconstruct 0x2295350";
}
// XP2 pending 0x226e370
void GameCore::Definition::SecretSociety::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226e370: mov    DWORD PTR [rdi+0x10],esi
    0x226e373: ret
    */
    throw "TODO: reconstruct 0x226e370";
}
// XP2 pending 0x2118ee0
uint32 GameCore::Definition::SecretSociety::GetCollectionIndex() const {
    /* XP2 assembly
    0x2118ee0: mov    eax,DWORD PTR [rdi+0x14]
    0x2118ee3: ret
    */
    throw "TODO: reconstruct 0x2118ee0";
}
// XP2 pending 0x2304480
void GameCore::Definition::SecretSociety::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2304480: mov    DWORD PTR [rdi+0x14],esi
    0x2304483: ret
    */
    throw "TODO: reconstruct 0x2304480";
}
// XP2 pending 0x23049a0
uint32 GameCore::Definition::SecretSociety::GetTypeHash() const {
    /* XP2 assembly
    0x23049a0: mov    eax,DWORD PTR [rdi+0x18]
    0x23049a3: ret
    */
    throw "TODO: reconstruct 0x23049a0";
}
// XP2 pending 0x231e3a0
const char * GameCore::Definition::SecretSociety::GetTypeName() const {
    /* XP2 assembly
    0x231e3a0: add    rdi,0x38
    0x231e3a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e3a0";
}
// XP2 pending 0x2217750
void GameCore::Definition::SecretSociety::SetDescription(const char * description) {
    /* XP2 assembly
    0x2217750: add    rdi,0x58
    0x2217754: test   rsi,rsi
    0x2217757: je     221775e
    0x2217759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221775e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217750";
}
// XP2 pending 0x2dcec40
int32 GameCore::Definition::SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const {
    /* XP2 assembly
    0x2dcec40: mov    eax,DWORD PTR [rdi+0x1c]
    0x2dcec43: ret
    */
    throw "TODO: reconstruct 0x2dcec40";
}
// XP2 pending 0x226e380
void GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance) {
    /* XP2 assembly
    0x226e380: mov    DWORD PTR [rdi+0x1c],esi
    0x226e383: ret
    */
    throw "TODO: reconstruct 0x226e380";
}
// XP2 pending 0x2dcec50
int32 GameCore::Definition::SecretSociety::GetDiscoverAtCityStateBaseChance() const {
    /* XP2 assembly
    0x2dcec50: mov    eax,DWORD PTR [rdi+0x20]
    0x2dcec53: ret
    */
    throw "TODO: reconstruct 0x2dcec50";
}
// XP2 pending 0x226e390
void GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance) {
    /* XP2 assembly
    0x226e390: mov    DWORD PTR [rdi+0x20],esi
    0x226e393: ret
    */
    throw "TODO: reconstruct 0x226e390";
}
// XP2 pending 0x2dcec60
int32 GameCore::Definition::SecretSociety::GetDiscoverAtGoodyHutBaseChance() const {
    /* XP2 assembly
    0x2dcec60: mov    eax,DWORD PTR [rdi+0x24]
    0x2dcec63: ret
    */
    throw "TODO: reconstruct 0x2dcec60";
}
// XP2 pending 0x226e3a0
void GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance) {
    /* XP2 assembly
    0x226e3a0: mov    DWORD PTR [rdi+0x24],esi
    0x226e3a3: ret
    */
    throw "TODO: reconstruct 0x226e3a0";
}
// XP2 pending 0x2dcec30
int32 GameCore::Definition::SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const {
    /* XP2 assembly
    0x2dcec30: mov    eax,DWORD PTR [rdi+0x28]
    0x2dcec33: ret
    */
    throw "TODO: reconstruct 0x2dcec30";
}
// XP2 pending 0x226e3b0
void GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance) {
    /* XP2 assembly
    0x226e3b0: mov    DWORD PTR [rdi+0x28],esi
    0x226e3b3: ret
    */
    throw "TODO: reconstruct 0x226e3b0";
}
// XP2 pending 0x2217770
void GameCore::Definition::SecretSociety::SetDiscoveryText(const char * discoveryText) {
    /* XP2 assembly
    0x2217770: add    rdi,0x60
    0x2217774: test   rsi,rsi
    0x2217777: je     221777e
    0x2217779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221777e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217770";
}
// XP2 pending 0x2217790
void GameCore::Definition::SecretSociety::SetGovernorType(const char * governorType) {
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
    throw "TODO: reconstruct 0x2217790";
}
// XP2 pending 0x22177f0
void GameCore::Definition::SecretSociety::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x22177f0: add    rdi,0x30
    0x22177f4: test   rsi,rsi
    0x22177f7: je     22177fe
    0x22177f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22177fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22177f0";
}
// XP2 pending 0x2217810
void GameCore::Definition::SecretSociety::SetMembershipText(const char * membershipText) {
    /* XP2 assembly
    0x2217810: add    rdi,0x68
    0x2217814: test   rsi,rsi
    0x2217817: je     221781e
    0x2217819: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221781e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217810";
}
// XP2 pending 0x295d800
const char * GameCore::Definition::SecretSociety::GetName() const {
    /* XP2 assembly
    0x295d800: add    rdi,0x70
    0x295d804: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295d800";
}
// XP2 pending 0x2217830
void GameCore::Definition::SecretSociety::SetName(const char * name) {
    /* XP2 assembly
    0x2217830: add    rdi,0x70
    0x2217834: test   rsi,rsi
    0x2217837: je     221783e
    0x2217839: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221783e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217830";
}
// XP2 pending 0x2217850
void GameCore::Definition::SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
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
    throw "TODO: reconstruct 0x2217850";
}
// XP2 pending 0x2217890
void GameCore::Definition::SecretSociety::SetSmallIcon(const char * smallIcon) {
    /* XP2 assembly
    0x2217890: add    rdi,0x40
    0x2217894: test   rsi,rsi
    0x2217897: je     221789e
    0x2217899: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221789e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217890";
}
// XP2 pending 0x2dceba0
const GameCore::Definition::Governor * GameCore::Definition::SecretSociety::GetGovernorReference() const {
    /* XP2 assembly
    0x2dceba0: mov    rax,QWORD PTR [rdi+0x78]
    0x2dceba4: ret
    */
    throw "TODO: reconstruct 0x2dceba0";
}
// XP2 pending 0x2320f60
void GameCore::Definition::SecretSociety::SetGovernorReference(const GameCore::Definition::Governor * governorReference) {
    /* XP2 assembly
    0x2320f60: mov    QWORD PTR [rdi+0x78],rsi
    0x2320f64: ret
    */
    throw "TODO: reconstruct 0x2320f60";
}
// XP2 pending 0x231e370
void GameCore::Definition::SecretSociety::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231e370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SecretSocietyCollectionBuilder
// XP2 pending 0x22178b0
GameCore::Definition::SecretSociety * GameCore::Definition::SecretSocietyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22178b0: push   r14
    0x22178b2: push   rbx
    0x22178b3: push   rax
    0x22178b4: mov    rbx,rdi
    0x22178b7: mov    edi,0x80
    0x22178bc: call   1e72570 <operator new(unsigned long)@plt>
    0x22178c1: mov    r14,rax
    0x22178c4: xorps  xmm0,xmm0
    0x22178c7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x22178cc: movaps XMMWORD PTR [r14+0x60],xmm0
    0x22178d1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22178d6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22178db: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22178e0: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22178e5: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22178ea: movaps XMMWORD PTR [r14],xmm0
    0x22178ee: mov    rdi,r14
    0x22178f1: call   1ea6000 <GameCore::Definition::SecretSociety::SecretSociety()@plt>
    0x22178f6: mov    rax,QWORD PTR [rbx]
    0x22178f9: xor    esi,esi
    0x22178fb: mov    rdi,rbx
    0x22178fe: call   QWORD PTR [rax+0xf8]
    0x2217904: mov    rdi,r14
    0x2217907: mov    esi,eax
    0x2217909: call   1ec3b90 <GameCore::Definition::SecretSociety::SetDatabaseRowId(int)@plt>
    0x221790e: mov    rax,QWORD PTR [rbx]
    0x2217911: mov    esi,0x1
    0x2217916: mov    rdi,rbx
    0x2217919: call   QWORD PTR [rax+0xe8]
    0x221791f: mov    rdi,r14
    0x2217922: mov    rsi,rax
    0x2217925: call   1fb63b0 <GameCore::Definition::SecretSociety::SetDescription(char const*)@plt>
    0x221792a: mov    rax,QWORD PTR [rbx]
    0x221792d: mov    esi,0x2
    0x2217932: mov    rdi,rbx
    0x2217935: call   QWORD PTR [rax+0xf8]
    0x221793b: mov    rdi,r14
    0x221793e: mov    esi,eax
    0x2217940: call   1f34570 <GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int)@plt>
    0x2217945: mov    rax,QWORD PTR [rbx]
    0x2217948: mov    esi,0x3
    0x221794d: mov    rdi,rbx
    0x2217950: call   QWORD PTR [rax+0xf8]
    0x2217956: mov    rdi,r14
    0x2217959: mov    esi,eax
    0x221795b: call   1f901a0 <GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int)@plt>
    0x2217960: mov    rax,QWORD PTR [rbx]
    0x2217963: mov    esi,0x4
    0x2217968: mov    rdi,rbx
    0x221796b: call   QWORD PTR [rax+0xf8]
    0x2217971: mov    rdi,r14
    0x2217974: mov    esi,eax
    0x2217976: call   1f222d0 <GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int)@plt>
    0x221797b: mov    rax,QWORD PTR [rbx]
    0x221797e: mov    esi,0x5
    0x2217983: mov    rdi,rbx
    0x2217986: call   QWORD PTR [rax+0xf8]
    0x221798c: mov    rdi,r14
    0x221798f: mov    esi,eax
    0x2217991: call   1e1abc0 <GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int)@plt>
    0x2217996: mov    rax,QWORD PTR [rbx]
    0x2217999: mov    esi,0x6
    0x221799e: mov    rdi,rbx
    0x22179a1: call   QWORD PTR [rax+0xe8]
    0x22179a7: mov    rdi,r14
    0x22179aa: mov    rsi,rax
    0x22179ad: call   1e3d930 <GameCore::Definition::SecretSociety::SetDiscoveryText(char const*)@plt>
    0x22179b2: mov    rax,QWORD PTR [rbx]
    0x22179b5: mov    esi,0x7
    0x22179ba: mov    rdi,rbx
    0x22179bd: call   QWORD PTR [rax+0xd0]
    0x22179c3: cmp    eax,0x5
    0x22179c6: jne    22179cf
    0x22179c8: xor    esi,esi
    0x22179ca: mov    rdi,r14
    0x22179cd: jmp    22179e6
    0x22179cf: mov    rax,QWORD PTR [rbx]
    0x22179d2: mov    esi,0x7
    0x22179d7: mov    rdi,rbx
    0x22179da: call   QWORD PTR [rax+0xe8]
    0x22179e0: mov    rdi,r14
    0x22179e3: mov    rsi,rax
    0x22179e6: call   1e8b410 <GameCore::Definition::SecretSociety::SetGovernorType(char const*)@plt>
    0x22179eb: mov    rax,QWORD PTR [rbx]
    0x22179ee: mov    esi,0x8
    0x22179f3: mov    rdi,rbx
    0x22179f6: call   QWORD PTR [rax+0xe8]
    0x22179fc: mov    rdi,r14
    0x22179ff: mov    rsi,rax
    0x2217a02: call   1e98730 <GameCore::Definition::SecretSociety::SetIconString(char const*)@plt>
    0x2217a07: mov    rax,QWORD PTR [rbx]
    0x2217a0a: mov    esi,0x9
    0x2217a0f: mov    rdi,rbx
    0x2217a12: call   QWORD PTR [rax+0xe8]
    0x2217a18: mov    rdi,r14
    0x2217a1b: mov    rsi,rax
    0x2217a1e: call   1ec0690 <GameCore::Definition::SecretSociety::SetMembershipText(char const*)@plt>
    0x2217a23: mov    rax,QWORD PTR [rbx]
    0x2217a26: mov    esi,0xa
    0x2217a2b: mov    rdi,rbx
    0x2217a2e: call   QWORD PTR [rax+0xe8]
    0x2217a34: mov    rdi,r14
    0x2217a37: mov    rsi,rax
    0x2217a3a: call   1f43800 <GameCore::Definition::SecretSociety::SetName(char const*)@plt>
    0x2217a3f: mov    rax,QWORD PTR [rbx]
    0x2217a42: mov    esi,0xb
    0x2217a47: mov    rdi,rbx
    0x2217a4a: call   QWORD PTR [rax+0xe8]
    0x2217a50: mov    rdi,r14
    0x2217a53: mov    rsi,rax
    0x2217a56: call   1eb82a0 <GameCore::Definition::SecretSociety::SetSecretSocietyType(char const*)@plt>
    0x2217a5b: mov    rax,QWORD PTR [rbx]
    0x2217a5e: mov    esi,0xc
    0x2217a63: mov    rdi,rbx
    0x2217a66: call   QWORD PTR [rax+0xe8]
    0x2217a6c: mov    rdi,r14
    0x2217a6f: mov    rsi,rax
    0x2217a72: call   1f3b420 <GameCore::Definition::SecretSociety::SetSmallIcon(char const*)@plt>
    0x2217a77: mov    rax,r14
    0x2217a7a: add    rsp,0x8
    0x2217a7e: pop    rbx
    0x2217a7f: pop    r14
    0x2217a81: ret
    0x2217a82: mov    rbx,rax
    0x2217a85: mov    rdi,r14
    0x2217a88: call   1e79f60 <operator delete(void*)@plt>
    0x2217a8d: mov    rdi,rbx
    0x2217a90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22178b0";
}
// XP2 pending 0x2217aa0
const char * GameCore::Definition::SecretSocietyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217aa0: lea    rax,[rip+0xc29a3e]        # 2e414e5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb8c5>
    0x2217aa7: ret
    */
    throw "TODO: reconstruct 0x2217aa0";
}
// XP2 pending 0x2217ab0
const char * GameCore::Definition::SecretSocietyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217ab0: lea    rax,[rip+0xc29a53]        # 2e4150a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb8ea>
    0x2217ab7: ret
    */
    throw "TODO: reconstruct 0x2217ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder
// XP2 pending 0x2320f40
const char * GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320f40: lea    rax,[rip+0xb343d4]        # 2e5531b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f6fb>
    0x2320f47: ret
    */
    throw "TODO: reconstruct 0x2320f40";
}
// XP2 pending 0x2320f50
void GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference) {
    /* XP2 assembly
    0x2320f50: jmp    1e92a40 <GameCore::Definition::SecretSociety::SetGovernorReference(GameCore::Definition::Governor const*)@plt>
    */
    throw "TODO: reconstruct 0x2320f50";
}
#endif // XP2 scaffold
