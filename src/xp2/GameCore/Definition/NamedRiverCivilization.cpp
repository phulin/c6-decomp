#include "xp2/GameCore/Definition/NamedRiverCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22041c0
void NamedRiverCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x22041c0: add    rdi,0x18
    0x22041c4: test   rsi,rsi
    0x22041c7: je     22041ce
    0x22041c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22041ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22041c0);
}

// XP2 pending 0x22041e0
void NamedRiverCivilization::SetNamedRiverType(const char * namedRiverType) {
    /* XP2 assembly
    0x22041e0: add    rdi,0x20
    0x22041e4: test   rsi,rsi
    0x22041e7: je     22041ee
    0x22041e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22041ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22041e0);
}

// XP2 pending 0x2240800
NamedRiverCivilization::NamedRiverCivilization() {
    /* XP2 assembly
    0x2240800: push   r15
    0x2240802: push   r14
    0x2240804: push   rbx
    0x2240805: mov    rbx,rdi
    0x2240808: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224080d: mov    rax,QWORD PTR [rip+0x18d0314]        # 3b10b28 <vtable for GameCore::Definition::NamedRiverCivilization+0xea6c0>
    0x2240814: add    rax,0x10
    0x2240818: mov    QWORD PTR [rbx],rax
    0x224081b: lea    r14,[rbx+0x18]
    0x224081f: mov    rdi,r14
    0x2240822: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240827: lea    rdi,[rbx+0x20]
    0x224082b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240830: pop    rbx
    0x2240831: pop    r14
    0x2240833: pop    r15
    0x2240835: ret
    0x2240836: mov    r15,rax
    0x2240839: mov    rdi,r14
    0x224083c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240841: jmp    2240846
    0x2240843: mov    r15,rax
    0x2240846: mov    rdi,rbx
    0x2240849: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224084e: mov    rdi,r15
    0x2240851: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2240800);
}

// XP2 pending 0x2240860
void NamedRiverCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240860: mov    DWORD PTR [rdi+0x10],esi
    0x2240863: ret
    */
    xp2::unimplemented(0x2240860);
}

// XP2 pending 0x227e540
// XP2 pending 0x227e570
NamedRiverCivilization::~NamedRiverCivilization() {
    /* XP2 assembly
    0x227e540: push   rbx
    0x227e541: mov    rbx,rdi
    0x227e544: mov    rax,QWORD PTR [rip+0x18925dd]        # 3b10b28 <vtable for GameCore::Definition::NamedRiverCivilization+0xea6c0>
    0x227e54b: add    rax,0x10
    0x227e54f: mov    QWORD PTR [rbx],rax
    0x227e552: lea    rdi,[rbx+0x20]
    0x227e556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e55b: lea    rdi,[rbx+0x18]
    0x227e55f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e564: mov    rdi,rbx
    0x227e567: pop    rbx
    0x227e568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e570: push   rbx
    0x227e571: mov    rbx,rdi
    0x227e574: call   1ea26e0 <GameCore::Definition::NamedRiverCivilization::~NamedRiverCivilization()@plt>
    0x227e579: mov    rdi,rbx
    0x227e57c: pop    rbx
    0x227e57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e540);
}

// XP2 pending 0x229a3c0
int32_t NamedRiverCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a3c0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a3c3: ret
    */
    xp2::unimplemented(0x229a3c0);
}

// XP2 pending 0x229a430
void NamedRiverCivilization::SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference) {
    /* XP2 assembly
    0x229a430: mov    QWORD PTR [rdi+0x28],rsi
    0x229a434: ret
    */
    xp2::unimplemented(0x229a430);
}

// XP2 pending 0x22ec320
void NamedRiverCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ec320: mov    DWORD PTR [rdi+0x14],esi
    0x22ec323: ret
    */
    xp2::unimplemented(0x22ec320);
}

// XP2 pending 0x231d270
void NamedRiverCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d270: ret
    */
    xp2::unimplemented(0x231d270);
}

} // namespace xp2::GameCore::Definition
