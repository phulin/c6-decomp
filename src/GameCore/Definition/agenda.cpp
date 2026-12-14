#include "GameCore/Definition/agenda.hpp"

namespace GameCore::Definition {

// XP2 pending 0x210b400
int32_t Agenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210b400: mov    eax,DWORD PTR [rdi+0x10]
    0x210b403: ret
    */
    ::xp2::unimplemented(0x210b400);
}

// XP2 pending 0x214f8a0
const char * Agenda::GetOperationList() const {
    /* XP2 assembly
    0x214f8a0: push   rbx
    0x214f8a1: mov    rbx,rdi
    0x214f8a4: add    rbx,0x38
    0x214f8a8: mov    rdi,rbx
    0x214f8ab: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x214f8b0: test   al,al
    0x214f8b2: je     214f8c5
    0x214f8b4: mov    rdi,rbx
    0x214f8b7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x214f8bc: mov    rdi,rax
    0x214f8bf: pop    rbx
    0x214f8c0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x214f8c5: xor    eax,eax
    0x214f8c7: pop    rbx
    0x214f8c8: ret
    */
    ::xp2::unimplemented(0x214f8a0);
}

// XP2 pending 0x21e7f80
void Agenda::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e7f80: push   r14
    0x21e7f82: push   rbx
    0x21e7f83: push   rax
    0x21e7f84: mov    rbx,rsi
    0x21e7f87: mov    r14,rdi
    0x21e7f8a: lea    rdi,[r14+0x20]
    0x21e7f8e: test   rbx,rbx
    0x21e7f91: je     21e7fa5
    0x21e7f93: mov    rsi,rbx
    0x21e7f96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7f9b: mov    rdi,rbx
    0x21e7f9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e7fa3: jmp    21e7fac
    0x21e7fa5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e7faa: xor    eax,eax
    0x21e7fac: mov    DWORD PTR [r14+0x18],eax
    0x21e7fb0: add    rsp,0x8
    0x21e7fb4: pop    rbx
    0x21e7fb5: pop    r14
    0x21e7fb7: ret
    */
    ::xp2::unimplemented(0x21e7f80);
}

// XP2 pending 0x21e7fc0
void Agenda::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e7fc0: add    rdi,0x28
    0x21e7fc4: test   rsi,rsi
    0x21e7fc7: je     21e7fce
    0x21e7fc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7fce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e7fc0);
}

// XP2 pending 0x21e7fe0
void Agenda::SetName(const char * name) {
    /* XP2 assembly
    0x21e7fe0: add    rdi,0x30
    0x21e7fe4: test   rsi,rsi
    0x21e7fe7: je     21e7fee
    0x21e7fe9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7fee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e7fe0);
}

// XP2 pending 0x21e8000
void Agenda::SetOperationList(const char * operationList) {
    /* XP2 assembly
    0x21e8000: push   r14
    0x21e8002: push   rbx
    0x21e8003: push   rax
    0x21e8004: mov    rbx,rdi
    0x21e8007: test   rsi,rsi
    0x21e800a: je     21e8036
    0x21e800c: mov    r14,rsp
    0x21e800f: mov    rdi,r14
    0x21e8012: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8017: add    rbx,0x38
    0x21e801b: mov    rdi,rbx
    0x21e801e: mov    rsi,r14
    0x21e8021: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8026: mov    rdi,rsp
    0x21e8029: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e802e: add    rsp,0x8
    0x21e8032: pop    rbx
    0x21e8033: pop    r14
    0x21e8035: ret
    0x21e8036: add    rbx,0x38
    0x21e803a: mov    rdi,rbx
    0x21e803d: add    rsp,0x8
    0x21e8041: pop    rbx
    0x21e8042: pop    r14
    0x21e8044: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8049: mov    rbx,rax
    0x21e804c: mov    rdi,rsp
    0x21e804f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8054: mov    rdi,rbx
    0x21e8057: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21e8000);
}

// XP2 pending 0x2220790
void Agenda::Construct() {
    /* XP2 assembly
    0x2220790: push   r15
    0x2220792: push   r14
    0x2220794: push   r13
    0x2220796: push   r12
    0x2220798: push   rbx
    0x2220799: mov    rbx,rdi
    0x222079c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22207a1: mov    rax,QWORD PTR [rip+0x18f7400]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x22207a8: add    rax,0x10
    0x22207ac: mov    QWORD PTR [rbx],rax
    0x22207af: lea    r14,[rbx+0x20]
    0x22207b3: mov    rdi,r14
    0x22207b6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207bb: lea    r15,[rbx+0x28]
    0x22207bf: mov    rdi,r15
    0x22207c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207c7: lea    r13,[rbx+0x30]
    0x22207cb: mov    rdi,r13
    0x22207ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22207d3: lea    rdi,[rbx+0x38]
    0x22207d7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22207dc: lea    rdi,[rbx+0x48]
    0x22207e0: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207e5: lea    rdi,[rbx+0x60]
    0x22207e9: call   1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x22207ee: lea    rdi,[rbx+0x78]
    0x22207f2: call   1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x22207f7: add    rbx,0x90
    0x22207fe: mov    rdi,rbx
    0x2220801: pop    rbx
    0x2220802: pop    r12
    0x2220804: pop    r13
    0x2220806: pop    r14
    0x2220808: pop    r15
    0x222080a: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x222080f: mov    r12,rax
    0x2220812: mov    rdi,r13
    0x2220815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222081a: jmp    222081f
    0x222081c: mov    r12,rax
    0x222081f: mov    rdi,r15
    0x2220822: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220827: jmp    222082c
    0x2220829: mov    r12,rax
    0x222082c: mov    rdi,r14
    0x222082f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220834: jmp    2220839
    0x2220836: mov    r12,rax
    0x2220839: mov    rdi,rbx
    0x222083c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220841: mov    rdi,r12
    0x2220844: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2220790);
}

// XP2 pending 0x2220850
void Agenda::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2220850: mov    DWORD PTR [rdi+0x10],esi
    0x2220853: ret
    */
    ::xp2::unimplemented(0x2220850);
}

// XP2 pending 0x2278180
// XP2 pending 0x22781f0
void Agenda::Destruct() {
    /* XP2 assembly
    0x2278180: push   rbx
    0x2278181: mov    rbx,rdi
    0x2278184: mov    rax,QWORD PTR [rip+0x189fa1d]        # 3b17ba8 <vtable for GameCore::Definition::Agenda+0xf4780>
    0x227818b: add    rax,0x10
    0x227818f: mov    QWORD PTR [rbx],rax
    0x2278192: lea    rdi,[rbx+0x90]
    0x2278199: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x227819e: lea    rdi,[rbx+0x78]
    0x22781a2: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781a7: lea    rdi,[rbx+0x60]
    0x22781ab: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x22781b0: lea    rdi,[rbx+0x48]
    0x22781b4: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x22781b9: lea    rdi,[rbx+0x38]
    0x22781bd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22781c2: lea    rdi,[rbx+0x30]
    0x22781c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781cb: lea    rdi,[rbx+0x28]
    0x22781cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781d4: lea    rdi,[rbx+0x20]
    0x22781d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22781dd: mov    rdi,rbx
    0x22781e0: pop    rbx
    0x22781e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22781f0: push   rbx
    0x22781f1: mov    rbx,rdi
    0x22781f4: call   1f5a3e0 <GameCore::Definition::Agenda::~Agenda()@plt>
    0x22781f9: mov    rdi,rbx
    0x22781fc: pop    rbx
    0x22781fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278180);
}

// XP2 pending 0x2282510
void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    /* XP2 assembly
    0x2282510: add    rdi,0x48
    0x2282514: jmp    1f7fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    ::xp2::unimplemented(0x2282510);
}

// XP2 pending 0x2282890
void Agenda::SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282890: add    rdi,0x60
    0x2282894: jmp    1e59c60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    ::xp2::unimplemented(0x2282890);
}

// XP2 pending 0x2282950
void Agenda::SetSecondExclusions(GameCore::Definition::AgendaReferenceCollection && secondExclusions) {
    /* XP2 assembly
    0x2282950: add    rdi,0x78
    0x2282954: jmp    1f7fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    ::xp2::unimplemented(0x2282950);
}

// XP2 pending 0x2282c40
void Agenda::SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x2282c40: add    rdi,0x90
    0x2282c47: jmp    1f4deb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    ::xp2::unimplemented(0x2282c40);
}

// XP2 pending 0x22a6e30
void Agenda::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a6e30: mov    DWORD PTR [rdi+0x14],esi
    0x22a6e33: ret
    */
    ::xp2::unimplemented(0x22a6e30);
}

// XP2 pending 0x231a990
void Agenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231a990: push   r14
    0x231a992: push   rbx
    0x231a993: push   rax
    0x231a994: mov    r14,rsi
    0x231a997: mov    rbx,rdi
    0x231a99a: call   1fa0130 <GameCore::Definition::Agenda::GetTypeName() const@plt>
    0x231a99f: mov    rdi,rbx
    0x231a9a2: mov    rsi,r14
    0x231a9a5: mov    rdx,rax
    0x231a9a8: add    rsp,0x8
    0x231a9ac: pop    rbx
    0x231a9ad: pop    r14
    0x231a9af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231a990);
}

// XP2 pending 0x231a9c0
const char * Agenda::GetTypeName() const {
    /* XP2 assembly
    0x231a9c0: add    rdi,0x20
    0x231a9c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231a9c0);
}

// XP2 pending 0x26ae8e0
const char * Agenda::GetName() const {
    /* XP2 assembly
    0x26ae8e0: add    rdi,0x30
    0x26ae8e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x26ae8e0);
}

// XP2 pending 0x2915650
const GameCore::Definition::TraitReferenceCollection & Agenda::GetTraitCollection() const {
    /* XP2 assembly
    0x2915650: lea    rax,[rdi+0x90]
    0x2915657: ret
    */
    ::xp2::unimplemented(0x2915650);
}

} // namespace GameCore::Definition
