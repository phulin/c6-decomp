
#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotion
// XP2 pending 0x22761c0
GameCore::Definition::UnitPromotion::UnitPromotion() {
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
    throw "TODO: reconstruct 0x22761c0";
}
// XP2 pending 0x22817f0
GameCore::Definition::UnitPromotion::~UnitPromotion() {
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
    throw "TODO: reconstruct 0x22817f0";
}
// XP2 pending 0x2281850
GameCore::Definition::UnitPromotion::~UnitPromotion() {
    /* XP2 assembly
    0x2281850: push   rbx
    0x2281851: mov    rbx,rdi
    0x2281854: call   1f68450 <GameCore::Definition::UnitPromotion::~UnitPromotion()@plt>
    0x2281859: mov    rdi,rbx
    0x228185c: pop    rbx
    0x228185d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281850";
}
// XP2 pending 0x2324ef0
int32 GameCore::Definition::UnitPromotion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324ef0: mov    eax,DWORD PTR [rdi+0x10]
    0x2324ef3: ret
    */
    throw "TODO: reconstruct 0x2324ef0";
}
// XP2 pending 0x2276280
void GameCore::Definition::UnitPromotion::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2276280: mov    DWORD PTR [rdi+0x10],esi
    0x2276283: ret
    */
    throw "TODO: reconstruct 0x2276280";
}
// XP2 pending 0x2314f10
void GameCore::Definition::UnitPromotion::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2314f10: mov    DWORD PTR [rdi+0x14],esi
    0x2314f13: ret
    */
    throw "TODO: reconstruct 0x2314f10";
}
// XP2 pending 0x2276290
void GameCore::Definition::UnitPromotion::SetColumn(int32 column) {
    /* XP2 assembly
    0x2276290: mov    DWORD PTR [rdi+0x20],esi
    0x2276293: ret
    */
    throw "TODO: reconstruct 0x2276290";
}
// XP2 pending 0x221d940
void GameCore::Definition::UnitPromotion::SetDescription(const char * description) {
    /* XP2 assembly
    0x221d940: add    rdi,0x50
    0x221d944: test   rsi,rsi
    0x221d947: je     221d94e
    0x221d949: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d94e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221d940";
}
// XP2 pending 0x21d6360
int32 GameCore::Definition::UnitPromotion::GetLevel() const {
    /* XP2 assembly
    0x21d6360: mov    eax,DWORD PTR [rdi+0x24]
    0x21d6363: ret
    */
    throw "TODO: reconstruct 0x21d6360";
}
// XP2 pending 0x22762a0
void GameCore::Definition::UnitPromotion::SetLevel(int32 level) {
    /* XP2 assembly
    0x22762a0: mov    DWORD PTR [rdi+0x24],esi
    0x22762a3: ret
    */
    throw "TODO: reconstruct 0x22762a0";
}
// XP2 pending 0x295bde0
const char * GameCore::Definition::UnitPromotion::GetName() const {
    /* XP2 assembly
    0x295bde0: add    rdi,0x58
    0x295bde4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295bde0";
}
// XP2 pending 0x221d960
void GameCore::Definition::UnitPromotion::SetName(const char * name) {
    /* XP2 assembly
    0x221d960: add    rdi,0x58
    0x221d964: test   rsi,rsi
    0x221d967: je     221d96e
    0x221d969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221d960";
}
// XP2 pending 0x221d980
void GameCore::Definition::UnitPromotion::SetPromotionClass(const char * promotionClass) {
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
    throw "TODO: reconstruct 0x221d980";
}
// XP2 pending 0x221da00
void GameCore::Definition::UnitPromotion::SetSpecialization(const char * specialization) {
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
    throw "TODO: reconstruct 0x221da00";
}
// XP2 pending 0x221da60
void GameCore::Definition::UnitPromotion::SetUnitPromotionType(const char * unitPromotionType) {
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
    throw "TODO: reconstruct 0x221da60";
}
// XP2 pending 0x23251d0
void GameCore::Definition::UnitPromotion::SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    /* XP2 assembly
    0x23251d0: add    rdi,0x60
    0x23251d4: jmp    1e0c820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x23251d0";
}
// XP2 pending 0x2325290
void GameCore::Definition::UnitPromotion::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x2325290: mov    QWORD PTR [rdi+0x78],rsi
    0x2325294: ret
    */
    throw "TODO: reconstruct 0x2325290";
}
// XP2 pending 0x231f0c0
void GameCore::Definition::UnitPromotion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231f0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionCollectionBuilder
// XP2 pending 0x221daa0
GameCore::Definition::UnitPromotion * GameCore::Definition::UnitPromotionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221daa0: push   r14
    0x221daa2: push   rbx
    0x221daa3: push   rax
    0x221daa4: mov    rbx,rdi
    0x221daa7: mov    edi,0x80
    0x221daac: call   1e72570 <operator new(unsigned long)@plt>
    0x221dab1: mov    r14,rax
    0x221dab4: xorps  xmm0,xmm0
    0x221dab7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x221dabc: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221dac1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221dac6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221dacb: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221dad0: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221dad5: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221dada: movaps XMMWORD PTR [r14],xmm0
    0x221dade: mov    rdi,r14
    0x221dae1: call   1dfeeb0 <GameCore::Definition::UnitPromotion::UnitPromotion()@plt>
    0x221dae6: mov    rax,QWORD PTR [rbx]
    0x221dae9: xor    esi,esi
    0x221daeb: mov    rdi,rbx
    0x221daee: call   QWORD PTR [rax+0xf8]
    0x221daf4: mov    rdi,r14
    0x221daf7: mov    esi,eax
    0x221daf9: call   1ed1f50 <GameCore::Definition::UnitPromotion::SetDatabaseRowId(int)@plt>
    0x221dafe: mov    rax,QWORD PTR [rbx]
    0x221db01: mov    esi,0x1
    0x221db06: mov    rdi,rbx
    0x221db09: call   QWORD PTR [rax+0xf8]
    0x221db0f: mov    rdi,r14
    0x221db12: mov    esi,eax
    0x221db14: call   1e58220 <GameCore::Definition::UnitPromotion::SetColumn(int)@plt>
    0x221db19: mov    rax,QWORD PTR [rbx]
    0x221db1c: mov    esi,0x2
    0x221db21: mov    rdi,rbx
    0x221db24: call   QWORD PTR [rax+0xe8]
    0x221db2a: mov    rdi,r14
    0x221db2d: mov    rsi,rax
    0x221db30: call   1e6fc60 <GameCore::Definition::UnitPromotion::SetDescription(char const*)@plt>
    0x221db35: mov    rax,QWORD PTR [rbx]
    0x221db38: mov    esi,0x3
    0x221db3d: mov    rdi,rbx
    0x221db40: call   QWORD PTR [rax+0xf8]
    0x221db46: mov    rdi,r14
    0x221db49: mov    esi,eax
    0x221db4b: call   1f1b590 <GameCore::Definition::UnitPromotion::SetLevel(int)@plt>
    0x221db50: mov    rax,QWORD PTR [rbx]
    0x221db53: mov    esi,0x4
    0x221db58: mov    rdi,rbx
    0x221db5b: call   QWORD PTR [rax+0xe8]
    0x221db61: mov    rdi,r14
    0x221db64: mov    rsi,rax
    0x221db67: call   1f66480 <GameCore::Definition::UnitPromotion::SetName(char const*)@plt>
    0x221db6c: mov    rax,QWORD PTR [rbx]
    0x221db6f: mov    esi,0x5
    0x221db74: mov    rdi,rbx
    0x221db77: call   QWORD PTR [rax+0xd0]
    0x221db7d: cmp    eax,0x5
    0x221db80: jne    221db89
    0x221db82: xor    esi,esi
    0x221db84: mov    rdi,r14
    0x221db87: jmp    221dba0
    0x221db89: mov    rax,QWORD PTR [rbx]
    0x221db8c: mov    esi,0x5
    0x221db91: mov    rdi,rbx
    0x221db94: call   QWORD PTR [rax+0xe8]
    0x221db9a: mov    rdi,r14
    0x221db9d: mov    rsi,rax
    0x221dba0: call   1e49880 <GameCore::Definition::UnitPromotion::SetPromotionClass(char const*)@plt>
    0x221dba5: mov    rax,QWORD PTR [rbx]
    0x221dba8: mov    esi,0x6
    0x221dbad: mov    rdi,rbx
    0x221dbb0: call   QWORD PTR [rax+0xd0]
    0x221dbb6: cmp    eax,0x5
    0x221dbb9: jne    221dbc2
    0x221dbbb: xor    esi,esi
    0x221dbbd: mov    rdi,r14
    0x221dbc0: jmp    221dbd9
    0x221dbc2: mov    rax,QWORD PTR [rbx]
    0x221dbc5: mov    esi,0x6
    0x221dbca: mov    rdi,rbx
    0x221dbcd: call   QWORD PTR [rax+0xe8]
    0x221dbd3: mov    rdi,r14
    0x221dbd6: mov    rsi,rax
    0x221dbd9: call   1e410d0 <GameCore::Definition::UnitPromotion::SetSpecialization(char const*)@plt>
    0x221dbde: mov    rax,QWORD PTR [rbx]
    0x221dbe1: mov    esi,0x7
    0x221dbe6: mov    rdi,rbx
    0x221dbe9: call   QWORD PTR [rax+0xe8]
    0x221dbef: mov    rdi,r14
    0x221dbf2: mov    rsi,rax
    0x221dbf5: call   1e5c590 <GameCore::Definition::UnitPromotion::SetUnitPromotionType(char const*)@plt>
    0x221dbfa: mov    rax,r14
    0x221dbfd: add    rsp,0x8
    0x221dc01: pop    rbx
    0x221dc02: pop    r14
    0x221dc04: ret
    0x221dc05: mov    rbx,rax
    0x221dc08: mov    rdi,r14
    0x221dc0b: call   1e79f60 <operator delete(void*)@plt>
    0x221dc10: mov    rdi,rbx
    0x221dc13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221daa0";
}
// XP2 pending 0x221dc20
const char * GameCore::Definition::UnitPromotionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221dc20: lea    rax,[rip+0xc2550b]        # 2e43132 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd512>
    0x221dc27: ret
    */
    throw "TODO: reconstruct 0x221dc20";
}
// XP2 pending 0x221dc30
const char * GameCore::Definition::UnitPromotionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221dc30: lea    rax,[rip+0xc2551f]        # 2e43156 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd536>
    0x221dc37: ret
    */
    throw "TODO: reconstruct 0x221dc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder
// XP2 pending 0x2324ee0
const char * GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324ee0: lea    rax,[rip+0xb33767]        # 2e5864e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22a2e>
    0x2324ee7: ret
    */
    throw "TODO: reconstruct 0x2324ee0";
}
// XP2 pending 0x2324f80
void GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    /* XP2 assembly
    0x2324f80: jmp    1e012b0 <GameCore::Definition::UnitPromotion::SetPrereqUnitPromotionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x2324f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder
// XP2 pending 0x2325270
const char * GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325270: lea    rax,[rip+0xb3347b]        # 2e586f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22ad2>
    0x2325277: ret
    */
    throw "TODO: reconstruct 0x2325270";
}
// XP2 pending 0x2325280
void GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x2325280: jmp    1e74d80 <GameCore::Definition::UnitPromotion::SetPromotionClassReference(GameCore::Definition::UnitPromotionClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2325280";
}
#endif // XP2 scaffold
