#include "GameCore/Definition/unit_promotion.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d940
void UnitPromotion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221d960
void UnitPromotion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221d980
void UnitPromotion::SetPromotionClass(const char* promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.reset();
    m_PromotionClassHash = promotionClass ? c6::initialization::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221da00
void UnitPromotion::SetSpecialization(const char* specialization) {
    if (specialization) m_Specialization = specialization;
    else m_Specialization.reset();
}

// Linux XP2 RVA 0x221da60
void UnitPromotion::SetUnitPromotionType(const char* unitPromotionType) {
    m_UnitPromotionType = unitPromotionType ? unitPromotionType : "";
    m_UnitPromotionTypeHash = unitPromotionType ? c6::initialization::MakeHash(unitPromotionType) : 0;
}

// XP2 pending 0x22761c0
void UnitPromotion::Construct() {
    /* XP2 assembly
    0x22761c0: push   rbp
    0x22761c1: push   r15
    0x22761c3: push   r14
    0x22761c5: push   r13
    0x22761c7: push   r12
    0x22761c9: push   rbx
    0x22761ca: push   rax
    0x22761cb: mov    rbx,rdi
    0x22761ce: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22761d3: mov    rax,QWORD PTR [rip+0x18aa09e]        # 3b20278 <vtable for GameCore::Definition::UnitPromotion+0xf8250>
    0x22761da: add    rax,0x10
    0x22761de: mov    QWORD PTR [rbx],rax
    0x22761e1: lea    r14,[rbx+0x28]
    0x22761e5: mov    rdi,r14
    0x22761e8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22761ed: lea    r15,[rbx+0x30]
    0x22761f1: mov    rdi,r15
    0x22761f4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22761f9: lea    r13,[rbx+0x40]
    0x22761fd: mov    rdi,r13
    0x2276200: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276205: lea    rbp,[rbx+0x50]
    0x2276209: mov    rdi,rbp
    0x227620c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276211: lea    rdi,[rbx+0x58]
    0x2276215: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227621a: add    rbx,0x60
    0x227621e: mov    rdi,rbx
    0x2276221: add    rsp,0x8
    0x2276225: pop    rbx
    0x2276226: pop    r12
    0x2276228: pop    r13
    0x227622a: pop    r14
    0x227622c: pop    r15
    0x227622e: pop    rbp
    0x227622f: jmp    1e12de0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::DefinitionReferenceCollection()@plt>
    0x2276234: mov    r12,rax
    0x2276237: mov    rdi,rbp
    0x227623a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227623f: jmp    2276244
    0x2276241: mov    r12,rax
    0x2276244: mov    rdi,r13
    0x2276247: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227624c: jmp    2276251
    0x227624e: mov    r12,rax
    0x2276251: mov    rdi,r15
    0x2276254: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2276259: jmp    227625e
    0x227625b: mov    r12,rax
    0x227625e: mov    rdi,r14
    0x2276261: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276266: jmp    227626b
    0x2276268: mov    r12,rax
    0x227626b: mov    rdi,rbx
    0x227626e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276273: mov    rdi,r12
    0x2276276: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22761c0);
}

// XP2 pending 0x22817f0
// XP2 pending 0x2281850
void UnitPromotion::Destruct() {
    /* XP2 assembly
    0x22817f0: push   rbx
    0x22817f1: mov    rbx,rdi
    0x22817f4: mov    rax,QWORD PTR [rip+0x189ea7d]        # 3b20278 <vtable for GameCore::Definition::UnitPromotion+0xf8250>
    0x22817fb: add    rax,0x10
    0x22817ff: mov    QWORD PTR [rbx],rax
    0x2281802: lea    rdi,[rbx+0x60]
    0x2281806: call   1f1d720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionReferenceCollection()@plt>
    0x228180b: lea    rdi,[rbx+0x58]
    0x228180f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281814: lea    rdi,[rbx+0x50]
    0x2281818: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228181d: lea    rdi,[rbx+0x40]
    0x2281821: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281826: lea    rdi,[rbx+0x30]
    0x228182a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228182f: lea    rdi,[rbx+0x28]
    0x2281833: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281838: mov    rdi,rbx
    0x228183b: pop    rbx
    0x228183c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281850: push   rbx
    0x2281851: mov    rbx,rdi
    0x2281854: call   1f68450 <GameCore::Definition::UnitPromotion::~UnitPromotion()@plt>
    0x2281859: mov    rdi,rbx
    0x228185c: pop    rbx
    0x228185d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22817f0);
}

// XP2 pending 0x231f0c0
void UnitPromotion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f0c0: push   r14
    0x231f0c2: push   rbx
    0x231f0c3: push   rax
    0x231f0c4: mov    r14,rsi
    0x231f0c7: mov    rbx,rdi
    0x231f0ca: call   1ec8a60 <GameCore::Definition::UnitPromotion::GetTypeName() const@plt>
    0x231f0cf: mov    rdi,rbx
    0x231f0d2: mov    rsi,r14
    0x231f0d5: mov    rdx,rax
    0x231f0d8: add    rsp,0x8
    0x231f0dc: pop    rbx
    0x231f0dd: pop    r14
    0x231f0df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f0c0);
}

// Linux XP2 RVA 0x295bde0
const char* UnitPromotion::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
