#include "GameCore/Definition/building_great_work.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede30
void Building_GreatWork::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? c6::initialization::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char* themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.reset();
}

// XP2 pending 0x2227330
void Building_GreatWork::Construct() {
    /* XP2 assembly
    0x2227330: push   r15
    0x2227332: push   r14
    0x2227334: push   r12
    0x2227336: push   rbx
    0x2227337: push   rax
    0x2227338: mov    rbx,rdi
    0x222733b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227340: mov    rax,QWORD PTR [rip+0x18f7301]        # 3b1e648 <vtable for GameCore::Definition::Building_GreatWork+0xfa960>
    0x2227347: add    rax,0x10
    0x222734b: mov    QWORD PTR [rbx],rax
    0x222734e: lea    r14,[rbx+0x30]
    0x2227352: mov    rdi,r14
    0x2227355: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222735a: lea    r12,[rbx+0x38]
    0x222735e: mov    rdi,r12
    0x2227361: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227366: lea    rdi,[rbx+0x40]
    0x222736a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222736f: add    rbx,0x58
    0x2227373: mov    rdi,rbx
    0x2227376: add    rsp,0x8
    0x222737a: pop    rbx
    0x222737b: pop    r12
    0x222737d: pop    r14
    0x222737f: pop    r15
    0x2227381: jmp    1f447e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::DefinitionReferenceCollection()@plt>
    0x2227386: mov    r15,rax
    0x2227389: mov    rdi,r12
    0x222738c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227391: jmp    2227396
    0x2227393: mov    r15,rax
    0x2227396: mov    rdi,r14
    0x2227399: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222739e: jmp    22273a3
    0x22273a0: mov    r15,rax
    0x22273a3: mov    rdi,rbx
    0x22273a6: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22273ab: mov    rdi,r15
    0x22273ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2227330);
}

// XP2 pending 0x22795a0
// XP2 pending 0x22795e0
void Building_GreatWork::Destruct() {
    /* XP2 assembly
    0x22795a0: push   rbx
    0x22795a1: mov    rbx,rdi
    0x22795a4: mov    rax,QWORD PTR [rip+0x18a509d]        # 3b1e648 <vtable for GameCore::Definition::Building_GreatWork+0xfa960>
    0x22795ab: add    rax,0x10
    0x22795af: mov    QWORD PTR [rbx],rax
    0x22795b2: lea    rdi,[rbx+0x58]
    0x22795b6: call   1e21f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::~DefinitionReferenceCollection()@plt>
    0x22795bb: lea    rdi,[rbx+0x40]
    0x22795bf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22795c4: lea    rdi,[rbx+0x38]
    0x22795c8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22795cd: lea    rdi,[rbx+0x30]
    0x22795d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22795d6: mov    rdi,rbx
    0x22795d9: pop    rbx
    0x22795da: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22795e0: push   rbx
    0x22795e1: mov    rbx,rdi
    0x22795e4: call   1ef0d20 <GameCore::Definition::Building_GreatWork::~Building_GreatWork()@plt>
    0x22795e9: mov    rdi,rbx
    0x22795ec: pop    rbx
    0x22795ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22795a0);
}

// XP2 pending 0x231b020
void Building_GreatWork::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b020: ret
    */
    ::xp2::unimplemented(0x231b020);
}

} // namespace GameCore::Definition
