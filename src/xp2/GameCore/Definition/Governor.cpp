#include "xp2/GameCore/Definition/Governor.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2118eb0
const GameCore::Definition::SecretSocietyReferenceCollection & Governor::GetSecretSocietyCollection() const {
    /* XP2 assembly
    0x2118eb0: lea    rax,[rdi+0x88]
    0x2118eb7: ret
    */
    xp2::unimplemented(0x2118eb0);
}

// XP2 pending 0x21fb3e0
void Governor::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fb3e0: add    rdi,0x50
    0x21fb3e4: test   rsi,rsi
    0x21fb3e7: je     21fb3ee
    0x21fb3e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb3ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb3e0);
}

// XP2 pending 0x21fb400
void Governor::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb400: push   r14
    0x21fb402: push   rbx
    0x21fb403: push   rax
    0x21fb404: mov    rbx,rsi
    0x21fb407: mov    r14,rdi
    0x21fb40a: lea    rdi,[r14+0x28]
    0x21fb40e: test   rbx,rbx
    0x21fb411: je     21fb425
    0x21fb413: mov    rsi,rbx
    0x21fb416: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb41b: mov    rdi,rbx
    0x21fb41e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb423: jmp    21fb42c
    0x21fb425: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb42a: xor    eax,eax
    0x21fb42c: mov    DWORD PTR [r14+0x18],eax
    0x21fb430: add    rsp,0x8
    0x21fb434: pop    rbx
    0x21fb435: pop    r14
    0x21fb437: ret
    */
    xp2::unimplemented(0x21fb400);
}

// XP2 pending 0x21fb440
void Governor::SetImage(const char * image) {
    /* XP2 assembly
    0x21fb440: add    rdi,0x30
    0x21fb444: test   rsi,rsi
    0x21fb447: je     21fb44e
    0x21fb449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb44e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb440);
}

// XP2 pending 0x21fb460
void Governor::SetName(const char * name) {
    /* XP2 assembly
    0x21fb460: add    rdi,0x58
    0x21fb464: test   rsi,rsi
    0x21fb467: je     21fb46e
    0x21fb469: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb46e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb460);
}

// XP2 pending 0x21fb480
void Governor::SetShortTitle(const char * shortTitle) {
    /* XP2 assembly
    0x21fb480: add    rdi,0x60
    0x21fb484: test   rsi,rsi
    0x21fb487: je     21fb48e
    0x21fb489: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb48e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb480);
}

// XP2 pending 0x21fb4a0
void Governor::SetTitle(const char * title) {
    /* XP2 assembly
    0x21fb4a0: add    rdi,0x68
    0x21fb4a4: test   rsi,rsi
    0x21fb4a7: je     21fb4ae
    0x21fb4a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb4ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb4a0);
}

// XP2 pending 0x21fb4c0
void Governor::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21fb4c0: push   r15
    0x21fb4c2: push   r14
    0x21fb4c4: push   rbx
    0x21fb4c5: sub    rsp,0x10
    0x21fb4c9: mov    rbx,rsi
    0x21fb4cc: mov    r14,rdi
    0x21fb4cf: test   rbx,rbx
    0x21fb4d2: je     21fb504
    0x21fb4d4: lea    r15,[rsp+0x8]
    0x21fb4d9: mov    rdi,r15
    0x21fb4dc: mov    rsi,rbx
    0x21fb4df: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fb4e4: lea    rdi,[r14+0x38]
    0x21fb4e8: mov    rsi,r15
    0x21fb4eb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fb4f0: lea    rdi,[rsp+0x8]
    0x21fb4f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fb4fa: mov    rdi,rbx
    0x21fb4fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb502: jmp    21fb50f
    0x21fb504: lea    rdi,[r14+0x38]
    0x21fb508: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fb50d: xor    eax,eax
    0x21fb50f: mov    DWORD PTR [r14+0x1c],eax
    0x21fb513: add    rsp,0x10
    0x21fb517: pop    rbx
    0x21fb518: pop    r14
    0x21fb51a: pop    r15
    0x21fb51c: ret
    0x21fb51d: mov    rbx,rax
    0x21fb520: lea    rdi,[rsp+0x8]
    0x21fb525: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fb52a: mov    rdi,rbx
    0x21fb52d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fb4c0);
}

// XP2 pending 0x2236850
Governor::Governor() {
    /* XP2 assembly
    0x2236850: push   rbp
    0x2236851: push   r15
    0x2236853: push   r14
    0x2236855: push   r13
    0x2236857: push   r12
    0x2236859: push   rbx
    0x223685a: sub    rsp,0x18
    0x223685e: mov    rbx,rdi
    0x2236861: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236866: mov    rax,QWORD PTR [rip+0x18d3943]        # 3b0a1b0 <vtable for GameCore::Definition::Governor+0xe4e08>
    0x223686d: add    rax,0x10
    0x2236871: mov    QWORD PTR [rbx],rax
    0x2236874: lea    r14,[rbx+0x28]
    0x2236878: mov    rdi,r14
    0x223687b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236880: lea    rbp,[rbx+0x30]
    0x2236884: mov    rdi,rbp
    0x2236887: mov    QWORD PTR [rsp+0x10],r14
    0x223688c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236891: lea    r12,[rbx+0x38]
    0x2236895: mov    rdi,r12
    0x2236898: mov    QWORD PTR [rsp+0x8],rbp
    0x223689d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22368a2: lea    r15,[rbx+0x50]
    0x22368a6: mov    rdi,r15
    0x22368a9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368ae: lea    r13,[rbx+0x58]
    0x22368b2: mov    rdi,r13
    0x22368b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368ba: lea    r14,[rbx+0x60]
    0x22368be: mov    rdi,r14
    0x22368c1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368c6: lea    rdi,[rbx+0x68]
    0x22368ca: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368cf: lea    rdi,[rbx+0x70]
    0x22368d3: call   1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x22368d8: add    rbx,0x88
    0x22368df: mov    rdi,rbx
    0x22368e2: add    rsp,0x18
    0x22368e6: pop    rbx
    0x22368e7: pop    r12
    0x22368e9: pop    r13
    0x22368eb: pop    r14
    0x22368ed: pop    r15
    0x22368ef: pop    rbp
    0x22368f0: jmp    1e78720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::DefinitionReferenceCollection()@plt>
    0x22368f5: mov    rbp,rax
    0x22368f8: mov    rdi,r14
    0x22368fb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236900: jmp    2236905
    0x2236902: mov    rbp,rax
    0x2236905: mov    rdi,r13
    0x2236908: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223690d: jmp    2236912
    0x223690f: mov    rbp,rax
    0x2236912: mov    rdi,r15
    0x2236915: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223691a: jmp    223691f
    0x223691c: mov    rbp,rax
    0x223691f: mov    rdi,r12
    0x2236922: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2236927: jmp    223692c
    0x2236929: mov    rbp,rax
    0x223692c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2236931: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236936: mov    rdi,QWORD PTR [rsp+0x10]
    0x223693b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236940: mov    rdi,rbx
    0x2236943: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236948: mov    rdi,rbp
    0x223694b: call   1f76d40 <_Unwind_Resume@plt>
    0x2236950: mov    rbp,rax
    0x2236953: jmp    2236936
    0x2236955: mov    rbp,rax
    0x2236958: jmp    2236940
    */
    xp2::unimplemented(0x2236850);
}

// XP2 pending 0x2236960
void Governor::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236960: mov    DWORD PTR [rdi+0x10],esi
    0x2236963: ret
    */
    xp2::unimplemented(0x2236960);
}

// XP2 pending 0x2236970
void Governor::SetIsAssignCityState(bool assignCityState) {
    /* XP2 assembly
    0x2236970: mov    al,BYTE PTR [rdi+0x48]
    0x2236973: and    al,0xfe
    0x2236975: or     al,sil
    0x2236978: mov    BYTE PTR [rdi+0x48],al
    0x223697b: ret
    */
    xp2::unimplemented(0x2236970);
}

// XP2 pending 0x2236980
void Governor::SetIdentityPressure(int32_t identityPressure) {
    /* XP2 assembly
    0x2236980: mov    DWORD PTR [rdi+0x20],esi
    0x2236983: ret
    */
    xp2::unimplemented(0x2236980);
}

// XP2 pending 0x2236990
void Governor::SetTransitionStrength(int32_t transitionStrength) {
    /* XP2 assembly
    0x2236990: mov    DWORD PTR [rdi+0x24],esi
    0x2236993: ret
    */
    xp2::unimplemented(0x2236990);
}

// XP2 pending 0x227c760
// XP2 pending 0x227c7d0
Governor::~Governor() {
    /* XP2 assembly
    0x227c760: push   rbx
    0x227c761: mov    rbx,rdi
    0x227c764: mov    rax,QWORD PTR [rip+0x188da45]        # 3b0a1b0 <vtable for GameCore::Definition::Governor+0xe4e08>
    0x227c76b: add    rax,0x10
    0x227c76f: mov    QWORD PTR [rbx],rax
    0x227c772: lea    rdi,[rbx+0x88]
    0x227c779: call   1eeb6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::~DefinitionReferenceCollection()@plt>
    0x227c77e: lea    rdi,[rbx+0x70]
    0x227c782: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x227c787: lea    rdi,[rbx+0x68]
    0x227c78b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c790: lea    rdi,[rbx+0x60]
    0x227c794: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c799: lea    rdi,[rbx+0x58]
    0x227c79d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7a2: lea    rdi,[rbx+0x50]
    0x227c7a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7ab: lea    rdi,[rbx+0x38]
    0x227c7af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c7b4: lea    rdi,[rbx+0x30]
    0x227c7b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7bd: lea    rdi,[rbx+0x28]
    0x227c7c1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7c6: mov    rdi,rbx
    0x227c7c9: pop    rbx
    0x227c7ca: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c7d0: push   rbx
    0x227c7d1: mov    rbx,rdi
    0x227c7d4: call   1e46b10 <GameCore::Definition::Governor::~Governor()@plt>
    0x227c7d9: mov    rdi,rbx
    0x227c7dc: pop    rbx
    0x227c7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c760);
}

// XP2 pending 0x2294f30
int32_t Governor::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294f30: mov    eax,DWORD PTR [rdi+0x10]
    0x2294f33: ret
    */
    xp2::unimplemented(0x2294f30);
}

// XP2 pending 0x2295210
void Governor::SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2295210: add    rdi,0x70
    0x2295214: jmp    1fb0db0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    xp2::unimplemented(0x2295210);
}

// XP2 pending 0x2295590
void Governor::SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection) {
    /* XP2 assembly
    0x2295590: add    rdi,0x88
    0x2295597: jmp    1f84860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>&&)@plt>
    */
    xp2::unimplemented(0x2295590);
}

// XP2 pending 0x22d4070
void Governor::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d4070: mov    DWORD PTR [rdi+0x14],esi
    0x22d4073: ret
    */
    xp2::unimplemented(0x22d4070);
}

// XP2 pending 0x231c4a0
void Governor::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c4a0: push   r14
    0x231c4a2: push   rbx
    0x231c4a3: push   rax
    0x231c4a4: mov    r14,rsi
    0x231c4a7: mov    rbx,rdi
    0x231c4aa: call   1f26430 <GameCore::Definition::Governor::GetTypeName() const@plt>
    0x231c4af: mov    rdi,rbx
    0x231c4b2: mov    rsi,r14
    0x231c4b5: mov    rdx,rax
    0x231c4b8: add    rsp,0x8
    0x231c4bc: pop    rbx
    0x231c4bd: pop    r14
    0x231c4bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c4a0);
}

// XP2 pending 0x231c4d0
const char * Governor::GetTypeName() const {
    /* XP2 assembly
    0x231c4d0: add    rdi,0x28
    0x231c4d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c4d0);
}

// XP2 pending 0x295d3d0
const char * Governor::GetName() const {
    /* XP2 assembly
    0x295d3d0: add    rdi,0x58
    0x295d3d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295d3d0);
}

} // namespace xp2::GameCore::Definition
