#include "GameCore/Definition/building_condition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ed6f0
void BuildingCondition::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ed6f0: push   r14
    0x21ed6f2: push   rbx
    0x21ed6f3: push   rax
    0x21ed6f4: mov    rbx,rsi
    0x21ed6f7: mov    r14,rdi
    0x21ed6fa: lea    rdi,[r14+0x20]
    0x21ed6fe: test   rbx,rbx
    0x21ed701: je     21ed715
    0x21ed703: mov    rsi,rbx
    0x21ed706: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed70b: mov    rdi,rbx
    0x21ed70e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ed713: jmp    21ed71c
    0x21ed715: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ed71a: xor    eax,eax
    0x21ed71c: mov    DWORD PTR [r14+0x18],eax
    0x21ed720: add    rsp,0x8
    0x21ed724: pop    rbx
    0x21ed725: pop    r14
    0x21ed727: ret
    */
    ::xp2::unimplemented(0x21ed6f0);
}

// XP2 pending 0x2226870
void BuildingCondition::Construct() {
    /* XP2 assembly
    0x2226870: push   r14
    0x2226872: push   rbx
    0x2226873: push   rax
    0x2226874: mov    rbx,rdi
    0x2226877: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222687c: mov    rax,QWORD PTR [rip+0x18faccd]        # 3b21550 <vtable for GameCore::Definition::BuildingCondition+0xfd9e8>
    0x2226883: add    rax,0x10
    0x2226887: mov    QWORD PTR [rbx],rax
    0x222688a: lea    rdi,[rbx+0x20]
    0x222688e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226893: add    rsp,0x8
    0x2226897: pop    rbx
    0x2226898: pop    r14
    0x222689a: ret
    0x222689b: mov    r14,rax
    0x222689e: mov    rdi,rbx
    0x22268a1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22268a6: mov    rdi,r14
    0x22268a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2226870);
}

// XP2 pending 0x22793b0
// XP2 pending 0x22793e0
void BuildingCondition::Destruct() {
    /* XP2 assembly
    0x22793b0: push   rbx
    0x22793b1: mov    rbx,rdi
    0x22793b4: mov    rax,QWORD PTR [rip+0x18a8195]        # 3b21550 <vtable for GameCore::Definition::BuildingCondition+0xfd9e8>
    0x22793bb: add    rax,0x10
    0x22793bf: mov    QWORD PTR [rbx],rax
    0x22793c2: lea    rdi,[rbx+0x20]
    0x22793c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22793cb: mov    rdi,rbx
    0x22793ce: pop    rbx
    0x22793cf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22793e0: push   rbx
    0x22793e1: mov    rbx,rdi
    0x22793e4: call   1f0cfe0 <GameCore::Definition::BuildingCondition::~BuildingCondition()@plt>
    0x22793e9: mov    rdi,rbx
    0x22793ec: pop    rbx
    0x22793ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22793b0);
}

// XP2 pending 0x231b120
void BuildingCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b120: push   r14
    0x231b122: push   rbx
    0x231b123: push   rax
    0x231b124: mov    r14,rsi
    0x231b127: mov    rbx,rdi
    0x231b12a: call   1f73fe0 <GameCore::Definition::BuildingCondition::GetTypeName() const@plt>
    0x231b12f: mov    rdi,rbx
    0x231b132: mov    rsi,r14
    0x231b135: mov    rdx,rax
    0x231b138: add    rsp,0x8
    0x231b13c: pop    rbx
    0x231b13d: pop    r14
    0x231b13f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b120);
}

// XP2 pending 0x231b150
const char * BuildingCondition::GetTypeName() const {
    /* XP2 assembly
    0x231b150: add    rdi,0x20
    0x231b154: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b150);
}

} // namespace GameCore::Definition
