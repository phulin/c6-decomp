#include "xp2/GameCore/Definition/NamedOceanCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203f70
void NamedOceanCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203f70: add    rdi,0x18
    0x2203f74: test   rsi,rsi
    0x2203f77: je     2203f7e
    0x2203f79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203f7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203f70);
}

// XP2 pending 0x2203f90
void NamedOceanCivilization::SetNamedOceanType(const char * namedOceanType) {
    /* XP2 assembly
    0x2203f90: add    rdi,0x20
    0x2203f94: test   rsi,rsi
    0x2203f97: je     2203f9e
    0x2203f99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203f9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203f90);
}

// XP2 pending 0x22404e0
NamedOceanCivilization::NamedOceanCivilization() {
    /* XP2 assembly
    0x22404e0: push   r15
    0x22404e2: push   r14
    0x22404e4: push   rbx
    0x22404e5: mov    rbx,rdi
    0x22404e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22404ed: mov    rax,QWORD PTR [rip+0x18d69fc]        # 3b16ef0 <vtable for GameCore::Definition::NamedOceanCivilization+0xf0b08>
    0x22404f4: add    rax,0x10
    0x22404f8: mov    QWORD PTR [rbx],rax
    0x22404fb: lea    r14,[rbx+0x18]
    0x22404ff: mov    rdi,r14
    0x2240502: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240507: lea    rdi,[rbx+0x20]
    0x224050b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240510: pop    rbx
    0x2240511: pop    r14
    0x2240513: pop    r15
    0x2240515: ret
    0x2240516: mov    r15,rax
    0x2240519: mov    rdi,r14
    0x224051c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240521: jmp    2240526
    0x2240523: mov    r15,rax
    0x2240526: mov    rdi,rbx
    0x2240529: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224052e: mov    rdi,r15
    0x2240531: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22404e0);
}

// XP2 pending 0x2240540
void NamedOceanCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240540: mov    DWORD PTR [rdi+0x10],esi
    0x2240543: ret
    */
    xp2::unimplemented(0x2240540);
}

// XP2 pending 0x227e490
// XP2 pending 0x227e4c0
NamedOceanCivilization::~NamedOceanCivilization() {
    /* XP2 assembly
    0x227e490: push   rbx
    0x227e491: mov    rbx,rdi
    0x227e494: mov    rax,QWORD PTR [rip+0x1898a55]        # 3b16ef0 <vtable for GameCore::Definition::NamedOceanCivilization+0xf0b08>
    0x227e49b: add    rax,0x10
    0x227e49f: mov    QWORD PTR [rbx],rax
    0x227e4a2: lea    rdi,[rbx+0x20]
    0x227e4a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e4ab: lea    rdi,[rbx+0x18]
    0x227e4af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e4b4: mov    rdi,rbx
    0x227e4b7: pop    rbx
    0x227e4b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e4c0: push   rbx
    0x227e4c1: mov    rbx,rdi
    0x227e4c4: call   1e7ee20 <GameCore::Definition::NamedOceanCivilization::~NamedOceanCivilization()@plt>
    0x227e4c9: mov    rdi,rbx
    0x227e4cc: pop    rbx
    0x227e4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e490);
}

// XP2 pending 0x229a2b0
int32_t NamedOceanCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a2b0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a2b3: ret
    */
    xp2::unimplemented(0x229a2b0);
}

// XP2 pending 0x229a320
void NamedOceanCivilization::SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference) {
    /* XP2 assembly
    0x229a320: mov    QWORD PTR [rdi+0x28],rsi
    0x229a324: ret
    */
    xp2::unimplemented(0x229a320);
}

// XP2 pending 0x22eb7f0
void NamedOceanCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22eb7f0: mov    DWORD PTR [rdi+0x14],esi
    0x22eb7f3: ret
    */
    xp2::unimplemented(0x22eb7f0);
}

// XP2 pending 0x231d220
void NamedOceanCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d220: ret
    */
    xp2::unimplemented(0x231d220);
}

} // namespace xp2::GameCore::Definition
