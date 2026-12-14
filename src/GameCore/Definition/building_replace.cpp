#include "GameCore/Definition/building_replace.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    /* XP2 assembly
    0x21ed920: push   r14
    0x21ed922: push   rbx
    0x21ed923: push   rax
    0x21ed924: mov    rbx,rsi
    0x21ed927: mov    r14,rdi
    0x21ed92a: lea    rdi,[r14+0x20]
    0x21ed92e: test   rbx,rbx
    0x21ed931: je     21ed945
    0x21ed933: mov    rsi,rbx
    0x21ed936: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed93b: mov    rdi,rbx
    0x21ed93e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ed943: jmp    21ed94c
    0x21ed945: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ed94a: xor    eax,eax
    0x21ed94c: mov    DWORD PTR [r14+0x18],eax
    0x21ed950: add    rsp,0x8
    0x21ed954: pop    rbx
    0x21ed955: pop    r14
    0x21ed957: ret
    */
    ::xp2::unimplemented(0x21ed920);
}

// XP2 pending 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char * replacesBuildingType) {
    /* XP2 assembly
    0x21ed960: add    rdi,0x28
    0x21ed964: test   rsi,rsi
    0x21ed967: je     21ed96e
    0x21ed969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ed960);
}

// XP2 pending 0x2226c40
void BuildingReplace::Construct() {
    /* XP2 assembly
    0x2226c40: push   r15
    0x2226c42: push   r14
    0x2226c44: push   rbx
    0x2226c45: mov    rbx,rdi
    0x2226c48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226c4d: mov    rax,QWORD PTR [rip+0x18f403c]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x2226c54: add    rax,0x10
    0x2226c58: mov    QWORD PTR [rbx],rax
    0x2226c5b: lea    r14,[rbx+0x20]
    0x2226c5f: mov    rdi,r14
    0x2226c62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c67: lea    rdi,[rbx+0x28]
    0x2226c6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c70: pop    rbx
    0x2226c71: pop    r14
    0x2226c73: pop    r15
    0x2226c75: ret
    0x2226c76: mov    r15,rax
    0x2226c79: mov    rdi,r14
    0x2226c7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226c81: jmp    2226c86
    0x2226c83: mov    r15,rax
    0x2226c86: mov    rdi,rbx
    0x2226c89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226c8e: mov    rdi,r15
    0x2226c91: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2226c40);
}

// XP2 pending 0x2226ca0
void BuildingReplace::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2226ca0: mov    DWORD PTR [rdi+0x10],esi
    0x2226ca3: ret
    */
    ::xp2::unimplemented(0x2226ca0);
}

// XP2 pending 0x2279450
// XP2 pending 0x2279480
void BuildingReplace::Destruct() {
    /* XP2 assembly
    0x2279450: push   rbx
    0x2279451: mov    rbx,rdi
    0x2279454: mov    rax,QWORD PTR [rip+0x18a1835]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x227945b: add    rax,0x10
    0x227945f: mov    QWORD PTR [rbx],rax
    0x2279462: lea    rdi,[rbx+0x28]
    0x2279466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227946b: lea    rdi,[rbx+0x20]
    0x227946f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279474: mov    rdi,rbx
    0x2279477: pop    rbx
    0x2279478: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279480: push   rbx
    0x2279481: mov    rbx,rdi
    0x2279484: call   1f17110 <GameCore::Definition::BuildingReplace::~BuildingReplace()@plt>
    0x2279489: mov    rdi,rbx
    0x227948c: pop    rbx
    0x227948d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279450);
}

// XP2 pending 0x2285940
int32_t BuildingReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2285940: mov    eax,DWORD PTR [rdi+0x10]
    0x2285943: ret
    */
    ::xp2::unimplemented(0x2285940);
}

// XP2 pending 0x2287540
void BuildingReplace::SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference) {
    /* XP2 assembly
    0x2287540: mov    QWORD PTR [rdi+0x30],rsi
    0x2287544: ret
    */
    ::xp2::unimplemented(0x2287540);
}

// XP2 pending 0x2287570
void BuildingReplace::SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference) {
    /* XP2 assembly
    0x2287570: mov    QWORD PTR [rdi+0x38],rsi
    0x2287574: ret
    */
    ::xp2::unimplemented(0x2287570);
}

// XP2 pending 0x22b4850
void BuildingReplace::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b4850: mov    DWORD PTR [rdi+0x14],esi
    0x22b4853: ret
    */
    ::xp2::unimplemented(0x22b4850);
}

// XP2 pending 0x231b170
void BuildingReplace::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b170: ret
    */
    ::xp2::unimplemented(0x231b170);
}

} // namespace GameCore::Definition
