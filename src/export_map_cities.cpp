
#if 0 // XP2 scaffold
// GameCore::Exports::MapCities
// XP2 pending 0x2c8a910
GameCore::Exports::MapCities::MapCities(const GameCore::Map::CityContainer * pkMapCities) {
    /* XP2 assembly
    0x2c8a910: push   r14
    0x2c8a912: push   rbx
    0x2c8a913: push   rax
    0x2c8a914: mov    r14,rsi
    0x2c8a917: mov    rbx,rdi
    0x2c8a91a: call   1f7c700 <GameCore::Interfaces::IMapCities1::IMapCities1()@plt>
    0x2c8a91f: mov    rax,QWORD PTR [rip+0xe9426a]        # 3b1eb90 <vtable for GameCore::Exports::MapCities+0x30980>
    0x2c8a926: add    rax,0x10
    0x2c8a92a: mov    QWORD PTR [rbx],rax
    0x2c8a92d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8a931: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8a939: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8a940: add    rsp,0x8
    0x2c8a944: pop    rbx
    0x2c8a945: pop    r14
    0x2c8a947: ret
    */
    throw "TODO: reconstruct 0x2c8a910";
}
// XP2 pending 0x2c8a950
GameCore::Exports::MapCities::MapCities(const GameCore::Cache::Map::CityContainer * pkMapCities) {
    /* XP2 assembly
    0x2c8a950: push   r14
    0x2c8a952: push   rbx
    0x2c8a953: push   rax
    0x2c8a954: mov    r14,rsi
    0x2c8a957: mov    rbx,rdi
    0x2c8a95a: call   1f7c700 <GameCore::Interfaces::IMapCities1::IMapCities1()@plt>
    0x2c8a95f: mov    rax,QWORD PTR [rip+0xe9422a]        # 3b1eb90 <vtable for GameCore::Exports::MapCities+0x30980>
    0x2c8a966: add    rax,0x10
    0x2c8a96a: mov    QWORD PTR [rbx],rax
    0x2c8a96d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8a975: mov    QWORD PTR [rbx+0x10],r14
    0x2c8a979: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8a980: add    rsp,0x8
    0x2c8a984: pop    rbx
    0x2c8a985: pop    r14
    0x2c8a987: ret
    */
    throw "TODO: reconstruct 0x2c8a950";
}
// XP2 pending 0x2c8a990
GameCore::Exports::MapCities::~MapCities() {
    /* XP2 assembly
    0x2c8a990: ret
    */
    throw "TODO: reconstruct 0x2c8a990";
}
// XP2 pending 0x2c8a9a0
void * GameCore::Exports::MapCities::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8a9a0: push   r15
    0x2c8a9a2: push   r14
    0x2c8a9a4: push   rbx
    0x2c8a9a5: mov    r15,rdx
    0x2c8a9a8: mov    rbx,rsi
    0x2c8a9ab: mov    r14,rdi
    0x2c8a9ae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8a9b3: mov    rcx,rdx
    0x2c8a9b6: mov    rdi,rbx
    0x2c8a9b9: mov    rsi,r15
    0x2c8a9bc: mov    rdx,rax
    0x2c8a9bf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8a9c4: test   al,al
    0x2c8a9c6: jne    2c8a9e2
    0x2c8a9c8: call   1f04590 <GameCore::Interfaces::IMapCities1::GetInterfaceId()@plt>
    0x2c8a9cd: mov    rcx,rdx
    0x2c8a9d0: mov    rdi,rbx
    0x2c8a9d3: mov    rsi,r15
    0x2c8a9d6: mov    rdx,rax
    0x2c8a9d9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8a9de: test   al,al
    0x2c8a9e0: je     2c8a9ec
    0x2c8a9e2: mov    rdi,r14
    0x2c8a9e5: call   1f65230 <GameCore::Exports::MapCities::IncrementReference()@plt>
    0x2c8a9ea: jmp    2c8a9ef
    0x2c8a9ec: xor    r14d,r14d
    0x2c8a9ef: mov    rax,r14
    0x2c8a9f2: pop    rbx
    0x2c8a9f3: pop    r14
    0x2c8a9f5: pop    r15
    0x2c8a9f7: ret
    */
    throw "TODO: reconstruct 0x2c8a9a0";
}
// XP2 pending 0x2c8aa10
const GameCore::Player::ComponentID GameCore::Exports::MapCities::GetCity(int iX, int iY) const {
    /* XP2 assembly
    0x2c8aa10: push   rbx
    0x2c8aa11: mov    rbx,rdi
    0x2c8aa14: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8aa18: test   rax,rax
    0x2c8aa1b: je     2c8aa25
    0x2c8aa1d: mov    rdi,rbx
    0x2c8aa20: mov    rsi,rax
    0x2c8aa23: jmp    2c8aa2c
    0x2c8aa25: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8aa29: mov    rdi,rbx
    0x2c8aa2c: call   1e28270 <GameCore::Map::CityContainer::GetCity(int, int) const@plt>
    0x2c8aa31: mov    rax,rbx
    0x2c8aa34: pop    rbx
    0x2c8aa35: ret
    */
    throw "TODO: reconstruct 0x2c8aa10";
}
// XP2 pending 0x2c8aa40
const GameCore::Player::ComponentID GameCore::Exports::MapCities::GetDistrict(int iX, int iY) const {
    /* XP2 assembly
    0x2c8aa40: push   rbx
    0x2c8aa41: mov    rbx,rdi
    0x2c8aa44: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8aa48: test   rax,rax
    0x2c8aa4b: je     2c8aa55
    0x2c8aa4d: mov    rdi,rbx
    0x2c8aa50: mov    rsi,rax
    0x2c8aa53: jmp    2c8aa5c
    0x2c8aa55: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8aa59: mov    rdi,rbx
    0x2c8aa5c: call   1f60a20 <GameCore::Map::CityContainer::GetDistrict(int, int) const@plt>
    0x2c8aa61: mov    rax,rbx
    0x2c8aa64: pop    rbx
    0x2c8aa65: ret
    */
    throw "TODO: reconstruct 0x2c8aa40";
}
// XP2 pending 0x2c8aa00
void GameCore::Exports::MapCities::Destroy() {
    /* XP2 assembly
    0x2c8aa00: jmp    1e70500 <GameCore::Exports::MapCities::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8aa00";
}
// XP2 pending 0x2c8aab0
unsigned int GameCore::Exports::MapCities::IncrementReference() {
    /* XP2 assembly
    0x2c8aab0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8aab3: add    eax,0x1
    0x2c8aab6: mov    DWORD PTR [rdi+0x18],eax
    0x2c8aab9: ret
    */
    throw "TODO: reconstruct 0x2c8aab0";
}
// XP2 pending 0x2c8aac0
unsigned int GameCore::Exports::MapCities::DecrementReference() {
    /* XP2 assembly
    0x2c8aac0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8aac3: cmp    eax,0x1
    0x2c8aac6: jne    2c8aad5
    0x2c8aac8: push   rax
    0x2c8aac9: call   1e53fc0 <GameCore::Exports::MapCities::operator delete(void*)@plt>
    0x2c8aace: xor    eax,eax
    0x2c8aad0: add    rsp,0x8
    0x2c8aad4: ret
    0x2c8aad5: add    eax,0xffffffff
    0x2c8aad8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8aadb: ret
    */
    throw "TODO: reconstruct 0x2c8aac0";
}
// XP2 pending 0x2c8a8f0
void GameCore::Exports::MapCities::operator delete(void * p) {
    /* XP2 assembly
    0x2c8a8f0: push   rax
    0x2c8a8f1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8a8f6: pop    rax
    0x2c8a8f7: ret
    0x2c8a8f8: mov    rdi,rax
    0x2c8a8fb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8a8f0";
}
// XP2 pending 0x2c8a900
void * GameCore::Exports::MapCities::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8a900: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8a900";
}
#endif // XP2 scaffold
