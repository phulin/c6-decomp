#include "GameCore/Definition/emergency_alliance_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x203bb70
const GameCore::Definition::DiscussionReferenceCollection & EmergencyAlliance_XP2::GetDiscussionCollectionReference() const {
    /* XP2 assembly
    0x203bb70: lea    rax,[rdi+0x58]
    0x203bb74: ret
    */
    ::xp2::unimplemented(0x203bb70);
}

// XP2 pending 0x206dde0
const GameCore::Definition::EmergencyScoreSourceReferenceCollection & EmergencyAlliance_XP2::GetScoreSources() const {
    /* XP2 assembly
    0x206dde0: lea    rax,[rdi+0x78]
    0x206dde4: ret
    */
    ::xp2::unimplemented(0x206dde0);
}

// XP2 pending 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f6270: push   r15
    0x21f6272: push   r14
    0x21f6274: push   rbx
    0x21f6275: sub    rsp,0x10
    0x21f6279: mov    rbx,rsi
    0x21f627c: mov    r14,rdi
    0x21f627f: test   rbx,rbx
    0x21f6282: je     21f62b4
    0x21f6284: lea    r15,[rsp+0x8]
    0x21f6289: mov    rdi,r15
    0x21f628c: mov    rsi,rbx
    0x21f628f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6294: lea    rdi,[r14+0x20]
    0x21f6298: mov    rsi,r15
    0x21f629b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f62a0: lea    rdi,[rsp+0x8]
    0x21f62a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f62aa: mov    rdi,rbx
    0x21f62ad: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f62b2: jmp    21f62bf
    0x21f62b4: lea    rdi,[r14+0x20]
    0x21f62b8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f62bd: xor    eax,eax
    0x21f62bf: mov    DWORD PTR [r14+0x18],eax
    0x21f62c3: add    rsp,0x10
    0x21f62c7: pop    rbx
    0x21f62c8: pop    r14
    0x21f62ca: pop    r15
    0x21f62cc: ret
    0x21f62cd: mov    rbx,rax
    0x21f62d0: lea    rdi,[rsp+0x8]
    0x21f62d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f62da: mov    rdi,rbx
    0x21f62dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f6270);
}

// XP2 pending 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char * uIBackgroundPrefix) {
    /* XP2 assembly
    0x21f62f0: push   r14
    0x21f62f2: push   rbx
    0x21f62f3: push   rax
    0x21f62f4: mov    rbx,rdi
    0x21f62f7: test   rsi,rsi
    0x21f62fa: je     21f6326
    0x21f62fc: mov    r14,rsp
    0x21f62ff: mov    rdi,r14
    0x21f6302: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6307: add    rbx,0x30
    0x21f630b: mov    rdi,rbx
    0x21f630e: mov    rsi,r14
    0x21f6311: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6316: mov    rdi,rsp
    0x21f6319: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f631e: add    rsp,0x8
    0x21f6322: pop    rbx
    0x21f6323: pop    r14
    0x21f6325: ret
    0x21f6326: add    rbx,0x30
    0x21f632a: mov    rdi,rbx
    0x21f632d: add    rsp,0x8
    0x21f6331: pop    rbx
    0x21f6332: pop    r14
    0x21f6334: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6339: mov    rbx,rax
    0x21f633c: mov    rdi,rsp
    0x21f633f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6344: mov    rdi,rbx
    0x21f6347: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f62f0);
}

// XP2 pending 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char * uIType) {
    /* XP2 assembly
    0x21f6350: push   r15
    0x21f6352: push   r14
    0x21f6354: push   rbx
    0x21f6355: sub    rsp,0x10
    0x21f6359: mov    rbx,rsi
    0x21f635c: mov    r14,rdi
    0x21f635f: test   rbx,rbx
    0x21f6362: je     21f6394
    0x21f6364: lea    r15,[rsp+0x8]
    0x21f6369: mov    rdi,r15
    0x21f636c: mov    rsi,rbx
    0x21f636f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6374: lea    rdi,[r14+0x40]
    0x21f6378: mov    rsi,r15
    0x21f637b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6380: lea    rdi,[rsp+0x8]
    0x21f6385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f638a: mov    rdi,rbx
    0x21f638d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6392: jmp    21f639f
    0x21f6394: lea    rdi,[r14+0x40]
    0x21f6398: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f639d: xor    eax,eax
    0x21f639f: mov    DWORD PTR [r14+0x1c],eax
    0x21f63a3: add    rsp,0x10
    0x21f63a7: pop    rbx
    0x21f63a8: pop    r14
    0x21f63aa: pop    r15
    0x21f63ac: ret
    0x21f63ad: mov    rbx,rax
    0x21f63b0: lea    rdi,[rsp+0x8]
    0x21f63b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f63ba: mov    rdi,rbx
    0x21f63bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f6350);
}

// XP2 pending 0x2231550
void EmergencyAlliance_XP2::Construct() {
    /* XP2 assembly
    0x2231550: push   r15
    0x2231552: push   r14
    0x2231554: push   r12
    0x2231556: push   rbx
    0x2231557: push   rax
    0x2231558: mov    rbx,rdi
    0x223155b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231560: mov    rax,QWORD PTR [rip+0x18d9951]        # 3b0aeb8 <vtable for GameCore::Definition::EmergencyAlliance_XP2+0xe6410>
    0x2231567: add    rax,0x10
    0x223156b: mov    QWORD PTR [rbx],rax
    0x223156e: lea    r14,[rbx+0x20]
    0x2231572: mov    rdi,r14
    0x2231575: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223157a: lea    r12,[rbx+0x30]
    0x223157e: mov    rdi,r12
    0x2231581: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231586: lea    rdi,[rbx+0x40]
    0x223158a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223158f: lea    rdi,[rbx+0x58]
    0x2231593: call   1e51d50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::DefinitionReferenceCollection()@plt>
    0x2231598: add    rbx,0x78
    0x223159c: mov    rdi,rbx
    0x223159f: add    rsp,0x8
    0x22315a3: pop    rbx
    0x22315a4: pop    r12
    0x22315a6: pop    r14
    0x22315a8: pop    r15
    0x22315aa: jmp    1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x22315af: mov    r15,rax
    0x22315b2: mov    rdi,r12
    0x22315b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22315ba: jmp    22315bf
    0x22315bc: mov    r15,rax
    0x22315bf: mov    rdi,r14
    0x22315c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22315c7: jmp    22315cc
    0x22315c9: mov    r15,rax
    0x22315cc: mov    rdi,rbx
    0x22315cf: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22315d4: mov    rdi,r15
    0x22315d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2231550);
}

// XP2 pending 0x22315e0
void EmergencyAlliance_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22315e0: mov    DWORD PTR [rdi+0x10],esi
    0x22315e3: ret
    */
    ::xp2::unimplemented(0x22315e0);
}

// XP2 pending 0x22315f0
void EmergencyAlliance_XP2::SetIsHostile(bool hostile) {
    /* XP2 assembly
    0x22315f0: mov    al,BYTE PTR [rdi+0x50]
    0x22315f3: and    al,0xfe
    0x22315f5: or     al,sil
    0x22315f8: mov    BYTE PTR [rdi+0x50],al
    0x22315fb: ret
    */
    ::xp2::unimplemented(0x22315f0);
}

// XP2 pending 0x2231600
void EmergencyAlliance_XP2::SetIsNoCongress(bool noCongress) {
    /* XP2 assembly
    0x2231600: mov    al,BYTE PTR [rdi+0x50]
    0x2231603: add    sil,sil
    0x2231606: and    al,0xfd
    0x2231608: or     al,sil
    0x223160b: mov    BYTE PTR [rdi+0x50],al
    0x223160e: ret
    */
    ::xp2::unimplemented(0x2231600);
}

// XP2 pending 0x2231610
void EmergencyAlliance_XP2::SetIsNoTarget(bool noTarget) {
    /* XP2 assembly
    0x2231610: mov    al,BYTE PTR [rdi+0x50]
    0x2231613: shl    sil,0x2
    0x2231617: and    al,0xfb
    0x2231619: or     al,sil
    0x223161c: mov    BYTE PTR [rdi+0x50],al
    0x223161f: ret
    */
    ::xp2::unimplemented(0x2231610);
}

// XP2 pending 0x227b460
// XP2 pending 0x227b4b0
void EmergencyAlliance_XP2::Destruct() {
    /* XP2 assembly
    0x227b460: push   rbx
    0x227b461: mov    rbx,rdi
    0x227b464: mov    rax,QWORD PTR [rip+0x188fa4d]        # 3b0aeb8 <vtable for GameCore::Definition::EmergencyAlliance_XP2+0xe6410>
    0x227b46b: add    rax,0x10
    0x227b46f: mov    QWORD PTR [rbx],rax
    0x227b472: lea    rdi,[rbx+0x78]
    0x227b476: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x227b47b: lea    rdi,[rbx+0x58]
    0x227b47f: call   1eac050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::~DefinitionReferenceCollection()@plt>
    0x227b484: lea    rdi,[rbx+0x40]
    0x227b488: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b48d: lea    rdi,[rbx+0x30]
    0x227b491: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b496: lea    rdi,[rbx+0x20]
    0x227b49a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b49f: mov    rdi,rbx
    0x227b4a2: pop    rbx
    0x227b4a3: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b4b0: push   rbx
    0x227b4b1: mov    rbx,rdi
    0x227b4b4: call   1ec1e80 <GameCore::Definition::EmergencyAlliance_XP2::~EmergencyAlliance_XP2()@plt>
    0x227b4b9: mov    rdi,rbx
    0x227b4bc: pop    rbx
    0x227b4bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b460);
}

// XP2 pending 0x2290520
int32_t EmergencyAlliance_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2290520: mov    eax,DWORD PTR [rdi+0x10]
    0x2290523: ret
    */
    ::xp2::unimplemented(0x2290520);
}

// XP2 pending 0x22907a0
void EmergencyAlliance_XP2::SetDiscussionCollectionReference(GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference) {
    /* XP2 assembly
    0x22907a0: add    rdi,0x58
    0x22907a4: jmp    1f768c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>&&)@plt>
    */
    ::xp2::unimplemented(0x22907a0);
}

// XP2 pending 0x2290860
void EmergencyAlliance_XP2::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x2290860: mov    QWORD PTR [rdi+0x70],rsi
    0x2290864: ret
    */
    ::xp2::unimplemented(0x2290860);
}

// XP2 pending 0x2290b50
void EmergencyAlliance_XP2::SetScoreSources(GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources) {
    /* XP2 assembly
    0x2290b50: add    rdi,0x78
    0x2290b54: jmp    1e01ec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    */
    ::xp2::unimplemented(0x2290b50);
}

// XP2 pending 0x22c5de0
void EmergencyAlliance_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c5de0: mov    DWORD PTR [rdi+0x14],esi
    0x22c5de3: ret
    */
    ::xp2::unimplemented(0x22c5de0);
}

// XP2 pending 0x231bbc0
void EmergencyAlliance_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bbc0: push   r14
    0x231bbc2: push   rbx
    0x231bbc3: push   rax
    0x231bbc4: mov    r14,rsi
    0x231bbc7: mov    rbx,rdi
    0x231bbca: call   1fb3070 <GameCore::Definition::EmergencyAlliance_XP2::GetTypeName() const@plt>
    0x231bbcf: mov    rdi,rbx
    0x231bbd2: mov    rsi,r14
    0x231bbd5: mov    rdx,rax
    0x231bbd8: add    rsp,0x8
    0x231bbdc: pop    rbx
    0x231bbdd: pop    r14
    0x231bbdf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bbc0);
}

// XP2 pending 0x231bbf0
const char * EmergencyAlliance_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231bbf0: push   rbx
    0x231bbf1: mov    rbx,rdi
    0x231bbf4: add    rbx,0x20
    0x231bbf8: mov    rdi,rbx
    0x231bbfb: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231bc00: test   al,al
    0x231bc02: je     231bc15
    0x231bc04: mov    rdi,rbx
    0x231bc07: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231bc0c: mov    rdi,rax
    0x231bc0f: pop    rbx
    0x231bc10: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231bc15: xor    eax,eax
    0x231bc17: pop    rbx
    0x231bc18: ret
    */
    ::xp2::unimplemented(0x231bbf0);
}

} // namespace GameCore::Definition
