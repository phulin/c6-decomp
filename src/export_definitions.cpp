
#if 0 // XP2 scaffold
// GameCore::Exports::Definitions
// XP2 pending 0x2c7ea60
GameCore::Exports::Definitions::Definitions() {
    /* XP2 assembly
    0x2c7ea60: push   rbx
    0x2c7ea61: mov    rbx,rdi
    0x2c7ea64: call   1f433d0 <GameCore::Interfaces::IDefinitions1::IDefinitions1()@plt>
    0x2c7ea69: lea    rdi,[rbx+0x8]
    0x2c7ea6d: call   1f9e9b0 <GameCore::Interfaces::IDefinitions2::IDefinitions2()@plt>
    0x2c7ea72: mov    rax,QWORD PTR [rip+0xe8a567]        # 3b08fe0 <vtable for GameCore::Exports::Definitions+0x1d0c0>
    0x2c7ea79: lea    rcx,[rax+0x10]
    0x2c7ea7d: mov    QWORD PTR [rbx],rcx
    0x2c7ea80: add    rax,0x600
    0x2c7ea86: mov    QWORD PTR [rbx+0x8],rax
    0x2c7ea8a: pop    rbx
    0x2c7ea8b: ret
    */
    throw "TODO: reconstruct 0x2c7ea60";
}
// XP2 pending 0x2c7ea90
GameCore::Exports::Definitions::~Definitions() {
    /* XP2 assembly
    0x2c7ea90: ret
    */
    throw "TODO: reconstruct 0x2c7ea90";
}
// XP2 pending 0x2c7eaa0
void * GameCore::Exports::Definitions::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7eaa0: push   r15
    0x2c7eaa2: push   r14
    0x2c7eaa4: push   rbx
    0x2c7eaa5: mov    r15,rdx
    0x2c7eaa8: mov    rbx,rsi
    0x2c7eaab: mov    r14,rdi
    0x2c7eaae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7eab3: mov    rcx,rdx
    0x2c7eab6: mov    rdi,rbx
    0x2c7eab9: mov    rsi,r15
    0x2c7eabc: mov    rdx,rax
    0x2c7eabf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eac4: test   al,al
    0x2c7eac6: jne    2c7eb05
    0x2c7eac8: call   1e58070 <GameCore::Interfaces::IDefinitions1::GetInterfaceId()@plt>
    0x2c7eacd: mov    rcx,rdx
    0x2c7ead0: mov    rdi,rbx
    0x2c7ead3: mov    rsi,r15
    0x2c7ead6: mov    rdx,rax
    0x2c7ead9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eade: test   al,al
    0x2c7eae0: jne    2c7eb05
    0x2c7eae2: call   1e0edb0 <GameCore::Interfaces::IDefinitions2::GetInterfaceId()@plt>
    0x2c7eae7: mov    rcx,rdx
    0x2c7eaea: mov    rdi,rbx
    0x2c7eaed: mov    rsi,r15
    0x2c7eaf0: mov    rdx,rax
    0x2c7eaf3: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7eaf8: test   al,al
    0x2c7eafa: je     2c7eb02
    0x2c7eafc: add    r14,0x8
    0x2c7eb00: jmp    2c7eb05
    0x2c7eb02: xor    r14d,r14d
    0x2c7eb05: mov    rax,r14
    0x2c7eb08: pop    rbx
    0x2c7eb09: pop    r14
    0x2c7eb0b: pop    r15
    0x2c7eb0d: ret
    */
    throw "TODO: reconstruct 0x2c7eaa0";
}
// XP2 pending 0x2c7eb40
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x2c7eb40: push   rbx
    0x2c7eb41: mov    ebx,esi
    0x2c7eb43: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eb48: test   rax,rax
    0x2c7eb4b: je     2c7eb5d
    0x2c7eb4d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c7eb52: mov    rdi,rax
    0x2c7eb55: mov    esi,ebx
    0x2c7eb57: pop    rbx
    0x2c7eb58: jmp    1f95340 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, GameCore::UnitTypes)@plt>
    0x2c7eb5d: mov    eax,0xffffffff
    0x2c7eb62: pop    rbx
    0x2c7eb63: ret
    */
    throw "TODO: reconstruct 0x2c7eb40";
}
// XP2 pending 0x2c7eb70
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x2c7eb70: push   rbx
    0x2c7eb71: mov    ebx,esi
    0x2c7eb73: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eb78: test   rax,rax
    0x2c7eb7b: je     2c7eb8d
    0x2c7eb7d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c7eb82: mov    rdi,rax
    0x2c7eb85: mov    esi,ebx
    0x2c7eb87: pop    rbx
    0x2c7eb88: jmp    1ef3aa0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, GameCore::UnitTypes)@plt>
    0x2c7eb8d: mov    eax,0xffffffff
    0x2c7eb92: pop    rbx
    0x2c7eb93: ret
    */
    throw "TODO: reconstruct 0x2c7eb70";
}
// XP2 pending 0x2c7eba0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x2c7eba0: push   rbx
    0x2c7eba1: mov    ebx,esi
    0x2c7eba3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eba8: test   rax,rax
    0x2c7ebab: je     2c7ebbd
    0x2c7ebad: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c7ebb2: mov    rdi,rax
    0x2c7ebb5: mov    esi,ebx
    0x2c7ebb7: pop    rbx
    0x2c7ebb8: jmp    1e582a0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, GameCore::UnitTypes)@plt>
    0x2c7ebbd: xor    eax,eax
    0x2c7ebbf: pop    rbx
    0x2c7ebc0: ret
    */
    throw "TODO: reconstruct 0x2c7eba0";
}
// XP2 pending 0x2c7ebd0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x2c7ebd0: push   rbx
    0x2c7ebd1: mov    ebx,esi
    0x2c7ebd3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ebd8: test   rax,rax
    0x2c7ebdb: je     2c7ebed
    0x2c7ebdd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c7ebe2: mov    rdi,rax
    0x2c7ebe5: mov    esi,ebx
    0x2c7ebe7: pop    rbx
    0x2c7ebe8: jmp    1ef3fd0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, GameCore::UnitTypes)@plt>
    0x2c7ebed: xor    eax,eax
    0x2c7ebef: pop    rbx
    0x2c7ebf0: ret
    */
    throw "TODO: reconstruct 0x2c7ebd0";
}
// XP2 pending 0x2c7ec00
uint GameCore::Exports::Definitions::GetTypeCount_Units() {
    /* XP2 assembly
    0x2c7ec00: push   rax
    0x2c7ec01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ec06: test   rax,rax
    0x2c7ec09: je     2c7ec19
    0x2c7ec0b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c7ec10: mov    rdi,rax
    0x2c7ec13: pop    rax
    0x2c7ec14: jmp    1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2c7ec19: xor    eax,eax
    0x2c7ec1b: pop    rcx
    0x2c7ec1c: ret
    */
    throw "TODO: reconstruct 0x2c7ec00";
}
// XP2 pending 0x2c7ec20
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::BuildingTypes eType) {
    /* XP2 assembly
    0x2c7ec20: push   rbx
    0x2c7ec21: mov    ebx,esi
    0x2c7ec23: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ec28: test   rax,rax
    0x2c7ec2b: je     2c7ec3d
    0x2c7ec2d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7ec32: mov    rdi,rax
    0x2c7ec35: mov    esi,ebx
    0x2c7ec37: pop    rbx
    0x2c7ec38: jmp    1f55260 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, GameCore::BuildingTypes)@plt>
    0x2c7ec3d: mov    eax,0xffffffff
    0x2c7ec42: pop    rbx
    0x2c7ec43: ret
    */
    throw "TODO: reconstruct 0x2c7ec20";
}
// XP2 pending 0x2c7ec50
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::BuildingTypes eType) {
    /* XP2 assembly
    0x2c7ec50: push   rbx
    0x2c7ec51: mov    ebx,esi
    0x2c7ec53: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ec58: test   rax,rax
    0x2c7ec5b: je     2c7ec6d
    0x2c7ec5d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7ec62: mov    rdi,rax
    0x2c7ec65: mov    esi,ebx
    0x2c7ec67: pop    rbx
    0x2c7ec68: jmp    1f67d60 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, GameCore::BuildingTypes)@plt>
    0x2c7ec6d: mov    eax,0xffffffff
    0x2c7ec72: pop    rbx
    0x2c7ec73: ret
    */
    throw "TODO: reconstruct 0x2c7ec50";
}
// XP2 pending 0x2c7ec80
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::BuildingTypes eType) {
    /* XP2 assembly
    0x2c7ec80: push   rbx
    0x2c7ec81: mov    ebx,esi
    0x2c7ec83: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ec88: test   rax,rax
    0x2c7ec8b: je     2c7ec9d
    0x2c7ec8d: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7ec92: mov    rdi,rax
    0x2c7ec95: mov    esi,ebx
    0x2c7ec97: pop    rbx
    0x2c7ec98: jmp    1fac820 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, GameCore::BuildingTypes)@plt>
    0x2c7ec9d: xor    eax,eax
    0x2c7ec9f: pop    rbx
    0x2c7eca0: ret
    */
    throw "TODO: reconstruct 0x2c7ec80";
}
// XP2 pending 0x2c7ecb0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::BuildingTypes eType) {
    /* XP2 assembly
    0x2c7ecb0: push   rbx
    0x2c7ecb1: mov    ebx,esi
    0x2c7ecb3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ecb8: test   rax,rax
    0x2c7ecbb: je     2c7eccd
    0x2c7ecbd: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7ecc2: mov    rdi,rax
    0x2c7ecc5: mov    esi,ebx
    0x2c7ecc7: pop    rbx
    0x2c7ecc8: jmp    1f62600 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, GameCore::BuildingTypes)@plt>
    0x2c7eccd: xor    eax,eax
    0x2c7eccf: pop    rbx
    0x2c7ecd0: ret
    */
    throw "TODO: reconstruct 0x2c7ecb0";
}
// XP2 pending 0x2c7ece0
uint GameCore::Exports::Definitions::GetTypeCount_Buildings() {
    /* XP2 assembly
    0x2c7ece0: push   rax
    0x2c7ece1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ece6: test   rax,rax
    0x2c7ece9: je     2c7ecf9
    0x2c7eceb: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c7ecf0: mov    rdi,rax
    0x2c7ecf3: pop    rax
    0x2c7ecf4: jmp    1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c7ecf9: xor    eax,eax
    0x2c7ecfb: pop    rcx
    0x2c7ecfc: ret
    */
    throw "TODO: reconstruct 0x2c7ece0";
}
// XP2 pending 0x2c7ed00
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::CivilizationTypes eType) {
    /* XP2 assembly
    0x2c7ed00: push   rbx
    0x2c7ed01: mov    ebx,esi
    0x2c7ed03: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ed08: test   rax,rax
    0x2c7ed0b: je     2c7ed1d
    0x2c7ed0d: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2c7ed12: mov    rdi,rax
    0x2c7ed15: mov    esi,ebx
    0x2c7ed17: pop    rbx
    0x2c7ed18: jmp    1f29940 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&, GameCore::CivilizationTypes)@plt>
    0x2c7ed1d: mov    eax,0xffffffff
    0x2c7ed22: pop    rbx
    0x2c7ed23: ret
    */
    throw "TODO: reconstruct 0x2c7ed00";
}
// XP2 pending 0x2c7ed30
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::CivilizationTypes eType) {
    /* XP2 assembly
    0x2c7ed30: push   rbx
    0x2c7ed31: mov    ebx,esi
    0x2c7ed33: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ed38: test   rax,rax
    0x2c7ed3b: je     2c7ed4d
    0x2c7ed3d: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2c7ed42: mov    rdi,rax
    0x2c7ed45: mov    esi,ebx
    0x2c7ed47: pop    rbx
    0x2c7ed48: jmp    1f9be10 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&, GameCore::CivilizationTypes)@plt>
    0x2c7ed4d: mov    eax,0xffffffff
    0x2c7ed52: pop    rbx
    0x2c7ed53: ret
    */
    throw "TODO: reconstruct 0x2c7ed30";
}
// XP2 pending 0x2c7ed60
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::CivilizationTypes eType) {
    /* XP2 assembly
    0x2c7ed60: push   rbx
    0x2c7ed61: mov    ebx,esi
    0x2c7ed63: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ed68: test   rax,rax
    0x2c7ed6b: je     2c7ed7d
    0x2c7ed6d: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2c7ed72: mov    rdi,rax
    0x2c7ed75: mov    esi,ebx
    0x2c7ed77: pop    rbx
    0x2c7ed78: jmp    1eb0550 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&, GameCore::CivilizationTypes)@plt>
    0x2c7ed7d: xor    eax,eax
    0x2c7ed7f: pop    rbx
    0x2c7ed80: ret
    */
    throw "TODO: reconstruct 0x2c7ed60";
}
// XP2 pending 0x2c7ed90
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::CivilizationTypes eType) {
    /* XP2 assembly
    0x2c7ed90: push   rbx
    0x2c7ed91: mov    ebx,esi
    0x2c7ed93: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ed98: test   rax,rax
    0x2c7ed9b: je     2c7edad
    0x2c7ed9d: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2c7eda2: mov    rdi,rax
    0x2c7eda5: mov    esi,ebx
    0x2c7eda7: pop    rbx
    0x2c7eda8: jmp    1ee4b30 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> const&, GameCore::CivilizationTypes)@plt>
    0x2c7edad: xor    eax,eax
    0x2c7edaf: pop    rbx
    0x2c7edb0: ret
    */
    throw "TODO: reconstruct 0x2c7ed90";
}
// XP2 pending 0x2c7edc0
uint GameCore::Exports::Definitions::GetTypeCount_Civilizations() {
    /* XP2 assembly
    0x2c7edc0: push   rax
    0x2c7edc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7edc6: test   rax,rax
    0x2c7edc9: je     2c7edd9
    0x2c7edcb: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2c7edd0: mov    rdi,rax
    0x2c7edd3: pop    rax
    0x2c7edd4: jmp    1ea51d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::GetCount() const@plt>
    0x2c7edd9: xor    eax,eax
    0x2c7eddb: pop    rcx
    0x2c7eddc: ret
    */
    throw "TODO: reconstruct 0x2c7edc0";
}
// XP2 pending 0x2c7ede0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::LeaderTypes eType) {
    /* XP2 assembly
    0x2c7ede0: push   rbx
    0x2c7ede1: mov    ebx,esi
    0x2c7ede3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ede8: test   rax,rax
    0x2c7edeb: je     2c7edfd
    0x2c7eded: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2c7edf2: mov    rdi,rax
    0x2c7edf5: mov    esi,ebx
    0x2c7edf7: pop    rbx
    0x2c7edf8: jmp    1f08770 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&, GameCore::LeaderTypes)@plt>
    0x2c7edfd: mov    eax,0xffffffff
    0x2c7ee02: pop    rbx
    0x2c7ee03: ret
    */
    throw "TODO: reconstruct 0x2c7ede0";
}
// XP2 pending 0x2c7ee10
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::LeaderTypes eType) {
    /* XP2 assembly
    0x2c7ee10: push   rbx
    0x2c7ee11: mov    ebx,esi
    0x2c7ee13: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ee18: test   rax,rax
    0x2c7ee1b: je     2c7ee2d
    0x2c7ee1d: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2c7ee22: mov    rdi,rax
    0x2c7ee25: mov    esi,ebx
    0x2c7ee27: pop    rbx
    0x2c7ee28: jmp    1fadb00 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&, GameCore::LeaderTypes)@plt>
    0x2c7ee2d: mov    eax,0xffffffff
    0x2c7ee32: pop    rbx
    0x2c7ee33: ret
    */
    throw "TODO: reconstruct 0x2c7ee10";
}
// XP2 pending 0x2c7ee40
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::LeaderTypes eType) {
    /* XP2 assembly
    0x2c7ee40: push   rbx
    0x2c7ee41: mov    ebx,esi
    0x2c7ee43: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ee48: test   rax,rax
    0x2c7ee4b: je     2c7ee5d
    0x2c7ee4d: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2c7ee52: mov    rdi,rax
    0x2c7ee55: mov    esi,ebx
    0x2c7ee57: pop    rbx
    0x2c7ee58: jmp    1f369c0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&, GameCore::LeaderTypes)@plt>
    0x2c7ee5d: xor    eax,eax
    0x2c7ee5f: pop    rbx
    0x2c7ee60: ret
    */
    throw "TODO: reconstruct 0x2c7ee40";
}
// XP2 pending 0x2c7ee70
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::LeaderTypes eType) {
    /* XP2 assembly
    0x2c7ee70: push   rbx
    0x2c7ee71: mov    ebx,esi
    0x2c7ee73: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ee78: test   rax,rax
    0x2c7ee7b: je     2c7ee8d
    0x2c7ee7d: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2c7ee82: mov    rdi,rax
    0x2c7ee85: mov    esi,ebx
    0x2c7ee87: pop    rbx
    0x2c7ee88: jmp    1e774f0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&, GameCore::LeaderTypes)@plt>
    0x2c7ee8d: xor    eax,eax
    0x2c7ee8f: pop    rbx
    0x2c7ee90: ret
    */
    throw "TODO: reconstruct 0x2c7ee70";
}
// XP2 pending 0x2c7eea0
uint GameCore::Exports::Definitions::GetTypeCount_Leaders() {
    /* XP2 assembly
    0x2c7eea0: push   rax
    0x2c7eea1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eea6: test   rax,rax
    0x2c7eea9: je     2c7eeb9
    0x2c7eeab: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2c7eeb0: mov    rdi,rax
    0x2c7eeb3: pop    rax
    0x2c7eeb4: jmp    1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x2c7eeb9: xor    eax,eax
    0x2c7eebb: pop    rcx
    0x2c7eebc: ret
    */
    throw "TODO: reconstruct 0x2c7eea0";
}
// XP2 pending 0x2c7eec0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::ImprovementTypes eType) {
    /* XP2 assembly
    0x2c7eec0: push   rbx
    0x2c7eec1: mov    ebx,esi
    0x2c7eec3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eec8: test   rax,rax
    0x2c7eecb: je     2c7eedd
    0x2c7eecd: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c7eed2: mov    rdi,rax
    0x2c7eed5: mov    esi,ebx
    0x2c7eed7: pop    rbx
    0x2c7eed8: jmp    1e853e0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, GameCore::ImprovementTypes)@plt>
    0x2c7eedd: mov    eax,0xffffffff
    0x2c7eee2: pop    rbx
    0x2c7eee3: ret
    */
    throw "TODO: reconstruct 0x2c7eec0";
}
// XP2 pending 0x2c7eef0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::ImprovementTypes eType) {
    /* XP2 assembly
    0x2c7eef0: push   rbx
    0x2c7eef1: mov    ebx,esi
    0x2c7eef3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7eef8: test   rax,rax
    0x2c7eefb: je     2c7ef0d
    0x2c7eefd: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c7ef02: mov    rdi,rax
    0x2c7ef05: mov    esi,ebx
    0x2c7ef07: pop    rbx
    0x2c7ef08: jmp    1e1f3b0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, GameCore::ImprovementTypes)@plt>
    0x2c7ef0d: mov    eax,0xffffffff
    0x2c7ef12: pop    rbx
    0x2c7ef13: ret
    */
    throw "TODO: reconstruct 0x2c7eef0";
}
// XP2 pending 0x2c7ef20
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::ImprovementTypes eType) {
    /* XP2 assembly
    0x2c7ef20: push   rbx
    0x2c7ef21: mov    ebx,esi
    0x2c7ef23: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ef28: test   rax,rax
    0x2c7ef2b: je     2c7ef3d
    0x2c7ef2d: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c7ef32: mov    rdi,rax
    0x2c7ef35: mov    esi,ebx
    0x2c7ef37: pop    rbx
    0x2c7ef38: jmp    1f71ea0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, GameCore::ImprovementTypes)@plt>
    0x2c7ef3d: xor    eax,eax
    0x2c7ef3f: pop    rbx
    0x2c7ef40: ret
    */
    throw "TODO: reconstruct 0x2c7ef20";
}
// XP2 pending 0x2c7ef50
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::ImprovementTypes eType) {
    /* XP2 assembly
    0x2c7ef50: push   rbx
    0x2c7ef51: mov    ebx,esi
    0x2c7ef53: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ef58: test   rax,rax
    0x2c7ef5b: je     2c7ef6d
    0x2c7ef5d: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c7ef62: mov    rdi,rax
    0x2c7ef65: mov    esi,ebx
    0x2c7ef67: pop    rbx
    0x2c7ef68: jmp    1ea5820 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, GameCore::ImprovementTypes)@plt>
    0x2c7ef6d: xor    eax,eax
    0x2c7ef6f: pop    rbx
    0x2c7ef70: ret
    */
    throw "TODO: reconstruct 0x2c7ef50";
}
// XP2 pending 0x2c7ef80
uint GameCore::Exports::Definitions::GetTypeCount_Improvements() {
    /* XP2 assembly
    0x2c7ef80: push   rax
    0x2c7ef81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ef86: test   rax,rax
    0x2c7ef89: je     2c7ef99
    0x2c7ef8b: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c7ef90: mov    rdi,rax
    0x2c7ef93: pop    rax
    0x2c7ef94: jmp    1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2c7ef99: xor    eax,eax
    0x2c7ef9b: pop    rcx
    0x2c7ef9c: ret
    */
    throw "TODO: reconstruct 0x2c7ef80";
}
// XP2 pending 0x2c7efa0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::FeatureTypes eType) {
    /* XP2 assembly
    0x2c7efa0: push   rbx
    0x2c7efa1: mov    ebx,esi
    0x2c7efa3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7efa8: test   rax,rax
    0x2c7efab: je     2c7efbd
    0x2c7efad: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c7efb2: mov    rdi,rax
    0x2c7efb5: mov    esi,ebx
    0x2c7efb7: pop    rbx
    0x2c7efb8: jmp    1e0ca60 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, GameCore::FeatureTypes)@plt>
    0x2c7efbd: mov    eax,0xffffffff
    0x2c7efc2: pop    rbx
    0x2c7efc3: ret
    */
    throw "TODO: reconstruct 0x2c7efa0";
}
// XP2 pending 0x2c7efd0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::FeatureTypes eType) {
    /* XP2 assembly
    0x2c7efd0: push   rbx
    0x2c7efd1: mov    ebx,esi
    0x2c7efd3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7efd8: test   rax,rax
    0x2c7efdb: je     2c7efed
    0x2c7efdd: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c7efe2: mov    rdi,rax
    0x2c7efe5: mov    esi,ebx
    0x2c7efe7: pop    rbx
    0x2c7efe8: jmp    1efff00 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, GameCore::FeatureTypes)@plt>
    0x2c7efed: mov    eax,0xffffffff
    0x2c7eff2: pop    rbx
    0x2c7eff3: ret
    */
    throw "TODO: reconstruct 0x2c7efd0";
}
// XP2 pending 0x2c7f000
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::FeatureTypes eType) {
    /* XP2 assembly
    0x2c7f000: push   rbx
    0x2c7f001: mov    ebx,esi
    0x2c7f003: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f008: test   rax,rax
    0x2c7f00b: je     2c7f01d
    0x2c7f00d: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c7f012: mov    rdi,rax
    0x2c7f015: mov    esi,ebx
    0x2c7f017: pop    rbx
    0x2c7f018: jmp    1e00260 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, GameCore::FeatureTypes)@plt>
    0x2c7f01d: xor    eax,eax
    0x2c7f01f: pop    rbx
    0x2c7f020: ret
    */
    throw "TODO: reconstruct 0x2c7f000";
}
// XP2 pending 0x2c7f030
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::FeatureTypes eType) {
    /* XP2 assembly
    0x2c7f030: push   rbx
    0x2c7f031: mov    ebx,esi
    0x2c7f033: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f038: test   rax,rax
    0x2c7f03b: je     2c7f04d
    0x2c7f03d: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c7f042: mov    rdi,rax
    0x2c7f045: mov    esi,ebx
    0x2c7f047: pop    rbx
    0x2c7f048: jmp    1dffdd0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, GameCore::FeatureTypes)@plt>
    0x2c7f04d: xor    eax,eax
    0x2c7f04f: pop    rbx
    0x2c7f050: ret
    */
    throw "TODO: reconstruct 0x2c7f030";
}
// XP2 pending 0x2c7f060
uint GameCore::Exports::Definitions::GetTypeCount_Features() {
    /* XP2 assembly
    0x2c7f060: push   rax
    0x2c7f061: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f066: test   rax,rax
    0x2c7f069: je     2c7f079
    0x2c7f06b: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c7f070: mov    rdi,rax
    0x2c7f073: pop    rax
    0x2c7f074: jmp    1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2c7f079: xor    eax,eax
    0x2c7f07b: pop    rcx
    0x2c7f07c: ret
    */
    throw "TODO: reconstruct 0x2c7f060";
}
// XP2 pending 0x2c7f080
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::ResourceTypes eType) {
    /* XP2 assembly
    0x2c7f080: push   rbx
    0x2c7f081: mov    ebx,esi
    0x2c7f083: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f088: test   rax,rax
    0x2c7f08b: je     2c7f09d
    0x2c7f08d: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c7f092: mov    rdi,rax
    0x2c7f095: mov    esi,ebx
    0x2c7f097: pop    rbx
    0x2c7f098: jmp    1f43660 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, GameCore::ResourceTypes)@plt>
    0x2c7f09d: mov    eax,0xffffffff
    0x2c7f0a2: pop    rbx
    0x2c7f0a3: ret
    */
    throw "TODO: reconstruct 0x2c7f080";
}
// XP2 pending 0x2c7f0b0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::ResourceTypes eType) {
    /* XP2 assembly
    0x2c7f0b0: push   rbx
    0x2c7f0b1: mov    ebx,esi
    0x2c7f0b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f0b8: test   rax,rax
    0x2c7f0bb: je     2c7f0cd
    0x2c7f0bd: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c7f0c2: mov    rdi,rax
    0x2c7f0c5: mov    esi,ebx
    0x2c7f0c7: pop    rbx
    0x2c7f0c8: jmp    1f93ac0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, GameCore::ResourceTypes)@plt>
    0x2c7f0cd: mov    eax,0xffffffff
    0x2c7f0d2: pop    rbx
    0x2c7f0d3: ret
    */
    throw "TODO: reconstruct 0x2c7f0b0";
}
// XP2 pending 0x2c7f0e0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::ResourceTypes eType) {
    /* XP2 assembly
    0x2c7f0e0: push   rbx
    0x2c7f0e1: mov    ebx,esi
    0x2c7f0e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f0e8: test   rax,rax
    0x2c7f0eb: je     2c7f0fd
    0x2c7f0ed: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c7f0f2: mov    rdi,rax
    0x2c7f0f5: mov    esi,ebx
    0x2c7f0f7: pop    rbx
    0x2c7f0f8: jmp    1e9e640 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, GameCore::ResourceTypes)@plt>
    0x2c7f0fd: xor    eax,eax
    0x2c7f0ff: pop    rbx
    0x2c7f100: ret
    */
    throw "TODO: reconstruct 0x2c7f0e0";
}
// XP2 pending 0x2c7f110
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::ResourceTypes eType) {
    /* XP2 assembly
    0x2c7f110: push   rbx
    0x2c7f111: mov    ebx,esi
    0x2c7f113: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f118: test   rax,rax
    0x2c7f11b: je     2c7f12d
    0x2c7f11d: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c7f122: mov    rdi,rax
    0x2c7f125: mov    esi,ebx
    0x2c7f127: pop    rbx
    0x2c7f128: jmp    1f46c00 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, GameCore::ResourceTypes)@plt>
    0x2c7f12d: xor    eax,eax
    0x2c7f12f: pop    rbx
    0x2c7f130: ret
    */
    throw "TODO: reconstruct 0x2c7f110";
}
// XP2 pending 0x2c7f140
uint GameCore::Exports::Definitions::GetTypeCount_Resources() {
    /* XP2 assembly
    0x2c7f140: push   rax
    0x2c7f141: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f146: test   rax,rax
    0x2c7f149: je     2c7f159
    0x2c7f14b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c7f150: mov    rdi,rax
    0x2c7f153: pop    rax
    0x2c7f154: jmp    1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2c7f159: xor    eax,eax
    0x2c7f15b: pop    rcx
    0x2c7f15c: ret
    */
    throw "TODO: reconstruct 0x2c7f140";
}
// XP2 pending 0x2c7f160
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::YieldTypes eType) {
    /* XP2 assembly
    0x2c7f160: push   rbx
    0x2c7f161: mov    ebx,esi
    0x2c7f163: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f168: test   rax,rax
    0x2c7f16b: je     2c7f17d
    0x2c7f16d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c7f172: mov    rdi,rax
    0x2c7f175: mov    esi,ebx
    0x2c7f177: pop    rbx
    0x2c7f178: jmp    1f31330 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, GameCore::YieldTypes)@plt>
    0x2c7f17d: mov    eax,0xffffffff
    0x2c7f182: pop    rbx
    0x2c7f183: ret
    */
    throw "TODO: reconstruct 0x2c7f160";
}
// XP2 pending 0x2c7f190
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::YieldTypes eType) {
    /* XP2 assembly
    0x2c7f190: push   rbx
    0x2c7f191: mov    ebx,esi
    0x2c7f193: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f198: test   rax,rax
    0x2c7f19b: je     2c7f1ad
    0x2c7f19d: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c7f1a2: mov    rdi,rax
    0x2c7f1a5: mov    esi,ebx
    0x2c7f1a7: pop    rbx
    0x2c7f1a8: jmp    1ef0e80 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, GameCore::YieldTypes)@plt>
    0x2c7f1ad: mov    eax,0xffffffff
    0x2c7f1b2: pop    rbx
    0x2c7f1b3: ret
    */
    throw "TODO: reconstruct 0x2c7f190";
}
// XP2 pending 0x2c7f1c0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::YieldTypes eType) {
    /* XP2 assembly
    0x2c7f1c0: push   rbx
    0x2c7f1c1: mov    ebx,esi
    0x2c7f1c3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f1c8: test   rax,rax
    0x2c7f1cb: je     2c7f1dd
    0x2c7f1cd: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c7f1d2: mov    rdi,rax
    0x2c7f1d5: mov    esi,ebx
    0x2c7f1d7: pop    rbx
    0x2c7f1d8: jmp    1e0e270 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, GameCore::YieldTypes)@plt>
    0x2c7f1dd: xor    eax,eax
    0x2c7f1df: pop    rbx
    0x2c7f1e0: ret
    */
    throw "TODO: reconstruct 0x2c7f1c0";
}
// XP2 pending 0x2c7f1f0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::YieldTypes eType) {
    /* XP2 assembly
    0x2c7f1f0: push   rbx
    0x2c7f1f1: mov    ebx,esi
    0x2c7f1f3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f1f8: test   rax,rax
    0x2c7f1fb: je     2c7f20d
    0x2c7f1fd: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c7f202: mov    rdi,rax
    0x2c7f205: mov    esi,ebx
    0x2c7f207: pop    rbx
    0x2c7f208: jmp    1f2b790 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, GameCore::YieldTypes)@plt>
    0x2c7f20d: xor    eax,eax
    0x2c7f20f: pop    rbx
    0x2c7f210: ret
    */
    throw "TODO: reconstruct 0x2c7f1f0";
}
// XP2 pending 0x2c7f220
uint GameCore::Exports::Definitions::GetTypeCount_Yields() {
    /* XP2 assembly
    0x2c7f220: push   rax
    0x2c7f221: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f226: test   rax,rax
    0x2c7f229: je     2c7f239
    0x2c7f22b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c7f230: mov    rdi,rax
    0x2c7f233: pop    rax
    0x2c7f234: jmp    1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c7f239: xor    eax,eax
    0x2c7f23b: pop    rcx
    0x2c7f23c: ret
    */
    throw "TODO: reconstruct 0x2c7f220";
}
// XP2 pending 0x2c7f240
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::PolicyTypes eType) {
    /* XP2 assembly
    0x2c7f240: push   rbx
    0x2c7f241: mov    ebx,esi
    0x2c7f243: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f248: test   rax,rax
    0x2c7f24b: je     2c7f25d
    0x2c7f24d: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c7f252: mov    rdi,rax
    0x2c7f255: mov    esi,ebx
    0x2c7f257: pop    rbx
    0x2c7f258: jmp    1e53200 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, GameCore::PolicyTypes)@plt>
    0x2c7f25d: mov    eax,0xffffffff
    0x2c7f262: pop    rbx
    0x2c7f263: ret
    */
    throw "TODO: reconstruct 0x2c7f240";
}
// XP2 pending 0x2c7f270
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::PolicyTypes eType) {
    /* XP2 assembly
    0x2c7f270: push   rbx
    0x2c7f271: mov    ebx,esi
    0x2c7f273: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f278: test   rax,rax
    0x2c7f27b: je     2c7f28d
    0x2c7f27d: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c7f282: mov    rdi,rax
    0x2c7f285: mov    esi,ebx
    0x2c7f287: pop    rbx
    0x2c7f288: jmp    1e631d0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, GameCore::PolicyTypes)@plt>
    0x2c7f28d: mov    eax,0xffffffff
    0x2c7f292: pop    rbx
    0x2c7f293: ret
    */
    throw "TODO: reconstruct 0x2c7f270";
}
// XP2 pending 0x2c7f2a0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::PolicyTypes eType) {
    /* XP2 assembly
    0x2c7f2a0: push   rbx
    0x2c7f2a1: mov    ebx,esi
    0x2c7f2a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f2a8: test   rax,rax
    0x2c7f2ab: je     2c7f2bd
    0x2c7f2ad: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c7f2b2: mov    rdi,rax
    0x2c7f2b5: mov    esi,ebx
    0x2c7f2b7: pop    rbx
    0x2c7f2b8: jmp    1e20850 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, GameCore::PolicyTypes)@plt>
    0x2c7f2bd: xor    eax,eax
    0x2c7f2bf: pop    rbx
    0x2c7f2c0: ret
    */
    throw "TODO: reconstruct 0x2c7f2a0";
}
// XP2 pending 0x2c7f2d0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::PolicyTypes eType) {
    /* XP2 assembly
    0x2c7f2d0: push   rbx
    0x2c7f2d1: mov    ebx,esi
    0x2c7f2d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f2d8: test   rax,rax
    0x2c7f2db: je     2c7f2ed
    0x2c7f2dd: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c7f2e2: mov    rdi,rax
    0x2c7f2e5: mov    esi,ebx
    0x2c7f2e7: pop    rbx
    0x2c7f2e8: jmp    1ed0e30 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&, GameCore::PolicyTypes)@plt>
    0x2c7f2ed: xor    eax,eax
    0x2c7f2ef: pop    rbx
    0x2c7f2f0: ret
    */
    throw "TODO: reconstruct 0x2c7f2d0";
}
// XP2 pending 0x2c7f300
uint GameCore::Exports::Definitions::GetTypeCount_Policies() {
    /* XP2 assembly
    0x2c7f300: push   rax
    0x2c7f301: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f306: test   rax,rax
    0x2c7f309: je     2c7f319
    0x2c7f30b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c7f310: mov    rdi,rax
    0x2c7f313: pop    rax
    0x2c7f314: jmp    1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c7f319: xor    eax,eax
    0x2c7f31b: pop    rcx
    0x2c7f31c: ret
    */
    throw "TODO: reconstruct 0x2c7f300";
}
// XP2 pending 0x2c7f320
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::DistrictTypes eType) {
    /* XP2 assembly
    0x2c7f320: push   rbx
    0x2c7f321: mov    ebx,esi
    0x2c7f323: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f328: test   rax,rax
    0x2c7f32b: je     2c7f33d
    0x2c7f32d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c7f332: mov    rdi,rax
    0x2c7f335: mov    esi,ebx
    0x2c7f337: pop    rbx
    0x2c7f338: jmp    1eb8660 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, GameCore::DistrictTypes)@plt>
    0x2c7f33d: mov    eax,0xffffffff
    0x2c7f342: pop    rbx
    0x2c7f343: ret
    */
    throw "TODO: reconstruct 0x2c7f320";
}
// XP2 pending 0x2c7f350
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::DistrictTypes eType) {
    /* XP2 assembly
    0x2c7f350: push   rbx
    0x2c7f351: mov    ebx,esi
    0x2c7f353: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f358: test   rax,rax
    0x2c7f35b: je     2c7f36d
    0x2c7f35d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c7f362: mov    rdi,rax
    0x2c7f365: mov    esi,ebx
    0x2c7f367: pop    rbx
    0x2c7f368: jmp    1f8ae90 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, GameCore::DistrictTypes)@plt>
    0x2c7f36d: mov    eax,0xffffffff
    0x2c7f372: pop    rbx
    0x2c7f373: ret
    */
    throw "TODO: reconstruct 0x2c7f350";
}
// XP2 pending 0x2c7f380
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::DistrictTypes eType) {
    /* XP2 assembly
    0x2c7f380: push   rbx
    0x2c7f381: mov    ebx,esi
    0x2c7f383: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f388: test   rax,rax
    0x2c7f38b: je     2c7f39d
    0x2c7f38d: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c7f392: mov    rdi,rax
    0x2c7f395: mov    esi,ebx
    0x2c7f397: pop    rbx
    0x2c7f398: jmp    1e78350 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, GameCore::DistrictTypes)@plt>
    0x2c7f39d: xor    eax,eax
    0x2c7f39f: pop    rbx
    0x2c7f3a0: ret
    */
    throw "TODO: reconstruct 0x2c7f380";
}
// XP2 pending 0x2c7f3b0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::DistrictTypes eType) {
    /* XP2 assembly
    0x2c7f3b0: push   rbx
    0x2c7f3b1: mov    ebx,esi
    0x2c7f3b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f3b8: test   rax,rax
    0x2c7f3bb: je     2c7f3cd
    0x2c7f3bd: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c7f3c2: mov    rdi,rax
    0x2c7f3c5: mov    esi,ebx
    0x2c7f3c7: pop    rbx
    0x2c7f3c8: jmp    1fb2670 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, GameCore::DistrictTypes)@plt>
    0x2c7f3cd: xor    eax,eax
    0x2c7f3cf: pop    rbx
    0x2c7f3d0: ret
    */
    throw "TODO: reconstruct 0x2c7f3b0";
}
// XP2 pending 0x2c7f3e0
uint GameCore::Exports::Definitions::GetTypeCount_Districts() {
    /* XP2 assembly
    0x2c7f3e0: push   rax
    0x2c7f3e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f3e6: test   rax,rax
    0x2c7f3e9: je     2c7f3f9
    0x2c7f3eb: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c7f3f0: mov    rdi,rax
    0x2c7f3f3: pop    rax
    0x2c7f3f4: jmp    1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x2c7f3f9: xor    eax,eax
    0x2c7f3fb: pop    rcx
    0x2c7f3fc: ret
    */
    throw "TODO: reconstruct 0x2c7f3e0";
}
// XP2 pending 0x2c7f400
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::TerrainTypes eType) {
    /* XP2 assembly
    0x2c7f400: push   rbx
    0x2c7f401: mov    ebx,esi
    0x2c7f403: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f408: test   rax,rax
    0x2c7f40b: je     2c7f41d
    0x2c7f40d: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c7f412: mov    rdi,rax
    0x2c7f415: mov    esi,ebx
    0x2c7f417: pop    rbx
    0x2c7f418: jmp    1f0d160 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, GameCore::TerrainTypes)@plt>
    0x2c7f41d: mov    eax,0xffffffff
    0x2c7f422: pop    rbx
    0x2c7f423: ret
    */
    throw "TODO: reconstruct 0x2c7f400";
}
// XP2 pending 0x2c7f430
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::TerrainTypes eType) {
    /* XP2 assembly
    0x2c7f430: push   rbx
    0x2c7f431: mov    ebx,esi
    0x2c7f433: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f438: test   rax,rax
    0x2c7f43b: je     2c7f44d
    0x2c7f43d: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c7f442: mov    rdi,rax
    0x2c7f445: mov    esi,ebx
    0x2c7f447: pop    rbx
    0x2c7f448: jmp    1f1c4e0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, GameCore::TerrainTypes)@plt>
    0x2c7f44d: mov    eax,0xffffffff
    0x2c7f452: pop    rbx
    0x2c7f453: ret
    */
    throw "TODO: reconstruct 0x2c7f430";
}
// XP2 pending 0x2c7f460
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::TerrainTypes eType) {
    /* XP2 assembly
    0x2c7f460: push   rbx
    0x2c7f461: mov    ebx,esi
    0x2c7f463: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f468: test   rax,rax
    0x2c7f46b: je     2c7f47d
    0x2c7f46d: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c7f472: mov    rdi,rax
    0x2c7f475: mov    esi,ebx
    0x2c7f477: pop    rbx
    0x2c7f478: jmp    1ecfd80 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, GameCore::TerrainTypes)@plt>
    0x2c7f47d: xor    eax,eax
    0x2c7f47f: pop    rbx
    0x2c7f480: ret
    */
    throw "TODO: reconstruct 0x2c7f460";
}
// XP2 pending 0x2c7f490
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::TerrainTypes eType) {
    /* XP2 assembly
    0x2c7f490: push   rbx
    0x2c7f491: mov    ebx,esi
    0x2c7f493: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f498: test   rax,rax
    0x2c7f49b: je     2c7f4ad
    0x2c7f49d: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c7f4a2: mov    rdi,rax
    0x2c7f4a5: mov    esi,ebx
    0x2c7f4a7: pop    rbx
    0x2c7f4a8: jmp    1ed55d0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, GameCore::TerrainTypes)@plt>
    0x2c7f4ad: xor    eax,eax
    0x2c7f4af: pop    rbx
    0x2c7f4b0: ret
    */
    throw "TODO: reconstruct 0x2c7f490";
}
// XP2 pending 0x2c7f4c0
uint GameCore::Exports::Definitions::GetTypeCount_Terrain() {
    /* XP2 assembly
    0x2c7f4c0: push   rax
    0x2c7f4c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f4c6: test   rax,rax
    0x2c7f4c9: je     2c7f4d9
    0x2c7f4cb: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c7f4d0: mov    rdi,rax
    0x2c7f4d3: pop    rax
    0x2c7f4d4: jmp    1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2c7f4d9: xor    eax,eax
    0x2c7f4db: pop    rcx
    0x2c7f4dc: ret
    */
    throw "TODO: reconstruct 0x2c7f4c0";
}
// XP2 pending 0x2c7f4e0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::TerrainClassTypes eType) {
    /* XP2 assembly
    0x2c7f4e0: push   rbx
    0x2c7f4e1: mov    ebx,esi
    0x2c7f4e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f4e8: test   rax,rax
    0x2c7f4eb: je     2c7f4fd
    0x2c7f4ed: call   1f14250 <GameCore::Definitions::GetTerrainClassDefinitions()@plt>
    0x2c7f4f2: mov    rdi,rax
    0x2c7f4f5: mov    esi,ebx
    0x2c7f4f7: pop    rbx
    0x2c7f4f8: jmp    1f5b390 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&, GameCore::TerrainClassTypes)@plt>
    0x2c7f4fd: mov    eax,0xffffffff
    0x2c7f502: pop    rbx
    0x2c7f503: ret
    */
    throw "TODO: reconstruct 0x2c7f4e0";
}
// XP2 pending 0x2c7f510
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::TerrainClassTypes eType) {
    /* XP2 assembly
    0x2c7f510: push   rbx
    0x2c7f511: mov    ebx,esi
    0x2c7f513: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f518: test   rax,rax
    0x2c7f51b: je     2c7f52d
    0x2c7f51d: call   1f14250 <GameCore::Definitions::GetTerrainClassDefinitions()@plt>
    0x2c7f522: mov    rdi,rax
    0x2c7f525: mov    esi,ebx
    0x2c7f527: pop    rbx
    0x2c7f528: jmp    1eab770 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&, GameCore::TerrainClassTypes)@plt>
    0x2c7f52d: mov    eax,0xffffffff
    0x2c7f532: pop    rbx
    0x2c7f533: ret
    */
    throw "TODO: reconstruct 0x2c7f510";
}
// XP2 pending 0x2c7f540
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::TerrainClassTypes eType) {
    /* XP2 assembly
    0x2c7f540: push   rbx
    0x2c7f541: mov    ebx,esi
    0x2c7f543: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f548: test   rax,rax
    0x2c7f54b: je     2c7f55d
    0x2c7f54d: call   1f14250 <GameCore::Definitions::GetTerrainClassDefinitions()@plt>
    0x2c7f552: mov    rdi,rax
    0x2c7f555: mov    esi,ebx
    0x2c7f557: pop    rbx
    0x2c7f558: jmp    1f43540 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&, GameCore::TerrainClassTypes)@plt>
    0x2c7f55d: xor    eax,eax
    0x2c7f55f: pop    rbx
    0x2c7f560: ret
    */
    throw "TODO: reconstruct 0x2c7f540";
}
// XP2 pending 0x2c7f570
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::TerrainClassTypes eType) {
    /* XP2 assembly
    0x2c7f570: push   rbx
    0x2c7f571: mov    ebx,esi
    0x2c7f573: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f578: test   rax,rax
    0x2c7f57b: je     2c7f58d
    0x2c7f57d: call   1f14250 <GameCore::Definitions::GetTerrainClassDefinitions()@plt>
    0x2c7f582: mov    rdi,rax
    0x2c7f585: mov    esi,ebx
    0x2c7f587: pop    rbx
    0x2c7f588: jmp    1efe0e0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> const&, GameCore::TerrainClassTypes)@plt>
    0x2c7f58d: xor    eax,eax
    0x2c7f58f: pop    rbx
    0x2c7f590: ret
    */
    throw "TODO: reconstruct 0x2c7f570";
}
// XP2 pending 0x2c7f5a0
uint GameCore::Exports::Definitions::GetTypeCount_TerrainClass() {
    /* XP2 assembly
    0x2c7f5a0: push   rax
    0x2c7f5a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f5a6: test   rax,rax
    0x2c7f5a9: je     2c7f5b9
    0x2c7f5ab: call   1f14250 <GameCore::Definitions::GetTerrainClassDefinitions()@plt>
    0x2c7f5b0: mov    rdi,rax
    0x2c7f5b3: pop    rax
    0x2c7f5b4: jmp    1fa38f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::GetCount() const@plt>
    0x2c7f5b9: xor    eax,eax
    0x2c7f5bb: pop    rcx
    0x2c7f5bc: ret
    */
    throw "TODO: reconstruct 0x2c7f5a0";
}
// XP2 pending 0x2c7f5c0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2c7f5c0: push   rbx
    0x2c7f5c1: mov    ebx,esi
    0x2c7f5c3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f5c8: test   rax,rax
    0x2c7f5cb: je     2c7f5dd
    0x2c7f5cd: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c7f5d2: mov    rdi,rax
    0x2c7f5d5: mov    esi,ebx
    0x2c7f5d7: pop    rbx
    0x2c7f5d8: jmp    1ef9940 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, GameCore::EraTypes)@plt>
    0x2c7f5dd: mov    eax,0xffffffff
    0x2c7f5e2: pop    rbx
    0x2c7f5e3: ret
    */
    throw "TODO: reconstruct 0x2c7f5c0";
}
// XP2 pending 0x2c7f5f0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2c7f5f0: push   rbx
    0x2c7f5f1: mov    ebx,esi
    0x2c7f5f3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f5f8: test   rax,rax
    0x2c7f5fb: je     2c7f60d
    0x2c7f5fd: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c7f602: mov    rdi,rax
    0x2c7f605: mov    esi,ebx
    0x2c7f607: pop    rbx
    0x2c7f608: jmp    1e103f0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, GameCore::EraTypes)@plt>
    0x2c7f60d: mov    eax,0xffffffff
    0x2c7f612: pop    rbx
    0x2c7f613: ret
    */
    throw "TODO: reconstruct 0x2c7f5f0";
}
// XP2 pending 0x2c7f620
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2c7f620: push   rbx
    0x2c7f621: mov    ebx,esi
    0x2c7f623: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f628: test   rax,rax
    0x2c7f62b: je     2c7f63d
    0x2c7f62d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c7f632: mov    rdi,rax
    0x2c7f635: mov    esi,ebx
    0x2c7f637: pop    rbx
    0x2c7f638: jmp    1e82b40 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, GameCore::EraTypes)@plt>
    0x2c7f63d: xor    eax,eax
    0x2c7f63f: pop    rbx
    0x2c7f640: ret
    */
    throw "TODO: reconstruct 0x2c7f620";
}
// XP2 pending 0x2c7f650
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::EraTypes eType) {
    /* XP2 assembly
    0x2c7f650: push   rbx
    0x2c7f651: mov    ebx,esi
    0x2c7f653: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f658: test   rax,rax
    0x2c7f65b: je     2c7f66d
    0x2c7f65d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c7f662: mov    rdi,rax
    0x2c7f665: mov    esi,ebx
    0x2c7f667: pop    rbx
    0x2c7f668: jmp    1ea5b20 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, GameCore::EraTypes)@plt>
    0x2c7f66d: xor    eax,eax
    0x2c7f66f: pop    rbx
    0x2c7f670: ret
    */
    throw "TODO: reconstruct 0x2c7f650";
}
// XP2 pending 0x2c7f680
uint GameCore::Exports::Definitions::GetTypeCount_Eras() {
    /* XP2 assembly
    0x2c7f680: push   rax
    0x2c7f681: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f686: test   rax,rax
    0x2c7f689: je     2c7f699
    0x2c7f68b: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c7f690: mov    rdi,rax
    0x2c7f693: pop    rax
    0x2c7f694: jmp    1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x2c7f699: xor    eax,eax
    0x2c7f69b: pop    rcx
    0x2c7f69c: ret
    */
    throw "TODO: reconstruct 0x2c7f680";
}
// XP2 pending 0x2c7f6a0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::GoodyHutTypes eType) {
    /* XP2 assembly
    0x2c7f6a0: push   rbx
    0x2c7f6a1: mov    ebx,esi
    0x2c7f6a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f6a8: test   rax,rax
    0x2c7f6ab: je     2c7f6bd
    0x2c7f6ad: call   1ed9de0 <GameCore::Definitions::GetGoodyHutDefinitions()@plt>
    0x2c7f6b2: mov    rdi,rax
    0x2c7f6b5: mov    esi,ebx
    0x2c7f6b7: pop    rbx
    0x2c7f6b8: jmp    1f15c30 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> const&, GameCore::GoodyHutTypes)@plt>
    0x2c7f6bd: mov    eax,0xffffffff
    0x2c7f6c2: pop    rbx
    0x2c7f6c3: ret
    */
    throw "TODO: reconstruct 0x2c7f6a0";
}
// XP2 pending 0x2c7f6d0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::GoodyHutTypes eType) {
    /* XP2 assembly
    0x2c7f6d0: push   rbx
    0x2c7f6d1: mov    ebx,esi
    0x2c7f6d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f6d8: test   rax,rax
    0x2c7f6db: je     2c7f6ed
    0x2c7f6dd: call   1ed9de0 <GameCore::Definitions::GetGoodyHutDefinitions()@plt>
    0x2c7f6e2: mov    rdi,rax
    0x2c7f6e5: mov    esi,ebx
    0x2c7f6e7: pop    rbx
    0x2c7f6e8: jmp    1f3e0b0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> const&, GameCore::GoodyHutTypes)@plt>
    0x2c7f6ed: mov    eax,0xffffffff
    0x2c7f6f2: pop    rbx
    0x2c7f6f3: ret
    */
    throw "TODO: reconstruct 0x2c7f6d0";
}
// XP2 pending 0x2c7f700
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::GoodyHutTypes eType) {
    /* XP2 assembly
    0x2c7f700: push   rbx
    0x2c7f701: mov    ebx,esi
    0x2c7f703: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f708: test   rax,rax
    0x2c7f70b: je     2c7f71d
    0x2c7f70d: call   1ed9de0 <GameCore::Definitions::GetGoodyHutDefinitions()@plt>
    0x2c7f712: mov    rdi,rax
    0x2c7f715: mov    esi,ebx
    0x2c7f717: pop    rbx
    0x2c7f718: jmp    1e10650 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> const&, GameCore::GoodyHutTypes)@plt>
    0x2c7f71d: xor    eax,eax
    0x2c7f71f: pop    rbx
    0x2c7f720: ret
    */
    throw "TODO: reconstruct 0x2c7f700";
}
// XP2 pending 0x2c7f730
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::GoodyHutTypes eType) {
    /* XP2 assembly
    0x2c7f730: push   rbx
    0x2c7f731: mov    ebx,esi
    0x2c7f733: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f738: test   rax,rax
    0x2c7f73b: je     2c7f74d
    0x2c7f73d: call   1ed9de0 <GameCore::Definitions::GetGoodyHutDefinitions()@plt>
    0x2c7f742: mov    rdi,rax
    0x2c7f745: mov    esi,ebx
    0x2c7f747: pop    rbx
    0x2c7f748: jmp    1e10650 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut> const&, GameCore::GoodyHutTypes)@plt>
    0x2c7f74d: xor    eax,eax
    0x2c7f74f: pop    rbx
    0x2c7f750: ret
    */
    throw "TODO: reconstruct 0x2c7f730";
}
// XP2 pending 0x2c7f760
uint GameCore::Exports::Definitions::GetTypeCount_GoodyHuts() {
    /* XP2 assembly
    0x2c7f760: push   rax
    0x2c7f761: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f766: test   rax,rax
    0x2c7f769: je     2c7f779
    0x2c7f76b: call   1ed9de0 <GameCore::Definitions::GetGoodyHutDefinitions()@plt>
    0x2c7f770: mov    rdi,rax
    0x2c7f773: pop    rax
    0x2c7f774: jmp    1ed7080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::GetCount() const@plt>
    0x2c7f779: xor    eax,eax
    0x2c7f77b: pop    rcx
    0x2c7f77c: ret
    */
    throw "TODO: reconstruct 0x2c7f760";
}
// XP2 pending 0x2c7f780
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::GameSpeedTypes eType) {
    /* XP2 assembly
    0x2c7f780: push   rbx
    0x2c7f781: mov    ebx,esi
    0x2c7f783: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f788: test   rax,rax
    0x2c7f78b: je     2c7f79d
    0x2c7f78d: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2c7f792: mov    rdi,rax
    0x2c7f795: mov    esi,ebx
    0x2c7f797: pop    rbx
    0x2c7f798: jmp    1ee2790 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&, GameCore::GameSpeedTypes)@plt>
    0x2c7f79d: mov    eax,0xffffffff
    0x2c7f7a2: pop    rbx
    0x2c7f7a3: ret
    */
    throw "TODO: reconstruct 0x2c7f780";
}
// XP2 pending 0x2c7f7b0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::GameSpeedTypes eType) {
    /* XP2 assembly
    0x2c7f7b0: push   rbx
    0x2c7f7b1: mov    ebx,esi
    0x2c7f7b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f7b8: test   rax,rax
    0x2c7f7bb: je     2c7f7cd
    0x2c7f7bd: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2c7f7c2: mov    rdi,rax
    0x2c7f7c5: mov    esi,ebx
    0x2c7f7c7: pop    rbx
    0x2c7f7c8: jmp    1ebff30 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&, GameCore::GameSpeedTypes)@plt>
    0x2c7f7cd: mov    eax,0xffffffff
    0x2c7f7d2: pop    rbx
    0x2c7f7d3: ret
    */
    throw "TODO: reconstruct 0x2c7f7b0";
}
// XP2 pending 0x2c7f7e0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::GameSpeedTypes eType) {
    /* XP2 assembly
    0x2c7f7e0: push   rbx
    0x2c7f7e1: mov    ebx,esi
    0x2c7f7e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f7e8: test   rax,rax
    0x2c7f7eb: je     2c7f7fd
    0x2c7f7ed: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2c7f7f2: mov    rdi,rax
    0x2c7f7f5: mov    esi,ebx
    0x2c7f7f7: pop    rbx
    0x2c7f7f8: jmp    1f40100 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&, GameCore::GameSpeedTypes)@plt>
    0x2c7f7fd: xor    eax,eax
    0x2c7f7ff: pop    rbx
    0x2c7f800: ret
    */
    throw "TODO: reconstruct 0x2c7f7e0";
}
// XP2 pending 0x2c7f810
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::GameSpeedTypes eType) {
    /* XP2 assembly
    0x2c7f810: push   rbx
    0x2c7f811: mov    ebx,esi
    0x2c7f813: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f818: test   rax,rax
    0x2c7f81b: je     2c7f82d
    0x2c7f81d: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2c7f822: mov    rdi,rax
    0x2c7f825: mov    esi,ebx
    0x2c7f827: pop    rbx
    0x2c7f828: jmp    1e37510 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed> const&, GameCore::GameSpeedTypes)@plt>
    0x2c7f82d: xor    eax,eax
    0x2c7f82f: pop    rbx
    0x2c7f830: ret
    */
    throw "TODO: reconstruct 0x2c7f810";
}
// XP2 pending 0x2c7f840
uint GameCore::Exports::Definitions::GetTypeCount_GameSpeeds() {
    /* XP2 assembly
    0x2c7f840: push   rax
    0x2c7f841: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f846: test   rax,rax
    0x2c7f849: je     2c7f859
    0x2c7f84b: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2c7f850: mov    rdi,rax
    0x2c7f853: pop    rax
    0x2c7f854: jmp    1f93c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::GetCount() const@plt>
    0x2c7f859: xor    eax,eax
    0x2c7f85b: pop    rcx
    0x2c7f85c: ret
    */
    throw "TODO: reconstruct 0x2c7f840";
}
// XP2 pending 0x2c7f860
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::MapSizeTypes eType) {
    /* XP2 assembly
    0x2c7f860: push   rbx
    0x2c7f861: mov    ebx,esi
    0x2c7f863: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f868: test   rax,rax
    0x2c7f86b: je     2c7f87d
    0x2c7f86d: call   1e9a8a0 <GameCore::Definitions::GetMapDefinitions()@plt>
    0x2c7f872: mov    rdi,rax
    0x2c7f875: mov    esi,ebx
    0x2c7f877: pop    rbx
    0x2c7f878: jmp    1f5f120 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&, GameCore::MapSizeTypes)@plt>
    0x2c7f87d: mov    eax,0xffffffff
    0x2c7f882: pop    rbx
    0x2c7f883: ret
    */
    throw "TODO: reconstruct 0x2c7f860";
}
// XP2 pending 0x2c7f890
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::MapSizeTypes eType) {
    /* XP2 assembly
    0x2c7f890: push   rbx
    0x2c7f891: mov    ebx,esi
    0x2c7f893: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f898: test   rax,rax
    0x2c7f89b: je     2c7f8ad
    0x2c7f89d: call   1e9a8a0 <GameCore::Definitions::GetMapDefinitions()@plt>
    0x2c7f8a2: mov    rdi,rax
    0x2c7f8a5: mov    esi,ebx
    0x2c7f8a7: pop    rbx
    0x2c7f8a8: jmp    1f6c4e0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&, GameCore::MapSizeTypes)@plt>
    0x2c7f8ad: mov    eax,0xffffffff
    0x2c7f8b2: pop    rbx
    0x2c7f8b3: ret
    */
    throw "TODO: reconstruct 0x2c7f890";
}
// XP2 pending 0x2c7f8c0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::MapSizeTypes eType) {
    /* XP2 assembly
    0x2c7f8c0: push   rbx
    0x2c7f8c1: mov    ebx,esi
    0x2c7f8c3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f8c8: test   rax,rax
    0x2c7f8cb: je     2c7f8dd
    0x2c7f8cd: call   1e9a8a0 <GameCore::Definitions::GetMapDefinitions()@plt>
    0x2c7f8d2: mov    rdi,rax
    0x2c7f8d5: mov    esi,ebx
    0x2c7f8d7: pop    rbx
    0x2c7f8d8: jmp    1fab3a0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&, GameCore::MapSizeTypes)@plt>
    0x2c7f8dd: xor    eax,eax
    0x2c7f8df: pop    rbx
    0x2c7f8e0: ret
    */
    throw "TODO: reconstruct 0x2c7f8c0";
}
// XP2 pending 0x2c7f8f0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::MapSizeTypes eType) {
    /* XP2 assembly
    0x2c7f8f0: push   rbx
    0x2c7f8f1: mov    ebx,esi
    0x2c7f8f3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f8f8: test   rax,rax
    0x2c7f8fb: je     2c7f90d
    0x2c7f8fd: call   1e9a8a0 <GameCore::Definitions::GetMapDefinitions()@plt>
    0x2c7f902: mov    rdi,rax
    0x2c7f905: mov    esi,ebx
    0x2c7f907: pop    rbx
    0x2c7f908: jmp    1f931e0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> const&, GameCore::MapSizeTypes)@plt>
    0x2c7f90d: xor    eax,eax
    0x2c7f90f: pop    rbx
    0x2c7f910: ret
    */
    throw "TODO: reconstruct 0x2c7f8f0";
}
// XP2 pending 0x2c7f920
uint GameCore::Exports::Definitions::GetTypeCount_MapSizes() {
    /* XP2 assembly
    0x2c7f920: push   rax
    0x2c7f921: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f926: test   rax,rax
    0x2c7f929: je     2c7f939
    0x2c7f92b: call   1e9a8a0 <GameCore::Definitions::GetMapDefinitions()@plt>
    0x2c7f930: mov    rdi,rax
    0x2c7f933: pop    rax
    0x2c7f934: jmp    1ea7260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::GetCount() const@plt>
    0x2c7f939: xor    eax,eax
    0x2c7f93b: pop    rcx
    0x2c7f93c: ret
    */
    throw "TODO: reconstruct 0x2c7f920";
}
// XP2 pending 0x2c7f940
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::RouteTypes eType) {
    /* XP2 assembly
    0x2c7f940: push   rbx
    0x2c7f941: mov    ebx,esi
    0x2c7f943: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f948: test   rax,rax
    0x2c7f94b: je     2c7f95d
    0x2c7f94d: call   1f3ac20 <GameCore::Definitions::GetRouteDefinitions()@plt>
    0x2c7f952: mov    rdi,rax
    0x2c7f955: mov    esi,ebx
    0x2c7f957: pop    rbx
    0x2c7f958: jmp    1f1e900 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&, GameCore::RouteTypes)@plt>
    0x2c7f95d: mov    eax,0xffffffff
    0x2c7f962: pop    rbx
    0x2c7f963: ret
    */
    throw "TODO: reconstruct 0x2c7f940";
}
// XP2 pending 0x2c7f970
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::RouteTypes eType) {
    /* XP2 assembly
    0x2c7f970: push   rbx
    0x2c7f971: mov    ebx,esi
    0x2c7f973: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f978: test   rax,rax
    0x2c7f97b: je     2c7f98d
    0x2c7f97d: call   1f3ac20 <GameCore::Definitions::GetRouteDefinitions()@plt>
    0x2c7f982: mov    rdi,rax
    0x2c7f985: mov    esi,ebx
    0x2c7f987: pop    rbx
    0x2c7f988: jmp    1fa30b0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&, GameCore::RouteTypes)@plt>
    0x2c7f98d: mov    eax,0xffffffff
    0x2c7f992: pop    rbx
    0x2c7f993: ret
    */
    throw "TODO: reconstruct 0x2c7f970";
}
// XP2 pending 0x2c7f9a0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::RouteTypes eType) {
    /* XP2 assembly
    0x2c7f9a0: push   rbx
    0x2c7f9a1: mov    ebx,esi
    0x2c7f9a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f9a8: test   rax,rax
    0x2c7f9ab: je     2c7f9bd
    0x2c7f9ad: call   1f3ac20 <GameCore::Definitions::GetRouteDefinitions()@plt>
    0x2c7f9b2: mov    rdi,rax
    0x2c7f9b5: mov    esi,ebx
    0x2c7f9b7: pop    rbx
    0x2c7f9b8: jmp    1eeeff0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&, GameCore::RouteTypes)@plt>
    0x2c7f9bd: xor    eax,eax
    0x2c7f9bf: pop    rbx
    0x2c7f9c0: ret
    */
    throw "TODO: reconstruct 0x2c7f9a0";
}
// XP2 pending 0x2c7f9d0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::RouteTypes eType) {
    /* XP2 assembly
    0x2c7f9d0: push   rbx
    0x2c7f9d1: mov    ebx,esi
    0x2c7f9d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7f9d8: test   rax,rax
    0x2c7f9db: je     2c7f9ed
    0x2c7f9dd: call   1f3ac20 <GameCore::Definitions::GetRouteDefinitions()@plt>
    0x2c7f9e2: mov    rdi,rax
    0x2c7f9e5: mov    esi,ebx
    0x2c7f9e7: pop    rbx
    0x2c7f9e8: jmp    1f6bf10 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> const&, GameCore::RouteTypes)@plt>
    0x2c7f9ed: xor    eax,eax
    0x2c7f9ef: pop    rbx
    0x2c7f9f0: ret
    */
    throw "TODO: reconstruct 0x2c7f9d0";
}
// XP2 pending 0x2c7fa00
uint GameCore::Exports::Definitions::GetTypeCount_Routes() {
    /* XP2 assembly
    0x2c7fa00: push   rax
    0x2c7fa01: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fa06: test   rax,rax
    0x2c7fa09: je     2c7fa19
    0x2c7fa0b: call   1f3ac20 <GameCore::Definitions::GetRouteDefinitions()@plt>
    0x2c7fa10: mov    rdi,rax
    0x2c7fa13: pop    rax
    0x2c7fa14: jmp    1e20900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::GetCount() const@plt>
    0x2c7fa19: xor    eax,eax
    0x2c7fa1b: pop    rcx
    0x2c7fa1c: ret
    */
    throw "TODO: reconstruct 0x2c7fa00";
}
// XP2 pending 0x2c7fa20
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::Notifications::Types eType) {
    /* XP2 assembly
    0x2c7fa20: push   rbx
    0x2c7fa21: mov    ebx,esi
    0x2c7fa23: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fa28: test   rax,rax
    0x2c7fa2b: je     2c7fa3d
    0x2c7fa2d: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2c7fa32: mov    rdi,rax
    0x2c7fa35: mov    esi,ebx
    0x2c7fa37: pop    rbx
    0x2c7fa38: jmp    1f8f8f0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> const&, GameCore::Notifications::Types)@plt>
    0x2c7fa3d: mov    eax,0xffffffff
    0x2c7fa42: pop    rbx
    0x2c7fa43: ret
    */
    throw "TODO: reconstruct 0x2c7fa20";
}
// XP2 pending 0x2c7fa50
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::Notifications::Types eType) {
    /* XP2 assembly
    0x2c7fa50: push   rbx
    0x2c7fa51: mov    ebx,esi
    0x2c7fa53: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fa58: test   rax,rax
    0x2c7fa5b: je     2c7fa6d
    0x2c7fa5d: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2c7fa62: mov    rdi,rax
    0x2c7fa65: mov    esi,ebx
    0x2c7fa67: pop    rbx
    0x2c7fa68: jmp    1f79dc0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> const&, GameCore::Notifications::Types)@plt>
    0x2c7fa6d: mov    eax,0xffffffff
    0x2c7fa72: pop    rbx
    0x2c7fa73: ret
    */
    throw "TODO: reconstruct 0x2c7fa50";
}
// XP2 pending 0x2c7fa80
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::Notifications::Types eType) {
    /* XP2 assembly
    0x2c7fa80: push   rbx
    0x2c7fa81: mov    ebx,esi
    0x2c7fa83: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fa88: test   rax,rax
    0x2c7fa8b: je     2c7fa9d
    0x2c7fa8d: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2c7fa92: mov    rdi,rax
    0x2c7fa95: mov    esi,ebx
    0x2c7fa97: pop    rbx
    0x2c7fa98: jmp    1ed37a0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> const&, GameCore::Notifications::Types)@plt>
    0x2c7fa9d: xor    eax,eax
    0x2c7fa9f: pop    rbx
    0x2c7faa0: ret
    */
    throw "TODO: reconstruct 0x2c7fa80";
}
// XP2 pending 0x2c7fab0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::Notifications::Types eType) {
    /* XP2 assembly
    0x2c7fab0: push   rbx
    0x2c7fab1: mov    ebx,esi
    0x2c7fab3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fab8: test   rax,rax
    0x2c7fabb: je     2c7facd
    0x2c7fabd: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2c7fac2: mov    rdi,rax
    0x2c7fac5: mov    esi,ebx
    0x2c7fac7: pop    rbx
    0x2c7fac8: jmp    1ed37a0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification> const&, GameCore::Notifications::Types)@plt>
    0x2c7facd: xor    eax,eax
    0x2c7facf: pop    rbx
    0x2c7fad0: ret
    */
    throw "TODO: reconstruct 0x2c7fab0";
}
// XP2 pending 0x2c7fae0
uint GameCore::Exports::Definitions::GetTypeCount_Notifications() {
    /* XP2 assembly
    0x2c7fae0: push   rax
    0x2c7fae1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fae6: test   rax,rax
    0x2c7fae9: je     2c7faf9
    0x2c7faeb: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2c7faf0: mov    rdi,rax
    0x2c7faf3: pop    rax
    0x2c7faf4: jmp    1ef2b70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::GetCount() const@plt>
    0x2c7faf9: xor    eax,eax
    0x2c7fafb: pop    rcx
    0x2c7fafc: ret
    */
    throw "TODO: reconstruct 0x2c7fae0";
}
// XP2 pending 0x2c7fb00
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::UnitPromotionTypes eType) {
    /* XP2 assembly
    0x2c7fb00: push   rbx
    0x2c7fb01: mov    ebx,esi
    0x2c7fb03: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fb08: test   rax,rax
    0x2c7fb0b: je     2c7fb1d
    0x2c7fb0d: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2c7fb12: mov    rdi,rax
    0x2c7fb15: mov    esi,ebx
    0x2c7fb17: pop    rbx
    0x2c7fb18: jmp    1e66af0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&, GameCore::UnitPromotionTypes)@plt>
    0x2c7fb1d: mov    eax,0xffffffff
    0x2c7fb22: pop    rbx
    0x2c7fb23: ret
    */
    throw "TODO: reconstruct 0x2c7fb00";
}
// XP2 pending 0x2c7fb30
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::UnitPromotionTypes eType) {
    /* XP2 assembly
    0x2c7fb30: push   rbx
    0x2c7fb31: mov    ebx,esi
    0x2c7fb33: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fb38: test   rax,rax
    0x2c7fb3b: je     2c7fb4d
    0x2c7fb3d: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2c7fb42: mov    rdi,rax
    0x2c7fb45: mov    esi,ebx
    0x2c7fb47: pop    rbx
    0x2c7fb48: jmp    1e0dd50 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&, GameCore::UnitPromotionTypes)@plt>
    0x2c7fb4d: mov    eax,0xffffffff
    0x2c7fb52: pop    rbx
    0x2c7fb53: ret
    */
    throw "TODO: reconstruct 0x2c7fb30";
}
// XP2 pending 0x2c7fb60
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::UnitPromotionTypes eType) {
    /* XP2 assembly
    0x2c7fb60: push   rbx
    0x2c7fb61: mov    ebx,esi
    0x2c7fb63: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fb68: test   rax,rax
    0x2c7fb6b: je     2c7fb7d
    0x2c7fb6d: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2c7fb72: mov    rdi,rax
    0x2c7fb75: mov    esi,ebx
    0x2c7fb77: pop    rbx
    0x2c7fb78: jmp    1e55730 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&, GameCore::UnitPromotionTypes)@plt>
    0x2c7fb7d: xor    eax,eax
    0x2c7fb7f: pop    rbx
    0x2c7fb80: ret
    */
    throw "TODO: reconstruct 0x2c7fb60";
}
// XP2 pending 0x2c7fb90
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::UnitPromotionTypes eType) {
    /* XP2 assembly
    0x2c7fb90: push   rbx
    0x2c7fb91: mov    ebx,esi
    0x2c7fb93: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fb98: test   rax,rax
    0x2c7fb9b: je     2c7fbad
    0x2c7fb9d: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2c7fba2: mov    rdi,rax
    0x2c7fba5: mov    esi,ebx
    0x2c7fba7: pop    rbx
    0x2c7fba8: jmp    1fb5480 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> const&, GameCore::UnitPromotionTypes)@plt>
    0x2c7fbad: xor    eax,eax
    0x2c7fbaf: pop    rbx
    0x2c7fbb0: ret
    */
    throw "TODO: reconstruct 0x2c7fb90";
}
// XP2 pending 0x2c7fbc0
uint GameCore::Exports::Definitions::GetTypeCount_UnitPromotions() {
    /* XP2 assembly
    0x2c7fbc0: push   rax
    0x2c7fbc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fbc6: test   rax,rax
    0x2c7fbc9: je     2c7fbd9
    0x2c7fbcb: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x2c7fbd0: mov    rdi,rax
    0x2c7fbd3: pop    rax
    0x2c7fbd4: jmp    1f1c680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::GetCount() const@plt>
    0x2c7fbd9: xor    eax,eax
    0x2c7fbdb: pop    rcx
    0x2c7fbdc: ret
    */
    throw "TODO: reconstruct 0x2c7fbc0";
}
// XP2 pending 0x2c7fbe0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::HandicapTypes eType) {
    /* XP2 assembly
    0x2c7fbe0: push   rbx
    0x2c7fbe1: mov    ebx,esi
    0x2c7fbe3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fbe8: test   rax,rax
    0x2c7fbeb: je     2c7fbfd
    0x2c7fbed: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2c7fbf2: mov    rdi,rax
    0x2c7fbf5: mov    esi,ebx
    0x2c7fbf7: pop    rbx
    0x2c7fbf8: jmp    1e152d0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&, GameCore::HandicapTypes)@plt>
    0x2c7fbfd: mov    eax,0xffffffff
    0x2c7fc02: pop    rbx
    0x2c7fc03: ret
    */
    throw "TODO: reconstruct 0x2c7fbe0";
}
// XP2 pending 0x2c7fc10
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::HandicapTypes eType) {
    /* XP2 assembly
    0x2c7fc10: push   rbx
    0x2c7fc11: mov    ebx,esi
    0x2c7fc13: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fc18: test   rax,rax
    0x2c7fc1b: je     2c7fc2d
    0x2c7fc1d: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2c7fc22: mov    rdi,rax
    0x2c7fc25: mov    esi,ebx
    0x2c7fc27: pop    rbx
    0x2c7fc28: jmp    1ec1340 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&, GameCore::HandicapTypes)@plt>
    0x2c7fc2d: mov    eax,0xffffffff
    0x2c7fc32: pop    rbx
    0x2c7fc33: ret
    */
    throw "TODO: reconstruct 0x2c7fc10";
}
// XP2 pending 0x2c7fc40
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::HandicapTypes eType) {
    /* XP2 assembly
    0x2c7fc40: push   rbx
    0x2c7fc41: mov    ebx,esi
    0x2c7fc43: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fc48: test   rax,rax
    0x2c7fc4b: je     2c7fc5d
    0x2c7fc4d: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2c7fc52: mov    rdi,rax
    0x2c7fc55: mov    esi,ebx
    0x2c7fc57: pop    rbx
    0x2c7fc58: jmp    1e4d140 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&, GameCore::HandicapTypes)@plt>
    0x2c7fc5d: xor    eax,eax
    0x2c7fc5f: pop    rbx
    0x2c7fc60: ret
    */
    throw "TODO: reconstruct 0x2c7fc40";
}
// XP2 pending 0x2c7fc70
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::HandicapTypes eType) {
    /* XP2 assembly
    0x2c7fc70: push   rbx
    0x2c7fc71: mov    ebx,esi
    0x2c7fc73: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fc78: test   rax,rax
    0x2c7fc7b: je     2c7fc8d
    0x2c7fc7d: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2c7fc82: mov    rdi,rax
    0x2c7fc85: mov    esi,ebx
    0x2c7fc87: pop    rbx
    0x2c7fc88: jmp    1e9ec80 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&, GameCore::HandicapTypes)@plt>
    0x2c7fc8d: xor    eax,eax
    0x2c7fc8f: pop    rbx
    0x2c7fc90: ret
    */
    throw "TODO: reconstruct 0x2c7fc70";
}
// XP2 pending 0x2c7fca0
uint GameCore::Exports::Definitions::GetTypeCount_Handicaps() {
    /* XP2 assembly
    0x2c7fca0: push   rax
    0x2c7fca1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fca6: test   rax,rax
    0x2c7fca9: je     2c7fcb9
    0x2c7fcab: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x2c7fcb0: mov    rdi,rax
    0x2c7fcb3: pop    rax
    0x2c7fcb4: jmp    1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2c7fcb9: xor    eax,eax
    0x2c7fcbb: pop    rcx
    0x2c7fcbc: ret
    */
    throw "TODO: reconstruct 0x2c7fca0";
}
// XP2 pending 0x2c7fcc0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::VictoryTypes eType) {
    /* XP2 assembly
    0x2c7fcc0: push   rbx
    0x2c7fcc1: mov    ebx,esi
    0x2c7fcc3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fcc8: test   rax,rax
    0x2c7fccb: je     2c7fcdd
    0x2c7fccd: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x2c7fcd2: mov    rdi,rax
    0x2c7fcd5: mov    esi,ebx
    0x2c7fcd7: pop    rbx
    0x2c7fcd8: jmp    1dff480 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&, GameCore::VictoryTypes)@plt>
    0x2c7fcdd: mov    eax,0xffffffff
    0x2c7fce2: pop    rbx
    0x2c7fce3: ret
    */
    throw "TODO: reconstruct 0x2c7fcc0";
}
// XP2 pending 0x2c7fcf0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::VictoryTypes eType) {
    /* XP2 assembly
    0x2c7fcf0: push   rbx
    0x2c7fcf1: mov    ebx,esi
    0x2c7fcf3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fcf8: test   rax,rax
    0x2c7fcfb: je     2c7fd0d
    0x2c7fcfd: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x2c7fd02: mov    rdi,rax
    0x2c7fd05: mov    esi,ebx
    0x2c7fd07: pop    rbx
    0x2c7fd08: jmp    1f39cc0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&, GameCore::VictoryTypes)@plt>
    0x2c7fd0d: mov    eax,0xffffffff
    0x2c7fd12: pop    rbx
    0x2c7fd13: ret
    */
    throw "TODO: reconstruct 0x2c7fcf0";
}
// XP2 pending 0x2c7fd20
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::VictoryTypes eType) {
    /* XP2 assembly
    0x2c7fd20: push   rbx
    0x2c7fd21: mov    ebx,esi
    0x2c7fd23: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fd28: test   rax,rax
    0x2c7fd2b: je     2c7fd3d
    0x2c7fd2d: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x2c7fd32: mov    rdi,rax
    0x2c7fd35: mov    esi,ebx
    0x2c7fd37: pop    rbx
    0x2c7fd38: jmp    1eaf9f0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&, GameCore::VictoryTypes)@plt>
    0x2c7fd3d: xor    eax,eax
    0x2c7fd3f: pop    rbx
    0x2c7fd40: ret
    */
    throw "TODO: reconstruct 0x2c7fd20";
}
// XP2 pending 0x2c7fd50
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::VictoryTypes eType) {
    /* XP2 assembly
    0x2c7fd50: push   rbx
    0x2c7fd51: mov    ebx,esi
    0x2c7fd53: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fd58: test   rax,rax
    0x2c7fd5b: je     2c7fd6d
    0x2c7fd5d: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x2c7fd62: mov    rdi,rax
    0x2c7fd65: mov    esi,ebx
    0x2c7fd67: pop    rbx
    0x2c7fd68: jmp    1f740d0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> const&, GameCore::VictoryTypes)@plt>
    0x2c7fd6d: xor    eax,eax
    0x2c7fd6f: pop    rbx
    0x2c7fd70: ret
    */
    throw "TODO: reconstruct 0x2c7fd50";
}
// XP2 pending 0x2c7fd80
uint GameCore::Exports::Definitions::GetTypeCount_Victories() {
    /* XP2 assembly
    0x2c7fd80: push   rax
    0x2c7fd81: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fd86: test   rax,rax
    0x2c7fd89: je     2c7fd99
    0x2c7fd8b: call   1e818c0 <GameCore::Definitions::GetVictoryDefinitions()@plt>
    0x2c7fd90: mov    rdi,rax
    0x2c7fd93: pop    rax
    0x2c7fd94: jmp    1f5ce90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const@plt>
    0x2c7fd99: xor    eax,eax
    0x2c7fd9b: pop    rcx
    0x2c7fd9c: ret
    */
    throw "TODO: reconstruct 0x2c7fd80";
}
// XP2 pending 0x2c7fda0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::AgendaTypes eType) {
    /* XP2 assembly
    0x2c7fda0: push   rbx
    0x2c7fda1: mov    ebx,esi
    0x2c7fda3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fda8: test   rax,rax
    0x2c7fdab: je     2c7fdbd
    0x2c7fdad: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2c7fdb2: mov    rdi,rax
    0x2c7fdb5: mov    esi,ebx
    0x2c7fdb7: pop    rbx
    0x2c7fdb8: jmp    1f3b460 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, GameCore::AgendaTypes)@plt>
    0x2c7fdbd: mov    eax,0xffffffff
    0x2c7fdc2: pop    rbx
    0x2c7fdc3: ret
    */
    throw "TODO: reconstruct 0x2c7fda0";
}
// XP2 pending 0x2c7fdd0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::AgendaTypes eType) {
    /* XP2 assembly
    0x2c7fdd0: push   rbx
    0x2c7fdd1: mov    ebx,esi
    0x2c7fdd3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fdd8: test   rax,rax
    0x2c7fddb: je     2c7fded
    0x2c7fddd: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2c7fde2: mov    rdi,rax
    0x2c7fde5: mov    esi,ebx
    0x2c7fde7: pop    rbx
    0x2c7fde8: jmp    1efb270 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, GameCore::AgendaTypes)@plt>
    0x2c7fded: mov    eax,0xffffffff
    0x2c7fdf2: pop    rbx
    0x2c7fdf3: ret
    */
    throw "TODO: reconstruct 0x2c7fdd0";
}
// XP2 pending 0x2c7fe00
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::AgendaTypes eType) {
    /* XP2 assembly
    0x2c7fe00: push   rbx
    0x2c7fe01: mov    ebx,esi
    0x2c7fe03: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fe08: test   rax,rax
    0x2c7fe0b: je     2c7fe1d
    0x2c7fe0d: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2c7fe12: mov    rdi,rax
    0x2c7fe15: mov    esi,ebx
    0x2c7fe17: pop    rbx
    0x2c7fe18: jmp    1e5cf50 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, GameCore::AgendaTypes)@plt>
    0x2c7fe1d: xor    eax,eax
    0x2c7fe1f: pop    rbx
    0x2c7fe20: ret
    */
    throw "TODO: reconstruct 0x2c7fe00";
}
// XP2 pending 0x2c7fe30
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::AgendaTypes eType) {
    /* XP2 assembly
    0x2c7fe30: push   rbx
    0x2c7fe31: mov    ebx,esi
    0x2c7fe33: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fe38: test   rax,rax
    0x2c7fe3b: je     2c7fe4d
    0x2c7fe3d: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2c7fe42: mov    rdi,rax
    0x2c7fe45: mov    esi,ebx
    0x2c7fe47: pop    rbx
    0x2c7fe48: jmp    1e34f10 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> const&, GameCore::AgendaTypes)@plt>
    0x2c7fe4d: xor    eax,eax
    0x2c7fe4f: pop    rbx
    0x2c7fe50: ret
    */
    throw "TODO: reconstruct 0x2c7fe30";
}
// XP2 pending 0x2c7fe60
uint GameCore::Exports::Definitions::GetTypeCount_Agendas() {
    /* XP2 assembly
    0x2c7fe60: push   rax
    0x2c7fe61: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fe66: test   rax,rax
    0x2c7fe69: je     2c7fe79
    0x2c7fe6b: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2c7fe70: mov    rdi,rax
    0x2c7fe73: pop    rax
    0x2c7fe74: jmp    1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2c7fe79: xor    eax,eax
    0x2c7fe7b: pop    rcx
    0x2c7fe7c: ret
    */
    throw "TODO: reconstruct 0x2c7fe60";
}
// XP2 pending 0x2c7fe80
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2c7fe80: push   rbx
    0x2c7fe81: mov    ebx,esi
    0x2c7fe83: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fe88: test   rax,rax
    0x2c7fe8b: je     2c7fe9d
    0x2c7fe8d: call   1fa1510 <GameCore::Definitions::GetDealItemDefinitions()@plt>
    0x2c7fe92: mov    rdi,rax
    0x2c7fe95: mov    esi,ebx
    0x2c7fe97: pop    rbx
    0x2c7fe98: jmp    1f03680 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> const&, GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2c7fe9d: mov    eax,0xffffffff
    0x2c7fea2: pop    rbx
    0x2c7fea3: ret
    */
    throw "TODO: reconstruct 0x2c7fe80";
}
// XP2 pending 0x2c7feb0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2c7feb0: push   rbx
    0x2c7feb1: mov    ebx,esi
    0x2c7feb3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7feb8: test   rax,rax
    0x2c7febb: je     2c7fecd
    0x2c7febd: call   1fa1510 <GameCore::Definitions::GetDealItemDefinitions()@plt>
    0x2c7fec2: mov    rdi,rax
    0x2c7fec5: mov    esi,ebx
    0x2c7fec7: pop    rbx
    0x2c7fec8: jmp    1dff170 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> const&, GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2c7fecd: mov    eax,0xffffffff
    0x2c7fed2: pop    rbx
    0x2c7fed3: ret
    */
    throw "TODO: reconstruct 0x2c7feb0";
}
// XP2 pending 0x2c7fee0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2c7fee0: push   rbx
    0x2c7fee1: mov    ebx,esi
    0x2c7fee3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fee8: test   rax,rax
    0x2c7feeb: je     2c7fefd
    0x2c7feed: call   1fa1510 <GameCore::Definitions::GetDealItemDefinitions()@plt>
    0x2c7fef2: mov    rdi,rax
    0x2c7fef5: mov    esi,ebx
    0x2c7fef7: pop    rbx
    0x2c7fef8: jmp    1f5a400 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> const&, GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2c7fefd: xor    eax,eax
    0x2c7feff: pop    rbx
    0x2c7ff00: ret
    */
    throw "TODO: reconstruct 0x2c7fee0";
}
// XP2 pending 0x2c7ff10
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2c7ff10: push   rbx
    0x2c7ff11: mov    ebx,esi
    0x2c7ff13: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ff18: test   rax,rax
    0x2c7ff1b: je     2c7ff2d
    0x2c7ff1d: call   1fa1510 <GameCore::Definitions::GetDealItemDefinitions()@plt>
    0x2c7ff22: mov    rdi,rax
    0x2c7ff25: mov    esi,ebx
    0x2c7ff27: pop    rbx
    0x2c7ff28: jmp    1f170b0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem> const&, GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2c7ff2d: xor    eax,eax
    0x2c7ff2f: pop    rbx
    0x2c7ff30: ret
    */
    throw "TODO: reconstruct 0x2c7ff10";
}
// XP2 pending 0x2c7ff40
uint GameCore::Exports::Definitions::GetTypeCount_DealItems() {
    /* XP2 assembly
    0x2c7ff40: push   rax
    0x2c7ff41: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ff46: test   rax,rax
    0x2c7ff49: je     2c7ff59
    0x2c7ff4b: call   1fa1510 <GameCore::Definitions::GetDealItemDefinitions()@plt>
    0x2c7ff50: mov    rdi,rax
    0x2c7ff53: pop    rax
    0x2c7ff54: jmp    1edbdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const@plt>
    0x2c7ff59: xor    eax,eax
    0x2c7ff5b: pop    rcx
    0x2c7ff5c: ret
    */
    throw "TODO: reconstruct 0x2c7ff40";
}
// XP2 pending 0x2c7ff60
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x2c7ff60: push   rbx
    0x2c7ff61: mov    ebx,esi
    0x2c7ff63: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ff68: test   rax,rax
    0x2c7ff6b: je     2c7ff7d
    0x2c7ff6d: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2c7ff72: mov    rdi,rax
    0x2c7ff75: mov    esi,ebx
    0x2c7ff77: pop    rbx
    0x2c7ff78: jmp    1e9ce20 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> const&, GameCore::GossipTypes)@plt>
    0x2c7ff7d: mov    eax,0xffffffff
    0x2c7ff82: pop    rbx
    0x2c7ff83: ret
    */
    throw "TODO: reconstruct 0x2c7ff60";
}
// XP2 pending 0x2c7ff90
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x2c7ff90: push   rbx
    0x2c7ff91: mov    ebx,esi
    0x2c7ff93: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ff98: test   rax,rax
    0x2c7ff9b: je     2c7ffad
    0x2c7ff9d: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2c7ffa2: mov    rdi,rax
    0x2c7ffa5: mov    esi,ebx
    0x2c7ffa7: pop    rbx
    0x2c7ffa8: jmp    1f6cc80 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> const&, GameCore::GossipTypes)@plt>
    0x2c7ffad: mov    eax,0xffffffff
    0x2c7ffb2: pop    rbx
    0x2c7ffb3: ret
    */
    throw "TODO: reconstruct 0x2c7ff90";
}
// XP2 pending 0x2c7ffc0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x2c7ffc0: push   rbx
    0x2c7ffc1: mov    ebx,esi
    0x2c7ffc3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7ffc8: test   rax,rax
    0x2c7ffcb: je     2c7ffdd
    0x2c7ffcd: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2c7ffd2: mov    rdi,rax
    0x2c7ffd5: mov    esi,ebx
    0x2c7ffd7: pop    rbx
    0x2c7ffd8: jmp    1e9a5d0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> const&, GameCore::GossipTypes)@plt>
    0x2c7ffdd: xor    eax,eax
    0x2c7ffdf: pop    rbx
    0x2c7ffe0: ret
    */
    throw "TODO: reconstruct 0x2c7ffc0";
}
// XP2 pending 0x2c7fff0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::GossipTypes eType) {
    /* XP2 assembly
    0x2c7fff0: push   rbx
    0x2c7fff1: mov    ebx,esi
    0x2c7fff3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c7fff8: test   rax,rax
    0x2c7fffb: je     2c8000d
    0x2c7fffd: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2c80002: mov    rdi,rax
    0x2c80005: mov    esi,ebx
    0x2c80007: pop    rbx
    0x2c80008: jmp    1dff930 <char const* GameCore::Exports::GetTypeDisplayDescriptionT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip> const&, GameCore::GossipTypes)@plt>
    0x2c8000d: xor    eax,eax
    0x2c8000f: pop    rbx
    0x2c80010: ret
    */
    throw "TODO: reconstruct 0x2c7fff0";
}
// XP2 pending 0x2c80020
uint GameCore::Exports::Definitions::GetTypeCount_Gossips() {
    /* XP2 assembly
    0x2c80020: push   rax
    0x2c80021: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80026: test   rax,rax
    0x2c80029: je     2c80039
    0x2c8002b: call   1e5e4d0 <GameCore::Definitions::GetGossipDefinitions()@plt>
    0x2c80030: mov    rdi,rax
    0x2c80033: pop    rax
    0x2c80034: jmp    1dff300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const@plt>
    0x2c80039: xor    eax,eax
    0x2c8003b: pop    rcx
    0x2c8003c: ret
    */
    throw "TODO: reconstruct 0x2c80020";
}
// XP2 pending 0x2c80040
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::MomentTypes eType) {
    /* XP2 assembly
    0x2c80040: push   rbx
    0x2c80041: mov    ebx,esi
    0x2c80043: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80048: test   rax,rax
    0x2c8004b: je     2c8005d
    0x2c8004d: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c80052: mov    rdi,rax
    0x2c80055: mov    esi,ebx
    0x2c80057: pop    rbx
    0x2c80058: jmp    1f0fa80 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> const&, GameCore::MomentTypes)@plt>
    0x2c8005d: mov    eax,0xffffffff
    0x2c80062: pop    rbx
    0x2c80063: ret
    */
    throw "TODO: reconstruct 0x2c80040";
}
// XP2 pending 0x2c80070
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::MomentTypes eType) {
    /* XP2 assembly
    0x2c80070: push   rbx
    0x2c80071: mov    ebx,esi
    0x2c80073: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80078: test   rax,rax
    0x2c8007b: je     2c8008d
    0x2c8007d: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c80082: mov    rdi,rax
    0x2c80085: mov    esi,ebx
    0x2c80087: pop    rbx
    0x2c80088: jmp    1ee95e0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> const&, GameCore::MomentTypes)@plt>
    0x2c8008d: mov    eax,0xffffffff
    0x2c80092: pop    rbx
    0x2c80093: ret
    */
    throw "TODO: reconstruct 0x2c80070";
}
// XP2 pending 0x2c800a0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::MomentTypes eType) {
    /* XP2 assembly
    0x2c800a0: push   rbx
    0x2c800a1: mov    ebx,esi
    0x2c800a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c800a8: test   rax,rax
    0x2c800ab: je     2c800bd
    0x2c800ad: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c800b2: mov    rdi,rax
    0x2c800b5: mov    esi,ebx
    0x2c800b7: pop    rbx
    0x2c800b8: jmp    1e6e770 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> const&, GameCore::MomentTypes)@plt>
    0x2c800bd: xor    eax,eax
    0x2c800bf: pop    rbx
    0x2c800c0: ret
    */
    throw "TODO: reconstruct 0x2c800a0";
}
// XP2 pending 0x2c800d0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::MomentTypes eType) {
    /* XP2 assembly
    0x2c800d0: push   rbx
    0x2c800d1: mov    ebx,esi
    0x2c800d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c800d8: test   rax,rax
    0x2c800db: je     2c800ed
    0x2c800dd: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c800e2: mov    rdi,rax
    0x2c800e5: mov    esi,ebx
    0x2c800e7: pop    rbx
    0x2c800e8: jmp    1f60b40 <char const* GameCore::Exports::GetTypeDisplayDescriptionT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment> const&, GameCore::MomentTypes)@plt>
    0x2c800ed: xor    eax,eax
    0x2c800ef: pop    rbx
    0x2c800f0: ret
    */
    throw "TODO: reconstruct 0x2c800d0";
}
// XP2 pending 0x2c80100
uint GameCore::Exports::Definitions::GetTypeCount_Moments() {
    /* XP2 assembly
    0x2c80100: push   rax
    0x2c80101: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80106: test   rax,rax
    0x2c80109: je     2c80119
    0x2c8010b: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2c80110: mov    rdi,rax
    0x2c80113: pop    rax
    0x2c80114: jmp    1e64620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const@plt>
    0x2c80119: xor    eax,eax
    0x2c8011b: pop    rcx
    0x2c8011c: ret
    */
    throw "TODO: reconstruct 0x2c80100";
}
// XP2 pending 0x2c80120
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::WMDTypes eType) {
    /* XP2 assembly
    0x2c80120: push   rbx
    0x2c80121: mov    ebx,esi
    0x2c80123: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80128: test   rax,rax
    0x2c8012b: je     2c8013d
    0x2c8012d: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2c80132: mov    rdi,rax
    0x2c80135: mov    esi,ebx
    0x2c80137: pop    rbx
    0x2c80138: jmp    1f69800 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>, GameCore::WMDTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, GameCore::WMDTypes)@plt>
    0x2c8013d: mov    eax,0xffffffff
    0x2c80142: pop    rbx
    0x2c80143: ret
    */
    throw "TODO: reconstruct 0x2c80120";
}
// XP2 pending 0x2c80150
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::WMDTypes eType) {
    /* XP2 assembly
    0x2c80150: push   rbx
    0x2c80151: mov    ebx,esi
    0x2c80153: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80158: test   rax,rax
    0x2c8015b: je     2c8016d
    0x2c8015d: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2c80162: mov    rdi,rax
    0x2c80165: mov    esi,ebx
    0x2c80167: pop    rbx
    0x2c80168: jmp    1e2a080 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>, GameCore::WMDTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, GameCore::WMDTypes)@plt>
    0x2c8016d: mov    eax,0xffffffff
    0x2c80172: pop    rbx
    0x2c80173: ret
    */
    throw "TODO: reconstruct 0x2c80150";
}
// XP2 pending 0x2c80180
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::WMDTypes eType) {
    /* XP2 assembly
    0x2c80180: push   rbx
    0x2c80181: mov    ebx,esi
    0x2c80183: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80188: test   rax,rax
    0x2c8018b: je     2c8019d
    0x2c8018d: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2c80192: mov    rdi,rax
    0x2c80195: mov    esi,ebx
    0x2c80197: pop    rbx
    0x2c80198: jmp    1f9a560 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>, GameCore::WMDTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, GameCore::WMDTypes)@plt>
    0x2c8019d: xor    eax,eax
    0x2c8019f: pop    rbx
    0x2c801a0: ret
    */
    throw "TODO: reconstruct 0x2c80180";
}
// XP2 pending 0x2c801b0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::WMDTypes eType) {
    /* XP2 assembly
    0x2c801b0: push   rbx
    0x2c801b1: mov    ebx,esi
    0x2c801b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c801b8: test   rax,rax
    0x2c801bb: je     2c801cd
    0x2c801bd: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2c801c2: mov    rdi,rax
    0x2c801c5: mov    esi,ebx
    0x2c801c7: pop    rbx
    0x2c801c8: jmp    1ec1320 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>, GameCore::WMDTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, GameCore::WMDTypes)@plt>
    0x2c801cd: xor    eax,eax
    0x2c801cf: pop    rbx
    0x2c801d0: ret
    */
    throw "TODO: reconstruct 0x2c801b0";
}
// XP2 pending 0x2c801e0
uint GameCore::Exports::Definitions::GetTypeCount_WMDs() {
    /* XP2 assembly
    0x2c801e0: push   rax
    0x2c801e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c801e6: test   rax,rax
    0x2c801e9: je     2c801f9
    0x2c801eb: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2c801f0: mov    rdi,rax
    0x2c801f3: pop    rax
    0x2c801f4: jmp    1e4cc00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::GetCount() const@plt>
    0x2c801f9: xor    eax,eax
    0x2c801fb: pop    rcx
    0x2c801fc: ret
    */
    throw "TODO: reconstruct 0x2c801e0";
}
// XP2 pending 0x2c80200
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::ContinentTypes eType) {
    /* XP2 assembly
    0x2c80200: push   rbx
    0x2c80201: mov    ebx,esi
    0x2c80203: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80208: test   rax,rax
    0x2c8020b: je     2c8021d
    0x2c8020d: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2c80212: mov    rdi,rax
    0x2c80215: mov    esi,ebx
    0x2c80217: pop    rbx
    0x2c80218: jmp    1fa0d70 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> const&, GameCore::ContinentTypes)@plt>
    0x2c8021d: mov    eax,0xffffffff
    0x2c80222: pop    rbx
    0x2c80223: ret
    */
    throw "TODO: reconstruct 0x2c80200";
}
// XP2 pending 0x2c80230
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::ContinentTypes eType) {
    /* XP2 assembly
    0x2c80230: push   rbx
    0x2c80231: mov    ebx,esi
    0x2c80233: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80238: test   rax,rax
    0x2c8023b: je     2c8024d
    0x2c8023d: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2c80242: mov    rdi,rax
    0x2c80245: mov    esi,ebx
    0x2c80247: pop    rbx
    0x2c80248: jmp    1f4c9b0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> const&, GameCore::ContinentTypes)@plt>
    0x2c8024d: mov    eax,0xffffffff
    0x2c80252: pop    rbx
    0x2c80253: ret
    */
    throw "TODO: reconstruct 0x2c80230";
}
// XP2 pending 0x2c80260
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::ContinentTypes eType) {
    /* XP2 assembly
    0x2c80260: push   rbx
    0x2c80261: mov    ebx,esi
    0x2c80263: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80268: test   rax,rax
    0x2c8026b: je     2c8027d
    0x2c8026d: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2c80272: mov    rdi,rax
    0x2c80275: mov    esi,ebx
    0x2c80277: pop    rbx
    0x2c80278: jmp    1ef4e60 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> const&, GameCore::ContinentTypes)@plt>
    0x2c8027d: xor    eax,eax
    0x2c8027f: pop    rbx
    0x2c80280: ret
    */
    throw "TODO: reconstruct 0x2c80260";
}
// XP2 pending 0x2c80290
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::ContinentTypes eType) {
    /* XP2 assembly
    0x2c80290: push   rbx
    0x2c80291: mov    ebx,esi
    0x2c80293: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80298: test   rax,rax
    0x2c8029b: je     2c802ad
    0x2c8029d: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2c802a2: mov    rdi,rax
    0x2c802a5: mov    esi,ebx
    0x2c802a7: pop    rbx
    0x2c802a8: jmp    1dff3e0 <char const* GameCore::Exports::GetTypeDisplayDescriptionT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent> const&, GameCore::ContinentTypes)@plt>
    0x2c802ad: xor    eax,eax
    0x2c802af: pop    rbx
    0x2c802b0: ret
    */
    throw "TODO: reconstruct 0x2c80290";
}
// XP2 pending 0x2c802c0
uint GameCore::Exports::Definitions::GetTypeCount_Continents() {
    /* XP2 assembly
    0x2c802c0: push   rax
    0x2c802c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c802c6: test   rax,rax
    0x2c802c9: je     2c802d9
    0x2c802cb: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2c802d0: mov    rdi,rax
    0x2c802d3: pop    rax
    0x2c802d4: jmp    1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x2c802d9: xor    eax,eax
    0x2c802db: pop    rcx
    0x2c802dc: ret
    */
    throw "TODO: reconstruct 0x2c802c0";
}
// XP2 pending 0x2c802e0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::GovernmentTypes eType) {
    /* XP2 assembly
    0x2c802e0: push   rbx
    0x2c802e1: mov    ebx,esi
    0x2c802e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c802e8: test   rax,rax
    0x2c802eb: je     2c802fd
    0x2c802ed: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c802f2: mov    rdi,rax
    0x2c802f5: mov    esi,ebx
    0x2c802f7: pop    rbx
    0x2c802f8: jmp    1e4bfe0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&, GameCore::GovernmentTypes)@plt>
    0x2c802fd: mov    eax,0xffffffff
    0x2c80302: pop    rbx
    0x2c80303: ret
    */
    throw "TODO: reconstruct 0x2c802e0";
}
// XP2 pending 0x2c80310
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::GovernmentTypes eType) {
    /* XP2 assembly
    0x2c80310: push   rbx
    0x2c80311: mov    ebx,esi
    0x2c80313: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80318: test   rax,rax
    0x2c8031b: je     2c8032d
    0x2c8031d: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c80322: mov    rdi,rax
    0x2c80325: mov    esi,ebx
    0x2c80327: pop    rbx
    0x2c80328: jmp    1e00c70 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&, GameCore::GovernmentTypes)@plt>
    0x2c8032d: mov    eax,0xffffffff
    0x2c80332: pop    rbx
    0x2c80333: ret
    */
    throw "TODO: reconstruct 0x2c80310";
}
// XP2 pending 0x2c80340
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::GovernmentTypes eType) {
    /* XP2 assembly
    0x2c80340: push   rbx
    0x2c80341: mov    ebx,esi
    0x2c80343: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80348: test   rax,rax
    0x2c8034b: je     2c8035d
    0x2c8034d: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c80352: mov    rdi,rax
    0x2c80355: mov    esi,ebx
    0x2c80357: pop    rbx
    0x2c80358: jmp    1f98f90 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&, GameCore::GovernmentTypes)@plt>
    0x2c8035d: xor    eax,eax
    0x2c8035f: pop    rbx
    0x2c80360: ret
    */
    throw "TODO: reconstruct 0x2c80340";
}
// XP2 pending 0x2c80370
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::GovernmentTypes eType) {
    /* XP2 assembly
    0x2c80370: push   rbx
    0x2c80371: mov    ebx,esi
    0x2c80373: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80378: test   rax,rax
    0x2c8037b: je     2c8038d
    0x2c8037d: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c80382: mov    rdi,rax
    0x2c80385: mov    esi,ebx
    0x2c80387: pop    rbx
    0x2c80388: jmp    1e415c0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&, GameCore::GovernmentTypes)@plt>
    0x2c8038d: xor    eax,eax
    0x2c8038f: pop    rbx
    0x2c80390: ret
    */
    throw "TODO: reconstruct 0x2c80370";
}
// XP2 pending 0x2c803a0
uint GameCore::Exports::Definitions::GetTypeCount_Governments() {
    /* XP2 assembly
    0x2c803a0: push   rax
    0x2c803a1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c803a6: test   rax,rax
    0x2c803a9: je     2c803b9
    0x2c803ab: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c803b0: mov    rdi,rax
    0x2c803b3: pop    rax
    0x2c803b4: jmp    1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2c803b9: xor    eax,eax
    0x2c803bb: pop    rcx
    0x2c803bc: ret
    */
    throw "TODO: reconstruct 0x2c803a0";
}
// XP2 pending 0x2c803c0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::CivicTypes eType) {
    /* XP2 assembly
    0x2c803c0: push   rbx
    0x2c803c1: mov    ebx,esi
    0x2c803c3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c803c8: test   rax,rax
    0x2c803cb: je     2c803dd
    0x2c803cd: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c803d2: mov    rdi,rax
    0x2c803d5: mov    esi,ebx
    0x2c803d7: pop    rbx
    0x2c803d8: jmp    1e81260 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, GameCore::CivicTypes)@plt>
    0x2c803dd: mov    eax,0xffffffff
    0x2c803e2: pop    rbx
    0x2c803e3: ret
    */
    throw "TODO: reconstruct 0x2c803c0";
}
// XP2 pending 0x2c803f0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::CivicTypes eType) {
    /* XP2 assembly
    0x2c803f0: push   rbx
    0x2c803f1: mov    ebx,esi
    0x2c803f3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c803f8: test   rax,rax
    0x2c803fb: je     2c8040d
    0x2c803fd: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c80402: mov    rdi,rax
    0x2c80405: mov    esi,ebx
    0x2c80407: pop    rbx
    0x2c80408: jmp    1f9e530 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, GameCore::CivicTypes)@plt>
    0x2c8040d: mov    eax,0xffffffff
    0x2c80412: pop    rbx
    0x2c80413: ret
    */
    throw "TODO: reconstruct 0x2c803f0";
}
// XP2 pending 0x2c80420
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::CivicTypes eType) {
    /* XP2 assembly
    0x2c80420: push   rbx
    0x2c80421: mov    ebx,esi
    0x2c80423: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80428: test   rax,rax
    0x2c8042b: je     2c8043d
    0x2c8042d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c80432: mov    rdi,rax
    0x2c80435: mov    esi,ebx
    0x2c80437: pop    rbx
    0x2c80438: jmp    1e3bd20 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, GameCore::CivicTypes)@plt>
    0x2c8043d: xor    eax,eax
    0x2c8043f: pop    rbx
    0x2c80440: ret
    */
    throw "TODO: reconstruct 0x2c80420";
}
// XP2 pending 0x2c80450
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::CivicTypes eType) {
    /* XP2 assembly
    0x2c80450: push   rbx
    0x2c80451: mov    ebx,esi
    0x2c80453: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80458: test   rax,rax
    0x2c8045b: je     2c8046d
    0x2c8045d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c80462: mov    rdi,rax
    0x2c80465: mov    esi,ebx
    0x2c80467: pop    rbx
    0x2c80468: jmp    1f591e0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, GameCore::CivicTypes)@plt>
    0x2c8046d: xor    eax,eax
    0x2c8046f: pop    rbx
    0x2c80470: ret
    */
    throw "TODO: reconstruct 0x2c80450";
}
// XP2 pending 0x2c80480
uint GameCore::Exports::Definitions::GetTypeCount_Civics() {
    /* XP2 assembly
    0x2c80480: push   rax
    0x2c80481: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80486: test   rax,rax
    0x2c80489: je     2c80499
    0x2c8048b: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c80490: mov    rdi,rax
    0x2c80493: pop    rax
    0x2c80494: jmp    1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2c80499: xor    eax,eax
    0x2c8049b: pop    rcx
    0x2c8049c: ret
    */
    throw "TODO: reconstruct 0x2c80480";
}
// XP2 pending 0x2c804a0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::TechTypes eType) {
    /* XP2 assembly
    0x2c804a0: push   rbx
    0x2c804a1: mov    ebx,esi
    0x2c804a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c804a8: test   rax,rax
    0x2c804ab: je     2c804bd
    0x2c804ad: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c804b2: mov    rdi,rax
    0x2c804b5: mov    esi,ebx
    0x2c804b7: pop    rbx
    0x2c804b8: jmp    1f54bd0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, GameCore::TechTypes)@plt>
    0x2c804bd: mov    eax,0xffffffff
    0x2c804c2: pop    rbx
    0x2c804c3: ret
    */
    throw "TODO: reconstruct 0x2c804a0";
}
// XP2 pending 0x2c804d0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::TechTypes eType) {
    /* XP2 assembly
    0x2c804d0: push   rbx
    0x2c804d1: mov    ebx,esi
    0x2c804d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c804d8: test   rax,rax
    0x2c804db: je     2c804ed
    0x2c804dd: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c804e2: mov    rdi,rax
    0x2c804e5: mov    esi,ebx
    0x2c804e7: pop    rbx
    0x2c804e8: jmp    1fb1770 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, GameCore::TechTypes)@plt>
    0x2c804ed: mov    eax,0xffffffff
    0x2c804f2: pop    rbx
    0x2c804f3: ret
    */
    throw "TODO: reconstruct 0x2c804d0";
}
// XP2 pending 0x2c80500
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::TechTypes eType) {
    /* XP2 assembly
    0x2c80500: push   rbx
    0x2c80501: mov    ebx,esi
    0x2c80503: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80508: test   rax,rax
    0x2c8050b: je     2c8051d
    0x2c8050d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c80512: mov    rdi,rax
    0x2c80515: mov    esi,ebx
    0x2c80517: pop    rbx
    0x2c80518: jmp    1f22950 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, GameCore::TechTypes)@plt>
    0x2c8051d: xor    eax,eax
    0x2c8051f: pop    rbx
    0x2c80520: ret
    */
    throw "TODO: reconstruct 0x2c80500";
}
// XP2 pending 0x2c80530
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::TechTypes eType) {
    /* XP2 assembly
    0x2c80530: push   rbx
    0x2c80531: mov    ebx,esi
    0x2c80533: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80538: test   rax,rax
    0x2c8053b: je     2c8054d
    0x2c8053d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c80542: mov    rdi,rax
    0x2c80545: mov    esi,ebx
    0x2c80547: pop    rbx
    0x2c80548: jmp    1f3be10 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, GameCore::TechTypes)@plt>
    0x2c8054d: xor    eax,eax
    0x2c8054f: pop    rbx
    0x2c80550: ret
    */
    throw "TODO: reconstruct 0x2c80530";
}
// XP2 pending 0x2c80560
uint GameCore::Exports::Definitions::GetTypeCount_Techs() {
    /* XP2 assembly
    0x2c80560: push   rax
    0x2c80561: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80566: test   rax,rax
    0x2c80569: je     2c80579
    0x2c8056b: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c80570: mov    rdi,rax
    0x2c80573: pop    rax
    0x2c80574: jmp    1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2c80579: xor    eax,eax
    0x2c8057b: pop    rcx
    0x2c8057c: ret
    */
    throw "TODO: reconstruct 0x2c80560";
}
// XP2 pending 0x2c80580
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::ReligionTypes eType) {
    /* XP2 assembly
    0x2c80580: push   rbx
    0x2c80581: mov    ebx,esi
    0x2c80583: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80588: test   rax,rax
    0x2c8058b: je     2c8059d
    0x2c8058d: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2c80592: mov    rdi,rax
    0x2c80595: mov    esi,ebx
    0x2c80597: pop    rbx
    0x2c80598: jmp    1e0df70 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&, GameCore::ReligionTypes)@plt>
    0x2c8059d: mov    eax,0xffffffff
    0x2c805a2: pop    rbx
    0x2c805a3: ret
    */
    throw "TODO: reconstruct 0x2c80580";
}
// XP2 pending 0x2c805b0
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::ReligionTypes eType) {
    /* XP2 assembly
    0x2c805b0: push   rbx
    0x2c805b1: mov    ebx,esi
    0x2c805b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c805b8: test   rax,rax
    0x2c805bb: je     2c805cd
    0x2c805bd: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2c805c2: mov    rdi,rax
    0x2c805c5: mov    esi,ebx
    0x2c805c7: pop    rbx
    0x2c805c8: jmp    1e14a10 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&, GameCore::ReligionTypes)@plt>
    0x2c805cd: mov    eax,0xffffffff
    0x2c805d2: pop    rbx
    0x2c805d3: ret
    */
    throw "TODO: reconstruct 0x2c805b0";
}
// XP2 pending 0x2c805e0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::ReligionTypes eType) {
    /* XP2 assembly
    0x2c805e0: push   rbx
    0x2c805e1: mov    ebx,esi
    0x2c805e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c805e8: test   rax,rax
    0x2c805eb: je     2c805fd
    0x2c805ed: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2c805f2: mov    rdi,rax
    0x2c805f5: mov    esi,ebx
    0x2c805f7: pop    rbx
    0x2c805f8: jmp    1f82380 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&, GameCore::ReligionTypes)@plt>
    0x2c805fd: xor    eax,eax
    0x2c805ff: pop    rbx
    0x2c80600: ret
    */
    throw "TODO: reconstruct 0x2c805e0";
}
// XP2 pending 0x2c80610
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::ReligionTypes eType) {
    /* XP2 assembly
    0x2c80610: push   rbx
    0x2c80611: mov    ebx,esi
    0x2c80613: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80618: test   rax,rax
    0x2c8061b: je     2c8062d
    0x2c8061d: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2c80622: mov    rdi,rax
    0x2c80625: mov    esi,ebx
    0x2c80627: pop    rbx
    0x2c80628: jmp    1eca200 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> const&, GameCore::ReligionTypes)@plt>
    0x2c8062d: xor    eax,eax
    0x2c8062f: pop    rbx
    0x2c80630: ret
    */
    throw "TODO: reconstruct 0x2c80610";
}
// XP2 pending 0x2c80640
uint GameCore::Exports::Definitions::GetTypeCount_Religions() {
    /* XP2 assembly
    0x2c80640: push   rax
    0x2c80641: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80646: test   rax,rax
    0x2c80649: je     2c80659
    0x2c8064b: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2c80650: mov    rdi,rax
    0x2c80653: pop    rax
    0x2c80654: jmp    1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2c80659: xor    eax,eax
    0x2c8065b: pop    rcx
    0x2c8065c: ret
    */
    throw "TODO: reconstruct 0x2c80640";
}
// XP2 pending 0x2c80660
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::BeliefTypes eType) {
    /* XP2 assembly
    0x2c80660: push   rbx
    0x2c80661: mov    ebx,esi
    0x2c80663: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80668: test   rax,rax
    0x2c8066b: je     2c8067d
    0x2c8066d: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2c80672: mov    rdi,rax
    0x2c80675: mov    esi,ebx
    0x2c80677: pop    rbx
    0x2c80678: jmp    1e33180 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> const&, GameCore::BeliefTypes)@plt>
    0x2c8067d: mov    eax,0xffffffff
    0x2c80682: pop    rbx
    0x2c80683: ret
    */
    throw "TODO: reconstruct 0x2c80660";
}
// XP2 pending 0x2c80690
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::BeliefTypes eType) {
    /* XP2 assembly
    0x2c80690: push   rbx
    0x2c80691: mov    ebx,esi
    0x2c80693: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80698: test   rax,rax
    0x2c8069b: je     2c806ad
    0x2c8069d: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2c806a2: mov    rdi,rax
    0x2c806a5: mov    esi,ebx
    0x2c806a7: pop    rbx
    0x2c806a8: jmp    1e6a260 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> const&, GameCore::BeliefTypes)@plt>
    0x2c806ad: mov    eax,0xffffffff
    0x2c806b2: pop    rbx
    0x2c806b3: ret
    */
    throw "TODO: reconstruct 0x2c80690";
}
// XP2 pending 0x2c806c0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::BeliefTypes eType) {
    /* XP2 assembly
    0x2c806c0: push   rbx
    0x2c806c1: mov    ebx,esi
    0x2c806c3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c806c8: test   rax,rax
    0x2c806cb: je     2c806dd
    0x2c806cd: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2c806d2: mov    rdi,rax
    0x2c806d5: mov    esi,ebx
    0x2c806d7: pop    rbx
    0x2c806d8: jmp    1ecc230 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> const&, GameCore::BeliefTypes)@plt>
    0x2c806dd: xor    eax,eax
    0x2c806df: pop    rbx
    0x2c806e0: ret
    */
    throw "TODO: reconstruct 0x2c806c0";
}
// XP2 pending 0x2c806f0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::BeliefTypes eType) {
    /* XP2 assembly
    0x2c806f0: push   rbx
    0x2c806f1: mov    ebx,esi
    0x2c806f3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c806f8: test   rax,rax
    0x2c806fb: je     2c8070d
    0x2c806fd: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2c80702: mov    rdi,rax
    0x2c80705: mov    esi,ebx
    0x2c80707: pop    rbx
    0x2c80708: jmp    1f1fbf0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> const&, GameCore::BeliefTypes)@plt>
    0x2c8070d: xor    eax,eax
    0x2c8070f: pop    rbx
    0x2c80710: ret
    */
    throw "TODO: reconstruct 0x2c806f0";
}
// XP2 pending 0x2c80720
uint GameCore::Exports::Definitions::GetTypeCount_Beliefs() {
    /* XP2 assembly
    0x2c80720: push   rax
    0x2c80721: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80726: test   rax,rax
    0x2c80729: je     2c80739
    0x2c8072b: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2c80730: mov    rdi,rax
    0x2c80733: pop    rax
    0x2c80734: jmp    1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2c80739: xor    eax,eax
    0x2c8073b: pop    rcx
    0x2c8073c: ret
    */
    throw "TODO: reconstruct 0x2c80720";
}
// XP2 pending 0x2c80740
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::ProjectTypes eType) {
    /* XP2 assembly
    0x2c80740: push   rbx
    0x2c80741: mov    ebx,esi
    0x2c80743: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80748: test   rax,rax
    0x2c8074b: je     2c8075d
    0x2c8074d: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c80752: mov    rdi,rax
    0x2c80755: mov    esi,ebx
    0x2c80757: pop    rbx
    0x2c80758: jmp    1e4a7f0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, GameCore::ProjectTypes)@plt>
    0x2c8075d: mov    eax,0xffffffff
    0x2c80762: pop    rbx
    0x2c80763: ret
    */
    throw "TODO: reconstruct 0x2c80740";
}
// XP2 pending 0x2c80770
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::ProjectTypes eType) {
    /* XP2 assembly
    0x2c80770: push   rbx
    0x2c80771: mov    ebx,esi
    0x2c80773: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80778: test   rax,rax
    0x2c8077b: je     2c8078d
    0x2c8077d: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c80782: mov    rdi,rax
    0x2c80785: mov    esi,ebx
    0x2c80787: pop    rbx
    0x2c80788: jmp    1f15fb0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, GameCore::ProjectTypes)@plt>
    0x2c8078d: mov    eax,0xffffffff
    0x2c80792: pop    rbx
    0x2c80793: ret
    */
    throw "TODO: reconstruct 0x2c80770";
}
// XP2 pending 0x2c807a0
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::ProjectTypes eType) {
    /* XP2 assembly
    0x2c807a0: push   rbx
    0x2c807a1: mov    ebx,esi
    0x2c807a3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c807a8: test   rax,rax
    0x2c807ab: je     2c807bd
    0x2c807ad: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c807b2: mov    rdi,rax
    0x2c807b5: mov    esi,ebx
    0x2c807b7: pop    rbx
    0x2c807b8: jmp    1ed39b0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, GameCore::ProjectTypes)@plt>
    0x2c807bd: xor    eax,eax
    0x2c807bf: pop    rbx
    0x2c807c0: ret
    */
    throw "TODO: reconstruct 0x2c807a0";
}
// XP2 pending 0x2c807d0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::ProjectTypes eType) {
    /* XP2 assembly
    0x2c807d0: push   rbx
    0x2c807d1: mov    ebx,esi
    0x2c807d3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c807d8: test   rax,rax
    0x2c807db: je     2c807ed
    0x2c807dd: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c807e2: mov    rdi,rax
    0x2c807e5: mov    esi,ebx
    0x2c807e7: pop    rbx
    0x2c807e8: jmp    1e70040 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, GameCore::ProjectTypes)@plt>
    0x2c807ed: xor    eax,eax
    0x2c807ef: pop    rbx
    0x2c807f0: ret
    */
    throw "TODO: reconstruct 0x2c807d0";
}
// XP2 pending 0x2c80800
uint GameCore::Exports::Definitions::GetTypeCount_Projects() {
    /* XP2 assembly
    0x2c80800: push   rax
    0x2c80801: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80806: test   rax,rax
    0x2c80809: je     2c80819
    0x2c8080b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c80810: mov    rdi,rax
    0x2c80813: pop    rax
    0x2c80814: jmp    1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2c80819: xor    eax,eax
    0x2c8081b: pop    rcx
    0x2c8081c: ret
    */
    throw "TODO: reconstruct 0x2c80800";
}
// XP2 pending 0x2c80820
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::GreatPersonIndividualTypes eType) {
    /* XP2 assembly
    0x2c80820: push   rbx
    0x2c80821: mov    ebx,esi
    0x2c80823: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80828: test   rax,rax
    0x2c8082b: je     2c8083d
    0x2c8082d: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2c80832: mov    rdi,rax
    0x2c80835: mov    esi,ebx
    0x2c80837: pop    rbx
    0x2c80838: jmp    1ef5c30 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&, GameCore::GreatPersonIndividualTypes)@plt>
    0x2c8083d: mov    eax,0xffffffff
    0x2c80842: pop    rbx
    0x2c80843: ret
    */
    throw "TODO: reconstruct 0x2c80820";
}
// XP2 pending 0x2c80850
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::GreatPersonIndividualTypes eType) {
    /* XP2 assembly
    0x2c80850: push   rbx
    0x2c80851: mov    ebx,esi
    0x2c80853: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80858: test   rax,rax
    0x2c8085b: je     2c8086d
    0x2c8085d: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2c80862: mov    rdi,rax
    0x2c80865: mov    esi,ebx
    0x2c80867: pop    rbx
    0x2c80868: jmp    1e9c0d0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&, GameCore::GreatPersonIndividualTypes)@plt>
    0x2c8086d: mov    eax,0xffffffff
    0x2c80872: pop    rbx
    0x2c80873: ret
    */
    throw "TODO: reconstruct 0x2c80850";
}
// XP2 pending 0x2c80880
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::GreatPersonIndividualTypes eType) {
    /* XP2 assembly
    0x2c80880: push   rbx
    0x2c80881: mov    ebx,esi
    0x2c80883: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80888: test   rax,rax
    0x2c8088b: je     2c8089d
    0x2c8088d: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2c80892: mov    rdi,rax
    0x2c80895: mov    esi,ebx
    0x2c80897: pop    rbx
    0x2c80898: jmp    1ea8860 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&, GameCore::GreatPersonIndividualTypes)@plt>
    0x2c8089d: xor    eax,eax
    0x2c8089f: pop    rbx
    0x2c808a0: ret
    */
    throw "TODO: reconstruct 0x2c80880";
}
// XP2 pending 0x2c808b0
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::GreatPersonIndividualTypes eType) {
    /* XP2 assembly
    0x2c808b0: push   rbx
    0x2c808b1: mov    ebx,esi
    0x2c808b3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c808b8: test   rax,rax
    0x2c808bb: je     2c808cd
    0x2c808bd: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2c808c2: mov    rdi,rax
    0x2c808c5: mov    esi,ebx
    0x2c808c7: pop    rbx
    0x2c808c8: jmp    1ed7020 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&, GameCore::GreatPersonIndividualTypes)@plt>
    0x2c808cd: xor    eax,eax
    0x2c808cf: pop    rbx
    0x2c808d0: ret
    */
    throw "TODO: reconstruct 0x2c808b0";
}
// XP2 pending 0x2c808e0
uint GameCore::Exports::Definitions::GetTypeCount_GreatPersonIndividuals() {
    /* XP2 assembly
    0x2c808e0: push   rax
    0x2c808e1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c808e6: test   rax,rax
    0x2c808e9: je     2c808f9
    0x2c808eb: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2c808f0: mov    rdi,rax
    0x2c808f3: pop    rax
    0x2c808f4: jmp    1e38500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::GetCount() const@plt>
    0x2c808f9: xor    eax,eax
    0x2c808fb: pop    rcx
    0x2c808fc: ret
    */
    throw "TODO: reconstruct 0x2c808e0";
}
// XP2 pending 0x2c80900
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::TurnTimerTypes eType) {
    /* XP2 assembly
    0x2c80900: push   rbx
    0x2c80901: mov    ebx,esi
    0x2c80903: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80908: test   rax,rax
    0x2c8090b: je     2c8091d
    0x2c8090d: call   1e5ce70 <GameCore::Definitions::GetTurnTimerDefinitions()@plt>
    0x2c80912: mov    rdi,rax
    0x2c80915: mov    esi,ebx
    0x2c80917: pop    rbx
    0x2c80918: jmp    1f87100 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> const&, GameCore::TurnTimerTypes)@plt>
    0x2c8091d: mov    eax,0xffffffff
    0x2c80922: pop    rbx
    0x2c80923: ret
    */
    throw "TODO: reconstruct 0x2c80900";
}
// XP2 pending 0x2c80930
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::TurnTimerTypes eType) {
    /* XP2 assembly
    0x2c80930: push   rbx
    0x2c80931: mov    ebx,esi
    0x2c80933: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80938: test   rax,rax
    0x2c8093b: je     2c8094d
    0x2c8093d: call   1e5ce70 <GameCore::Definitions::GetTurnTimerDefinitions()@plt>
    0x2c80942: mov    rdi,rax
    0x2c80945: mov    esi,ebx
    0x2c80947: pop    rbx
    0x2c80948: jmp    1e23f60 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> const&, GameCore::TurnTimerTypes)@plt>
    0x2c8094d: mov    eax,0xffffffff
    0x2c80952: pop    rbx
    0x2c80953: ret
    */
    throw "TODO: reconstruct 0x2c80930";
}
// XP2 pending 0x2c80960
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::TurnTimerTypes eType) {
    /* XP2 assembly
    0x2c80960: push   rbx
    0x2c80961: mov    ebx,esi
    0x2c80963: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80968: test   rax,rax
    0x2c8096b: je     2c8097d
    0x2c8096d: call   1e5ce70 <GameCore::Definitions::GetTurnTimerDefinitions()@plt>
    0x2c80972: mov    rdi,rax
    0x2c80975: mov    esi,ebx
    0x2c80977: pop    rbx
    0x2c80978: jmp    1f30fd0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> const&, GameCore::TurnTimerTypes)@plt>
    0x2c8097d: xor    eax,eax
    0x2c8097f: pop    rbx
    0x2c80980: ret
    */
    throw "TODO: reconstruct 0x2c80960";
}
// XP2 pending 0x2c80990
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::TurnTimerTypes eType) {
    /* XP2 assembly
    0x2c80990: push   rbx
    0x2c80991: mov    ebx,esi
    0x2c80993: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80998: test   rax,rax
    0x2c8099b: je     2c809ad
    0x2c8099d: call   1e5ce70 <GameCore::Definitions::GetTurnTimerDefinitions()@plt>
    0x2c809a2: mov    rdi,rax
    0x2c809a5: mov    esi,ebx
    0x2c809a7: pop    rbx
    0x2c809a8: jmp    1f252a0 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer> const&, GameCore::TurnTimerTypes)@plt>
    0x2c809ad: xor    eax,eax
    0x2c809af: pop    rbx
    0x2c809b0: ret
    */
    throw "TODO: reconstruct 0x2c80990";
}
// XP2 pending 0x2c809c0
uint GameCore::Exports::Definitions::GetTypeCount_TurnTimers() {
    /* XP2 assembly
    0x2c809c0: push   rax
    0x2c809c1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c809c6: test   rax,rax
    0x2c809c9: je     2c809d9
    0x2c809cb: call   1e5ce70 <GameCore::Definitions::GetTurnTimerDefinitions()@plt>
    0x2c809d0: mov    rdi,rax
    0x2c809d3: pop    rax
    0x2c809d4: jmp    1ecd2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const@plt>
    0x2c809d9: xor    eax,eax
    0x2c809db: pop    rcx
    0x2c809dc: ret
    */
    throw "TODO: reconstruct 0x2c809c0";
}
// XP2 pending 0x2c809e0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::RandomEventTypes eType) {
    /* XP2 assembly
    0x2c809e0: push   rbx
    0x2c809e1: mov    ebx,esi
    0x2c809e3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c809e8: test   rax,rax
    0x2c809eb: je     2c809fd
    0x2c809ed: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2c809f2: mov    rdi,rax
    0x2c809f5: mov    esi,ebx
    0x2c809f7: pop    rbx
    0x2c809f8: jmp    1e1f7a0 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&, GameCore::RandomEventTypes)@plt>
    0x2c809fd: mov    eax,0xffffffff
    0x2c80a02: pop    rbx
    0x2c80a03: ret
    */
    throw "TODO: reconstruct 0x2c809e0";
}
// XP2 pending 0x2c80a10
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::RandomEventTypes eType) {
    /* XP2 assembly
    0x2c80a10: push   rbx
    0x2c80a11: mov    ebx,esi
    0x2c80a13: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80a18: test   rax,rax
    0x2c80a1b: je     2c80a2d
    0x2c80a1d: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2c80a22: mov    rdi,rax
    0x2c80a25: mov    esi,ebx
    0x2c80a27: pop    rbx
    0x2c80a28: jmp    1e15860 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&, GameCore::RandomEventTypes)@plt>
    0x2c80a2d: mov    eax,0xffffffff
    0x2c80a32: pop    rbx
    0x2c80a33: ret
    */
    throw "TODO: reconstruct 0x2c80a10";
}
// XP2 pending 0x2c80a40
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::RandomEventTypes eType) {
    /* XP2 assembly
    0x2c80a40: push   rbx
    0x2c80a41: mov    ebx,esi
    0x2c80a43: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80a48: test   rax,rax
    0x2c80a4b: je     2c80a5d
    0x2c80a4d: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2c80a52: mov    rdi,rax
    0x2c80a55: mov    esi,ebx
    0x2c80a57: pop    rbx
    0x2c80a58: jmp    1ef4cf0 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&, GameCore::RandomEventTypes)@plt>
    0x2c80a5d: xor    eax,eax
    0x2c80a5f: pop    rbx
    0x2c80a60: ret
    */
    throw "TODO: reconstruct 0x2c80a40";
}
// XP2 pending 0x2c80a70
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::RandomEventTypes eType) {
    /* XP2 assembly
    0x2c80a70: push   rbx
    0x2c80a71: mov    ebx,esi
    0x2c80a73: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80a78: test   rax,rax
    0x2c80a7b: je     2c80a8d
    0x2c80a7d: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2c80a82: mov    rdi,rax
    0x2c80a85: mov    esi,ebx
    0x2c80a87: pop    rbx
    0x2c80a88: jmp    1e7ab10 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> const&, GameCore::RandomEventTypes)@plt>
    0x2c80a8d: xor    eax,eax
    0x2c80a8f: pop    rbx
    0x2c80a90: ret
    */
    throw "TODO: reconstruct 0x2c80a70";
}
// XP2 pending 0x2c80aa0
uint GameCore::Exports::Definitions::GetTypeCount_RandomEvents() {
    /* XP2 assembly
    0x2c80aa0: push   rax
    0x2c80aa1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80aa6: test   rax,rax
    0x2c80aa9: je     2c80ab9
    0x2c80aab: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2c80ab0: mov    rdi,rax
    0x2c80ab3: pop    rax
    0x2c80ab4: jmp    1ea33b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::GetCount() const@plt>
    0x2c80ab9: xor    eax,eax
    0x2c80abb: pop    rcx
    0x2c80abc: ret
    */
    throw "TODO: reconstruct 0x2c80aa0";
}
// XP2 pending 0x2c80ac0
uint GameCore::Exports::Definitions::GetTypeHash(GameCore::UnitAbilityTypes eType) {
    /* XP2 assembly
    0x2c80ac0: push   rbx
    0x2c80ac1: mov    ebx,esi
    0x2c80ac3: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80ac8: test   rax,rax
    0x2c80acb: je     2c80add
    0x2c80acd: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2c80ad2: mov    rdi,rax
    0x2c80ad5: mov    esi,ebx
    0x2c80ad7: pop    rbx
    0x2c80ad8: jmp    1e81140 <unsigned int GameCore::Exports::GetTypeHashT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, GameCore::UnitAbilityTypes)@plt>
    0x2c80add: mov    eax,0xffffffff
    0x2c80ae2: pop    rbx
    0x2c80ae3: ret
    */
    throw "TODO: reconstruct 0x2c80ac0";
}
// XP2 pending 0x2c80b00
uint GameCore::Exports::Definitions::GetTypeIndex(GameCore::UnitAbilityTypes eType) {
    /* XP2 assembly
    0x2c80b00: push   rbx
    0x2c80b01: mov    ebx,esi
    0x2c80b03: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80b08: test   rax,rax
    0x2c80b0b: je     2c80b1d
    0x2c80b0d: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2c80b12: mov    rdi,rax
    0x2c80b15: mov    esi,ebx
    0x2c80b17: pop    rbx
    0x2c80b18: jmp    1f988d0 <unsigned int GameCore::Exports::GetTypeIndexT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, GameCore::UnitAbilityTypes)@plt>
    0x2c80b1d: mov    eax,0xffffffff
    0x2c80b22: pop    rbx
    0x2c80b23: ret
    */
    throw "TODO: reconstruct 0x2c80b00";
}
// XP2 pending 0x2c80b40
const char * GameCore::Exports::Definitions::GetTypeName(GameCore::UnitAbilityTypes eType) {
    /* XP2 assembly
    0x2c80b40: push   rbx
    0x2c80b41: mov    ebx,esi
    0x2c80b43: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80b48: test   rax,rax
    0x2c80b4b: je     2c80b5d
    0x2c80b4d: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2c80b52: mov    rdi,rax
    0x2c80b55: mov    esi,ebx
    0x2c80b57: pop    rbx
    0x2c80b58: jmp    1ee6830 <char const* GameCore::Exports::GetTypeNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, GameCore::UnitAbilityTypes)@plt>
    0x2c80b5d: xor    eax,eax
    0x2c80b5f: pop    rbx
    0x2c80b60: ret
    */
    throw "TODO: reconstruct 0x2c80b40";
}
// XP2 pending 0x2c80b80
const char * GameCore::Exports::Definitions::GetTypeDisplayName(GameCore::UnitAbilityTypes eType) {
    /* XP2 assembly
    0x2c80b80: push   rbx
    0x2c80b81: mov    ebx,esi
    0x2c80b83: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80b88: test   rax,rax
    0x2c80b8b: je     2c80b9d
    0x2c80b8d: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2c80b92: mov    rdi,rax
    0x2c80b95: mov    esi,ebx
    0x2c80b97: pop    rbx
    0x2c80b98: jmp    1e8fa30 <char const* GameCore::Exports::GetTypeDisplayNameT<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes>(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, GameCore::UnitAbilityTypes)@plt>
    0x2c80b9d: xor    eax,eax
    0x2c80b9f: pop    rbx
    0x2c80ba0: ret
    */
    throw "TODO: reconstruct 0x2c80b80";
}
// XP2 pending 0x2c80bc0
uint GameCore::Exports::Definitions::GetTypeCount_UnitAbilityTypes() {
    /* XP2 assembly
    0x2c80bc0: push   rax
    0x2c80bc1: call   1e23130 <GameCore::Context::Globals::GetDefinitions()@plt>
    0x2c80bc6: test   rax,rax
    0x2c80bc9: je     2c80bd9
    0x2c80bcb: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2c80bd0: mov    rdi,rax
    0x2c80bd3: pop    rax
    0x2c80bd4: jmp    1e87b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::GetCount() const@plt>
    0x2c80bd9: xor    eax,eax
    0x2c80bdb: pop    rcx
    0x2c80bdc: ret
    */
    throw "TODO: reconstruct 0x2c80bc0";
}
// XP2 pending 0x2c80bf0
GameCore::Interfaces::IFeatureDefinition1 * GameCore::Exports::Definitions::GetDefinition(GameCore::FeatureTypes eType) {
    /* XP2 assembly
    0x2c80bf0: xor    eax,eax
    0x2c80bf2: ret
    */
    throw "TODO: reconstruct 0x2c80bf0";
}
// XP2 pending 0x2c7eb20
void GameCore::Exports::Definitions::Destroy() {
    /* XP2 assembly
    0x2c7eb20: test   rdi,rdi
    0x2c7eb23: je     2c7eb2a
    0x2c7eb25: jmp    1ed28b0 <GameCore::Exports::Definitions::operator delete(void*)@plt>
    0x2c7eb2a: ret
    */
    throw "TODO: reconstruct 0x2c7eb20";
}
// XP2 pending 0x2c7ea40
void GameCore::Exports::Definitions::operator delete(void * p) {
    /* XP2 assembly
    0x2c7ea40: push   rax
    0x2c7ea41: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7ea46: pop    rax
    0x2c7ea47: ret
    0x2c7ea48: mov    rdi,rax
    0x2c7ea4b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7ea40";
}
// XP2 pending 0x2c7ea50
void * GameCore::Exports::Definitions::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7ea50: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7ea50";
}
#endif // XP2 scaffold
