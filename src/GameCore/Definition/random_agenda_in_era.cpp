#include "GameCore/Definition/random_agenda_in_era.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2208230
void RandomAgendaInEra::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x2208230: push   r14
    0x2208232: push   rbx
    0x2208233: push   rax
    0x2208234: mov    rbx,rsi
    0x2208237: mov    r14,rdi
    0x220823a: lea    rdi,[r14+0x20]
    0x220823e: test   rbx,rbx
    0x2208241: je     2208255
    0x2208243: mov    rsi,rbx
    0x2208246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220824b: mov    rdi,rbx
    0x220824e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208253: jmp    220825c
    0x2208255: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220825a: xor    eax,eax
    0x220825c: mov    DWORD PTR [r14+0x18],eax
    0x2208260: add    rsp,0x8
    0x2208264: pop    rbx
    0x2208265: pop    r14
    0x2208267: ret
    */
    ::xp2::unimplemented(0x2208230);
}

// XP2 pending 0x2208270
void RandomAgendaInEra::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x2208270: add    rdi,0x28
    0x2208274: test   rsi,rsi
    0x2208277: je     220827e
    0x2208279: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220827e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2208270);
}

// XP2 pending 0x2244a80
void RandomAgendaInEra::Construct() {
    /* XP2 assembly
    0x2244a80: push   r15
    0x2244a82: push   r14
    0x2244a84: push   rbx
    0x2244a85: mov    rbx,rdi
    0x2244a88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244a8d: mov    rax,QWORD PTR [rip+0x18cc91c]        # 3b113b0 <vtable for GameCore::Definition::RandomAgendaInEra+0xea788>
    0x2244a94: add    rax,0x10
    0x2244a98: mov    QWORD PTR [rbx],rax
    0x2244a9b: lea    r14,[rbx+0x20]
    0x2244a9f: mov    rdi,r14
    0x2244aa2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244aa7: lea    rdi,[rbx+0x28]
    0x2244aab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244ab0: add    rbx,0x30
    0x2244ab4: mov    rdi,rbx
    0x2244ab7: pop    rbx
    0x2244ab8: pop    r14
    0x2244aba: pop    r15
    0x2244abc: jmp    1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x2244ac1: mov    r15,rax
    0x2244ac4: mov    rdi,r14
    0x2244ac7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244acc: jmp    2244ad1
    0x2244ace: mov    r15,rax
    0x2244ad1: mov    rdi,rbx
    0x2244ad4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244ad9: mov    rdi,r15
    0x2244adc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2244a80);
}

// XP2 pending 0x2244af0
void RandomAgendaInEra::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244af0: mov    DWORD PTR [rdi+0x10],esi
    0x2244af3: ret
    */
    ::xp2::unimplemented(0x2244af0);
}

// XP2 pending 0x2244b00
void RandomAgendaInEra::SetNumAgendas(int32_t numAgendas) {
    /* XP2 assembly
    0x2244b00: mov    DWORD PTR [rdi+0x1c],esi
    0x2244b03: ret
    */
    ::xp2::unimplemented(0x2244b00);
}

// XP2 pending 0x227f2b0
// XP2 pending 0x227f2f0
void RandomAgendaInEra::Destruct() {
    /* XP2 assembly
    0x227f2b0: push   rbx
    0x227f2b1: mov    rbx,rdi
    0x227f2b4: mov    rax,QWORD PTR [rip+0x18920f5]        # 3b113b0 <vtable for GameCore::Definition::RandomAgendaInEra+0xea788>
    0x227f2bb: add    rax,0x10
    0x227f2bf: mov    QWORD PTR [rbx],rax
    0x227f2c2: lea    rdi,[rbx+0x30]
    0x227f2c6: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x227f2cb: lea    rdi,[rbx+0x28]
    0x227f2cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f2d4: lea    rdi,[rbx+0x20]
    0x227f2d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f2dd: mov    rdi,rbx
    0x227f2e0: pop    rbx
    0x227f2e1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f2f0: push   rbx
    0x227f2f1: mov    rbx,rdi
    0x227f2f4: call   1e0b380 <GameCore::Definition::RandomAgendaInEra::~RandomAgendaInEra()@plt>
    0x227f2f9: mov    rdi,rbx
    0x227f2fc: pop    rbx
    0x227f2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f2b0);
}

// XP2 pending 0x229c6a0
int32_t RandomAgendaInEra::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c6a0: mov    eax,DWORD PTR [rdi+0x10]
    0x229c6a3: ret
    */
    ::xp2::unimplemented(0x229c6a0);
}

// XP2 pending 0x229c6c0
void RandomAgendaInEra::SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c6c0: add    rdi,0x30
    0x229c6c4: jmp    1f79970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    ::xp2::unimplemented(0x229c6c0);
}

// XP2 pending 0x229c6f0
void RandomAgendaInEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x229c6f0: mov    QWORD PTR [rdi+0x48],rsi
    0x229c6f4: ret
    */
    ::xp2::unimplemented(0x229c6f0);
}

// XP2 pending 0x229c720
void RandomAgendaInEra::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c720: mov    QWORD PTR [rdi+0x50],rsi
    0x229c724: ret
    */
    ::xp2::unimplemented(0x229c720);
}

// XP2 pending 0x22f8000
void RandomAgendaInEra::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f8000: mov    DWORD PTR [rdi+0x14],esi
    0x22f8003: ret
    */
    ::xp2::unimplemented(0x22f8000);
}

// XP2 pending 0x22f8530
uint32_t RandomAgendaInEra::GetTypeHash() const {
    /* XP2 assembly
    0x22f8530: mov    eax,DWORD PTR [rdi+0x18]
    0x22f8533: ret
    */
    ::xp2::unimplemented(0x22f8530);
}

// XP2 pending 0x231d9a0
void RandomAgendaInEra::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d9a0: push   r14
    0x231d9a2: push   rbx
    0x231d9a3: push   rax
    0x231d9a4: mov    r14,rsi
    0x231d9a7: mov    rbx,rdi
    0x231d9aa: call   1f64e30 <GameCore::Definition::RandomAgendaInEra::GetTypeName() const@plt>
    0x231d9af: mov    rdi,rbx
    0x231d9b2: mov    rsi,r14
    0x231d9b5: mov    rdx,rax
    0x231d9b8: add    rsp,0x8
    0x231d9bc: pop    rbx
    0x231d9bd: pop    r14
    0x231d9bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d9a0);
}

// XP2 pending 0x231d9d0
const char * RandomAgendaInEra::GetTypeName() const {
    /* XP2 assembly
    0x231d9d0: add    rdi,0x20
    0x231d9d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d9d0);
}

} // namespace GameCore::Definition
