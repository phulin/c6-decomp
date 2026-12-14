#include "GameCore/Definition/named_volcano.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2204520
void NamedVolcano::SetName(const char * name) {
    /* XP2 assembly
    0x2204520: add    rdi,0x20
    0x2204524: test   rsi,rsi
    0x2204527: je     220452e
    0x2204529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220452e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2204520);
}

// XP2 pending 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    /* XP2 assembly
    0x2204540: push   r14
    0x2204542: push   rbx
    0x2204543: push   rax
    0x2204544: mov    rbx,rsi
    0x2204547: mov    r14,rdi
    0x220454a: lea    rdi,[r14+0x28]
    0x220454e: test   rbx,rbx
    0x2204551: je     2204565
    0x2204553: mov    rsi,rbx
    0x2204556: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220455b: mov    rdi,rbx
    0x220455e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204563: jmp    220456c
    0x2204565: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220456a: xor    eax,eax
    0x220456c: mov    DWORD PTR [r14+0x18],eax
    0x2204570: add    rsp,0x8
    0x2204574: pop    rbx
    0x2204575: pop    r14
    0x2204577: ret
    */
    ::xp2::unimplemented(0x2204540);
}

// XP2 pending 0x2240c90
void NamedVolcano::Construct() {
    /* XP2 assembly
    0x2240c90: push   r15
    0x2240c92: push   r14
    0x2240c94: push   rbx
    0x2240c95: mov    rbx,rdi
    0x2240c98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240c9d: mov    rax,QWORD PTR [rip+0x18cc204]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x2240ca4: add    rax,0x10
    0x2240ca8: mov    QWORD PTR [rbx],rax
    0x2240cab: lea    r14,[rbx+0x20]
    0x2240caf: mov    rdi,r14
    0x2240cb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cb7: lea    rdi,[rbx+0x28]
    0x2240cbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240cc0: add    rbx,0x30
    0x2240cc4: mov    rdi,rbx
    0x2240cc7: pop    rbx
    0x2240cc8: pop    r14
    0x2240cca: pop    r15
    0x2240ccc: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240cd1: mov    r15,rax
    0x2240cd4: mov    rdi,r14
    0x2240cd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240cdc: jmp    2240ce1
    0x2240cde: mov    r15,rax
    0x2240ce1: mov    rdi,rbx
    0x2240ce4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240ce9: mov    rdi,r15
    0x2240cec: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240c90);
}

// XP2 pending 0x2240d00
void NamedVolcano::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240d00: mov    DWORD PTR [rdi+0x10],esi
    0x2240d03: ret
    */
    ::xp2::unimplemented(0x2240d00);
}

// XP2 pending 0x227e640
// XP2 pending 0x227e680
void NamedVolcano::Destruct() {
    /* XP2 assembly
    0x227e640: push   rbx
    0x227e641: mov    rbx,rdi
    0x227e644: mov    rax,QWORD PTR [rip+0x188e85d]        # 3b0cea8 <vtable for GameCore::Definition::NamedVolcano+0xe6980>
    0x227e64b: add    rax,0x10
    0x227e64f: mov    QWORD PTR [rbx],rax
    0x227e652: lea    rdi,[rbx+0x30]
    0x227e656: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e65b: lea    rdi,[rbx+0x28]
    0x227e65f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e664: lea    rdi,[rbx+0x20]
    0x227e668: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e66d: mov    rdi,rbx
    0x227e670: pop    rbx
    0x227e671: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e680: push   rbx
    0x227e681: mov    rbx,rdi
    0x227e684: call   1f1a2c0 <GameCore::Definition::NamedVolcano::~NamedVolcano()@plt>
    0x227e689: mov    rdi,rbx
    0x227e68c: pop    rbx
    0x227e68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e640);
}

// XP2 pending 0x229a580
int32_t NamedVolcano::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a580: mov    eax,DWORD PTR [rdi+0x10]
    0x229a583: ret
    */
    ::xp2::unimplemented(0x229a580);
}

// XP2 pending 0x229a5a0
void NamedVolcano::SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations) {
    /* XP2 assembly
    0x229a5a0: add    rdi,0x30
    0x229a5a4: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    ::xp2::unimplemented(0x229a5a0);
}

// XP2 pending 0x22ed170
void NamedVolcano::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ed170: mov    DWORD PTR [rdi+0x14],esi
    0x22ed173: ret
    */
    ::xp2::unimplemented(0x22ed170);
}

// XP2 pending 0x231d2d0
void NamedVolcano::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d2d0: push   r14
    0x231d2d2: push   rbx
    0x231d2d3: push   rax
    0x231d2d4: mov    r14,rsi
    0x231d2d7: mov    rbx,rdi
    0x231d2da: call   1e4d600 <GameCore::Definition::NamedVolcano::GetTypeName() const@plt>
    0x231d2df: mov    rdi,rbx
    0x231d2e2: mov    rsi,r14
    0x231d2e5: mov    rdx,rax
    0x231d2e8: add    rsp,0x8
    0x231d2ec: pop    rbx
    0x231d2ed: pop    r14
    0x231d2ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d2d0);
}

// XP2 pending 0x231d300
const char * NamedVolcano::GetTypeName() const {
    /* XP2 assembly
    0x231d300: add    rdi,0x28
    0x231d304: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d300);
}

} // namespace GameCore::Definition
