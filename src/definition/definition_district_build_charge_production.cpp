
#if 0 // XP2 scaffold
// GameCore::Definition::District_BuildChargeProduction
// XP2 pending 0x2230390
GameCore::Definition::District_BuildChargeProduction::District_BuildChargeProduction() {
    /* XP2 assembly
    0x2230390: push   r15
    0x2230392: push   r14
    0x2230394: push   rbx
    0x2230395: mov    rbx,rdi
    0x2230398: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223039d: mov    rax,QWORD PTR [rip+0x18e249c]        # 3b12840 <vtable for GameCore::Definition::District_BuildChargeProduction+0xedf58>
    0x22303a4: add    rax,0x10
    0x22303a8: mov    QWORD PTR [rbx],rax
    0x22303ab: lea    r14,[rbx+0x20]
    0x22303af: mov    rdi,r14
    0x22303b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22303b7: lea    rdi,[rbx+0x28]
    0x22303bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22303c0: pop    rbx
    0x22303c1: pop    r14
    0x22303c3: pop    r15
    0x22303c5: ret
    0x22303c6: mov    r15,rax
    0x22303c9: mov    rdi,r14
    0x22303cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22303d1: jmp    22303d6
    0x22303d3: mov    r15,rax
    0x22303d6: mov    rdi,rbx
    0x22303d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22303de: mov    rdi,r15
    0x22303e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230390";
}
// XP2 pending 0x227b140
GameCore::Definition::District_BuildChargeProduction::~District_BuildChargeProduction() {
    /* XP2 assembly
    0x227b140: push   rbx
    0x227b141: mov    rbx,rdi
    0x227b144: mov    rax,QWORD PTR [rip+0x18976f5]        # 3b12840 <vtable for GameCore::Definition::District_BuildChargeProduction+0xedf58>
    0x227b14b: add    rax,0x10
    0x227b14f: mov    QWORD PTR [rbx],rax
    0x227b152: lea    rdi,[rbx+0x28]
    0x227b156: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b15b: lea    rdi,[rbx+0x20]
    0x227b15f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b164: mov    rdi,rbx
    0x227b167: pop    rbx
    0x227b168: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b140";
}
// XP2 pending 0x227b170
GameCore::Definition::District_BuildChargeProduction::~District_BuildChargeProduction() {
    /* XP2 assembly
    0x227b170: push   rbx
    0x227b171: mov    rbx,rdi
    0x227b174: call   1f9cd40 <GameCore::Definition::District_BuildChargeProduction::~District_BuildChargeProduction()@plt>
    0x227b179: mov    rdi,rbx
    0x227b17c: pop    rbx
    0x227b17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b170";
}
// XP2 pending 0x22303f0
void GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22303f0: mov    DWORD PTR [rdi+0x10],esi
    0x22303f3: ret
    */
    throw "TODO: reconstruct 0x22303f0";
}
// XP2 pending 0x22c3650
void GameCore::Definition::District_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c3650: mov    DWORD PTR [rdi+0x14],esi
    0x22c3653: ret
    */
    throw "TODO: reconstruct 0x22c3650";
}
// XP2 pending 0x21f5570
void GameCore::Definition::District_BuildChargeProduction::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5570: add    rdi,0x20
    0x21f5574: test   rsi,rsi
    0x21f5577: je     21f557e
    0x21f5579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f557e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5570";
}
// XP2 pending 0x2230400
void GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    /* XP2 assembly
    0x2230400: mov    DWORD PTR [rdi+0x18],esi
    0x2230403: ret
    */
    throw "TODO: reconstruct 0x2230400";
}
// XP2 pending 0x21f5590
void GameCore::Definition::District_BuildChargeProduction::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21f5590: add    rdi,0x28
    0x21f5594: test   rsi,rsi
    0x21f5597: je     21f559e
    0x21f5599: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f559e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5590";
}
// XP2 pending 0x231ba90
void GameCore::Definition::District_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ba90: ret
    */
    throw "TODO: reconstruct 0x231ba90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_BuildChargeProductionCollectionBuilder
// XP2 pending 0x21f55b0
GameCore::Definition::District_BuildChargeProduction * GameCore::Definition::District_BuildChargeProductionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f55b0: push   r14
    0x21f55b2: push   rbx
    0x21f55b3: push   rax
    0x21f55b4: mov    r14,rdi
    0x21f55b7: mov    edi,0x30
    0x21f55bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f55c1: mov    rbx,rax
    0x21f55c4: xorps  xmm0,xmm0
    0x21f55c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f55cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f55cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f55d2: mov    rdi,rbx
    0x21f55d5: call   1e85730 <GameCore::Definition::District_BuildChargeProduction::District_BuildChargeProduction()@plt>
    0x21f55da: mov    rax,QWORD PTR [r14]
    0x21f55dd: xor    esi,esi
    0x21f55df: mov    rdi,r14
    0x21f55e2: call   QWORD PTR [rax+0xf8]
    0x21f55e8: mov    rdi,rbx
    0x21f55eb: mov    esi,eax
    0x21f55ed: call   1ee40b0 <GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int)@plt>
    0x21f55f2: mov    rax,QWORD PTR [r14]
    0x21f55f5: mov    esi,0x1
    0x21f55fa: mov    rdi,r14
    0x21f55fd: call   QWORD PTR [rax+0xe8]
    0x21f5603: mov    rdi,rbx
    0x21f5606: mov    rsi,rax
    0x21f5609: call   1f6fe60 <GameCore::Definition::District_BuildChargeProduction::SetDistrictType(char const*)@plt>
    0x21f560e: mov    rax,QWORD PTR [r14]
    0x21f5611: mov    esi,0x2
    0x21f5616: mov    rdi,r14
    0x21f5619: call   QWORD PTR [rax+0xf8]
    0x21f561f: mov    rdi,rbx
    0x21f5622: mov    esi,eax
    0x21f5624: call   1ed72f0 <GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int)@plt>
    0x21f5629: mov    rax,QWORD PTR [r14]
    0x21f562c: mov    esi,0x3
    0x21f5631: mov    rdi,r14
    0x21f5634: call   QWORD PTR [rax+0xe8]
    0x21f563a: mov    rdi,rbx
    0x21f563d: mov    rsi,rax
    0x21f5640: call   1ee99e0 <GameCore::Definition::District_BuildChargeProduction::SetUnitType(char const*)@plt>
    0x21f5645: mov    rax,rbx
    0x21f5648: add    rsp,0x8
    0x21f564c: pop    rbx
    0x21f564d: pop    r14
    0x21f564f: ret
    0x21f5650: mov    r14,rax
    0x21f5653: mov    rdi,rbx
    0x21f5656: call   1e79f60 <operator delete(void*)@plt>
    0x21f565b: mov    rdi,r14
    0x21f565e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f55b0";
}
// XP2 pending 0x21f5670
const char * GameCore::Definition::District_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5670: lea    rax,[rip+0xc445d2]        # 2e39c49 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4029>
    0x21f5677: ret
    */
    throw "TODO: reconstruct 0x21f5670";
}
// XP2 pending 0x21f5680
const char * GameCore::Definition::District_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5680: lea    rax,[rip+0xc445f7]        # 2e39c7e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x405e>
    0x21f5687: ret
    */
    throw "TODO: reconstruct 0x21f5680";
}
#endif // XP2 scaffold
