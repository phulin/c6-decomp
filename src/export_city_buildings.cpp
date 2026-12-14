
#if 0 // XP2 scaffold
// GameCore::Exports::CityBuildings
// XP2 pending 0x2c7ad10
GameCore::Exports::CityBuildings::CityBuildings(GameCore::City::Buildings * pkBuildings) {
    /* XP2 assembly
    0x2c7ad10: push   r14
    0x2c7ad12: push   rbx
    0x2c7ad13: push   rax
    0x2c7ad14: mov    r14,rsi
    0x2c7ad17: mov    rbx,rdi
    0x2c7ad1a: call   1f6d940 <GameCore::Interfaces::ICityBuildings1::ICityBuildings1()@plt>
    0x2c7ad1f: mov    rax,QWORD PTR [rip+0xe8f6f2]        # 3b0a418 <vtable for GameCore::Exports::CityBuildings+0x1f1e8>
    0x2c7ad26: add    rax,0x10
    0x2c7ad2a: mov    QWORD PTR [rbx],rax
    0x2c7ad2d: mov    QWORD PTR [rbx+0x8],r14
    0x2c7ad31: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7ad39: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7ad40: add    rsp,0x8
    0x2c7ad44: pop    rbx
    0x2c7ad45: pop    r14
    0x2c7ad47: ret
    */
    throw "TODO: reconstruct 0x2c7ad10";
}
// XP2 pending 0x2c7ad50
GameCore::Exports::CityBuildings::CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings) {
    /* XP2 assembly
    0x2c7ad50: push   r14
    0x2c7ad52: push   rbx
    0x2c7ad53: push   rax
    0x2c7ad54: mov    r14,rsi
    0x2c7ad57: mov    rbx,rdi
    0x2c7ad5a: call   1f6d940 <GameCore::Interfaces::ICityBuildings1::ICityBuildings1()@plt>
    0x2c7ad5f: mov    rax,QWORD PTR [rip+0xe8f6b2]        # 3b0a418 <vtable for GameCore::Exports::CityBuildings+0x1f1e8>
    0x2c7ad66: add    rax,0x10
    0x2c7ad6a: mov    QWORD PTR [rbx],rax
    0x2c7ad6d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7ad75: mov    QWORD PTR [rbx+0x10],r14
    0x2c7ad79: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7ad80: add    rsp,0x8
    0x2c7ad84: pop    rbx
    0x2c7ad85: pop    r14
    0x2c7ad87: ret
    */
    throw "TODO: reconstruct 0x2c7ad50";
}
// XP2 pending 0x2c7ad90
GameCore::Exports::CityBuildings::~CityBuildings() {
    /* XP2 assembly
    0x2c7ad90: ret
    */
    throw "TODO: reconstruct 0x2c7ad90";
}
// XP2 pending 0x2c7ada0
void * GameCore::Exports::CityBuildings::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7ada0: push   r15
    0x2c7ada2: push   r14
    0x2c7ada4: push   rbx
    0x2c7ada5: mov    r15,rdx
    0x2c7ada8: mov    rbx,rsi
    0x2c7adab: mov    r14,rdi
    0x2c7adae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7adb3: mov    rcx,rdx
    0x2c7adb6: mov    rdi,rbx
    0x2c7adb9: mov    rsi,r15
    0x2c7adbc: mov    rdx,rax
    0x2c7adbf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7adc4: test   al,al
    0x2c7adc6: jne    2c7ade2
    0x2c7adc8: call   1efcb10 <GameCore::Interfaces::ICityBuildings1::GetInterfaceId()@plt>
    0x2c7adcd: mov    rcx,rdx
    0x2c7add0: mov    rdi,rbx
    0x2c7add3: mov    rsi,r15
    0x2c7add6: mov    rdx,rax
    0x2c7add9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7adde: test   al,al
    0x2c7ade0: je     2c7adec
    0x2c7ade2: mov    rdi,r14
    0x2c7ade5: call   1e7c2b0 <GameCore::Exports::CityBuildings::IncrementReference()@plt>
    0x2c7adea: jmp    2c7adef
    0x2c7adec: xor    r14d,r14d
    0x2c7adef: mov    rax,r14
    0x2c7adf2: pop    rbx
    0x2c7adf3: pop    r14
    0x2c7adf5: pop    r15
    0x2c7adf7: ret
    */
    throw "TODO: reconstruct 0x2c7ada0";
}
// XP2 pending 0x2c7ae10
void GameCore::Exports::CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7ae10: ret
    */
    throw "TODO: reconstruct 0x2c7ae10";
}
// XP2 pending 0x2c7ae20
void GameCore::Exports::CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7ae20: ret
    */
    throw "TODO: reconstruct 0x2c7ae20";
}
// XP2 pending 0x2c7ae30
uint GameCore::Exports::CityBuildings::GetBuildingLocationListSize() const {
    /* XP2 assembly
    0x2c7ae30: mov    rax,rdi
    0x2c7ae33: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7ae37: test   rdi,rdi
    0x2c7ae3a: je     2c7ae45
    0x2c7ae3c: add    rdi,0x8
    0x2c7ae40: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7ae45: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7ae49: add    rdi,0x10
    0x2c7ae4d: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c7ae30";
}
// XP2 pending 0x2c7ae60
uint GameCore::Exports::CityBuildings::GetBuildingLocationList(short * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ae60: push   rbp
    0x2c7ae61: push   r15
    0x2c7ae63: push   r14
    0x2c7ae65: push   rbx
    0x2c7ae66: push   rax
    0x2c7ae67: mov    ebp,edx
    0x2c7ae69: mov    r15,rsi
    0x2c7ae6c: mov    rbx,rdi
    0x2c7ae6f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae73: test   r15,r15
    0x2c7ae76: je     2c7aea4
    0x2c7ae78: test   rdi,rdi
    0x2c7ae7b: je     2c7aeaf
    0x2c7ae7d: add    rdi,0x8
    0x2c7ae81: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2c7ae86: mov    r14,rax
    0x2c7ae89: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae8d: add    rdi,0x8
    0x2c7ae91: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7ae96: cmp    eax,ebp
    0x2c7ae98: ja     2c7aedf
    0x2c7ae9a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7ae9e: add    rdi,0x8
    0x2c7aea2: jmp    2c7aed8
    0x2c7aea4: test   rdi,rdi
    0x2c7aea7: je     2c7af04
    0x2c7aea9: add    rdi,0x8
    0x2c7aead: jmp    2c7af0c
    0x2c7aeaf: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aeb3: add    rdi,0x10
    0x2c7aeb7: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2c7aebc: mov    r14,rax
    0x2c7aebf: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aec3: add    rdi,0x10
    0x2c7aec7: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7aecc: cmp    eax,ebp
    0x2c7aece: ja     2c7aedf
    0x2c7aed0: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7aed4: add    rdi,0x10
    0x2c7aed8: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c7aedd: mov    ebp,eax
    0x2c7aedf: test   ebp,ebp
    0x2c7aee1: je     2c7aef5
    0x2c7aee3: mov    edx,ebp
    0x2c7aee5: add    rdx,rdx
    0x2c7aee8: mov    rdi,r15
    0x2c7aeeb: mov    rsi,r14
    0x2c7aeee: call   1e25e30 <memcpy@plt>
    0x2c7aef3: jmp    2c7aef7
    0x2c7aef5: xor    ebp,ebp
    0x2c7aef7: mov    eax,ebp
    0x2c7aef9: add    rsp,0x8
    0x2c7aefd: pop    rbx
    0x2c7aefe: pop    r14
    0x2c7af00: pop    r15
    0x2c7af02: pop    rbp
    0x2c7af03: ret
    0x2c7af04: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7af08: add    rdi,0x10
    0x2c7af0c: add    rsp,0x8
    0x2c7af10: pop    rbx
    0x2c7af11: pop    r14
    0x2c7af13: pop    r15
    0x2c7af15: pop    rbp
    0x2c7af16: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c7ae60";
}
// XP2 pending 0x2c7af20
uint GameCore::Exports::CityBuildings::GetWonderCount() const {
    /* XP2 assembly
    0x2c7af20: push   rbp
    0x2c7af21: push   r15
    0x2c7af23: push   r14
    0x2c7af25: push   rbx
    0x2c7af26: push   rax
    0x2c7af27: mov    r14,QWORD PTR [rdi+0x8]
    0x2c7af2b: test   r14,r14
    0x2c7af2e: je     2c7af36
    0x2c7af30: add    r14,0x8
    0x2c7af34: jmp    2c7af3e
    0x2c7af36: mov    r14,QWORD PTR [rdi+0x10]
    0x2c7af3a: add    r14,0x10
    0x2c7af3e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7af43: mov    rbp,rax
    0x2c7af46: mov    rdi,rbp
    0x2c7af49: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c7af4e: mov    rdi,rbp
    0x2c7af51: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2c7af56: mov    rbx,rax
    0x2c7af59: mov    rdi,rbp
    0x2c7af5c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2c7af61: mov    r15,rax
    0x2c7af64: xor    ebp,ebp
    0x2c7af66: cmp    rbx,r15
    0x2c7af69: je     2c7af9e
    0x2c7af6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c7af70: mov    rdi,QWORD PTR [rbx]
    0x2c7af73: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2c7af78: mov    esi,eax
    0x2c7af7a: mov    rdi,r14
    0x2c7af7d: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c7af82: cmp    WORD PTR [rax],0x0
    0x2c7af86: js     2c7af95
    0x2c7af88: mov    rdi,QWORD PTR [rbx]
    0x2c7af8b: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x2c7af90: movzx  eax,al
    0x2c7af93: add    ebp,eax
    0x2c7af95: add    rbx,0x8
    0x2c7af99: cmp    r15,rbx
    0x2c7af9c: jne    2c7af70
    0x2c7af9e: mov    eax,ebp
    0x2c7afa0: add    rsp,0x8
    0x2c7afa4: pop    rbx
    0x2c7afa5: pop    r14
    0x2c7afa7: pop    r15
    0x2c7afa9: pop    rbp
    0x2c7afaa: ret
    */
    throw "TODO: reconstruct 0x2c7af20";
}
// XP2 pending 0x2c7afb0
bool GameCore::Exports::CityBuildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7afb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7afb4: test   rax,rax
    0x2c7afb7: je     2c7afc1
    0x2c7afb9: mov    rdi,rax
    0x2c7afbc: jmp    1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2c7afc1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7afc5: jmp    1eb8ca0 <GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7afb0";
}
// XP2 pending 0x2c7afd0
bool GameCore::Exports::CityBuildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7afd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7afd4: test   rax,rax
    0x2c7afd7: je     2c7afe1
    0x2c7afd9: mov    rdi,rax
    0x2c7afdc: jmp    1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x2c7afe1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7afe5: jmp    1fb9260 <GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7afd0";
}
// XP2 pending 0x2c7aff0
int GameCore::Exports::CityBuildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7aff0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aff4: test   rax,rax
    0x2c7aff7: je     2c7b001
    0x2c7aff9: mov    rdi,rax
    0x2c7affc: jmp    1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x2c7b001: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7b005: jmp    1e10230 <GameCore::Cache::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aff0";
}
// XP2 pending 0x2c7ae00
void GameCore::Exports::CityBuildings::Destroy() {
    /* XP2 assembly
    0x2c7ae00: jmp    1f92e10 <GameCore::Exports::CityBuildings::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7ae00";
}
// XP2 pending 0x2c7b050
unsigned int GameCore::Exports::CityBuildings::IncrementReference() {
    /* XP2 assembly
    0x2c7b050: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b053: add    eax,0x1
    0x2c7b056: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b059: ret
    */
    throw "TODO: reconstruct 0x2c7b050";
}
// XP2 pending 0x2c7b060
unsigned int GameCore::Exports::CityBuildings::DecrementReference() {
    /* XP2 assembly
    0x2c7b060: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7b063: cmp    eax,0x1
    0x2c7b066: jne    2c7b075
    0x2c7b068: push   rax
    0x2c7b069: call   1eec3c0 <GameCore::Exports::CityBuildings::operator delete(void*)@plt>
    0x2c7b06e: xor    eax,eax
    0x2c7b070: add    rsp,0x8
    0x2c7b074: ret
    0x2c7b075: add    eax,0xffffffff
    0x2c7b078: mov    DWORD PTR [rdi+0x18],eax
    0x2c7b07b: ret
    */
    throw "TODO: reconstruct 0x2c7b060";
}
// XP2 pending 0x2c7acf0
void GameCore::Exports::CityBuildings::operator delete(void * p) {
    /* XP2 assembly
    0x2c7acf0: push   rax
    0x2c7acf1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7acf6: pop    rax
    0x2c7acf7: ret
    0x2c7acf8: mov    rdi,rax
    0x2c7acfb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7acf0";
}
// XP2 pending 0x2c7ad00
void * GameCore::Exports::CityBuildings::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7ad00: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7ad00";
}
#endif // XP2 scaffold
