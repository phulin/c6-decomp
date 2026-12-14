#include "GameCore/Definition/unit_promotion_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dc40
void UnitPromotionClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221dc60
void UnitPromotionClass::SetPromotionClassType(const char* promotionClassType) {
    m_PromotionClassType = promotionClassType ? promotionClassType : "";
    m_PromotionClassTypeHash = promotionClassType ? c6::initialization::MakeHash(promotionClassType) : 0;
}

// XP2 pending 0x22764e0
void UnitPromotionClass::Construct() {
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
    ::xp2::unimplemented(0x22764e0);
}

// XP2 pending 0x22818b0
// XP2 pending 0x22818f0
void UnitPromotionClass::Destruct() {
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
    ::xp2::unimplemented(0x22818b0);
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
    ::xp2::unimplemented(0x231f120);
}

// Linux XP2 RVA 0x295e360
const char* UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
