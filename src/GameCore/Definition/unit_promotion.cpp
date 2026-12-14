#include "GameCore/Definition/unit_promotion.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d6360
int32_t UnitPromotion::GetLevel() const {
    /* XP2 assembly
    0x21d6360: mov    eax,DWORD PTR [rdi+0x24]
    0x21d6363: ret
    */
    ::xp2::unimplemented(0x21d6360);
}

// XP2 pending 0x221d940
void UnitPromotion::SetDescription(const char * description) {
    /* XP2 assembly
    0x221d940: add    rdi,0x50
    0x221d944: test   rsi,rsi
    0x221d947: je     221d94e
    0x221d949: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d94e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221d940);
}

// XP2 pending 0x221d960
void UnitPromotion::SetName(const char * name) {
    /* XP2 assembly
    0x221d960: add    rdi,0x58
    0x221d964: test   rsi,rsi
    0x221d967: je     221d96e
    0x221d969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221d960);
}

// XP2 pending 0x221d980
void UnitPromotion::SetPromotionClass(const char * promotionClass) {
    /* XP2 assembly
    0x221d980: push   r15
    0x221d982: push   r14
    0x221d984: push   rbx
    0x221d985: sub    rsp,0x10
    0x221d989: mov    rbx,rsi
    0x221d98c: mov    r14,rdi
    0x221d98f: test   rbx,rbx
    0x221d992: je     221d9c4
    0x221d994: lea    r15,[rsp+0x8]
    0x221d999: mov    rdi,r15
    0x221d99c: mov    rsi,rbx
    0x221d99f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d9a4: lea    rdi,[r14+0x30]
    0x221d9a8: mov    rsi,r15
    0x221d9ab: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d9b0: lea    rdi,[rsp+0x8]
    0x221d9b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d9ba: mov    rdi,rbx
    0x221d9bd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221d9c2: jmp    221d9cf
    0x221d9c4: lea    rdi,[r14+0x30]
    0x221d9c8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d9cd: xor    eax,eax
    0x221d9cf: mov    DWORD PTR [r14+0x1c],eax
    0x221d9d3: add    rsp,0x10
    0x221d9d7: pop    rbx
    0x221d9d8: pop    r14
    0x221d9da: pop    r15
    0x221d9dc: ret
    0x221d9dd: mov    rbx,rax
    0x221d9e0: lea    rdi,[rsp+0x8]
    0x221d9e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d9ea: mov    rdi,rbx
    0x221d9ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221d980);
}

// XP2 pending 0x221da00
void UnitPromotion::SetSpecialization(const char * specialization) {
    /* XP2 assembly
    0x221da00: push   r14
    0x221da02: push   rbx
    0x221da03: push   rax
    0x221da04: mov    rbx,rdi
    0x221da07: test   rsi,rsi
    0x221da0a: je     221da36
    0x221da0c: mov    r14,rsp
    0x221da0f: mov    rdi,r14
    0x221da12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221da17: add    rbx,0x40
    0x221da1b: mov    rdi,rbx
    0x221da1e: mov    rsi,r14
    0x221da21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221da26: mov    rdi,rsp
    0x221da29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221da2e: add    rsp,0x8
    0x221da32: pop    rbx
    0x221da33: pop    r14
    0x221da35: ret
    0x221da36: add    rbx,0x40
    0x221da3a: mov    rdi,rbx
    0x221da3d: add    rsp,0x8
    0x221da41: pop    rbx
    0x221da42: pop    r14
    0x221da44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221da49: mov    rbx,rax
    0x221da4c: mov    rdi,rsp
    0x221da4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221da54: mov    rdi,rbx
    0x221da57: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221da00);
}

// XP2 pending 0x221da60
void UnitPromotion::SetUnitPromotionType(const char * unitPromotionType) {
    /* XP2 assembly
    0x221da60: push   r14
    0x221da62: push   rbx
    0x221da63: push   rax
    0x221da64: mov    rbx,rsi
    0x221da67: mov    r14,rdi
    0x221da6a: lea    rdi,[r14+0x28]
    0x221da6e: test   rbx,rbx
    0x221da71: je     221da85
    0x221da73: mov    rsi,rbx
    0x221da76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221da7b: mov    rdi,rbx
    0x221da7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221da83: jmp    221da8c
    0x221da85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221da8a: xor    eax,eax
    0x221da8c: mov    DWORD PTR [r14+0x18],eax
    0x221da90: add    rsp,0x8
    0x221da94: pop    rbx
    0x221da95: pop    r14
    0x221da97: ret
    */
    ::xp2::unimplemented(0x221da60);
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

// XP2 pending 0x2276280
void UnitPromotion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276280: mov    DWORD PTR [rdi+0x10],esi
    0x2276283: ret
    */
    ::xp2::unimplemented(0x2276280);
}

// XP2 pending 0x2276290
void UnitPromotion::SetColumn(int32_t column) {
    /* XP2 assembly
    0x2276290: mov    DWORD PTR [rdi+0x20],esi
    0x2276293: ret
    */
    ::xp2::unimplemented(0x2276290);
}

// XP2 pending 0x22762a0
void UnitPromotion::SetLevel(int32_t level) {
    /* XP2 assembly
    0x22762a0: mov    DWORD PTR [rdi+0x24],esi
    0x22762a3: ret
    */
    ::xp2::unimplemented(0x22762a0);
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

// XP2 pending 0x2314f10
void UnitPromotion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2314f10: mov    DWORD PTR [rdi+0x14],esi
    0x2314f13: ret
    */
    ::xp2::unimplemented(0x2314f10);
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

// XP2 pending 0x2324ef0
int32_t UnitPromotion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324ef0: mov    eax,DWORD PTR [rdi+0x10]
    0x2324ef3: ret
    */
    ::xp2::unimplemented(0x2324ef0);
}

// XP2 pending 0x23251d0
void UnitPromotion::SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    /* XP2 assembly
    0x23251d0: add    rdi,0x60
    0x23251d4: jmp    1e0c820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>&&)@plt>
    */
    ::xp2::unimplemented(0x23251d0);
}

// XP2 pending 0x2325290
void UnitPromotion::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x2325290: mov    QWORD PTR [rdi+0x78],rsi
    0x2325294: ret
    */
    ::xp2::unimplemented(0x2325290);
}

// XP2 pending 0x295bde0
const char * UnitPromotion::GetName() const {
    /* XP2 assembly
    0x295bde0: add    rdi,0x58
    0x295bde4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295bde0);
}

} // namespace GameCore::Definition
