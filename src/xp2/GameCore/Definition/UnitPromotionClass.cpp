#include "xp2/GameCore/Definition/UnitPromotionClass.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2110820
int32_t UnitPromotionClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2110820: mov    eax,DWORD PTR [rdi+0x10]
    0x2110823: ret
    */
    xp2::unimplemented(0x2110820);
}

// XP2 pending 0x221dc40
void UnitPromotionClass::SetName(const char * name) {
    /* XP2 assembly
    0x221dc40: add    rdi,0x28
    0x221dc44: test   rsi,rsi
    0x221dc47: je     221dc4e
    0x221dc49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dc4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221dc40);
}

// XP2 pending 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char * promotionClassType) {
    /* XP2 assembly
    0x221dc60: push   r14
    0x221dc62: push   rbx
    0x221dc63: push   rax
    0x221dc64: mov    rbx,rsi
    0x221dc67: mov    r14,rdi
    0x221dc6a: lea    rdi,[r14+0x20]
    0x221dc6e: test   rbx,rbx
    0x221dc71: je     221dc85
    0x221dc73: mov    rsi,rbx
    0x221dc76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dc7b: mov    rdi,rbx
    0x221dc7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221dc83: jmp    221dc8c
    0x221dc85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221dc8a: xor    eax,eax
    0x221dc8c: mov    DWORD PTR [r14+0x18],eax
    0x221dc90: add    rsp,0x8
    0x221dc94: pop    rbx
    0x221dc95: pop    r14
    0x221dc97: ret
    */
    xp2::unimplemented(0x221dc60);
}

// XP2 pending 0x22764e0
UnitPromotionClass::UnitPromotionClass() {
    /* XP2 assembly
    0x22764e0: push   r15
    0x22764e2: push   r14
    0x22764e4: push   rbx
    0x22764e5: mov    rbx,rdi
    0x22764e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22764ed: mov    rax,QWORD PTR [rip+0x18a009c]        # 3b16590 <vtable for GameCore::Definition::UnitPromotionClass+0xee528>
    0x22764f4: add    rax,0x10
    0x22764f8: mov    QWORD PTR [rbx],rax
    0x22764fb: lea    r14,[rbx+0x20]
    0x22764ff: mov    rdi,r14
    0x2276502: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276507: lea    rdi,[rbx+0x28]
    0x227650b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276510: lea    rdi,[rbx+0x30]
    0x2276514: call   1ecaa80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::DefinitionReferenceCollection()@plt>
    0x2276519: add    rbx,0x48
    0x227651d: mov    rdi,rbx
    0x2276520: pop    rbx
    0x2276521: pop    r14
    0x2276523: pop    r15
    0x2276525: jmp    1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x227652a: mov    r15,rax
    0x227652d: mov    rdi,r14
    0x2276530: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276535: jmp    227653a
    0x2276537: mov    r15,rax
    0x227653a: mov    rdi,rbx
    0x227653d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276542: mov    rdi,r15
    0x2276545: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22764e0);
}

// XP2 pending 0x2276550
void UnitPromotionClass::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276550: mov    DWORD PTR [rdi+0x10],esi
    0x2276553: ret
    */
    xp2::unimplemented(0x2276550);
}

// XP2 pending 0x22818b0
// XP2 pending 0x22818f0
UnitPromotionClass::~UnitPromotionClass() {
    /* XP2 assembly
    0x22818b0: push   rbx
    0x22818b1: mov    rbx,rdi
    0x22818b4: mov    rax,QWORD PTR [rip+0x1894cd5]        # 3b16590 <vtable for GameCore::Definition::UnitPromotionClass+0xee528>
    0x22818bb: add    rax,0x10
    0x22818bf: mov    QWORD PTR [rbx],rax
    0x22818c2: lea    rdi,[rbx+0x48]
    0x22818c6: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22818cb: lea    rdi,[rbx+0x30]
    0x22818cf: call   1f16410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::~DefinitionReferenceCollection()@plt>
    0x22818d4: lea    rdi,[rbx+0x28]
    0x22818d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22818dd: lea    rdi,[rbx+0x20]
    0x22818e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22818e6: mov    rdi,rbx
    0x22818e9: pop    rbx
    0x22818ea: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22818f0: push   rbx
    0x22818f1: mov    rbx,rdi
    0x22818f4: call   1e368a0 <GameCore::Definition::UnitPromotionClass::~UnitPromotionClass()@plt>
    0x22818f9: mov    rdi,rbx
    0x22818fc: pop    rbx
    0x22818fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22818b0);
}

// XP2 pending 0x2315740
void UnitPromotionClass::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2315740: mov    DWORD PTR [rdi+0x14],esi
    0x2315743: ret
    */
    xp2::unimplemented(0x2315740);
}

// XP2 pending 0x231f120
void UnitPromotionClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f120: push   r14
    0x231f122: push   rbx
    0x231f123: push   rax
    0x231f124: mov    r14,rsi
    0x231f127: mov    rbx,rdi
    0x231f12a: call   1ed4570 <GameCore::Definition::UnitPromotionClass::GetTypeName() const@plt>
    0x231f12f: mov    rdi,rbx
    0x231f132: mov    rsi,r14
    0x231f135: mov    rdx,rax
    0x231f138: add    rsp,0x8
    0x231f13c: pop    rbx
    0x231f13d: pop    r14
    0x231f13f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f120);
}

// XP2 pending 0x2325570
void UnitPromotionClass::SetPromotionCollection(GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2325570: add    rdi,0x30
    0x2325574: jmp    1eb02a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>&&)@plt>
    */
    xp2::unimplemented(0x2325570);
}

// XP2 pending 0x2325630
void UnitPromotionClass::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2325630: add    rdi,0x48
    0x2325634: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2325630);
}

// XP2 pending 0x295e360
const char * UnitPromotionClass::GetName() const {
    /* XP2 assembly
    0x295e360: add    rdi,0x28
    0x295e364: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295e360);
}

} // namespace xp2::GameCore::Definition
