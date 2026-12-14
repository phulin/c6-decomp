#include "GameCore/Definition/building_great_work.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d5300
const GameCore::Definition::GreatWorkObjectTypeReferenceCollection & Building_GreatWork::GetValidObjectTypes() const {
    /* XP2 assembly
    0x21d5300: lea    rax,[rdi+0x58]
    0x21d5304: ret
    */
    ::xp2::unimplemented(0x21d5300);
}

// XP2 pending 0x21ede30
void Building_GreatWork::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ede30: add    rdi,0x30
    0x21ede34: test   rsi,rsi
    0x21ede37: je     21ede3e
    0x21ede39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ede3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ede30);
}

// XP2 pending 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    /* XP2 assembly
    0x21ede50: push   r14
    0x21ede52: push   rbx
    0x21ede53: push   rax
    0x21ede54: mov    rbx,rsi
    0x21ede57: mov    r14,rdi
    0x21ede5a: lea    rdi,[r14+0x38]
    0x21ede5e: test   rbx,rbx
    0x21ede61: je     21ede75
    0x21ede63: mov    rsi,rbx
    0x21ede66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ede6b: mov    rdi,rbx
    0x21ede6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ede73: jmp    21ede7c
    0x21ede75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ede7a: xor    eax,eax
    0x21ede7c: mov    DWORD PTR [r14+0x18],eax
    0x21ede80: add    rsp,0x8
    0x21ede84: pop    rbx
    0x21ede85: pop    r14
    0x21ede87: ret
    */
    ::xp2::unimplemented(0x21ede50);
}

// XP2 pending 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char * themingBonusDescription) {
    /* XP2 assembly
    0x21ede90: push   r14
    0x21ede92: push   rbx
    0x21ede93: push   rax
    0x21ede94: mov    rbx,rdi
    0x21ede97: test   rsi,rsi
    0x21ede9a: je     21edec6
    0x21ede9c: mov    r14,rsp
    0x21ede9f: mov    rdi,r14
    0x21edea2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21edea7: add    rbx,0x40
    0x21edeab: mov    rdi,rbx
    0x21edeae: mov    rsi,r14
    0x21edeb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21edeb6: mov    rdi,rsp
    0x21edeb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21edebe: add    rsp,0x8
    0x21edec2: pop    rbx
    0x21edec3: pop    r14
    0x21edec5: ret
    0x21edec6: add    rbx,0x40
    0x21edeca: mov    rdi,rbx
    0x21edecd: add    rsp,0x8
    0x21eded1: pop    rbx
    0x21eded2: pop    r14
    0x21eded4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eded9: mov    rbx,rax
    0x21ededc: mov    rdi,rsp
    0x21ededf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21edee4: mov    rdi,rbx
    0x21edee7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ede90);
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

// XP2 pending 0x22273c0
void Building_GreatWork::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22273c0: mov    DWORD PTR [rdi+0x10],esi
    0x22273c3: ret
    */
    ::xp2::unimplemented(0x22273c0);
}

// XP2 pending 0x22273d0
void Building_GreatWork::SetNonUniquePersonTourism(int32_t nonUniquePersonTourism) {
    /* XP2 assembly
    0x22273d0: mov    DWORD PTR [rdi+0x1c],esi
    0x22273d3: ret
    */
    ::xp2::unimplemented(0x22273d0);
}

// XP2 pending 0x22273e0
void Building_GreatWork::SetNonUniquePersonYield(int32_t nonUniquePersonYield) {
    /* XP2 assembly
    0x22273e0: mov    DWORD PTR [rdi+0x20],esi
    0x22273e3: ret
    */
    ::xp2::unimplemented(0x22273e0);
}

// XP2 pending 0x22273f0
void Building_GreatWork::SetNumSlots(int32_t numSlots) {
    /* XP2 assembly
    0x22273f0: mov    DWORD PTR [rdi+0x24],esi
    0x22273f3: ret
    */
    ::xp2::unimplemented(0x22273f0);
}

// XP2 pending 0x2227400
void Building_GreatWork::SetIsThemingSameEras(bool themingSameEras) {
    /* XP2 assembly
    0x2227400: mov    al,BYTE PTR [rdi+0x50]
    0x2227403: and    al,0xfe
    0x2227405: or     al,sil
    0x2227408: mov    BYTE PTR [rdi+0x50],al
    0x222740b: ret
    */
    ::xp2::unimplemented(0x2227400);
}

// XP2 pending 0x2227410
void Building_GreatWork::SetIsThemingSameObjectType(bool themingSameObjectType) {
    /* XP2 assembly
    0x2227410: mov    al,BYTE PTR [rdi+0x50]
    0x2227413: add    sil,sil
    0x2227416: and    al,0xfd
    0x2227418: or     al,sil
    0x222741b: mov    BYTE PTR [rdi+0x50],al
    0x222741e: ret
    */
    ::xp2::unimplemented(0x2227410);
}

// XP2 pending 0x2227420
void Building_GreatWork::SetThemingTourismMultiplier(int32_t themingTourismMultiplier) {
    /* XP2 assembly
    0x2227420: mov    DWORD PTR [rdi+0x28],esi
    0x2227423: ret
    */
    ::xp2::unimplemented(0x2227420);
}

// XP2 pending 0x2227430
void Building_GreatWork::SetIsThemingUniqueCivs(bool themingUniqueCivs) {
    /* XP2 assembly
    0x2227430: mov    al,BYTE PTR [rdi+0x50]
    0x2227433: shl    sil,0x2
    0x2227437: and    al,0xfb
    0x2227439: or     al,sil
    0x222743c: mov    BYTE PTR [rdi+0x50],al
    0x222743f: ret
    */
    ::xp2::unimplemented(0x2227430);
}

// XP2 pending 0x2227440
void Building_GreatWork::SetIsThemingUniquePerson(bool themingUniquePerson) {
    /* XP2 assembly
    0x2227440: mov    al,BYTE PTR [rdi+0x50]
    0x2227443: shl    sil,0x3
    0x2227447: and    al,0xf7
    0x2227449: or     al,sil
    0x222744c: mov    BYTE PTR [rdi+0x50],al
    0x222744f: ret
    */
    ::xp2::unimplemented(0x2227440);
}

// XP2 pending 0x2227450
void Building_GreatWork::SetThemingYieldMultiplier(int32_t themingYieldMultiplier) {
    /* XP2 assembly
    0x2227450: mov    DWORD PTR [rdi+0x2c],esi
    0x2227453: ret
    */
    ::xp2::unimplemented(0x2227450);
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

// XP2 pending 0x2285150
int32_t Building_GreatWork::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2285150: mov    eax,DWORD PTR [rdi+0x10]
    0x2285153: ret
    */
    ::xp2::unimplemented(0x2285150);
}

// XP2 pending 0x22879b0
void Building_GreatWork::SetValidObjectTypes(GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    /* XP2 assembly
    0x22879b0: add    rdi,0x58
    0x22879b4: jmp    1f74430 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>&&)@plt>
    */
    ::xp2::unimplemented(0x22879b0);
}

// XP2 pending 0x22b1ad0
void Building_GreatWork::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b1ad0: mov    DWORD PTR [rdi+0x14],esi
    0x22b1ad3: ret
    */
    ::xp2::unimplemented(0x22b1ad0);
}

// XP2 pending 0x231b020
void Building_GreatWork::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b020: ret
    */
    ::xp2::unimplemented(0x231b020);
}

} // namespace GameCore::Definition
