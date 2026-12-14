
#if 0 // XP2 scaffold
// GameCore::Exports::CityDistricts
// XP2 pending 0x2c7b790
GameCore::Exports::CityDistricts::CityDistricts(GameCore::City::Districts * pkCityDistricts) {
    /* XP2 assembly
    0x2c7b790: push   r14
    0x2c7b792: push   rbx
    0x2c7b793: push   rax
    0x2c7b794: mov    r14,rsi
    0x2c7b797: mov    rbx,rdi
    0x2c7b79a: call   1e1b410 <GameCore::Interfaces::ICityDistricts1::ICityDistricts1()@plt>
    0x2c7b79f: mov    rax,QWORD PTR [rip+0xe9e44a]        # 3b19bf0 <vtable for GameCore::Exports::CityDistricts+0x2e6d0>
    0x2c7b7a6: add    rax,0x10
    0x2c7b7aa: mov    QWORD PTR [rbx],rax
    0x2c7b7ad: mov    QWORD PTR [rbx+0x8],r14
    0x2c7b7b1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7b7b9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b7c0: add    rsp,0x8
    0x2c7b7c4: pop    rbx
    0x2c7b7c5: pop    r14
    0x2c7b7c7: ret
    */
    throw "TODO: reconstruct 0x2c7b790";
}
// XP2 pending 0x2c7b7d0
GameCore::Exports::CityDistricts::CityDistricts(const GameCore::Cache::City::Districts * pkCityDistricts) {
    /* XP2 assembly
    0x2c7b7d0: push   r14
    0x2c7b7d2: push   rbx
    0x2c7b7d3: push   rax
    0x2c7b7d4: mov    r14,rsi
    0x2c7b7d7: mov    rbx,rdi
    0x2c7b7da: call   1e1b410 <GameCore::Interfaces::ICityDistricts1::ICityDistricts1()@plt>
    0x2c7b7df: mov    rax,QWORD PTR [rip+0xe9e40a]        # 3b19bf0 <vtable for GameCore::Exports::CityDistricts+0x2e6d0>
    0x2c7b7e6: add    rax,0x10
    0x2c7b7ea: mov    QWORD PTR [rbx],rax
    0x2c7b7ed: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7b7f5: mov    QWORD PTR [rbx+0x10],r14
    0x2c7b7f9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7b800: add    rsp,0x8
    0x2c7b804: pop    rbx
    0x2c7b805: pop    r14
    0x2c7b807: ret
    */
    throw "TODO: reconstruct 0x2c7b7d0";
}
// XP2 pending 0x2c7b810
GameCore::Exports::CityDistricts::~CityDistricts() {
    /* XP2 assembly
    0x2c7b810: ret
    */
    throw "TODO: reconstruct 0x2c7b810";
}
// XP2 pending 0x2c7b820
void * GameCore::Exports::CityDistricts::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7b820: push   r15
    0x2c7b822: push   r14
    0x2c7b824: push   rbx
    0x2c7b825: mov    r15,rdx
    0x2c7b828: mov    rbx,rsi
    0x2c7b82b: mov    r14,rdi
    0x2c7b82e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7b833: mov    rcx,rdx
    0x2c7b836: mov    rdi,rbx
    0x2c7b839: mov    rsi,r15
    0x2c7b83c: mov    rdx,rax
    0x2c7b83f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b844: test   al,al
    0x2c7b846: jne    2c7b862
    0x2c7b848: call   1ebc030 <GameCore::Interfaces::ICityDistricts1::GetInterfaceId()@plt>
    0x2c7b84d: mov    rcx,rdx
    0x2c7b850: mov    rdi,rbx
    0x2c7b853: mov    rsi,r15
    0x2c7b856: mov    rdx,rax
    0x2c7b859: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b85e: test   al,al
    0x2c7b860: je     2c7b86c
    0x2c7b862: mov    rdi,r14
    0x2c7b865: call   1f75020 <GameCore::Exports::CityDistricts::IncrementReference()@plt>
    0x2c7b86a: jmp    2c7b86f
    0x2c7b86c: xor    r14d,r14d
    0x2c7b86f: mov    rax,r14
    0x2c7b872: pop    rbx
    0x2c7b873: pop    r14
    0x2c7b875: pop    r15
    0x2c7b877: ret
    */
    throw "TODO: reconstruct 0x2c7b820";
}
// XP2 pending 0x2c7b890
bool GameCore::Exports::CityDistricts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    /* XP2 assembly
    0x2c7b890: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b894: test   rax,rax
    0x2c7b897: je     2c7b8a7
    0x2c7b899: movzx  edx,dl
    0x2c7b89c: movzx  ecx,cl
    0x2c7b89f: mov    rdi,rax
    0x2c7b8a2: jmp    1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x2c7b8a7: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b8ab: movzx  edx,dl
    0x2c7b8ae: movzx  ecx,cl
    0x2c7b8b1: jmp    1fb8850 <GameCore::Cache::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c7b890";
}
// XP2 pending 0x2c7b8c0
int GameCore::Exports::CityDistricts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const {
    /* XP2 assembly
    0x2c7b8c0: mov    rax,rdi
    0x2c7b8c3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7b8c7: test   rdi,rdi
    0x2c7b8ca: je     2c7b8e2
    0x2c7b8cc: movzx  esi,sil
    0x2c7b8d0: movzx  edx,dl
    0x2c7b8d3: movzx  ecx,cl
    0x2c7b8d6: movzx  r8d,r8b
    0x2c7b8da: xor    r9d,r9d
    0x2c7b8dd: jmp    1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x2c7b8e2: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7b8e6: movzx  esi,sil
    0x2c7b8ea: movzx  edx,dl
    0x2c7b8ed: movzx  ecx,cl
    0x2c7b8f0: movzx  r8d,r8b
    0x2c7b8f4: jmp    1fb8df0 <GameCore::Cache::City::Districts::GetNumDistricts(bool, bool, bool, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c7b8c0";
}
// XP2 pending 0x2c7b900
GameCore::DistrictTypes GameCore::Exports::CityDistricts::GetDistrictAt(int plotid, bool bMustBeComplete) const {
    /* XP2 assembly
    0x2c7b900: push   r14
    0x2c7b902: push   rbx
    0x2c7b903: push   rax
    0x2c7b904: mov    ebx,edx
    0x2c7b906: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7b90a: test   rax,rax
    0x2c7b90d: je     2c7b939
    0x2c7b90f: mov    rdi,rax
    0x2c7b912: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x2c7b917: mov    r14,rax
    0x2c7b91a: test   bl,bl
    0x2c7b91c: je     2c7b92a
    0x2c7b91e: mov    rdi,r14
    0x2c7b921: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2c7b926: test   al,al
    0x2c7b928: je     2c7b964
    0x2c7b92a: mov    rdi,r14
    0x2c7b92d: add    rsp,0x8
    0x2c7b931: pop    rbx
    0x2c7b932: pop    r14
    0x2c7b934: jmp    1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2c7b939: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b93d: call   1e8a3d0 <GameCore::Cache::City::Districts::GetDistrictAt(int) const@plt>
    0x2c7b942: mov    r14,rax
    0x2c7b945: test   bl,bl
    0x2c7b947: je     2c7b955
    0x2c7b949: mov    rdi,r14
    0x2c7b94c: call   1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x2c7b951: test   al,al
    0x2c7b953: je     2c7b964
    0x2c7b955: mov    rdi,r14
    0x2c7b958: add    rsp,0x8
    0x2c7b95c: pop    rbx
    0x2c7b95d: pop    r14
    0x2c7b95f: jmp    1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x2c7b964: mov    eax,0xffffffff
    0x2c7b969: add    rsp,0x8
    0x2c7b96d: pop    rbx
    0x2c7b96e: pop    r14
    0x2c7b970: ret
    */
    throw "TODO: reconstruct 0x2c7b900";
}
// XP2 pending 0x2c7b980
void GameCore::Exports::CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7b980: ret
    */
    throw "TODO: reconstruct 0x2c7b980";
}
// XP2 pending 0x2c7b990
void GameCore::Exports::CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7b990: ret
    */
    throw "TODO: reconstruct 0x2c7b990";
}
// XP2 pending 0x2c7b880
void GameCore::Exports::CityDistricts::Destroy() {
    /* XP2 assembly
    0x2c7b880: jmp    1f62ad0 <GameCore::Exports::CityDistricts::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7b880";
}
// XP2 pending 0x2c7b9e0
unsigned int GameCore::Exports::CityDistricts::IncrementReference() {
    /* XP2 assembly
    0x2c7b9e0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b9e3: add    eax,0x1
    0x2c7b9e6: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b9e9: ret
    */
    throw "TODO: reconstruct 0x2c7b9e0";
}
// XP2 pending 0x2c7b9f0
unsigned int GameCore::Exports::CityDistricts::DecrementReference() {
    /* XP2 assembly
    0x2c7b9f0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b9f3: cmp    eax,0x1
    0x2c7b9f6: jne    2c7ba05
    0x2c7b9f8: push   rax
    0x2c7b9f9: call   1e37dc0 <GameCore::Exports::CityDistricts::operator delete(void*)@plt>
    0x2c7b9fe: xor    eax,eax
    0x2c7ba00: add    rsp,0x8
    0x2c7ba04: ret
    0x2c7ba05: add    eax,0xffffffff
    0x2c7ba08: mov    DWORD PTR [rdi+0x18],eax
    0x2c7ba0b: ret
    */
    throw "TODO: reconstruct 0x2c7b9f0";
}
// XP2 pending 0x2c7b770
void GameCore::Exports::CityDistricts::operator delete(void * p) {
    /* XP2 assembly
    0x2c7b770: push   rax
    0x2c7b771: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b776: pop    rax
    0x2c7b777: ret
    0x2c7b778: mov    rdi,rax
    0x2c7b77b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7b770";
}
// XP2 pending 0x2c7b780
void * GameCore::Exports::CityDistricts::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7b780: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7b780";
}
#endif // XP2 scaffold
