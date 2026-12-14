#include "xp2/GameCore/Exports/functions.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c80c90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x2c80c90: push   r14
    0x2c80c92: push   rbx
    0x2c80c93: push   rax
    0x2c80c94: mov    ebx,esi
    0x2c80c96: mov    r14,rdi
    0x2c80c99: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2c80c9e: cmp    eax,ebx
    0x2c80ca0: jbe    2c80cc0
    0x2c80ca2: mov    rdi,r14
    0x2c80ca5: mov    esi,ebx
    0x2c80ca7: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c80cac: test   rax,rax
    0x2c80caf: je     2c80cde
    0x2c80cb1: mov    rdi,rax
    0x2c80cb4: add    rsp,0x8
    0x2c80cb8: pop    rbx
    0x2c80cb9: pop    r14
    0x2c80cbb: jmp    1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2c80cc0: mov    r14,rsp
    0x2c80cc3: mov    rdi,r14
    0x2c80cc6: mov    esi,ebx
    0x2c80cc8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80ccd: mov    rdi,r14
    0x2c80cd0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80cd5: test   al,al
    0x2c80cd7: je     2c80cde
    0x2c80cd9: mov    eax,DWORD PTR [rsp]
    0x2c80cdc: jmp    2c80ce3
    0x2c80cde: mov    eax,0xffffffff
    0x2c80ce3: add    rsp,0x8
    0x2c80ce7: pop    rbx
    0x2c80ce8: pop    r14
    0x2c80cea: ret
    */
    xp2::unimplemented(0x2c80c90);
}

// XP2 pending 0x2c80cf0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x2c80cf0: push   rbp
    0x2c80cf1: push   r14
    0x2c80cf3: push   rbx
    0x2c80cf4: sub    rsp,0x10
    0x2c80cf8: mov    ebp,esi
    0x2c80cfa: mov    rbx,rdi
    0x2c80cfd: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2c80d02: cmp    eax,ebp
    0x2c80d04: ja     2c80d61
    0x2c80d06: lea    r14,[rsp+0x8]
    0x2c80d0b: mov    rdi,r14
    0x2c80d0e: mov    esi,ebp
    0x2c80d10: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80d15: mov    rdi,r14
    0x2c80d18: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80d1d: test   al,al
    0x2c80d1f: je     2c80d5c
    0x2c80d21: mov    rdi,rbx
    0x2c80d24: call   1e17080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::size() const@plt>
    0x2c80d29: test   eax,eax
    0x2c80d2b: je     2c80d5c
    0x2c80d2d: xor    ebp,ebp
    0x2c80d2f: nop
    0x2c80d30: mov    rdi,rbx
    0x2c80d33: mov    esi,ebp
    0x2c80d35: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c80d3a: test   rax,rax
    0x2c80d3d: je     2c80d4d
    0x2c80d3f: mov    rdi,rax
    0x2c80d42: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2c80d47: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c80d4b: je     2c80d61
    0x2c80d4d: add    ebp,0x1
    0x2c80d50: mov    rdi,rbx
    0x2c80d53: call   1e17080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::size() const@plt>
    0x2c80d58: cmp    ebp,eax
    0x2c80d5a: jb     2c80d30
    0x2c80d5c: mov    ebp,0xffffffff
    0x2c80d61: mov    eax,ebp
    0x2c80d63: add    rsp,0x10
    0x2c80d67: pop    rbx
    0x2c80d68: pop    r14
    0x2c80d6a: pop    rbp
    0x2c80d6b: ret
    */
    xp2::unimplemented(0x2c80cf0);
}

// XP2 pending 0x2c80d70
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x2c80d70: push   rbp
    0x2c80d71: push   r14
    0x2c80d73: push   rbx
    0x2c80d74: sub    rsp,0x10
    0x2c80d78: mov    ebp,esi
    0x2c80d7a: mov    rbx,rdi
    0x2c80d7d: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2c80d82: cmp    eax,ebp
    0x2c80d84: jbe    2c80da5
    0x2c80d86: mov    rdi,rbx
    0x2c80d89: mov    esi,ebp
    0x2c80d8b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c80d90: test   rax,rax
    0x2c80d93: je     2c80ddb
    0x2c80d95: mov    rdi,rax
    0x2c80d98: add    rsp,0x10
    0x2c80d9c: pop    rbx
    0x2c80d9d: pop    r14
    0x2c80d9f: pop    rbp
    0x2c80da0: jmp    1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x2c80da5: lea    r14,[rsp+0x8]
    0x2c80daa: mov    rdi,r14
    0x2c80dad: mov    esi,ebp
    0x2c80daf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80db4: mov    rdi,r14
    0x2c80db7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80dbc: test   al,al
    0x2c80dbe: je     2c80ddb
    0x2c80dc0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c80dc4: mov    rdi,rbx
    0x2c80dc7: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2c80dcc: test   rax,rax
    0x2c80dcf: je     2c80ddb
    0x2c80dd1: mov    rdi,rax
    0x2c80dd4: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x2c80dd9: jmp    2c80de2
    0x2c80ddb: lea    rax,[rip+0x17bf70]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c80de2: add    rsp,0x10
    0x2c80de6: pop    rbx
    0x2c80de7: pop    r14
    0x2c80de9: pop    rbp
    0x2c80dea: ret
    */
    xp2::unimplemented(0x2c80d70);
}

// XP2 pending 0x2c80df0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & kDefinitions, GameCore::UnitTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::UnitTypes">) {
    /* XP2 assembly
    0x2c80df0: push   rbp
    0x2c80df1: push   r14
    0x2c80df3: push   rbx
    0x2c80df4: sub    rsp,0x10
    0x2c80df8: mov    ebp,esi
    0x2c80dfa: mov    rbx,rdi
    0x2c80dfd: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2c80e02: cmp    eax,ebp
    0x2c80e04: jbe    2c80e25
    0x2c80e06: mov    rdi,rbx
    0x2c80e09: mov    esi,ebp
    0x2c80e0b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c80e10: test   rax,rax
    0x2c80e13: je     2c80e5b
    0x2c80e15: mov    rdi,rax
    0x2c80e18: add    rsp,0x10
    0x2c80e1c: pop    rbx
    0x2c80e1d: pop    r14
    0x2c80e1f: pop    rbp
    0x2c80e20: jmp    1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c80e25: lea    r14,[rsp+0x8]
    0x2c80e2a: mov    rdi,r14
    0x2c80e2d: mov    esi,ebp
    0x2c80e2f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80e34: mov    rdi,r14
    0x2c80e37: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80e3c: test   al,al
    0x2c80e3e: je     2c80e5b
    0x2c80e40: mov    esi,DWORD PTR [rsp+0x8]
    0x2c80e44: mov    rdi,rbx
    0x2c80e47: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2c80e4c: test   rax,rax
    0x2c80e4f: je     2c80e5b
    0x2c80e51: mov    rdi,rax
    0x2c80e54: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c80e59: jmp    2c80e62
    0x2c80e5b: lea    rax,[rip+0x17bef0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c80e62: add    rsp,0x10
    0x2c80e66: pop    rbx
    0x2c80e67: pop    r14
    0x2c80e69: pop    rbp
    0x2c80e6a: ret
    */
    xp2::unimplemented(0x2c80df0);
}

// XP2 pending 0x2c80e70
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2c80e70: push   r14
    0x2c80e72: push   rbx
    0x2c80e73: push   rax
    0x2c80e74: mov    ebx,esi
    0x2c80e76: mov    r14,rdi
    0x2c80e79: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c80e7e: cmp    eax,ebx
    0x2c80e80: jbe    2c80ea0
    0x2c80e82: mov    rdi,r14
    0x2c80e85: mov    esi,ebx
    0x2c80e87: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c80e8c: test   rax,rax
    0x2c80e8f: je     2c80ebe
    0x2c80e91: mov    rdi,rax
    0x2c80e94: add    rsp,0x8
    0x2c80e98: pop    rbx
    0x2c80e99: pop    r14
    0x2c80e9b: jmp    1f3e390 <GameCore::Definition::Building::GetTypeHash() const@plt>
    0x2c80ea0: mov    r14,rsp
    0x2c80ea3: mov    rdi,r14
    0x2c80ea6: mov    esi,ebx
    0x2c80ea8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80ead: mov    rdi,r14
    0x2c80eb0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80eb5: test   al,al
    0x2c80eb7: je     2c80ebe
    0x2c80eb9: mov    eax,DWORD PTR [rsp]
    0x2c80ebc: jmp    2c80ec3
    0x2c80ebe: mov    eax,0xffffffff
    0x2c80ec3: add    rsp,0x8
    0x2c80ec7: pop    rbx
    0x2c80ec8: pop    r14
    0x2c80eca: ret
    */
    xp2::unimplemented(0x2c80e70);
}

// XP2 pending 0x2c80ed0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2c80ed0: push   rbp
    0x2c80ed1: push   r14
    0x2c80ed3: push   rbx
    0x2c80ed4: sub    rsp,0x10
    0x2c80ed8: mov    ebp,esi
    0x2c80eda: mov    rbx,rdi
    0x2c80edd: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c80ee2: cmp    eax,ebp
    0x2c80ee4: ja     2c80f41
    0x2c80ee6: lea    r14,[rsp+0x8]
    0x2c80eeb: mov    rdi,r14
    0x2c80eee: mov    esi,ebp
    0x2c80ef0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80ef5: mov    rdi,r14
    0x2c80ef8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80efd: test   al,al
    0x2c80eff: je     2c80f3c
    0x2c80f01: mov    rdi,rbx
    0x2c80f04: call   1f7eb10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::size() const@plt>
    0x2c80f09: test   eax,eax
    0x2c80f0b: je     2c80f3c
    0x2c80f0d: xor    ebp,ebp
    0x2c80f0f: nop
    0x2c80f10: mov    rdi,rbx
    0x2c80f13: mov    esi,ebp
    0x2c80f15: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c80f1a: test   rax,rax
    0x2c80f1d: je     2c80f2d
    0x2c80f1f: mov    rdi,rax
    0x2c80f22: call   1f3e390 <GameCore::Definition::Building::GetTypeHash() const@plt>
    0x2c80f27: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c80f2b: je     2c80f41
    0x2c80f2d: add    ebp,0x1
    0x2c80f30: mov    rdi,rbx
    0x2c80f33: call   1f7eb10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::size() const@plt>
    0x2c80f38: cmp    ebp,eax
    0x2c80f3a: jb     2c80f10
    0x2c80f3c: mov    ebp,0xffffffff
    0x2c80f41: mov    eax,ebp
    0x2c80f43: add    rsp,0x10
    0x2c80f47: pop    rbx
    0x2c80f48: pop    r14
    0x2c80f4a: pop    rbp
    0x2c80f4b: ret
    */
    xp2::unimplemented(0x2c80ed0);
}

// XP2 pending 0x2c80f50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2c80f50: push   rbp
    0x2c80f51: push   r14
    0x2c80f53: push   rbx
    0x2c80f54: sub    rsp,0x10
    0x2c80f58: mov    ebp,esi
    0x2c80f5a: mov    rbx,rdi
    0x2c80f5d: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c80f62: cmp    eax,ebp
    0x2c80f64: jbe    2c80f85
    0x2c80f66: mov    rdi,rbx
    0x2c80f69: mov    esi,ebp
    0x2c80f6b: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c80f70: test   rax,rax
    0x2c80f73: je     2c80fbb
    0x2c80f75: mov    rdi,rax
    0x2c80f78: add    rsp,0x10
    0x2c80f7c: pop    rbx
    0x2c80f7d: pop    r14
    0x2c80f7f: pop    rbp
    0x2c80f80: jmp    1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x2c80f85: lea    r14,[rsp+0x8]
    0x2c80f8a: mov    rdi,r14
    0x2c80f8d: mov    esi,ebp
    0x2c80f8f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c80f94: mov    rdi,r14
    0x2c80f97: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c80f9c: test   al,al
    0x2c80f9e: je     2c80fbb
    0x2c80fa0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c80fa4: mov    rdi,rbx
    0x2c80fa7: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2c80fac: test   rax,rax
    0x2c80faf: je     2c80fbb
    0x2c80fb1: mov    rdi,rax
    0x2c80fb4: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x2c80fb9: jmp    2c80fc2
    0x2c80fbb: lea    rax,[rip+0x17bd90]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c80fc2: add    rsp,0x10
    0x2c80fc6: pop    rbx
    0x2c80fc7: pop    r14
    0x2c80fc9: pop    rbp
    0x2c80fca: ret
    */
    xp2::unimplemented(0x2c80f50);
}

// XP2 pending 0x2c80fd0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & kDefinitions, GameCore::BuildingTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::BuildingTypes">) {
    /* XP2 assembly
    0x2c80fd0: push   rbp
    0x2c80fd1: push   r14
    0x2c80fd3: push   rbx
    0x2c80fd4: sub    rsp,0x10
    0x2c80fd8: mov    ebp,esi
    0x2c80fda: mov    rbx,rdi
    0x2c80fdd: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2c80fe2: cmp    eax,ebp
    0x2c80fe4: jbe    2c81005
    0x2c80fe6: mov    rdi,rbx
    0x2c80fe9: mov    esi,ebp
    0x2c80feb: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c80ff0: test   rax,rax
    0x2c80ff3: je     2c8103b
    0x2c80ff5: mov    rdi,rax
    0x2c80ff8: add    rsp,0x10
    0x2c80ffc: pop    rbx
    0x2c80ffd: pop    r14
    0x2c80fff: pop    rbp
    0x2c81000: jmp    1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c81005: lea    r14,[rsp+0x8]
    0x2c8100a: mov    rdi,r14
    0x2c8100d: mov    esi,ebp
    0x2c8100f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81014: mov    rdi,r14
    0x2c81017: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8101c: test   al,al
    0x2c8101e: je     2c8103b
    0x2c81020: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81024: mov    rdi,rbx
    0x2c81027: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2c8102c: test   rax,rax
    0x2c8102f: je     2c8103b
    0x2c81031: mov    rdi,rax
    0x2c81034: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c81039: jmp    2c81042
    0x2c8103b: lea    rax,[rip+0x17bd10]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81042: add    rsp,0x10
    0x2c81046: pop    rbx
    0x2c81047: pop    r14
    0x2c81049: pop    rbp
    0x2c8104a: ret
    */
    xp2::unimplemented(0x2c80fd0);
}

// XP2 pending 0x2c81050
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2c81050: push   r14
    0x2c81052: push   rbx
    0x2c81053: push   rax
    0x2c81054: mov    ebx,esi
    0x2c81056: mov    r14,rdi
    0x2c81059: call   1ea51d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::GetCount() const@plt>
    0x2c8105e: cmp    eax,ebx
    0x2c81060: jbe    2c81080
    0x2c81062: mov    rdi,r14
    0x2c81065: mov    esi,ebx
    0x2c81067: call   1ee5c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::At(unsigned int) const@plt>
    0x2c8106c: test   rax,rax
    0x2c8106f: je     2c8109e
    0x2c81071: mov    rdi,rax
    0x2c81074: add    rsp,0x8
    0x2c81078: pop    rbx
    0x2c81079: pop    r14
    0x2c8107b: jmp    1f46f60 <GameCore::Definition::Civilization::GetTypeHash() const@plt>
    0x2c81080: mov    r14,rsp
    0x2c81083: mov    rdi,r14
    0x2c81086: mov    esi,ebx
    0x2c81088: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8108d: mov    rdi,r14
    0x2c81090: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81095: test   al,al
    0x2c81097: je     2c8109e
    0x2c81099: mov    eax,DWORD PTR [rsp]
    0x2c8109c: jmp    2c810a3
    0x2c8109e: mov    eax,0xffffffff
    0x2c810a3: add    rsp,0x8
    0x2c810a7: pop    rbx
    0x2c810a8: pop    r14
    0x2c810aa: ret
    */
    xp2::unimplemented(0x2c81050);
}

// XP2 pending 0x2c810b0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2c810b0: push   rbp
    0x2c810b1: push   r14
    0x2c810b3: push   rbx
    0x2c810b4: sub    rsp,0x10
    0x2c810b8: mov    ebp,esi
    0x2c810ba: mov    rbx,rdi
    0x2c810bd: call   1ea51d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::GetCount() const@plt>
    0x2c810c2: cmp    eax,ebp
    0x2c810c4: ja     2c81121
    0x2c810c6: lea    r14,[rsp+0x8]
    0x2c810cb: mov    rdi,r14
    0x2c810ce: mov    esi,ebp
    0x2c810d0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c810d5: mov    rdi,r14
    0x2c810d8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c810dd: test   al,al
    0x2c810df: je     2c8111c
    0x2c810e1: mov    rdi,rbx
    0x2c810e4: call   1e6be90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::size() const@plt>
    0x2c810e9: test   eax,eax
    0x2c810eb: je     2c8111c
    0x2c810ed: xor    ebp,ebp
    0x2c810ef: nop
    0x2c810f0: mov    rdi,rbx
    0x2c810f3: mov    esi,ebp
    0x2c810f5: call   1ee5c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::At(unsigned int) const@plt>
    0x2c810fa: test   rax,rax
    0x2c810fd: je     2c8110d
    0x2c810ff: mov    rdi,rax
    0x2c81102: call   1f46f60 <GameCore::Definition::Civilization::GetTypeHash() const@plt>
    0x2c81107: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8110b: je     2c81121
    0x2c8110d: add    ebp,0x1
    0x2c81110: mov    rdi,rbx
    0x2c81113: call   1e6be90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::size() const@plt>
    0x2c81118: cmp    ebp,eax
    0x2c8111a: jb     2c810f0
    0x2c8111c: mov    ebp,0xffffffff
    0x2c81121: mov    eax,ebp
    0x2c81123: add    rsp,0x10
    0x2c81127: pop    rbx
    0x2c81128: pop    r14
    0x2c8112a: pop    rbp
    0x2c8112b: ret
    */
    xp2::unimplemented(0x2c810b0);
}

// XP2 pending 0x2c81130
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2c81130: push   rbp
    0x2c81131: push   r14
    0x2c81133: push   rbx
    0x2c81134: sub    rsp,0x10
    0x2c81138: mov    ebp,esi
    0x2c8113a: mov    rbx,rdi
    0x2c8113d: call   1ea51d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::GetCount() const@plt>
    0x2c81142: cmp    eax,ebp
    0x2c81144: jbe    2c81165
    0x2c81146: mov    rdi,rbx
    0x2c81149: mov    esi,ebp
    0x2c8114b: call   1ee5c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::At(unsigned int) const@plt>
    0x2c81150: test   rax,rax
    0x2c81153: je     2c8119b
    0x2c81155: mov    rdi,rax
    0x2c81158: add    rsp,0x10
    0x2c8115c: pop    rbx
    0x2c8115d: pop    r14
    0x2c8115f: pop    rbp
    0x2c81160: jmp    1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2c81165: lea    r14,[rsp+0x8]
    0x2c8116a: mov    rdi,r14
    0x2c8116d: mov    esi,ebp
    0x2c8116f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81174: mov    rdi,r14
    0x2c81177: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8117c: test   al,al
    0x2c8117e: je     2c8119b
    0x2c81180: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81184: mov    rdi,rbx
    0x2c81187: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2c8118c: test   rax,rax
    0x2c8118f: je     2c8119b
    0x2c81191: mov    rdi,rax
    0x2c81194: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2c81199: jmp    2c811a2
    0x2c8119b: lea    rax,[rip+0x17bbb0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c811a2: add    rsp,0x10
    0x2c811a6: pop    rbx
    0x2c811a7: pop    r14
    0x2c811a9: pop    rbp
    0x2c811aa: ret
    */
    xp2::unimplemented(0x2c81130);
}

// XP2 pending 0x2c811b0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & kDefinitions, GameCore::CivilizationTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::CivilizationTypes">) {
    /* XP2 assembly
    0x2c811b0: push   rbp
    0x2c811b1: push   r14
    0x2c811b3: push   rbx
    0x2c811b4: sub    rsp,0x10
    0x2c811b8: mov    ebp,esi
    0x2c811ba: mov    rbx,rdi
    0x2c811bd: call   1ea51d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::GetCount() const@plt>
    0x2c811c2: cmp    eax,ebp
    0x2c811c4: jbe    2c811e5
    0x2c811c6: mov    rdi,rbx
    0x2c811c9: mov    esi,ebp
    0x2c811cb: call   1ee5c20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::At(unsigned int) const@plt>
    0x2c811d0: test   rax,rax
    0x2c811d3: je     2c8121b
    0x2c811d5: mov    rdi,rax
    0x2c811d8: add    rsp,0x10
    0x2c811dc: pop    rbx
    0x2c811dd: pop    r14
    0x2c811df: pop    rbp
    0x2c811e0: jmp    1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x2c811e5: lea    r14,[rsp+0x8]
    0x2c811ea: mov    rdi,r14
    0x2c811ed: mov    esi,ebp
    0x2c811ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c811f4: mov    rdi,r14
    0x2c811f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c811fc: test   al,al
    0x2c811fe: je     2c8121b
    0x2c81200: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81204: mov    rdi,rbx
    0x2c81207: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2c8120c: test   rax,rax
    0x2c8120f: je     2c8121b
    0x2c81211: mov    rdi,rax
    0x2c81214: call   1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x2c81219: jmp    2c81222
    0x2c8121b: lea    rax,[rip+0x17bb30]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81222: add    rsp,0x10
    0x2c81226: pop    rbx
    0x2c81227: pop    r14
    0x2c81229: pop    rbp
    0x2c8122a: ret
    */
    xp2::unimplemented(0x2c811b0);
}

// XP2 pending 0x2c81230
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2c81230: push   r14
    0x2c81232: push   rbx
    0x2c81233: push   rax
    0x2c81234: mov    ebx,esi
    0x2c81236: mov    r14,rdi
    0x2c81239: call   1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x2c8123e: cmp    eax,ebx
    0x2c81240: jbe    2c81260
    0x2c81242: mov    rdi,r14
    0x2c81245: mov    esi,ebx
    0x2c81247: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2c8124c: test   rax,rax
    0x2c8124f: je     2c8127e
    0x2c81251: mov    rdi,rax
    0x2c81254: add    rsp,0x8
    0x2c81258: pop    rbx
    0x2c81259: pop    r14
    0x2c8125b: jmp    1e115e0 <GameCore::Definition::Leader::GetTypeHash() const@plt>
    0x2c81260: mov    r14,rsp
    0x2c81263: mov    rdi,r14
    0x2c81266: mov    esi,ebx
    0x2c81268: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8126d: mov    rdi,r14
    0x2c81270: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81275: test   al,al
    0x2c81277: je     2c8127e
    0x2c81279: mov    eax,DWORD PTR [rsp]
    0x2c8127c: jmp    2c81283
    0x2c8127e: mov    eax,0xffffffff
    0x2c81283: add    rsp,0x8
    0x2c81287: pop    rbx
    0x2c81288: pop    r14
    0x2c8128a: ret
    */
    xp2::unimplemented(0x2c81230);
}

// XP2 pending 0x2c81290
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2c81290: push   rbp
    0x2c81291: push   r14
    0x2c81293: push   rbx
    0x2c81294: sub    rsp,0x10
    0x2c81298: mov    ebp,esi
    0x2c8129a: mov    rbx,rdi
    0x2c8129d: call   1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x2c812a2: cmp    eax,ebp
    0x2c812a4: ja     2c81301
    0x2c812a6: lea    r14,[rsp+0x8]
    0x2c812ab: mov    rdi,r14
    0x2c812ae: mov    esi,ebp
    0x2c812b0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c812b5: mov    rdi,r14
    0x2c812b8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c812bd: test   al,al
    0x2c812bf: je     2c812fc
    0x2c812c1: mov    rdi,rbx
    0x2c812c4: call   1eac530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::size() const@plt>
    0x2c812c9: test   eax,eax
    0x2c812cb: je     2c812fc
    0x2c812cd: xor    ebp,ebp
    0x2c812cf: nop
    0x2c812d0: mov    rdi,rbx
    0x2c812d3: mov    esi,ebp
    0x2c812d5: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2c812da: test   rax,rax
    0x2c812dd: je     2c812ed
    0x2c812df: mov    rdi,rax
    0x2c812e2: call   1e115e0 <GameCore::Definition::Leader::GetTypeHash() const@plt>
    0x2c812e7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c812eb: je     2c81301
    0x2c812ed: add    ebp,0x1
    0x2c812f0: mov    rdi,rbx
    0x2c812f3: call   1eac530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::size() const@plt>
    0x2c812f8: cmp    ebp,eax
    0x2c812fa: jb     2c812d0
    0x2c812fc: mov    ebp,0xffffffff
    0x2c81301: mov    eax,ebp
    0x2c81303: add    rsp,0x10
    0x2c81307: pop    rbx
    0x2c81308: pop    r14
    0x2c8130a: pop    rbp
    0x2c8130b: ret
    */
    xp2::unimplemented(0x2c81290);
}

// XP2 pending 0x2c81310
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2c81310: push   rbp
    0x2c81311: push   r14
    0x2c81313: push   rbx
    0x2c81314: sub    rsp,0x10
    0x2c81318: mov    ebp,esi
    0x2c8131a: mov    rbx,rdi
    0x2c8131d: call   1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x2c81322: cmp    eax,ebp
    0x2c81324: jbe    2c81345
    0x2c81326: mov    rdi,rbx
    0x2c81329: mov    esi,ebp
    0x2c8132b: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2c81330: test   rax,rax
    0x2c81333: je     2c8137b
    0x2c81335: mov    rdi,rax
    0x2c81338: add    rsp,0x10
    0x2c8133c: pop    rbx
    0x2c8133d: pop    r14
    0x2c8133f: pop    rbp
    0x2c81340: jmp    1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x2c81345: lea    r14,[rsp+0x8]
    0x2c8134a: mov    rdi,r14
    0x2c8134d: mov    esi,ebp
    0x2c8134f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81354: mov    rdi,r14
    0x2c81357: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8135c: test   al,al
    0x2c8135e: je     2c8137b
    0x2c81360: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81364: mov    rdi,rbx
    0x2c81367: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x2c8136c: test   rax,rax
    0x2c8136f: je     2c8137b
    0x2c81371: mov    rdi,rax
    0x2c81374: call   1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x2c81379: jmp    2c81382
    0x2c8137b: lea    rax,[rip+0x17b9d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81382: add    rsp,0x10
    0x2c81386: pop    rbx
    0x2c81387: pop    r14
    0x2c81389: pop    rbp
    0x2c8138a: ret
    */
    xp2::unimplemented(0x2c81310);
}

// XP2 pending 0x2c81390
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & kDefinitions, GameCore::LeaderTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::LeaderTypes">) {
    /* XP2 assembly
    0x2c81390: push   rbp
    0x2c81391: push   r14
    0x2c81393: push   rbx
    0x2c81394: sub    rsp,0x10
    0x2c81398: mov    ebp,esi
    0x2c8139a: mov    rbx,rdi
    0x2c8139d: call   1f73800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::GetCount() const@plt>
    0x2c813a2: cmp    eax,ebp
    0x2c813a4: jbe    2c813c5
    0x2c813a6: mov    rdi,rbx
    0x2c813a9: mov    esi,ebp
    0x2c813ab: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2c813b0: test   rax,rax
    0x2c813b3: je     2c813fb
    0x2c813b5: mov    rdi,rax
    0x2c813b8: add    rsp,0x10
    0x2c813bc: pop    rbx
    0x2c813bd: pop    r14
    0x2c813bf: pop    rbp
    0x2c813c0: jmp    1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x2c813c5: lea    r14,[rsp+0x8]
    0x2c813ca: mov    rdi,r14
    0x2c813cd: mov    esi,ebp
    0x2c813cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c813d4: mov    rdi,r14
    0x2c813d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c813dc: test   al,al
    0x2c813de: je     2c813fb
    0x2c813e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c813e4: mov    rdi,rbx
    0x2c813e7: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x2c813ec: test   rax,rax
    0x2c813ef: je     2c813fb
    0x2c813f1: mov    rdi,rax
    0x2c813f4: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x2c813f9: jmp    2c81402
    0x2c813fb: lea    rax,[rip+0x17b950]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81402: add    rsp,0x10
    0x2c81406: pop    rbx
    0x2c81407: pop    r14
    0x2c81409: pop    rbp
    0x2c8140a: ret
    */
    xp2::unimplemented(0x2c81390);
}

// XP2 pending 0x2c81410
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2c81410: push   r14
    0x2c81412: push   rbx
    0x2c81413: push   rax
    0x2c81414: mov    ebx,esi
    0x2c81416: mov    r14,rdi
    0x2c81419: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2c8141e: cmp    eax,ebx
    0x2c81420: jbe    2c81440
    0x2c81422: mov    rdi,r14
    0x2c81425: mov    esi,ebx
    0x2c81427: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2c8142c: test   rax,rax
    0x2c8142f: je     2c8145e
    0x2c81431: mov    rdi,rax
    0x2c81434: add    rsp,0x8
    0x2c81438: pop    rbx
    0x2c81439: pop    r14
    0x2c8143b: jmp    1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2c81440: mov    r14,rsp
    0x2c81443: mov    rdi,r14
    0x2c81446: mov    esi,ebx
    0x2c81448: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8144d: mov    rdi,r14
    0x2c81450: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81455: test   al,al
    0x2c81457: je     2c8145e
    0x2c81459: mov    eax,DWORD PTR [rsp]
    0x2c8145c: jmp    2c81463
    0x2c8145e: mov    eax,0xffffffff
    0x2c81463: add    rsp,0x8
    0x2c81467: pop    rbx
    0x2c81468: pop    r14
    0x2c8146a: ret
    */
    xp2::unimplemented(0x2c81410);
}

// XP2 pending 0x2c81470
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2c81470: push   rbp
    0x2c81471: push   r14
    0x2c81473: push   rbx
    0x2c81474: sub    rsp,0x10
    0x2c81478: mov    ebp,esi
    0x2c8147a: mov    rbx,rdi
    0x2c8147d: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2c81482: cmp    eax,ebp
    0x2c81484: ja     2c814e1
    0x2c81486: lea    r14,[rsp+0x8]
    0x2c8148b: mov    rdi,r14
    0x2c8148e: mov    esi,ebp
    0x2c81490: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81495: mov    rdi,r14
    0x2c81498: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8149d: test   al,al
    0x2c8149f: je     2c814dc
    0x2c814a1: mov    rdi,rbx
    0x2c814a4: call   1e20d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::size() const@plt>
    0x2c814a9: test   eax,eax
    0x2c814ab: je     2c814dc
    0x2c814ad: xor    ebp,ebp
    0x2c814af: nop
    0x2c814b0: mov    rdi,rbx
    0x2c814b3: mov    esi,ebp
    0x2c814b5: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2c814ba: test   rax,rax
    0x2c814bd: je     2c814cd
    0x2c814bf: mov    rdi,rax
    0x2c814c2: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x2c814c7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c814cb: je     2c814e1
    0x2c814cd: add    ebp,0x1
    0x2c814d0: mov    rdi,rbx
    0x2c814d3: call   1e20d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::size() const@plt>
    0x2c814d8: cmp    ebp,eax
    0x2c814da: jb     2c814b0
    0x2c814dc: mov    ebp,0xffffffff
    0x2c814e1: mov    eax,ebp
    0x2c814e3: add    rsp,0x10
    0x2c814e7: pop    rbx
    0x2c814e8: pop    r14
    0x2c814ea: pop    rbp
    0x2c814eb: ret
    */
    xp2::unimplemented(0x2c81470);
}

// XP2 pending 0x2c814f0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2c814f0: push   rbp
    0x2c814f1: push   r14
    0x2c814f3: push   rbx
    0x2c814f4: sub    rsp,0x10
    0x2c814f8: mov    ebp,esi
    0x2c814fa: mov    rbx,rdi
    0x2c814fd: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2c81502: cmp    eax,ebp
    0x2c81504: jbe    2c81525
    0x2c81506: mov    rdi,rbx
    0x2c81509: mov    esi,ebp
    0x2c8150b: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2c81510: test   rax,rax
    0x2c81513: je     2c8155b
    0x2c81515: mov    rdi,rax
    0x2c81518: add    rsp,0x10
    0x2c8151c: pop    rbx
    0x2c8151d: pop    r14
    0x2c8151f: pop    rbp
    0x2c81520: jmp    1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x2c81525: lea    r14,[rsp+0x8]
    0x2c8152a: mov    rdi,r14
    0x2c8152d: mov    esi,ebp
    0x2c8152f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81534: mov    rdi,r14
    0x2c81537: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8153c: test   al,al
    0x2c8153e: je     2c8155b
    0x2c81540: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81544: mov    rdi,rbx
    0x2c81547: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2c8154c: test   rax,rax
    0x2c8154f: je     2c8155b
    0x2c81551: mov    rdi,rax
    0x2c81554: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x2c81559: jmp    2c81562
    0x2c8155b: lea    rax,[rip+0x17b7f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81562: add    rsp,0x10
    0x2c81566: pop    rbx
    0x2c81567: pop    r14
    0x2c81569: pop    rbp
    0x2c8156a: ret
    */
    xp2::unimplemented(0x2c814f0);
}

// XP2 pending 0x2c81570
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & kDefinitions, GameCore::ImprovementTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::ImprovementTypes">) {
    /* XP2 assembly
    0x2c81570: push   rbp
    0x2c81571: push   r14
    0x2c81573: push   rbx
    0x2c81574: sub    rsp,0x10
    0x2c81578: mov    ebp,esi
    0x2c8157a: mov    rbx,rdi
    0x2c8157d: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2c81582: cmp    eax,ebp
    0x2c81584: jbe    2c815a5
    0x2c81586: mov    rdi,rbx
    0x2c81589: mov    esi,ebp
    0x2c8158b: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x2c81590: test   rax,rax
    0x2c81593: je     2c815db
    0x2c81595: mov    rdi,rax
    0x2c81598: add    rsp,0x10
    0x2c8159c: pop    rbx
    0x2c8159d: pop    r14
    0x2c8159f: pop    rbp
    0x2c815a0: jmp    1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x2c815a5: lea    r14,[rsp+0x8]
    0x2c815aa: mov    rdi,r14
    0x2c815ad: mov    esi,ebp
    0x2c815af: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c815b4: mov    rdi,r14
    0x2c815b7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c815bc: test   al,al
    0x2c815be: je     2c815db
    0x2c815c0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c815c4: mov    rdi,rbx
    0x2c815c7: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2c815cc: test   rax,rax
    0x2c815cf: je     2c815db
    0x2c815d1: mov    rdi,rax
    0x2c815d4: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x2c815d9: jmp    2c815e2
    0x2c815db: lea    rax,[rip+0x17b770]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c815e2: add    rsp,0x10
    0x2c815e6: pop    rbx
    0x2c815e7: pop    r14
    0x2c815e9: pop    rbp
    0x2c815ea: ret
    */
    xp2::unimplemented(0x2c81570);
}

// XP2 pending 0x2c815f0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2c815f0: push   r14
    0x2c815f2: push   rbx
    0x2c815f3: push   rax
    0x2c815f4: mov    ebx,esi
    0x2c815f6: mov    r14,rdi
    0x2c815f9: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2c815fe: cmp    eax,ebx
    0x2c81600: jbe    2c81620
    0x2c81602: mov    rdi,r14
    0x2c81605: mov    esi,ebx
    0x2c81607: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c8160c: test   rax,rax
    0x2c8160f: je     2c8163e
    0x2c81611: mov    rdi,rax
    0x2c81614: add    rsp,0x8
    0x2c81618: pop    rbx
    0x2c81619: pop    r14
    0x2c8161b: jmp    1e71f50 <GameCore::Definition::Feature::GetTypeHash() const@plt>
    0x2c81620: mov    r14,rsp
    0x2c81623: mov    rdi,r14
    0x2c81626: mov    esi,ebx
    0x2c81628: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8162d: mov    rdi,r14
    0x2c81630: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81635: test   al,al
    0x2c81637: je     2c8163e
    0x2c81639: mov    eax,DWORD PTR [rsp]
    0x2c8163c: jmp    2c81643
    0x2c8163e: mov    eax,0xffffffff
    0x2c81643: add    rsp,0x8
    0x2c81647: pop    rbx
    0x2c81648: pop    r14
    0x2c8164a: ret
    */
    xp2::unimplemented(0x2c815f0);
}

// XP2 pending 0x2c81650
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2c81650: push   rbp
    0x2c81651: push   r14
    0x2c81653: push   rbx
    0x2c81654: sub    rsp,0x10
    0x2c81658: mov    ebp,esi
    0x2c8165a: mov    rbx,rdi
    0x2c8165d: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2c81662: cmp    eax,ebp
    0x2c81664: ja     2c816c1
    0x2c81666: lea    r14,[rsp+0x8]
    0x2c8166b: mov    rdi,r14
    0x2c8166e: mov    esi,ebp
    0x2c81670: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81675: mov    rdi,r14
    0x2c81678: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8167d: test   al,al
    0x2c8167f: je     2c816bc
    0x2c81681: mov    rdi,rbx
    0x2c81684: call   1ed1910 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::size() const@plt>
    0x2c81689: test   eax,eax
    0x2c8168b: je     2c816bc
    0x2c8168d: xor    ebp,ebp
    0x2c8168f: nop
    0x2c81690: mov    rdi,rbx
    0x2c81693: mov    esi,ebp
    0x2c81695: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c8169a: test   rax,rax
    0x2c8169d: je     2c816ad
    0x2c8169f: mov    rdi,rax
    0x2c816a2: call   1e71f50 <GameCore::Definition::Feature::GetTypeHash() const@plt>
    0x2c816a7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c816ab: je     2c816c1
    0x2c816ad: add    ebp,0x1
    0x2c816b0: mov    rdi,rbx
    0x2c816b3: call   1ed1910 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::size() const@plt>
    0x2c816b8: cmp    ebp,eax
    0x2c816ba: jb     2c81690
    0x2c816bc: mov    ebp,0xffffffff
    0x2c816c1: mov    eax,ebp
    0x2c816c3: add    rsp,0x10
    0x2c816c7: pop    rbx
    0x2c816c8: pop    r14
    0x2c816ca: pop    rbp
    0x2c816cb: ret
    */
    xp2::unimplemented(0x2c81650);
}

// XP2 pending 0x2c816d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2c816d0: push   rbp
    0x2c816d1: push   r14
    0x2c816d3: push   rbx
    0x2c816d4: sub    rsp,0x10
    0x2c816d8: mov    ebp,esi
    0x2c816da: mov    rbx,rdi
    0x2c816dd: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2c816e2: cmp    eax,ebp
    0x2c816e4: jbe    2c81705
    0x2c816e6: mov    rdi,rbx
    0x2c816e9: mov    esi,ebp
    0x2c816eb: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c816f0: test   rax,rax
    0x2c816f3: je     2c8173b
    0x2c816f5: mov    rdi,rax
    0x2c816f8: add    rsp,0x10
    0x2c816fc: pop    rbx
    0x2c816fd: pop    r14
    0x2c816ff: pop    rbp
    0x2c81700: jmp    1e5c220 <GameCore::Definition::Feature::GetTypeName() const@plt>
    0x2c81705: lea    r14,[rsp+0x8]
    0x2c8170a: mov    rdi,r14
    0x2c8170d: mov    esi,ebp
    0x2c8170f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81714: mov    rdi,r14
    0x2c81717: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8171c: test   al,al
    0x2c8171e: je     2c8173b
    0x2c81720: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81724: mov    rdi,rbx
    0x2c81727: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2c8172c: test   rax,rax
    0x2c8172f: je     2c8173b
    0x2c81731: mov    rdi,rax
    0x2c81734: call   1e5c220 <GameCore::Definition::Feature::GetTypeName() const@plt>
    0x2c81739: jmp    2c81742
    0x2c8173b: lea    rax,[rip+0x17b610]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81742: add    rsp,0x10
    0x2c81746: pop    rbx
    0x2c81747: pop    r14
    0x2c81749: pop    rbp
    0x2c8174a: ret
    */
    xp2::unimplemented(0x2c816d0);
}

// XP2 pending 0x2c81750
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>"> & kDefinitions, GameCore::FeatureTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::FeatureTypes">) {
    /* XP2 assembly
    0x2c81750: push   rbp
    0x2c81751: push   r14
    0x2c81753: push   rbx
    0x2c81754: sub    rsp,0x10
    0x2c81758: mov    ebp,esi
    0x2c8175a: mov    rbx,rdi
    0x2c8175d: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2c81762: cmp    eax,ebp
    0x2c81764: jbe    2c81785
    0x2c81766: mov    rdi,rbx
    0x2c81769: mov    esi,ebp
    0x2c8176b: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c81770: test   rax,rax
    0x2c81773: je     2c817bb
    0x2c81775: mov    rdi,rax
    0x2c81778: add    rsp,0x10
    0x2c8177c: pop    rbx
    0x2c8177d: pop    r14
    0x2c8177f: pop    rbp
    0x2c81780: jmp    1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c81785: lea    r14,[rsp+0x8]
    0x2c8178a: mov    rdi,r14
    0x2c8178d: mov    esi,ebp
    0x2c8178f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81794: mov    rdi,r14
    0x2c81797: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8179c: test   al,al
    0x2c8179e: je     2c817bb
    0x2c817a0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c817a4: mov    rdi,rbx
    0x2c817a7: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2c817ac: test   rax,rax
    0x2c817af: je     2c817bb
    0x2c817b1: mov    rdi,rax
    0x2c817b4: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c817b9: jmp    2c817c2
    0x2c817bb: lea    rax,[rip+0x17b590]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c817c2: add    rsp,0x10
    0x2c817c6: pop    rbx
    0x2c817c7: pop    r14
    0x2c817c9: pop    rbp
    0x2c817ca: ret
    */
    xp2::unimplemented(0x2c81750);
}

// XP2 pending 0x2c817d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x2c817d0: push   r14
    0x2c817d2: push   rbx
    0x2c817d3: push   rax
    0x2c817d4: mov    ebx,esi
    0x2c817d6: mov    r14,rdi
    0x2c817d9: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2c817de: cmp    eax,ebx
    0x2c817e0: jbe    2c81800
    0x2c817e2: mov    rdi,r14
    0x2c817e5: mov    esi,ebx
    0x2c817e7: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c817ec: test   rax,rax
    0x2c817ef: je     2c8181e
    0x2c817f1: mov    rdi,rax
    0x2c817f4: add    rsp,0x8
    0x2c817f8: pop    rbx
    0x2c817f9: pop    r14
    0x2c817fb: jmp    1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2c81800: mov    r14,rsp
    0x2c81803: mov    rdi,r14
    0x2c81806: mov    esi,ebx
    0x2c81808: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8180d: mov    rdi,r14
    0x2c81810: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81815: test   al,al
    0x2c81817: je     2c8181e
    0x2c81819: mov    eax,DWORD PTR [rsp]
    0x2c8181c: jmp    2c81823
    0x2c8181e: mov    eax,0xffffffff
    0x2c81823: add    rsp,0x8
    0x2c81827: pop    rbx
    0x2c81828: pop    r14
    0x2c8182a: ret
    */
    xp2::unimplemented(0x2c817d0);
}

// XP2 pending 0x2c81830
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x2c81830: push   rbp
    0x2c81831: push   r14
    0x2c81833: push   rbx
    0x2c81834: sub    rsp,0x10
    0x2c81838: mov    ebp,esi
    0x2c8183a: mov    rbx,rdi
    0x2c8183d: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2c81842: cmp    eax,ebp
    0x2c81844: ja     2c818a1
    0x2c81846: lea    r14,[rsp+0x8]
    0x2c8184b: mov    rdi,r14
    0x2c8184e: mov    esi,ebp
    0x2c81850: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81855: mov    rdi,r14
    0x2c81858: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8185d: test   al,al
    0x2c8185f: je     2c8189c
    0x2c81861: mov    rdi,rbx
    0x2c81864: call   1ee92d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::size() const@plt>
    0x2c81869: test   eax,eax
    0x2c8186b: je     2c8189c
    0x2c8186d: xor    ebp,ebp
    0x2c8186f: nop
    0x2c81870: mov    rdi,rbx
    0x2c81873: mov    esi,ebp
    0x2c81875: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c8187a: test   rax,rax
    0x2c8187d: je     2c8188d
    0x2c8187f: mov    rdi,rax
    0x2c81882: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2c81887: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8188b: je     2c818a1
    0x2c8188d: add    ebp,0x1
    0x2c81890: mov    rdi,rbx
    0x2c81893: call   1ee92d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::size() const@plt>
    0x2c81898: cmp    ebp,eax
    0x2c8189a: jb     2c81870
    0x2c8189c: mov    ebp,0xffffffff
    0x2c818a1: mov    eax,ebp
    0x2c818a3: add    rsp,0x10
    0x2c818a7: pop    rbx
    0x2c818a8: pop    r14
    0x2c818aa: pop    rbp
    0x2c818ab: ret
    */
    xp2::unimplemented(0x2c81830);
}

// XP2 pending 0x2c818b0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x2c818b0: push   rbp
    0x2c818b1: push   r14
    0x2c818b3: push   rbx
    0x2c818b4: sub    rsp,0x10
    0x2c818b8: mov    ebp,esi
    0x2c818ba: mov    rbx,rdi
    0x2c818bd: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2c818c2: cmp    eax,ebp
    0x2c818c4: jbe    2c818e5
    0x2c818c6: mov    rdi,rbx
    0x2c818c9: mov    esi,ebp
    0x2c818cb: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c818d0: test   rax,rax
    0x2c818d3: je     2c8191b
    0x2c818d5: mov    rdi,rax
    0x2c818d8: add    rsp,0x10
    0x2c818dc: pop    rbx
    0x2c818dd: pop    r14
    0x2c818df: pop    rbp
    0x2c818e0: jmp    1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x2c818e5: lea    r14,[rsp+0x8]
    0x2c818ea: mov    rdi,r14
    0x2c818ed: mov    esi,ebp
    0x2c818ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c818f4: mov    rdi,r14
    0x2c818f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c818fc: test   al,al
    0x2c818fe: je     2c8191b
    0x2c81900: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81904: mov    rdi,rbx
    0x2c81907: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c8190c: test   rax,rax
    0x2c8190f: je     2c8191b
    0x2c81911: mov    rdi,rax
    0x2c81914: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x2c81919: jmp    2c81922
    0x2c8191b: lea    rax,[rip+0x17b430]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81922: add    rsp,0x10
    0x2c81926: pop    rbx
    0x2c81927: pop    r14
    0x2c81929: pop    rbp
    0x2c8192a: ret
    */
    xp2::unimplemented(0x2c818b0);
}

// XP2 pending 0x2c81930
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & kDefinitions, GameCore::ResourceTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::ResourceTypes">) {
    /* XP2 assembly
    0x2c81930: push   rbp
    0x2c81931: push   r14
    0x2c81933: push   rbx
    0x2c81934: sub    rsp,0x10
    0x2c81938: mov    ebp,esi
    0x2c8193a: mov    rbx,rdi
    0x2c8193d: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2c81942: cmp    eax,ebp
    0x2c81944: jbe    2c81965
    0x2c81946: mov    rdi,rbx
    0x2c81949: mov    esi,ebp
    0x2c8194b: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c81950: test   rax,rax
    0x2c81953: je     2c8199b
    0x2c81955: mov    rdi,rax
    0x2c81958: add    rsp,0x10
    0x2c8195c: pop    rbx
    0x2c8195d: pop    r14
    0x2c8195f: pop    rbp
    0x2c81960: jmp    1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c81965: lea    r14,[rsp+0x8]
    0x2c8196a: mov    rdi,r14
    0x2c8196d: mov    esi,ebp
    0x2c8196f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81974: mov    rdi,r14
    0x2c81977: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8197c: test   al,al
    0x2c8197e: je     2c8199b
    0x2c81980: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81984: mov    rdi,rbx
    0x2c81987: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c8198c: test   rax,rax
    0x2c8198f: je     2c8199b
    0x2c81991: mov    rdi,rax
    0x2c81994: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c81999: jmp    2c819a2
    0x2c8199b: lea    rax,[rip+0x17b3b0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c819a2: add    rsp,0x10
    0x2c819a6: pop    rbx
    0x2c819a7: pop    r14
    0x2c819a9: pop    rbp
    0x2c819aa: ret
    */
    xp2::unimplemented(0x2c81930);
}

// XP2 pending 0x2c819b0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2c819b0: push   r14
    0x2c819b2: push   rbx
    0x2c819b3: push   rax
    0x2c819b4: mov    ebx,esi
    0x2c819b6: mov    r14,rdi
    0x2c819b9: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c819be: cmp    eax,ebx
    0x2c819c0: jbe    2c819e0
    0x2c819c2: mov    rdi,r14
    0x2c819c5: mov    esi,ebx
    0x2c819c7: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c819cc: test   rax,rax
    0x2c819cf: je     2c819fe
    0x2c819d1: mov    rdi,rax
    0x2c819d4: add    rsp,0x8
    0x2c819d8: pop    rbx
    0x2c819d9: pop    r14
    0x2c819db: jmp    1fb52a0 <GameCore::Definition::Yield::GetTypeHash() const@plt>
    0x2c819e0: mov    r14,rsp
    0x2c819e3: mov    rdi,r14
    0x2c819e6: mov    esi,ebx
    0x2c819e8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c819ed: mov    rdi,r14
    0x2c819f0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c819f5: test   al,al
    0x2c819f7: je     2c819fe
    0x2c819f9: mov    eax,DWORD PTR [rsp]
    0x2c819fc: jmp    2c81a03
    0x2c819fe: mov    eax,0xffffffff
    0x2c81a03: add    rsp,0x8
    0x2c81a07: pop    rbx
    0x2c81a08: pop    r14
    0x2c81a0a: ret
    */
    xp2::unimplemented(0x2c819b0);
}

// XP2 pending 0x2c81a10
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2c81a10: push   rbp
    0x2c81a11: push   r14
    0x2c81a13: push   rbx
    0x2c81a14: sub    rsp,0x10
    0x2c81a18: mov    ebp,esi
    0x2c81a1a: mov    rbx,rdi
    0x2c81a1d: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c81a22: cmp    eax,ebp
    0x2c81a24: ja     2c81a81
    0x2c81a26: lea    r14,[rsp+0x8]
    0x2c81a2b: mov    rdi,r14
    0x2c81a2e: mov    esi,ebp
    0x2c81a30: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81a35: mov    rdi,r14
    0x2c81a38: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81a3d: test   al,al
    0x2c81a3f: je     2c81a7c
    0x2c81a41: mov    rdi,rbx
    0x2c81a44: call   1fb3650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::size() const@plt>
    0x2c81a49: test   eax,eax
    0x2c81a4b: je     2c81a7c
    0x2c81a4d: xor    ebp,ebp
    0x2c81a4f: nop
    0x2c81a50: mov    rdi,rbx
    0x2c81a53: mov    esi,ebp
    0x2c81a55: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c81a5a: test   rax,rax
    0x2c81a5d: je     2c81a6d
    0x2c81a5f: mov    rdi,rax
    0x2c81a62: call   1fb52a0 <GameCore::Definition::Yield::GetTypeHash() const@plt>
    0x2c81a67: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c81a6b: je     2c81a81
    0x2c81a6d: add    ebp,0x1
    0x2c81a70: mov    rdi,rbx
    0x2c81a73: call   1fb3650 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::size() const@plt>
    0x2c81a78: cmp    ebp,eax
    0x2c81a7a: jb     2c81a50
    0x2c81a7c: mov    ebp,0xffffffff
    0x2c81a81: mov    eax,ebp
    0x2c81a83: add    rsp,0x10
    0x2c81a87: pop    rbx
    0x2c81a88: pop    r14
    0x2c81a8a: pop    rbp
    0x2c81a8b: ret
    */
    xp2::unimplemented(0x2c81a10);
}

// XP2 pending 0x2c81a90
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2c81a90: push   rbp
    0x2c81a91: push   r14
    0x2c81a93: push   rbx
    0x2c81a94: sub    rsp,0x10
    0x2c81a98: mov    ebp,esi
    0x2c81a9a: mov    rbx,rdi
    0x2c81a9d: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c81aa2: cmp    eax,ebp
    0x2c81aa4: jbe    2c81ac5
    0x2c81aa6: mov    rdi,rbx
    0x2c81aa9: mov    esi,ebp
    0x2c81aab: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c81ab0: test   rax,rax
    0x2c81ab3: je     2c81afb
    0x2c81ab5: mov    rdi,rax
    0x2c81ab8: add    rsp,0x10
    0x2c81abc: pop    rbx
    0x2c81abd: pop    r14
    0x2c81abf: pop    rbp
    0x2c81ac0: jmp    1f5b530 <GameCore::Definition::Yield::GetTypeName() const@plt>
    0x2c81ac5: lea    r14,[rsp+0x8]
    0x2c81aca: mov    rdi,r14
    0x2c81acd: mov    esi,ebp
    0x2c81acf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81ad4: mov    rdi,r14
    0x2c81ad7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81adc: test   al,al
    0x2c81ade: je     2c81afb
    0x2c81ae0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81ae4: mov    rdi,rbx
    0x2c81ae7: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x2c81aec: test   rax,rax
    0x2c81aef: je     2c81afb
    0x2c81af1: mov    rdi,rax
    0x2c81af4: call   1f5b530 <GameCore::Definition::Yield::GetTypeName() const@plt>
    0x2c81af9: jmp    2c81b02
    0x2c81afb: lea    rax,[rip+0x17b250]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81b02: add    rsp,0x10
    0x2c81b06: pop    rbx
    0x2c81b07: pop    r14
    0x2c81b09: pop    rbp
    0x2c81b0a: ret
    */
    xp2::unimplemented(0x2c81a90);
}

// XP2 pending 0x2c81b10
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & kDefinitions, GameCore::YieldTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::YieldTypes">) {
    /* XP2 assembly
    0x2c81b10: push   rbp
    0x2c81b11: push   r14
    0x2c81b13: push   rbx
    0x2c81b14: sub    rsp,0x10
    0x2c81b18: mov    ebp,esi
    0x2c81b1a: mov    rbx,rdi
    0x2c81b1d: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2c81b22: cmp    eax,ebp
    0x2c81b24: jbe    2c81b45
    0x2c81b26: mov    rdi,rbx
    0x2c81b29: mov    esi,ebp
    0x2c81b2b: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c81b30: test   rax,rax
    0x2c81b33: je     2c81b7b
    0x2c81b35: mov    rdi,rax
    0x2c81b38: add    rsp,0x10
    0x2c81b3c: pop    rbx
    0x2c81b3d: pop    r14
    0x2c81b3f: pop    rbp
    0x2c81b40: jmp    1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c81b45: lea    r14,[rsp+0x8]
    0x2c81b4a: mov    rdi,r14
    0x2c81b4d: mov    esi,ebp
    0x2c81b4f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81b54: mov    rdi,r14
    0x2c81b57: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81b5c: test   al,al
    0x2c81b5e: je     2c81b7b
    0x2c81b60: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81b64: mov    rdi,rbx
    0x2c81b67: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x2c81b6c: test   rax,rax
    0x2c81b6f: je     2c81b7b
    0x2c81b71: mov    rdi,rax
    0x2c81b74: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c81b79: jmp    2c81b82
    0x2c81b7b: lea    rax,[rip+0x17b1d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81b82: add    rsp,0x10
    0x2c81b86: pop    rbx
    0x2c81b87: pop    r14
    0x2c81b89: pop    rbp
    0x2c81b8a: ret
    */
    xp2::unimplemented(0x2c81b10);
}

// XP2 pending 0x2c81b90
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2c81b90: push   r14
    0x2c81b92: push   rbx
    0x2c81b93: push   rax
    0x2c81b94: mov    ebx,esi
    0x2c81b96: mov    r14,rdi
    0x2c81b99: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c81b9e: cmp    eax,ebx
    0x2c81ba0: jbe    2c81bc0
    0x2c81ba2: mov    rdi,r14
    0x2c81ba5: mov    esi,ebx
    0x2c81ba7: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c81bac: test   rax,rax
    0x2c81baf: je     2c81bde
    0x2c81bb1: mov    rdi,rax
    0x2c81bb4: add    rsp,0x8
    0x2c81bb8: pop    rbx
    0x2c81bb9: pop    r14
    0x2c81bbb: jmp    1f40060 <GameCore::Definition::Policy::GetTypeHash() const@plt>
    0x2c81bc0: mov    r14,rsp
    0x2c81bc3: mov    rdi,r14
    0x2c81bc6: mov    esi,ebx
    0x2c81bc8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81bcd: mov    rdi,r14
    0x2c81bd0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81bd5: test   al,al
    0x2c81bd7: je     2c81bde
    0x2c81bd9: mov    eax,DWORD PTR [rsp]
    0x2c81bdc: jmp    2c81be3
    0x2c81bde: mov    eax,0xffffffff
    0x2c81be3: add    rsp,0x8
    0x2c81be7: pop    rbx
    0x2c81be8: pop    r14
    0x2c81bea: ret
    */
    xp2::unimplemented(0x2c81b90);
}

// XP2 pending 0x2c81bf0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2c81bf0: push   rbp
    0x2c81bf1: push   r14
    0x2c81bf3: push   rbx
    0x2c81bf4: sub    rsp,0x10
    0x2c81bf8: mov    ebp,esi
    0x2c81bfa: mov    rbx,rdi
    0x2c81bfd: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c81c02: cmp    eax,ebp
    0x2c81c04: ja     2c81c61
    0x2c81c06: lea    r14,[rsp+0x8]
    0x2c81c0b: mov    rdi,r14
    0x2c81c0e: mov    esi,ebp
    0x2c81c10: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81c15: mov    rdi,r14
    0x2c81c18: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81c1d: test   al,al
    0x2c81c1f: je     2c81c5c
    0x2c81c21: mov    rdi,rbx
    0x2c81c24: call   1e6b900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::size() const@plt>
    0x2c81c29: test   eax,eax
    0x2c81c2b: je     2c81c5c
    0x2c81c2d: xor    ebp,ebp
    0x2c81c2f: nop
    0x2c81c30: mov    rdi,rbx
    0x2c81c33: mov    esi,ebp
    0x2c81c35: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c81c3a: test   rax,rax
    0x2c81c3d: je     2c81c4d
    0x2c81c3f: mov    rdi,rax
    0x2c81c42: call   1f40060 <GameCore::Definition::Policy::GetTypeHash() const@plt>
    0x2c81c47: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c81c4b: je     2c81c61
    0x2c81c4d: add    ebp,0x1
    0x2c81c50: mov    rdi,rbx
    0x2c81c53: call   1e6b900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::size() const@plt>
    0x2c81c58: cmp    ebp,eax
    0x2c81c5a: jb     2c81c30
    0x2c81c5c: mov    ebp,0xffffffff
    0x2c81c61: mov    eax,ebp
    0x2c81c63: add    rsp,0x10
    0x2c81c67: pop    rbx
    0x2c81c68: pop    r14
    0x2c81c6a: pop    rbp
    0x2c81c6b: ret
    */
    xp2::unimplemented(0x2c81bf0);
}

// XP2 pending 0x2c81c70
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2c81c70: push   rbp
    0x2c81c71: push   r14
    0x2c81c73: push   rbx
    0x2c81c74: sub    rsp,0x10
    0x2c81c78: mov    ebp,esi
    0x2c81c7a: mov    rbx,rdi
    0x2c81c7d: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c81c82: cmp    eax,ebp
    0x2c81c84: jbe    2c81ca5
    0x2c81c86: mov    rdi,rbx
    0x2c81c89: mov    esi,ebp
    0x2c81c8b: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c81c90: test   rax,rax
    0x2c81c93: je     2c81cdb
    0x2c81c95: mov    rdi,rax
    0x2c81c98: add    rsp,0x10
    0x2c81c9c: pop    rbx
    0x2c81c9d: pop    r14
    0x2c81c9f: pop    rbp
    0x2c81ca0: jmp    1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x2c81ca5: lea    r14,[rsp+0x8]
    0x2c81caa: mov    rdi,r14
    0x2c81cad: mov    esi,ebp
    0x2c81caf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81cb4: mov    rdi,r14
    0x2c81cb7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81cbc: test   al,al
    0x2c81cbe: je     2c81cdb
    0x2c81cc0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81cc4: mov    rdi,rbx
    0x2c81cc7: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c81ccc: test   rax,rax
    0x2c81ccf: je     2c81cdb
    0x2c81cd1: mov    rdi,rax
    0x2c81cd4: call   1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x2c81cd9: jmp    2c81ce2
    0x2c81cdb: lea    rax,[rip+0x17b070]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81ce2: add    rsp,0x10
    0x2c81ce6: pop    rbx
    0x2c81ce7: pop    r14
    0x2c81ce9: pop    rbp
    0x2c81cea: ret
    */
    xp2::unimplemented(0x2c81c70);
}

// XP2 pending 0x2c81cf0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & kDefinitions, GameCore::PolicyTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::PolicyTypes">) {
    /* XP2 assembly
    0x2c81cf0: push   rbp
    0x2c81cf1: push   r14
    0x2c81cf3: push   rbx
    0x2c81cf4: sub    rsp,0x10
    0x2c81cf8: mov    ebp,esi
    0x2c81cfa: mov    rbx,rdi
    0x2c81cfd: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c81d02: cmp    eax,ebp
    0x2c81d04: jbe    2c81d25
    0x2c81d06: mov    rdi,rbx
    0x2c81d09: mov    esi,ebp
    0x2c81d0b: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c81d10: test   rax,rax
    0x2c81d13: je     2c81d5b
    0x2c81d15: mov    rdi,rax
    0x2c81d18: add    rsp,0x10
    0x2c81d1c: pop    rbx
    0x2c81d1d: pop    r14
    0x2c81d1f: pop    rbp
    0x2c81d20: jmp    1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c81d25: lea    r14,[rsp+0x8]
    0x2c81d2a: mov    rdi,r14
    0x2c81d2d: mov    esi,ebp
    0x2c81d2f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81d34: mov    rdi,r14
    0x2c81d37: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81d3c: test   al,al
    0x2c81d3e: je     2c81d5b
    0x2c81d40: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81d44: mov    rdi,rbx
    0x2c81d47: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c81d4c: test   rax,rax
    0x2c81d4f: je     2c81d5b
    0x2c81d51: mov    rdi,rax
    0x2c81d54: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c81d59: jmp    2c81d62
    0x2c81d5b: lea    rax,[rip+0x17aff0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81d62: add    rsp,0x10
    0x2c81d66: pop    rbx
    0x2c81d67: pop    r14
    0x2c81d69: pop    rbp
    0x2c81d6a: ret
    */
    xp2::unimplemented(0x2c81cf0);
}

// XP2 pending 0x2c81d70
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2c81d70: push   r14
    0x2c81d72: push   rbx
    0x2c81d73: push   rax
    0x2c81d74: mov    ebx,esi
    0x2c81d76: mov    r14,rdi
    0x2c81d79: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x2c81d7e: cmp    eax,ebx
    0x2c81d80: jbe    2c81da0
    0x2c81d82: mov    rdi,r14
    0x2c81d85: mov    esi,ebx
    0x2c81d87: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c81d8c: test   rax,rax
    0x2c81d8f: je     2c81dbe
    0x2c81d91: mov    rdi,rax
    0x2c81d94: add    rsp,0x8
    0x2c81d98: pop    rbx
    0x2c81d99: pop    r14
    0x2c81d9b: jmp    1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x2c81da0: mov    r14,rsp
    0x2c81da3: mov    rdi,r14
    0x2c81da6: mov    esi,ebx
    0x2c81da8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81dad: mov    rdi,r14
    0x2c81db0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81db5: test   al,al
    0x2c81db7: je     2c81dbe
    0x2c81db9: mov    eax,DWORD PTR [rsp]
    0x2c81dbc: jmp    2c81dc3
    0x2c81dbe: mov    eax,0xffffffff
    0x2c81dc3: add    rsp,0x8
    0x2c81dc7: pop    rbx
    0x2c81dc8: pop    r14
    0x2c81dca: ret
    */
    xp2::unimplemented(0x2c81d70);
}

// XP2 pending 0x2c81dd0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2c81dd0: push   rbp
    0x2c81dd1: push   r14
    0x2c81dd3: push   rbx
    0x2c81dd4: sub    rsp,0x10
    0x2c81dd8: mov    ebp,esi
    0x2c81dda: mov    rbx,rdi
    0x2c81ddd: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x2c81de2: cmp    eax,ebp
    0x2c81de4: ja     2c81e41
    0x2c81de6: lea    r14,[rsp+0x8]
    0x2c81deb: mov    rdi,r14
    0x2c81dee: mov    esi,ebp
    0x2c81df0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81df5: mov    rdi,r14
    0x2c81df8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81dfd: test   al,al
    0x2c81dff: je     2c81e3c
    0x2c81e01: mov    rdi,rbx
    0x2c81e04: call   1f45470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::size() const@plt>
    0x2c81e09: test   eax,eax
    0x2c81e0b: je     2c81e3c
    0x2c81e0d: xor    ebp,ebp
    0x2c81e0f: nop
    0x2c81e10: mov    rdi,rbx
    0x2c81e13: mov    esi,ebp
    0x2c81e15: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c81e1a: test   rax,rax
    0x2c81e1d: je     2c81e2d
    0x2c81e1f: mov    rdi,rax
    0x2c81e22: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x2c81e27: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c81e2b: je     2c81e41
    0x2c81e2d: add    ebp,0x1
    0x2c81e30: mov    rdi,rbx
    0x2c81e33: call   1f45470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::size() const@plt>
    0x2c81e38: cmp    ebp,eax
    0x2c81e3a: jb     2c81e10
    0x2c81e3c: mov    ebp,0xffffffff
    0x2c81e41: mov    eax,ebp
    0x2c81e43: add    rsp,0x10
    0x2c81e47: pop    rbx
    0x2c81e48: pop    r14
    0x2c81e4a: pop    rbp
    0x2c81e4b: ret
    */
    xp2::unimplemented(0x2c81dd0);
}

// XP2 pending 0x2c81e50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2c81e50: push   rbp
    0x2c81e51: push   r14
    0x2c81e53: push   rbx
    0x2c81e54: sub    rsp,0x10
    0x2c81e58: mov    ebp,esi
    0x2c81e5a: mov    rbx,rdi
    0x2c81e5d: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x2c81e62: cmp    eax,ebp
    0x2c81e64: jbe    2c81e85
    0x2c81e66: mov    rdi,rbx
    0x2c81e69: mov    esi,ebp
    0x2c81e6b: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c81e70: test   rax,rax
    0x2c81e73: je     2c81ebb
    0x2c81e75: mov    rdi,rax
    0x2c81e78: add    rsp,0x10
    0x2c81e7c: pop    rbx
    0x2c81e7d: pop    r14
    0x2c81e7f: pop    rbp
    0x2c81e80: jmp    1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x2c81e85: lea    r14,[rsp+0x8]
    0x2c81e8a: mov    rdi,r14
    0x2c81e8d: mov    esi,ebp
    0x2c81e8f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81e94: mov    rdi,r14
    0x2c81e97: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81e9c: test   al,al
    0x2c81e9e: je     2c81ebb
    0x2c81ea0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81ea4: mov    rdi,rbx
    0x2c81ea7: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2c81eac: test   rax,rax
    0x2c81eaf: je     2c81ebb
    0x2c81eb1: mov    rdi,rax
    0x2c81eb4: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x2c81eb9: jmp    2c81ec2
    0x2c81ebb: lea    rax,[rip+0x17ae90]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81ec2: add    rsp,0x10
    0x2c81ec6: pop    rbx
    0x2c81ec7: pop    r14
    0x2c81ec9: pop    rbp
    0x2c81eca: ret
    */
    xp2::unimplemented(0x2c81e50);
}

// XP2 pending 0x2c81ed0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & kDefinitions, GameCore::DistrictTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::DistrictTypes">) {
    /* XP2 assembly
    0x2c81ed0: push   rbp
    0x2c81ed1: push   r14
    0x2c81ed3: push   rbx
    0x2c81ed4: sub    rsp,0x10
    0x2c81ed8: mov    ebp,esi
    0x2c81eda: mov    rbx,rdi
    0x2c81edd: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x2c81ee2: cmp    eax,ebp
    0x2c81ee4: jbe    2c81f05
    0x2c81ee6: mov    rdi,rbx
    0x2c81ee9: mov    esi,ebp
    0x2c81eeb: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c81ef0: test   rax,rax
    0x2c81ef3: je     2c81f3b
    0x2c81ef5: mov    rdi,rax
    0x2c81ef8: add    rsp,0x10
    0x2c81efc: pop    rbx
    0x2c81efd: pop    r14
    0x2c81eff: pop    rbp
    0x2c81f00: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c81f05: lea    r14,[rsp+0x8]
    0x2c81f0a: mov    rdi,r14
    0x2c81f0d: mov    esi,ebp
    0x2c81f0f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81f14: mov    rdi,r14
    0x2c81f17: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81f1c: test   al,al
    0x2c81f1e: je     2c81f3b
    0x2c81f20: mov    esi,DWORD PTR [rsp+0x8]
    0x2c81f24: mov    rdi,rbx
    0x2c81f27: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2c81f2c: test   rax,rax
    0x2c81f2f: je     2c81f3b
    0x2c81f31: mov    rdi,rax
    0x2c81f34: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c81f39: jmp    2c81f42
    0x2c81f3b: lea    rax,[rip+0x17ae10]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c81f42: add    rsp,0x10
    0x2c81f46: pop    rbx
    0x2c81f47: pop    r14
    0x2c81f49: pop    rbp
    0x2c81f4a: ret
    */
    xp2::unimplemented(0x2c81ed0);
}

// XP2 pending 0x2c81f50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">) {
    /* XP2 assembly
    0x2c81f50: push   r14
    0x2c81f52: push   rbx
    0x2c81f53: push   rax
    0x2c81f54: mov    ebx,esi
    0x2c81f56: mov    r14,rdi
    0x2c81f59: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2c81f5e: cmp    eax,ebx
    0x2c81f60: jbe    2c81f80
    0x2c81f62: mov    rdi,r14
    0x2c81f65: mov    esi,ebx
    0x2c81f67: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c81f6c: test   rax,rax
    0x2c81f6f: je     2c81f9e
    0x2c81f71: mov    rdi,rax
    0x2c81f74: add    rsp,0x8
    0x2c81f78: pop    rbx
    0x2c81f79: pop    r14
    0x2c81f7b: jmp    1f59940 <GameCore::Definition::Terrain::GetTypeHash() const@plt>
    0x2c81f80: mov    r14,rsp
    0x2c81f83: mov    rdi,r14
    0x2c81f86: mov    esi,ebx
    0x2c81f88: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81f8d: mov    rdi,r14
    0x2c81f90: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81f95: test   al,al
    0x2c81f97: je     2c81f9e
    0x2c81f99: mov    eax,DWORD PTR [rsp]
    0x2c81f9c: jmp    2c81fa3
    0x2c81f9e: mov    eax,0xffffffff
    0x2c81fa3: add    rsp,0x8
    0x2c81fa7: pop    rbx
    0x2c81fa8: pop    r14
    0x2c81faa: ret
    */
    xp2::unimplemented(0x2c81f50);
}

// XP2 pending 0x2c81fb0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">) {
    /* XP2 assembly
    0x2c81fb0: push   rbp
    0x2c81fb1: push   r14
    0x2c81fb3: push   rbx
    0x2c81fb4: sub    rsp,0x10
    0x2c81fb8: mov    ebp,esi
    0x2c81fba: mov    rbx,rdi
    0x2c81fbd: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2c81fc2: cmp    eax,ebp
    0x2c81fc4: ja     2c82021
    0x2c81fc6: lea    r14,[rsp+0x8]
    0x2c81fcb: mov    rdi,r14
    0x2c81fce: mov    esi,ebp
    0x2c81fd0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c81fd5: mov    rdi,r14
    0x2c81fd8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c81fdd: test   al,al
    0x2c81fdf: je     2c8201c
    0x2c81fe1: mov    rdi,rbx
    0x2c81fe4: call   1f69c40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::size() const@plt>
    0x2c81fe9: test   eax,eax
    0x2c81feb: je     2c8201c
    0x2c81fed: xor    ebp,ebp
    0x2c81fef: nop
    0x2c81ff0: mov    rdi,rbx
    0x2c81ff3: mov    esi,ebp
    0x2c81ff5: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c81ffa: test   rax,rax
    0x2c81ffd: je     2c8200d
    0x2c81fff: mov    rdi,rax
    0x2c82002: call   1f59940 <GameCore::Definition::Terrain::GetTypeHash() const@plt>
    0x2c82007: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8200b: je     2c82021
    0x2c8200d: add    ebp,0x1
    0x2c82010: mov    rdi,rbx
    0x2c82013: call   1f69c40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::size() const@plt>
    0x2c82018: cmp    ebp,eax
    0x2c8201a: jb     2c81ff0
    0x2c8201c: mov    ebp,0xffffffff
    0x2c82021: mov    eax,ebp
    0x2c82023: add    rsp,0x10
    0x2c82027: pop    rbx
    0x2c82028: pop    r14
    0x2c8202a: pop    rbp
    0x2c8202b: ret
    */
    xp2::unimplemented(0x2c81fb0);
}

// XP2 pending 0x2c82030
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">) {
    /* XP2 assembly
    0x2c82030: push   rbp
    0x2c82031: push   r14
    0x2c82033: push   rbx
    0x2c82034: sub    rsp,0x10
    0x2c82038: mov    ebp,esi
    0x2c8203a: mov    rbx,rdi
    0x2c8203d: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2c82042: cmp    eax,ebp
    0x2c82044: jbe    2c82065
    0x2c82046: mov    rdi,rbx
    0x2c82049: mov    esi,ebp
    0x2c8204b: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c82050: test   rax,rax
    0x2c82053: je     2c8209b
    0x2c82055: mov    rdi,rax
    0x2c82058: add    rsp,0x10
    0x2c8205c: pop    rbx
    0x2c8205d: pop    r14
    0x2c8205f: pop    rbp
    0x2c82060: jmp    1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x2c82065: lea    r14,[rsp+0x8]
    0x2c8206a: mov    rdi,r14
    0x2c8206d: mov    esi,ebp
    0x2c8206f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82074: mov    rdi,r14
    0x2c82077: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8207c: test   al,al
    0x2c8207e: je     2c8209b
    0x2c82080: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82084: mov    rdi,rbx
    0x2c82087: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2c8208c: test   rax,rax
    0x2c8208f: je     2c8209b
    0x2c82091: mov    rdi,rax
    0x2c82094: call   1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x2c82099: jmp    2c820a2
    0x2c8209b: lea    rax,[rip+0x17acb0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c820a2: add    rsp,0x10
    0x2c820a6: pop    rbx
    0x2c820a7: pop    r14
    0x2c820a9: pop    rbp
    0x2c820aa: ret
    */
    xp2::unimplemented(0x2c82030);
}

// XP2 pending 0x2c820b0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & kDefinitions, GameCore::TerrainTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::TerrainTypes">) {
    /* XP2 assembly
    0x2c820b0: push   rbp
    0x2c820b1: push   r14
    0x2c820b3: push   rbx
    0x2c820b4: sub    rsp,0x10
    0x2c820b8: mov    ebp,esi
    0x2c820ba: mov    rbx,rdi
    0x2c820bd: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2c820c2: cmp    eax,ebp
    0x2c820c4: jbe    2c820e5
    0x2c820c6: mov    rdi,rbx
    0x2c820c9: mov    esi,ebp
    0x2c820cb: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c820d0: test   rax,rax
    0x2c820d3: je     2c8211b
    0x2c820d5: mov    rdi,rax
    0x2c820d8: add    rsp,0x10
    0x2c820dc: pop    rbx
    0x2c820dd: pop    r14
    0x2c820df: pop    rbp
    0x2c820e0: jmp    1e36450 <GameCore::Definition::Terrain::GetName() const@plt>
    0x2c820e5: lea    r14,[rsp+0x8]
    0x2c820ea: mov    rdi,r14
    0x2c820ed: mov    esi,ebp
    0x2c820ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c820f4: mov    rdi,r14
    0x2c820f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c820fc: test   al,al
    0x2c820fe: je     2c8211b
    0x2c82100: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82104: mov    rdi,rbx
    0x2c82107: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2c8210c: test   rax,rax
    0x2c8210f: je     2c8211b
    0x2c82111: mov    rdi,rax
    0x2c82114: call   1e36450 <GameCore::Definition::Terrain::GetName() const@plt>
    0x2c82119: jmp    2c82122
    0x2c8211b: lea    rax,[rip+0x17ac30]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82122: add    rsp,0x10
    0x2c82126: pop    rbx
    0x2c82127: pop    r14
    0x2c82129: pop    rbp
    0x2c8212a: ret
    */
    xp2::unimplemented(0x2c820b0);
}

// XP2 pending 0x2c82130
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">) {
    /* XP2 assembly
    0x2c82130: push   r14
    0x2c82132: push   rbx
    0x2c82133: push   rax
    0x2c82134: mov    ebx,esi
    0x2c82136: mov    r14,rdi
    0x2c82139: call   1fa38f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::GetCount() const@plt>
    0x2c8213e: cmp    eax,ebx
    0x2c82140: jbe    2c82160
    0x2c82142: mov    rdi,r14
    0x2c82145: mov    esi,ebx
    0x2c82147: call   1e6aaf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::At(unsigned int) const@plt>
    0x2c8214c: test   rax,rax
    0x2c8214f: je     2c8217e
    0x2c82151: mov    rdi,rax
    0x2c82154: add    rsp,0x8
    0x2c82158: pop    rbx
    0x2c82159: pop    r14
    0x2c8215b: jmp    1e6cfc0 <GameCore::Definition::TerrainClass::GetTypeHash() const@plt>
    0x2c82160: mov    r14,rsp
    0x2c82163: mov    rdi,r14
    0x2c82166: mov    esi,ebx
    0x2c82168: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8216d: mov    rdi,r14
    0x2c82170: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82175: test   al,al
    0x2c82177: je     2c8217e
    0x2c82179: mov    eax,DWORD PTR [rsp]
    0x2c8217c: jmp    2c82183
    0x2c8217e: mov    eax,0xffffffff
    0x2c82183: add    rsp,0x8
    0x2c82187: pop    rbx
    0x2c82188: pop    r14
    0x2c8218a: ret
    */
    xp2::unimplemented(0x2c82130);
}

// XP2 pending 0x2c82190
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">) {
    /* XP2 assembly
    0x2c82190: push   rbp
    0x2c82191: push   r14
    0x2c82193: push   rbx
    0x2c82194: sub    rsp,0x10
    0x2c82198: mov    ebp,esi
    0x2c8219a: mov    rbx,rdi
    0x2c8219d: call   1fa38f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::GetCount() const@plt>
    0x2c821a2: cmp    eax,ebp
    0x2c821a4: ja     2c82201
    0x2c821a6: lea    r14,[rsp+0x8]
    0x2c821ab: mov    rdi,r14
    0x2c821ae: mov    esi,ebp
    0x2c821b0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c821b5: mov    rdi,r14
    0x2c821b8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c821bd: test   al,al
    0x2c821bf: je     2c821fc
    0x2c821c1: mov    rdi,rbx
    0x2c821c4: call   1f74350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::size() const@plt>
    0x2c821c9: test   eax,eax
    0x2c821cb: je     2c821fc
    0x2c821cd: xor    ebp,ebp
    0x2c821cf: nop
    0x2c821d0: mov    rdi,rbx
    0x2c821d3: mov    esi,ebp
    0x2c821d5: call   1e6aaf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::At(unsigned int) const@plt>
    0x2c821da: test   rax,rax
    0x2c821dd: je     2c821ed
    0x2c821df: mov    rdi,rax
    0x2c821e2: call   1e6cfc0 <GameCore::Definition::TerrainClass::GetTypeHash() const@plt>
    0x2c821e7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c821eb: je     2c82201
    0x2c821ed: add    ebp,0x1
    0x2c821f0: mov    rdi,rbx
    0x2c821f3: call   1f74350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::size() const@plt>
    0x2c821f8: cmp    ebp,eax
    0x2c821fa: jb     2c821d0
    0x2c821fc: mov    ebp,0xffffffff
    0x2c82201: mov    eax,ebp
    0x2c82203: add    rsp,0x10
    0x2c82207: pop    rbx
    0x2c82208: pop    r14
    0x2c8220a: pop    rbp
    0x2c8220b: ret
    */
    xp2::unimplemented(0x2c82190);
}

// XP2 pending 0x2c82210
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">) {
    /* XP2 assembly
    0x2c82210: push   rbp
    0x2c82211: push   r14
    0x2c82213: push   rbx
    0x2c82214: sub    rsp,0x10
    0x2c82218: mov    ebp,esi
    0x2c8221a: mov    rbx,rdi
    0x2c8221d: call   1fa38f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::GetCount() const@plt>
    0x2c82222: cmp    eax,ebp
    0x2c82224: jbe    2c82245
    0x2c82226: mov    rdi,rbx
    0x2c82229: mov    esi,ebp
    0x2c8222b: call   1e6aaf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::At(unsigned int) const@plt>
    0x2c82230: test   rax,rax
    0x2c82233: je     2c8227b
    0x2c82235: mov    rdi,rax
    0x2c82238: add    rsp,0x10
    0x2c8223c: pop    rbx
    0x2c8223d: pop    r14
    0x2c8223f: pop    rbp
    0x2c82240: jmp    1f163c0 <GameCore::Definition::TerrainClass::GetTypeName() const@plt>
    0x2c82245: lea    r14,[rsp+0x8]
    0x2c8224a: mov    rdi,r14
    0x2c8224d: mov    esi,ebp
    0x2c8224f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82254: mov    rdi,r14
    0x2c82257: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8225c: test   al,al
    0x2c8225e: je     2c8227b
    0x2c82260: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82264: mov    rdi,rbx
    0x2c82267: call   1f3b520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::Find(unsigned int) const@plt>
    0x2c8226c: test   rax,rax
    0x2c8226f: je     2c8227b
    0x2c82271: mov    rdi,rax
    0x2c82274: call   1f163c0 <GameCore::Definition::TerrainClass::GetTypeName() const@plt>
    0x2c82279: jmp    2c82282
    0x2c8227b: lea    rax,[rip+0x17aad0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82282: add    rsp,0x10
    0x2c82286: pop    rbx
    0x2c82287: pop    r14
    0x2c82289: pop    rbp
    0x2c8228a: ret
    */
    xp2::unimplemented(0x2c82210);
}

// XP2 pending 0x2c82290
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & kDefinitions, GameCore::TerrainClassTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::TerrainClassTypes">) {
    /* XP2 assembly
    0x2c82290: push   rbp
    0x2c82291: push   r14
    0x2c82293: push   rbx
    0x2c82294: sub    rsp,0x10
    0x2c82298: mov    ebp,esi
    0x2c8229a: mov    rbx,rdi
    0x2c8229d: call   1fa38f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::GetCount() const@plt>
    0x2c822a2: cmp    eax,ebp
    0x2c822a4: jbe    2c822c5
    0x2c822a6: mov    rdi,rbx
    0x2c822a9: mov    esi,ebp
    0x2c822ab: call   1e6aaf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::At(unsigned int) const@plt>
    0x2c822b0: test   rax,rax
    0x2c822b3: je     2c822fb
    0x2c822b5: mov    rdi,rax
    0x2c822b8: add    rsp,0x10
    0x2c822bc: pop    rbx
    0x2c822bd: pop    r14
    0x2c822bf: pop    rbp
    0x2c822c0: jmp    1e883a0 <GameCore::Definition::TerrainClass::GetName() const@plt>
    0x2c822c5: lea    r14,[rsp+0x8]
    0x2c822ca: mov    rdi,r14
    0x2c822cd: mov    esi,ebp
    0x2c822cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c822d4: mov    rdi,r14
    0x2c822d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c822dc: test   al,al
    0x2c822de: je     2c822fb
    0x2c822e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c822e4: mov    rdi,rbx
    0x2c822e7: call   1f3b520 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::Find(unsigned int) const@plt>
    0x2c822ec: test   rax,rax
    0x2c822ef: je     2c822fb
    0x2c822f1: mov    rdi,rax
    0x2c822f4: call   1e883a0 <GameCore::Definition::TerrainClass::GetName() const@plt>
    0x2c822f9: jmp    2c82302
    0x2c822fb: lea    rax,[rip+0x17aa50]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82302: add    rsp,0x10
    0x2c82306: pop    rbx
    0x2c82307: pop    r14
    0x2c82309: pop    rbp
    0x2c8230a: ret
    */
    xp2::unimplemented(0x2c82290);
}

// XP2 pending 0x2c82310
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2c82310: push   r14
    0x2c82312: push   rbx
    0x2c82313: push   rax
    0x2c82314: mov    ebx,esi
    0x2c82316: mov    r14,rdi
    0x2c82319: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x2c8231e: cmp    eax,ebx
    0x2c82320: jbe    2c82340
    0x2c82322: mov    rdi,r14
    0x2c82325: mov    esi,ebx
    0x2c82327: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2c8232c: test   rax,rax
    0x2c8232f: je     2c8235e
    0x2c82331: mov    rdi,rax
    0x2c82334: add    rsp,0x8
    0x2c82338: pop    rbx
    0x2c82339: pop    r14
    0x2c8233b: jmp    1e435a0 <GameCore::Definition::Era::GetTypeHash() const@plt>
    0x2c82340: mov    r14,rsp
    0x2c82343: mov    rdi,r14
    0x2c82346: mov    esi,ebx
    0x2c82348: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8234d: mov    rdi,r14
    0x2c82350: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82355: test   al,al
    0x2c82357: je     2c8235e
    0x2c82359: mov    eax,DWORD PTR [rsp]
    0x2c8235c: jmp    2c82363
    0x2c8235e: mov    eax,0xffffffff
    0x2c82363: add    rsp,0x8
    0x2c82367: pop    rbx
    0x2c82368: pop    r14
    0x2c8236a: ret
    */
    xp2::unimplemented(0x2c82310);
}

// XP2 pending 0x2c82370
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2c82370: push   rbp
    0x2c82371: push   r14
    0x2c82373: push   rbx
    0x2c82374: sub    rsp,0x10
    0x2c82378: mov    ebp,esi
    0x2c8237a: mov    rbx,rdi
    0x2c8237d: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x2c82382: cmp    eax,ebp
    0x2c82384: ja     2c823e1
    0x2c82386: lea    r14,[rsp+0x8]
    0x2c8238b: mov    rdi,r14
    0x2c8238e: mov    esi,ebp
    0x2c82390: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82395: mov    rdi,r14
    0x2c82398: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8239d: test   al,al
    0x2c8239f: je     2c823dc
    0x2c823a1: mov    rdi,rbx
    0x2c823a4: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c823a9: test   eax,eax
    0x2c823ab: je     2c823dc
    0x2c823ad: xor    ebp,ebp
    0x2c823af: nop
    0x2c823b0: mov    rdi,rbx
    0x2c823b3: mov    esi,ebp
    0x2c823b5: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2c823ba: test   rax,rax
    0x2c823bd: je     2c823cd
    0x2c823bf: mov    rdi,rax
    0x2c823c2: call   1e435a0 <GameCore::Definition::Era::GetTypeHash() const@plt>
    0x2c823c7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c823cb: je     2c823e1
    0x2c823cd: add    ebp,0x1
    0x2c823d0: mov    rdi,rbx
    0x2c823d3: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c823d8: cmp    ebp,eax
    0x2c823da: jb     2c823b0
    0x2c823dc: mov    ebp,0xffffffff
    0x2c823e1: mov    eax,ebp
    0x2c823e3: add    rsp,0x10
    0x2c823e7: pop    rbx
    0x2c823e8: pop    r14
    0x2c823ea: pop    rbp
    0x2c823eb: ret
    */
    xp2::unimplemented(0x2c82370);
}

// XP2 pending 0x2c823f0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2c823f0: push   rbp
    0x2c823f1: push   r14
    0x2c823f3: push   rbx
    0x2c823f4: sub    rsp,0x10
    0x2c823f8: mov    ebp,esi
    0x2c823fa: mov    rbx,rdi
    0x2c823fd: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x2c82402: cmp    eax,ebp
    0x2c82404: jbe    2c82425
    0x2c82406: mov    rdi,rbx
    0x2c82409: mov    esi,ebp
    0x2c8240b: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2c82410: test   rax,rax
    0x2c82413: je     2c8245b
    0x2c82415: mov    rdi,rax
    0x2c82418: add    rsp,0x10
    0x2c8241c: pop    rbx
    0x2c8241d: pop    r14
    0x2c8241f: pop    rbp
    0x2c82420: jmp    1f0a1c0 <GameCore::Definition::Era::GetTypeName() const@plt>
    0x2c82425: lea    r14,[rsp+0x8]
    0x2c8242a: mov    rdi,r14
    0x2c8242d: mov    esi,ebp
    0x2c8242f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82434: mov    rdi,r14
    0x2c82437: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8243c: test   al,al
    0x2c8243e: je     2c8245b
    0x2c82440: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82444: mov    rdi,rbx
    0x2c82447: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x2c8244c: test   rax,rax
    0x2c8244f: je     2c8245b
    0x2c82451: mov    rdi,rax
    0x2c82454: call   1f0a1c0 <GameCore::Definition::Era::GetTypeName() const@plt>
    0x2c82459: jmp    2c82462
    0x2c8245b: lea    rax,[rip+0x17a8f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82462: add    rsp,0x10
    0x2c82466: pop    rbx
    0x2c82467: pop    r14
    0x2c82469: pop    rbp
    0x2c8246a: ret
    */
    xp2::unimplemented(0x2c823f0);
}

// XP2 pending 0x2c82470
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & kDefinitions, GameCore::EraTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::EraTypes">) {
    /* XP2 assembly
    0x2c82470: push   rbp
    0x2c82471: push   r14
    0x2c82473: push   rbx
    0x2c82474: sub    rsp,0x10
    0x2c82478: mov    ebp,esi
    0x2c8247a: mov    rbx,rdi
    0x2c8247d: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x2c82482: cmp    eax,ebp
    0x2c82484: jbe    2c824a5
    0x2c82486: mov    rdi,rbx
    0x2c82489: mov    esi,ebp
    0x2c8248b: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2c82490: test   rax,rax
    0x2c82493: je     2c824db
    0x2c82495: mov    rdi,rax
    0x2c82498: add    rsp,0x10
    0x2c8249c: pop    rbx
    0x2c8249d: pop    r14
    0x2c8249f: pop    rbp
    0x2c824a0: jmp    1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x2c824a5: lea    r14,[rsp+0x8]
    0x2c824aa: mov    rdi,r14
    0x2c824ad: mov    esi,ebp
    0x2c824af: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c824b4: mov    rdi,r14
    0x2c824b7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c824bc: test   al,al
    0x2c824be: je     2c824db
    0x2c824c0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c824c4: mov    rdi,rbx
    0x2c824c7: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x2c824cc: test   rax,rax
    0x2c824cf: je     2c824db
    0x2c824d1: mov    rdi,rax
    0x2c824d4: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x2c824d9: jmp    2c824e2
    0x2c824db: lea    rax,[rip+0x17a870]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c824e2: add    rsp,0x10
    0x2c824e6: pop    rbx
    0x2c824e7: pop    r14
    0x2c824e9: pop    rbp
    0x2c824ea: ret
    */
    xp2::unimplemented(0x2c82470);
}

// XP2 pending 0x2c824f0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>"> & kDefinitions, GameCore::GoodyHutTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes">) {
    /* XP2 assembly
    0x2c824f0: push   r14
    0x2c824f2: push   rbx
    0x2c824f3: push   rax
    0x2c824f4: mov    ebx,esi
    0x2c824f6: mov    r14,rdi
    0x2c824f9: call   1ed7080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::GetCount() const@plt>
    0x2c824fe: cmp    eax,ebx
    0x2c82500: jbe    2c82520
    0x2c82502: mov    rdi,r14
    0x2c82505: mov    esi,ebx
    0x2c82507: call   1e75180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::At(unsigned int) const@plt>
    0x2c8250c: test   rax,rax
    0x2c8250f: je     2c8253e
    0x2c82511: mov    rdi,rax
    0x2c82514: add    rsp,0x8
    0x2c82518: pop    rbx
    0x2c82519: pop    r14
    0x2c8251b: jmp    1ee9390 <GameCore::Definition::GoodyHut::GetTypeHash() const@plt>
    0x2c82520: mov    r14,rsp
    0x2c82523: mov    rdi,r14
    0x2c82526: mov    esi,ebx
    0x2c82528: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8252d: mov    rdi,r14
    0x2c82530: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82535: test   al,al
    0x2c82537: je     2c8253e
    0x2c82539: mov    eax,DWORD PTR [rsp]
    0x2c8253c: jmp    2c82543
    0x2c8253e: mov    eax,0xffffffff
    0x2c82543: add    rsp,0x8
    0x2c82547: pop    rbx
    0x2c82548: pop    r14
    0x2c8254a: ret
    */
    xp2::unimplemented(0x2c824f0);
}

// XP2 pending 0x2c82550
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>"> & kDefinitions, GameCore::GoodyHutTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes">) {
    /* XP2 assembly
    0x2c82550: push   rbp
    0x2c82551: push   r14
    0x2c82553: push   rbx
    0x2c82554: sub    rsp,0x10
    0x2c82558: mov    ebp,esi
    0x2c8255a: mov    rbx,rdi
    0x2c8255d: call   1ed7080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::GetCount() const@plt>
    0x2c82562: cmp    eax,ebp
    0x2c82564: ja     2c825c1
    0x2c82566: lea    r14,[rsp+0x8]
    0x2c8256b: mov    rdi,r14
    0x2c8256e: mov    esi,ebp
    0x2c82570: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82575: mov    rdi,r14
    0x2c82578: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8257d: test   al,al
    0x2c8257f: je     2c825bc
    0x2c82581: mov    rdi,rbx
    0x2c82584: call   1f42780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::size() const@plt>
    0x2c82589: test   eax,eax
    0x2c8258b: je     2c825bc
    0x2c8258d: xor    ebp,ebp
    0x2c8258f: nop
    0x2c82590: mov    rdi,rbx
    0x2c82593: mov    esi,ebp
    0x2c82595: call   1e75180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::At(unsigned int) const@plt>
    0x2c8259a: test   rax,rax
    0x2c8259d: je     2c825ad
    0x2c8259f: mov    rdi,rax
    0x2c825a2: call   1ee9390 <GameCore::Definition::GoodyHut::GetTypeHash() const@plt>
    0x2c825a7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c825ab: je     2c825c1
    0x2c825ad: add    ebp,0x1
    0x2c825b0: mov    rdi,rbx
    0x2c825b3: call   1f42780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::size() const@plt>
    0x2c825b8: cmp    ebp,eax
    0x2c825ba: jb     2c82590
    0x2c825bc: mov    ebp,0xffffffff
    0x2c825c1: mov    eax,ebp
    0x2c825c3: add    rsp,0x10
    0x2c825c7: pop    rbx
    0x2c825c8: pop    r14
    0x2c825ca: pop    rbp
    0x2c825cb: ret
    */
    xp2::unimplemented(0x2c82550);
}

// XP2 pending 0x2c825d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>"> & kDefinitions, GameCore::GoodyHutTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>, GameCore::GoodyHutTypes">) {
    /* XP2 assembly
    0x2c825d0: push   rbp
    0x2c825d1: push   r14
    0x2c825d3: push   rbx
    0x2c825d4: sub    rsp,0x10
    0x2c825d8: mov    ebp,esi
    0x2c825da: mov    rbx,rdi
    0x2c825dd: call   1ed7080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::GetCount() const@plt>
    0x2c825e2: cmp    eax,ebp
    0x2c825e4: jbe    2c82605
    0x2c825e6: mov    rdi,rbx
    0x2c825e9: mov    esi,ebp
    0x2c825eb: call   1e75180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::At(unsigned int) const@plt>
    0x2c825f0: test   rax,rax
    0x2c825f3: je     2c8263b
    0x2c825f5: mov    rdi,rax
    0x2c825f8: add    rsp,0x10
    0x2c825fc: pop    rbx
    0x2c825fd: pop    r14
    0x2c825ff: pop    rbp
    0x2c82600: jmp    1f74340 <GameCore::Definition::GoodyHut::GetTypeName() const@plt>
    0x2c82605: lea    r14,[rsp+0x8]
    0x2c8260a: mov    rdi,r14
    0x2c8260d: mov    esi,ebp
    0x2c8260f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82614: mov    rdi,r14
    0x2c82617: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8261c: test   al,al
    0x2c8261e: je     2c8263b
    0x2c82620: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82624: mov    rdi,rbx
    0x2c82627: call   1e9e890 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GoodyHut>::Find(unsigned int) const@plt>
    0x2c8262c: test   rax,rax
    0x2c8262f: je     2c8263b
    0x2c82631: mov    rdi,rax
    0x2c82634: call   1f74340 <GameCore::Definition::GoodyHut::GetTypeName() const@plt>
    0x2c82639: jmp    2c82642
    0x2c8263b: lea    rax,[rip+0x17a710]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82642: add    rsp,0x10
    0x2c82646: pop    rbx
    0x2c82647: pop    r14
    0x2c82649: pop    rbp
    0x2c8264a: ret
    */
    xp2::unimplemented(0x2c825d0);
}

// XP2 pending 0x2c82650
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">) {
    /* XP2 assembly
    0x2c82650: push   r14
    0x2c82652: push   rbx
    0x2c82653: push   rax
    0x2c82654: mov    ebx,esi
    0x2c82656: mov    r14,rdi
    0x2c82659: call   1f93c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::GetCount() const@plt>
    0x2c8265e: cmp    eax,ebx
    0x2c82660: jbe    2c82680
    0x2c82662: mov    rdi,r14
    0x2c82665: mov    esi,ebx
    0x2c82667: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2c8266c: test   rax,rax
    0x2c8266f: je     2c8269e
    0x2c82671: mov    rdi,rax
    0x2c82674: add    rsp,0x8
    0x2c82678: pop    rbx
    0x2c82679: pop    r14
    0x2c8267b: jmp    1fb3690 <GameCore::Definition::GameSpeed::GetTypeHash() const@plt>
    0x2c82680: mov    r14,rsp
    0x2c82683: mov    rdi,r14
    0x2c82686: mov    esi,ebx
    0x2c82688: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8268d: mov    rdi,r14
    0x2c82690: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82695: test   al,al
    0x2c82697: je     2c8269e
    0x2c82699: mov    eax,DWORD PTR [rsp]
    0x2c8269c: jmp    2c826a3
    0x2c8269e: mov    eax,0xffffffff
    0x2c826a3: add    rsp,0x8
    0x2c826a7: pop    rbx
    0x2c826a8: pop    r14
    0x2c826aa: ret
    */
    xp2::unimplemented(0x2c82650);
}

// XP2 pending 0x2c826b0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">) {
    /* XP2 assembly
    0x2c826b0: push   rbp
    0x2c826b1: push   r14
    0x2c826b3: push   rbx
    0x2c826b4: sub    rsp,0x10
    0x2c826b8: mov    ebp,esi
    0x2c826ba: mov    rbx,rdi
    0x2c826bd: call   1f93c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::GetCount() const@plt>
    0x2c826c2: cmp    eax,ebp
    0x2c826c4: ja     2c82721
    0x2c826c6: lea    r14,[rsp+0x8]
    0x2c826cb: mov    rdi,r14
    0x2c826ce: mov    esi,ebp
    0x2c826d0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c826d5: mov    rdi,r14
    0x2c826d8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c826dd: test   al,al
    0x2c826df: je     2c8271c
    0x2c826e1: mov    rdi,rbx
    0x2c826e4: call   1f87620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::size() const@plt>
    0x2c826e9: test   eax,eax
    0x2c826eb: je     2c8271c
    0x2c826ed: xor    ebp,ebp
    0x2c826ef: nop
    0x2c826f0: mov    rdi,rbx
    0x2c826f3: mov    esi,ebp
    0x2c826f5: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2c826fa: test   rax,rax
    0x2c826fd: je     2c8270d
    0x2c826ff: mov    rdi,rax
    0x2c82702: call   1fb3690 <GameCore::Definition::GameSpeed::GetTypeHash() const@plt>
    0x2c82707: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8270b: je     2c82721
    0x2c8270d: add    ebp,0x1
    0x2c82710: mov    rdi,rbx
    0x2c82713: call   1f87620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::size() const@plt>
    0x2c82718: cmp    ebp,eax
    0x2c8271a: jb     2c826f0
    0x2c8271c: mov    ebp,0xffffffff
    0x2c82721: mov    eax,ebp
    0x2c82723: add    rsp,0x10
    0x2c82727: pop    rbx
    0x2c82728: pop    r14
    0x2c8272a: pop    rbp
    0x2c8272b: ret
    */
    xp2::unimplemented(0x2c826b0);
}

// XP2 pending 0x2c82730
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">) {
    /* XP2 assembly
    0x2c82730: push   rbp
    0x2c82731: push   r14
    0x2c82733: push   rbx
    0x2c82734: sub    rsp,0x10
    0x2c82738: mov    ebp,esi
    0x2c8273a: mov    rbx,rdi
    0x2c8273d: call   1f93c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::GetCount() const@plt>
    0x2c82742: cmp    eax,ebp
    0x2c82744: jbe    2c82765
    0x2c82746: mov    rdi,rbx
    0x2c82749: mov    esi,ebp
    0x2c8274b: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2c82750: test   rax,rax
    0x2c82753: je     2c8279b
    0x2c82755: mov    rdi,rax
    0x2c82758: add    rsp,0x10
    0x2c8275c: pop    rbx
    0x2c8275d: pop    r14
    0x2c8275f: pop    rbp
    0x2c82760: jmp    1f2e000 <GameCore::Definition::GameSpeed::GetTypeName() const@plt>
    0x2c82765: lea    r14,[rsp+0x8]
    0x2c8276a: mov    rdi,r14
    0x2c8276d: mov    esi,ebp
    0x2c8276f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82774: mov    rdi,r14
    0x2c82777: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8277c: test   al,al
    0x2c8277e: je     2c8279b
    0x2c82780: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82784: mov    rdi,rbx
    0x2c82787: call   1f7e720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::Find(unsigned int) const@plt>
    0x2c8278c: test   rax,rax
    0x2c8278f: je     2c8279b
    0x2c82791: mov    rdi,rax
    0x2c82794: call   1f2e000 <GameCore::Definition::GameSpeed::GetTypeName() const@plt>
    0x2c82799: jmp    2c827a2
    0x2c8279b: lea    rax,[rip+0x17a5b0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c827a2: add    rsp,0x10
    0x2c827a6: pop    rbx
    0x2c827a7: pop    r14
    0x2c827a9: pop    rbp
    0x2c827aa: ret
    */
    xp2::unimplemented(0x2c82730);
}

// XP2 pending 0x2c827b0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>"> & kDefinitions, GameCore::GameSpeedTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>, GameCore::GameSpeedTypes">) {
    /* XP2 assembly
    0x2c827b0: push   rbp
    0x2c827b1: push   r14
    0x2c827b3: push   rbx
    0x2c827b4: sub    rsp,0x10
    0x2c827b8: mov    ebp,esi
    0x2c827ba: mov    rbx,rdi
    0x2c827bd: call   1f93c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::GetCount() const@plt>
    0x2c827c2: cmp    eax,ebp
    0x2c827c4: jbe    2c827e5
    0x2c827c6: mov    rdi,rbx
    0x2c827c9: mov    esi,ebp
    0x2c827cb: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2c827d0: test   rax,rax
    0x2c827d3: je     2c8281b
    0x2c827d5: mov    rdi,rax
    0x2c827d8: add    rsp,0x10
    0x2c827dc: pop    rbx
    0x2c827dd: pop    r14
    0x2c827df: pop    rbp
    0x2c827e0: jmp    1ecb6e0 <GameCore::Definition::GameSpeed::GetName() const@plt>
    0x2c827e5: lea    r14,[rsp+0x8]
    0x2c827ea: mov    rdi,r14
    0x2c827ed: mov    esi,ebp
    0x2c827ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c827f4: mov    rdi,r14
    0x2c827f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c827fc: test   al,al
    0x2c827fe: je     2c8281b
    0x2c82800: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82804: mov    rdi,rbx
    0x2c82807: call   1f7e720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::Find(unsigned int) const@plt>
    0x2c8280c: test   rax,rax
    0x2c8280f: je     2c8281b
    0x2c82811: mov    rdi,rax
    0x2c82814: call   1ecb6e0 <GameCore::Definition::GameSpeed::GetName() const@plt>
    0x2c82819: jmp    2c82822
    0x2c8281b: lea    rax,[rip+0x17a530]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82822: add    rsp,0x10
    0x2c82826: pop    rbx
    0x2c82827: pop    r14
    0x2c82829: pop    rbp
    0x2c8282a: ret
    */
    xp2::unimplemented(0x2c827b0);
}

// XP2 pending 0x2c82830
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">) {
    /* XP2 assembly
    0x2c82830: push   r14
    0x2c82832: push   rbx
    0x2c82833: push   rax
    0x2c82834: mov    ebx,esi
    0x2c82836: mov    r14,rdi
    0x2c82839: call   1ea7260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::GetCount() const@plt>
    0x2c8283e: cmp    eax,ebx
    0x2c82840: jbe    2c82860
    0x2c82842: mov    rdi,r14
    0x2c82845: mov    esi,ebx
    0x2c82847: call   1f48c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::At(unsigned int) const@plt>
    0x2c8284c: test   rax,rax
    0x2c8284f: je     2c8287e
    0x2c82851: mov    rdi,rax
    0x2c82854: add    rsp,0x8
    0x2c82858: pop    rbx
    0x2c82859: pop    r14
    0x2c8285b: jmp    1fab350 <GameCore::Definition::Map::GetTypeHash() const@plt>
    0x2c82860: mov    r14,rsp
    0x2c82863: mov    rdi,r14
    0x2c82866: mov    esi,ebx
    0x2c82868: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8286d: mov    rdi,r14
    0x2c82870: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82875: test   al,al
    0x2c82877: je     2c8287e
    0x2c82879: mov    eax,DWORD PTR [rsp]
    0x2c8287c: jmp    2c82883
    0x2c8287e: mov    eax,0xffffffff
    0x2c82883: add    rsp,0x8
    0x2c82887: pop    rbx
    0x2c82888: pop    r14
    0x2c8288a: ret
    */
    xp2::unimplemented(0x2c82830);
}

// XP2 pending 0x2c82890
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">) {
    /* XP2 assembly
    0x2c82890: push   rbp
    0x2c82891: push   r14
    0x2c82893: push   rbx
    0x2c82894: sub    rsp,0x10
    0x2c82898: mov    ebp,esi
    0x2c8289a: mov    rbx,rdi
    0x2c8289d: call   1ea7260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::GetCount() const@plt>
    0x2c828a2: cmp    eax,ebp
    0x2c828a4: ja     2c82901
    0x2c828a6: lea    r14,[rsp+0x8]
    0x2c828ab: mov    rdi,r14
    0x2c828ae: mov    esi,ebp
    0x2c828b0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c828b5: mov    rdi,r14
    0x2c828b8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c828bd: test   al,al
    0x2c828bf: je     2c828fc
    0x2c828c1: mov    rdi,rbx
    0x2c828c4: call   1e62aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::size() const@plt>
    0x2c828c9: test   eax,eax
    0x2c828cb: je     2c828fc
    0x2c828cd: xor    ebp,ebp
    0x2c828cf: nop
    0x2c828d0: mov    rdi,rbx
    0x2c828d3: mov    esi,ebp
    0x2c828d5: call   1f48c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::At(unsigned int) const@plt>
    0x2c828da: test   rax,rax
    0x2c828dd: je     2c828ed
    0x2c828df: mov    rdi,rax
    0x2c828e2: call   1fab350 <GameCore::Definition::Map::GetTypeHash() const@plt>
    0x2c828e7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c828eb: je     2c82901
    0x2c828ed: add    ebp,0x1
    0x2c828f0: mov    rdi,rbx
    0x2c828f3: call   1e62aa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::size() const@plt>
    0x2c828f8: cmp    ebp,eax
    0x2c828fa: jb     2c828d0
    0x2c828fc: mov    ebp,0xffffffff
    0x2c82901: mov    eax,ebp
    0x2c82903: add    rsp,0x10
    0x2c82907: pop    rbx
    0x2c82908: pop    r14
    0x2c8290a: pop    rbp
    0x2c8290b: ret
    */
    xp2::unimplemented(0x2c82890);
}

// XP2 pending 0x2c82910
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">) {
    /* XP2 assembly
    0x2c82910: push   rbp
    0x2c82911: push   r14
    0x2c82913: push   rbx
    0x2c82914: sub    rsp,0x10
    0x2c82918: mov    ebp,esi
    0x2c8291a: mov    rbx,rdi
    0x2c8291d: call   1ea7260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::GetCount() const@plt>
    0x2c82922: cmp    eax,ebp
    0x2c82924: jbe    2c82945
    0x2c82926: mov    rdi,rbx
    0x2c82929: mov    esi,ebp
    0x2c8292b: call   1f48c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::At(unsigned int) const@plt>
    0x2c82930: test   rax,rax
    0x2c82933: je     2c8297b
    0x2c82935: mov    rdi,rax
    0x2c82938: add    rsp,0x10
    0x2c8293c: pop    rbx
    0x2c8293d: pop    r14
    0x2c8293f: pop    rbp
    0x2c82940: jmp    1eb5150 <GameCore::Definition::Map::GetTypeName() const@plt>
    0x2c82945: lea    r14,[rsp+0x8]
    0x2c8294a: mov    rdi,r14
    0x2c8294d: mov    esi,ebp
    0x2c8294f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82954: mov    rdi,r14
    0x2c82957: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8295c: test   al,al
    0x2c8295e: je     2c8297b
    0x2c82960: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82964: mov    rdi,rbx
    0x2c82967: call   1f67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::Find(unsigned int) const@plt>
    0x2c8296c: test   rax,rax
    0x2c8296f: je     2c8297b
    0x2c82971: mov    rdi,rax
    0x2c82974: call   1eb5150 <GameCore::Definition::Map::GetTypeName() const@plt>
    0x2c82979: jmp    2c82982
    0x2c8297b: lea    rax,[rip+0x17a3d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82982: add    rsp,0x10
    0x2c82986: pop    rbx
    0x2c82987: pop    r14
    0x2c82989: pop    rbp
    0x2c8298a: ret
    */
    xp2::unimplemented(0x2c82910);
}

// XP2 pending 0x2c82990
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>"> & kDefinitions, GameCore::MapSizeTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::MapSizeTypes">) {
    /* XP2 assembly
    0x2c82990: push   rbp
    0x2c82991: push   r14
    0x2c82993: push   rbx
    0x2c82994: sub    rsp,0x10
    0x2c82998: mov    ebp,esi
    0x2c8299a: mov    rbx,rdi
    0x2c8299d: call   1ea7260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::GetCount() const@plt>
    0x2c829a2: cmp    eax,ebp
    0x2c829a4: jbe    2c829c5
    0x2c829a6: mov    rdi,rbx
    0x2c829a9: mov    esi,ebp
    0x2c829ab: call   1f48c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::At(unsigned int) const@plt>
    0x2c829b0: test   rax,rax
    0x2c829b3: je     2c829fb
    0x2c829b5: mov    rdi,rax
    0x2c829b8: add    rsp,0x10
    0x2c829bc: pop    rbx
    0x2c829bd: pop    r14
    0x2c829bf: pop    rbp
    0x2c829c0: jmp    1f633a0 <GameCore::Definition::Map::GetName() const@plt>
    0x2c829c5: lea    r14,[rsp+0x8]
    0x2c829ca: mov    rdi,r14
    0x2c829cd: mov    esi,ebp
    0x2c829cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c829d4: mov    rdi,r14
    0x2c829d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c829dc: test   al,al
    0x2c829de: je     2c829fb
    0x2c829e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c829e4: mov    rdi,rbx
    0x2c829e7: call   1f67ac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>::Find(unsigned int) const@plt>
    0x2c829ec: test   rax,rax
    0x2c829ef: je     2c829fb
    0x2c829f1: mov    rdi,rax
    0x2c829f4: call   1f633a0 <GameCore::Definition::Map::GetName() const@plt>
    0x2c829f9: jmp    2c82a02
    0x2c829fb: lea    rax,[rip+0x17a350]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82a02: add    rsp,0x10
    0x2c82a06: pop    rbx
    0x2c82a07: pop    r14
    0x2c82a09: pop    rbp
    0x2c82a0a: ret
    */
    xp2::unimplemented(0x2c82990);
}

// XP2 pending 0x2c82a10
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">) {
    /* XP2 assembly
    0x2c82a10: push   r14
    0x2c82a12: push   rbx
    0x2c82a13: push   rax
    0x2c82a14: mov    ebx,esi
    0x2c82a16: mov    r14,rdi
    0x2c82a19: call   1e20900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::GetCount() const@plt>
    0x2c82a1e: cmp    eax,ebx
    0x2c82a20: jbe    2c82a40
    0x2c82a22: mov    rdi,r14
    0x2c82a25: mov    esi,ebx
    0x2c82a27: call   1f854b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::At(unsigned int) const@plt>
    0x2c82a2c: test   rax,rax
    0x2c82a2f: je     2c82a5e
    0x2c82a31: mov    rdi,rax
    0x2c82a34: add    rsp,0x8
    0x2c82a38: pop    rbx
    0x2c82a39: pop    r14
    0x2c82a3b: jmp    1eca430 <GameCore::Definition::Route::GetTypeHash() const@plt>
    0x2c82a40: mov    r14,rsp
    0x2c82a43: mov    rdi,r14
    0x2c82a46: mov    esi,ebx
    0x2c82a48: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82a4d: mov    rdi,r14
    0x2c82a50: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82a55: test   al,al
    0x2c82a57: je     2c82a5e
    0x2c82a59: mov    eax,DWORD PTR [rsp]
    0x2c82a5c: jmp    2c82a63
    0x2c82a5e: mov    eax,0xffffffff
    0x2c82a63: add    rsp,0x8
    0x2c82a67: pop    rbx
    0x2c82a68: pop    r14
    0x2c82a6a: ret
    */
    xp2::unimplemented(0x2c82a10);
}

// XP2 pending 0x2c82a70
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">) {
    /* XP2 assembly
    0x2c82a70: push   rbp
    0x2c82a71: push   r14
    0x2c82a73: push   rbx
    0x2c82a74: sub    rsp,0x10
    0x2c82a78: mov    ebp,esi
    0x2c82a7a: mov    rbx,rdi
    0x2c82a7d: call   1e20900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::GetCount() const@plt>
    0x2c82a82: cmp    eax,ebp
    0x2c82a84: ja     2c82ae1
    0x2c82a86: lea    r14,[rsp+0x8]
    0x2c82a8b: mov    rdi,r14
    0x2c82a8e: mov    esi,ebp
    0x2c82a90: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82a95: mov    rdi,r14
    0x2c82a98: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82a9d: test   al,al
    0x2c82a9f: je     2c82adc
    0x2c82aa1: mov    rdi,rbx
    0x2c82aa4: call   1e8b120 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::size() const@plt>
    0x2c82aa9: test   eax,eax
    0x2c82aab: je     2c82adc
    0x2c82aad: xor    ebp,ebp
    0x2c82aaf: nop
    0x2c82ab0: mov    rdi,rbx
    0x2c82ab3: mov    esi,ebp
    0x2c82ab5: call   1f854b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::At(unsigned int) const@plt>
    0x2c82aba: test   rax,rax
    0x2c82abd: je     2c82acd
    0x2c82abf: mov    rdi,rax
    0x2c82ac2: call   1eca430 <GameCore::Definition::Route::GetTypeHash() const@plt>
    0x2c82ac7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c82acb: je     2c82ae1
    0x2c82acd: add    ebp,0x1
    0x2c82ad0: mov    rdi,rbx
    0x2c82ad3: call   1e8b120 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::size() const@plt>
    0x2c82ad8: cmp    ebp,eax
    0x2c82ada: jb     2c82ab0
    0x2c82adc: mov    ebp,0xffffffff
    0x2c82ae1: mov    eax,ebp
    0x2c82ae3: add    rsp,0x10
    0x2c82ae7: pop    rbx
    0x2c82ae8: pop    r14
    0x2c82aea: pop    rbp
    0x2c82aeb: ret
    */
    xp2::unimplemented(0x2c82a70);
}

// XP2 pending 0x2c82af0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">) {
    /* XP2 assembly
    0x2c82af0: push   rbp
    0x2c82af1: push   r14
    0x2c82af3: push   rbx
    0x2c82af4: sub    rsp,0x10
    0x2c82af8: mov    ebp,esi
    0x2c82afa: mov    rbx,rdi
    0x2c82afd: call   1e20900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::GetCount() const@plt>
    0x2c82b02: cmp    eax,ebp
    0x2c82b04: jbe    2c82b25
    0x2c82b06: mov    rdi,rbx
    0x2c82b09: mov    esi,ebp
    0x2c82b0b: call   1f854b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::At(unsigned int) const@plt>
    0x2c82b10: test   rax,rax
    0x2c82b13: je     2c82b5b
    0x2c82b15: mov    rdi,rax
    0x2c82b18: add    rsp,0x10
    0x2c82b1c: pop    rbx
    0x2c82b1d: pop    r14
    0x2c82b1f: pop    rbp
    0x2c82b20: jmp    1e52b20 <GameCore::Definition::Route::GetTypeName() const@plt>
    0x2c82b25: lea    r14,[rsp+0x8]
    0x2c82b2a: mov    rdi,r14
    0x2c82b2d: mov    esi,ebp
    0x2c82b2f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82b34: mov    rdi,r14
    0x2c82b37: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82b3c: test   al,al
    0x2c82b3e: je     2c82b5b
    0x2c82b40: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82b44: mov    rdi,rbx
    0x2c82b47: call   1f64f70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::Find(unsigned int) const@plt>
    0x2c82b4c: test   rax,rax
    0x2c82b4f: je     2c82b5b
    0x2c82b51: mov    rdi,rax
    0x2c82b54: call   1e52b20 <GameCore::Definition::Route::GetTypeName() const@plt>
    0x2c82b59: jmp    2c82b62
    0x2c82b5b: lea    rax,[rip+0x17a1f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82b62: add    rsp,0x10
    0x2c82b66: pop    rbx
    0x2c82b67: pop    r14
    0x2c82b69: pop    rbp
    0x2c82b6a: ret
    */
    xp2::unimplemented(0x2c82af0);
}

// XP2 pending 0x2c82b70
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & kDefinitions, GameCore::RouteTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::RouteTypes">) {
    /* XP2 assembly
    0x2c82b70: push   rbp
    0x2c82b71: push   r14
    0x2c82b73: push   rbx
    0x2c82b74: sub    rsp,0x10
    0x2c82b78: mov    ebp,esi
    0x2c82b7a: mov    rbx,rdi
    0x2c82b7d: call   1e20900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::GetCount() const@plt>
    0x2c82b82: cmp    eax,ebp
    0x2c82b84: jbe    2c82ba5
    0x2c82b86: mov    rdi,rbx
    0x2c82b89: mov    esi,ebp
    0x2c82b8b: call   1f854b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::At(unsigned int) const@plt>
    0x2c82b90: test   rax,rax
    0x2c82b93: je     2c82bdb
    0x2c82b95: mov    rdi,rax
    0x2c82b98: add    rsp,0x10
    0x2c82b9c: pop    rbx
    0x2c82b9d: pop    r14
    0x2c82b9f: pop    rbp
    0x2c82ba0: jmp    1f897a0 <GameCore::Definition::Route::GetName() const@plt>
    0x2c82ba5: lea    r14,[rsp+0x8]
    0x2c82baa: mov    rdi,r14
    0x2c82bad: mov    esi,ebp
    0x2c82baf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82bb4: mov    rdi,r14
    0x2c82bb7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82bbc: test   al,al
    0x2c82bbe: je     2c82bdb
    0x2c82bc0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82bc4: mov    rdi,rbx
    0x2c82bc7: call   1f64f70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::Find(unsigned int) const@plt>
    0x2c82bcc: test   rax,rax
    0x2c82bcf: je     2c82bdb
    0x2c82bd1: mov    rdi,rax
    0x2c82bd4: call   1f897a0 <GameCore::Definition::Route::GetName() const@plt>
    0x2c82bd9: jmp    2c82be2
    0x2c82bdb: lea    rax,[rip+0x17a170]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82be2: add    rsp,0x10
    0x2c82be6: pop    rbx
    0x2c82be7: pop    r14
    0x2c82be9: pop    rbp
    0x2c82bea: ret
    */
    xp2::unimplemented(0x2c82b70);
}

// XP2 pending 0x2c82bf0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>"> & kDefinitions, GameCore::Notifications::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types">) {
    /* XP2 assembly
    0x2c82bf0: push   r14
    0x2c82bf2: push   rbx
    0x2c82bf3: push   rax
    0x2c82bf4: mov    ebx,esi
    0x2c82bf6: mov    r14,rdi
    0x2c82bf9: call   1ef2b70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::GetCount() const@plt>
    0x2c82bfe: cmp    eax,ebx
    0x2c82c00: jbe    2c82c20
    0x2c82c02: mov    rdi,r14
    0x2c82c05: mov    esi,ebx
    0x2c82c07: call   1e48cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::At(unsigned int) const@plt>
    0x2c82c0c: test   rax,rax
    0x2c82c0f: je     2c82c3e
    0x2c82c11: mov    rdi,rax
    0x2c82c14: add    rsp,0x8
    0x2c82c18: pop    rbx
    0x2c82c19: pop    r14
    0x2c82c1b: jmp    1f01a60 <GameCore::Definition::Notification::GetTypeHash() const@plt>
    0x2c82c20: mov    r14,rsp
    0x2c82c23: mov    rdi,r14
    0x2c82c26: mov    esi,ebx
    0x2c82c28: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82c2d: mov    rdi,r14
    0x2c82c30: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82c35: test   al,al
    0x2c82c37: je     2c82c3e
    0x2c82c39: mov    eax,DWORD PTR [rsp]
    0x2c82c3c: jmp    2c82c43
    0x2c82c3e: mov    eax,0xffffffff
    0x2c82c43: add    rsp,0x8
    0x2c82c47: pop    rbx
    0x2c82c48: pop    r14
    0x2c82c4a: ret
    */
    xp2::unimplemented(0x2c82bf0);
}

// XP2 pending 0x2c82c50
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>"> & kDefinitions, GameCore::Notifications::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types">) {
    /* XP2 assembly
    0x2c82c50: push   rbp
    0x2c82c51: push   r14
    0x2c82c53: push   rbx
    0x2c82c54: sub    rsp,0x10
    0x2c82c58: mov    ebp,esi
    0x2c82c5a: mov    rbx,rdi
    0x2c82c5d: call   1ef2b70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::GetCount() const@plt>
    0x2c82c62: cmp    eax,ebp
    0x2c82c64: ja     2c82cc1
    0x2c82c66: lea    r14,[rsp+0x8]
    0x2c82c6b: mov    rdi,r14
    0x2c82c6e: mov    esi,ebp
    0x2c82c70: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82c75: mov    rdi,r14
    0x2c82c78: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82c7d: test   al,al
    0x2c82c7f: je     2c82cbc
    0x2c82c81: mov    rdi,rbx
    0x2c82c84: call   1ecf530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::size() const@plt>
    0x2c82c89: test   eax,eax
    0x2c82c8b: je     2c82cbc
    0x2c82c8d: xor    ebp,ebp
    0x2c82c8f: nop
    0x2c82c90: mov    rdi,rbx
    0x2c82c93: mov    esi,ebp
    0x2c82c95: call   1e48cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::At(unsigned int) const@plt>
    0x2c82c9a: test   rax,rax
    0x2c82c9d: je     2c82cad
    0x2c82c9f: mov    rdi,rax
    0x2c82ca2: call   1f01a60 <GameCore::Definition::Notification::GetTypeHash() const@plt>
    0x2c82ca7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c82cab: je     2c82cc1
    0x2c82cad: add    ebp,0x1
    0x2c82cb0: mov    rdi,rbx
    0x2c82cb3: call   1ecf530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::size() const@plt>
    0x2c82cb8: cmp    ebp,eax
    0x2c82cba: jb     2c82c90
    0x2c82cbc: mov    ebp,0xffffffff
    0x2c82cc1: mov    eax,ebp
    0x2c82cc3: add    rsp,0x10
    0x2c82cc7: pop    rbx
    0x2c82cc8: pop    r14
    0x2c82cca: pop    rbp
    0x2c82ccb: ret
    */
    xp2::unimplemented(0x2c82c50);
}

// XP2 pending 0x2c82cd0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>"> & kDefinitions, GameCore::Notifications::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>, GameCore::Notifications::Types">) {
    /* XP2 assembly
    0x2c82cd0: push   rbp
    0x2c82cd1: push   r14
    0x2c82cd3: push   rbx
    0x2c82cd4: sub    rsp,0x10
    0x2c82cd8: mov    ebp,esi
    0x2c82cda: mov    rbx,rdi
    0x2c82cdd: call   1ef2b70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::GetCount() const@plt>
    0x2c82ce2: cmp    eax,ebp
    0x2c82ce4: jbe    2c82d05
    0x2c82ce6: mov    rdi,rbx
    0x2c82ce9: mov    esi,ebp
    0x2c82ceb: call   1e48cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::At(unsigned int) const@plt>
    0x2c82cf0: test   rax,rax
    0x2c82cf3: je     2c82d3b
    0x2c82cf5: mov    rdi,rax
    0x2c82cf8: add    rsp,0x10
    0x2c82cfc: pop    rbx
    0x2c82cfd: pop    r14
    0x2c82cff: pop    rbp
    0x2c82d00: jmp    1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2c82d05: lea    r14,[rsp+0x8]
    0x2c82d0a: mov    rdi,r14
    0x2c82d0d: mov    esi,ebp
    0x2c82d0f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82d14: mov    rdi,r14
    0x2c82d17: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82d1c: test   al,al
    0x2c82d1e: je     2c82d3b
    0x2c82d20: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82d24: mov    rdi,rbx
    0x2c82d27: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2c82d2c: test   rax,rax
    0x2c82d2f: je     2c82d3b
    0x2c82d31: mov    rdi,rax
    0x2c82d34: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2c82d39: jmp    2c82d42
    0x2c82d3b: lea    rax,[rip+0x17a010]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82d42: add    rsp,0x10
    0x2c82d46: pop    rbx
    0x2c82d47: pop    r14
    0x2c82d49: pop    rbp
    0x2c82d4a: ret
    */
    xp2::unimplemented(0x2c82cd0);
}

// XP2 pending 0x2c82d60
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2c82d60: push   r14
    0x2c82d62: push   rbx
    0x2c82d63: push   rax
    0x2c82d64: mov    ebx,esi
    0x2c82d66: mov    r14,rdi
    0x2c82d69: call   1f1c680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::GetCount() const@plt>
    0x2c82d6e: cmp    eax,ebx
    0x2c82d70: jbe    2c82d90
    0x2c82d72: mov    rdi,r14
    0x2c82d75: mov    esi,ebx
    0x2c82d77: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x2c82d7c: test   rax,rax
    0x2c82d7f: je     2c82dae
    0x2c82d81: mov    rdi,rax
    0x2c82d84: add    rsp,0x8
    0x2c82d88: pop    rbx
    0x2c82d89: pop    r14
    0x2c82d8b: jmp    1f81470 <GameCore::Definition::UnitPromotion::GetTypeHash() const@plt>
    0x2c82d90: mov    r14,rsp
    0x2c82d93: mov    rdi,r14
    0x2c82d96: mov    esi,ebx
    0x2c82d98: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82d9d: mov    rdi,r14
    0x2c82da0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82da5: test   al,al
    0x2c82da7: je     2c82dae
    0x2c82da9: mov    eax,DWORD PTR [rsp]
    0x2c82dac: jmp    2c82db3
    0x2c82dae: mov    eax,0xffffffff
    0x2c82db3: add    rsp,0x8
    0x2c82db7: pop    rbx
    0x2c82db8: pop    r14
    0x2c82dba: ret
    */
    xp2::unimplemented(0x2c82d60);
}

// XP2 pending 0x2c82dc0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2c82dc0: push   rbp
    0x2c82dc1: push   r14
    0x2c82dc3: push   rbx
    0x2c82dc4: sub    rsp,0x10
    0x2c82dc8: mov    ebp,esi
    0x2c82dca: mov    rbx,rdi
    0x2c82dcd: call   1f1c680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::GetCount() const@plt>
    0x2c82dd2: cmp    eax,ebp
    0x2c82dd4: ja     2c82e31
    0x2c82dd6: lea    r14,[rsp+0x8]
    0x2c82ddb: mov    rdi,r14
    0x2c82dde: mov    esi,ebp
    0x2c82de0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82de5: mov    rdi,r14
    0x2c82de8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82ded: test   al,al
    0x2c82def: je     2c82e2c
    0x2c82df1: mov    rdi,rbx
    0x2c82df4: call   1ef94a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::size() const@plt>
    0x2c82df9: test   eax,eax
    0x2c82dfb: je     2c82e2c
    0x2c82dfd: xor    ebp,ebp
    0x2c82dff: nop
    0x2c82e00: mov    rdi,rbx
    0x2c82e03: mov    esi,ebp
    0x2c82e05: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x2c82e0a: test   rax,rax
    0x2c82e0d: je     2c82e1d
    0x2c82e0f: mov    rdi,rax
    0x2c82e12: call   1f81470 <GameCore::Definition::UnitPromotion::GetTypeHash() const@plt>
    0x2c82e17: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c82e1b: je     2c82e31
    0x2c82e1d: add    ebp,0x1
    0x2c82e20: mov    rdi,rbx
    0x2c82e23: call   1ef94a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::size() const@plt>
    0x2c82e28: cmp    ebp,eax
    0x2c82e2a: jb     2c82e00
    0x2c82e2c: mov    ebp,0xffffffff
    0x2c82e31: mov    eax,ebp
    0x2c82e33: add    rsp,0x10
    0x2c82e37: pop    rbx
    0x2c82e38: pop    r14
    0x2c82e3a: pop    rbp
    0x2c82e3b: ret
    */
    xp2::unimplemented(0x2c82dc0);
}

// XP2 pending 0x2c82e40
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2c82e40: push   rbp
    0x2c82e41: push   r14
    0x2c82e43: push   rbx
    0x2c82e44: sub    rsp,0x10
    0x2c82e48: mov    ebp,esi
    0x2c82e4a: mov    rbx,rdi
    0x2c82e4d: call   1f1c680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::GetCount() const@plt>
    0x2c82e52: cmp    eax,ebp
    0x2c82e54: jbe    2c82e75
    0x2c82e56: mov    rdi,rbx
    0x2c82e59: mov    esi,ebp
    0x2c82e5b: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x2c82e60: test   rax,rax
    0x2c82e63: je     2c82eab
    0x2c82e65: mov    rdi,rax
    0x2c82e68: add    rsp,0x10
    0x2c82e6c: pop    rbx
    0x2c82e6d: pop    r14
    0x2c82e6f: pop    rbp
    0x2c82e70: jmp    1ec8a60 <GameCore::Definition::UnitPromotion::GetTypeName() const@plt>
    0x2c82e75: lea    r14,[rsp+0x8]
    0x2c82e7a: mov    rdi,r14
    0x2c82e7d: mov    esi,ebp
    0x2c82e7f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82e84: mov    rdi,r14
    0x2c82e87: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82e8c: test   al,al
    0x2c82e8e: je     2c82eab
    0x2c82e90: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82e94: mov    rdi,rbx
    0x2c82e97: call   1eaa830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::Find(unsigned int) const@plt>
    0x2c82e9c: test   rax,rax
    0x2c82e9f: je     2c82eab
    0x2c82ea1: mov    rdi,rax
    0x2c82ea4: call   1ec8a60 <GameCore::Definition::UnitPromotion::GetTypeName() const@plt>
    0x2c82ea9: jmp    2c82eb2
    0x2c82eab: lea    rax,[rip+0x179ea0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82eb2: add    rsp,0x10
    0x2c82eb6: pop    rbx
    0x2c82eb7: pop    r14
    0x2c82eb9: pop    rbp
    0x2c82eba: ret
    */
    xp2::unimplemented(0x2c82e40);
}

// XP2 pending 0x2c82ec0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & kDefinitions, GameCore::UnitPromotionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::UnitPromotionTypes">) {
    /* XP2 assembly
    0x2c82ec0: push   rbp
    0x2c82ec1: push   r14
    0x2c82ec3: push   rbx
    0x2c82ec4: sub    rsp,0x10
    0x2c82ec8: mov    ebp,esi
    0x2c82eca: mov    rbx,rdi
    0x2c82ecd: call   1f1c680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::GetCount() const@plt>
    0x2c82ed2: cmp    eax,ebp
    0x2c82ed4: jbe    2c82ef5
    0x2c82ed6: mov    rdi,rbx
    0x2c82ed9: mov    esi,ebp
    0x2c82edb: call   1e1b100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::At(unsigned int) const@plt>
    0x2c82ee0: test   rax,rax
    0x2c82ee3: je     2c82f2b
    0x2c82ee5: mov    rdi,rax
    0x2c82ee8: add    rsp,0x10
    0x2c82eec: pop    rbx
    0x2c82eed: pop    r14
    0x2c82eef: pop    rbp
    0x2c82ef0: jmp    1e4e3c0 <GameCore::Definition::UnitPromotion::GetName() const@plt>
    0x2c82ef5: lea    r14,[rsp+0x8]
    0x2c82efa: mov    rdi,r14
    0x2c82efd: mov    esi,ebp
    0x2c82eff: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82f04: mov    rdi,r14
    0x2c82f07: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82f0c: test   al,al
    0x2c82f0e: je     2c82f2b
    0x2c82f10: mov    esi,DWORD PTR [rsp+0x8]
    0x2c82f14: mov    rdi,rbx
    0x2c82f17: call   1eaa830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::Find(unsigned int) const@plt>
    0x2c82f1c: test   rax,rax
    0x2c82f1f: je     2c82f2b
    0x2c82f21: mov    rdi,rax
    0x2c82f24: call   1e4e3c0 <GameCore::Definition::UnitPromotion::GetName() const@plt>
    0x2c82f29: jmp    2c82f32
    0x2c82f2b: lea    rax,[rip+0x179e20]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c82f32: add    rsp,0x10
    0x2c82f36: pop    rbx
    0x2c82f37: pop    r14
    0x2c82f39: pop    rbp
    0x2c82f3a: ret
    */
    xp2::unimplemented(0x2c82ec0);
}

// XP2 pending 0x2c82f40
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2c82f40: push   r14
    0x2c82f42: push   rbx
    0x2c82f43: push   rax
    0x2c82f44: mov    ebx,esi
    0x2c82f46: mov    r14,rdi
    0x2c82f49: call   1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2c82f4e: cmp    eax,ebx
    0x2c82f50: jbe    2c82f70
    0x2c82f52: mov    rdi,r14
    0x2c82f55: mov    esi,ebx
    0x2c82f57: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x2c82f5c: test   rax,rax
    0x2c82f5f: je     2c82f8e
    0x2c82f61: mov    rdi,rax
    0x2c82f64: add    rsp,0x8
    0x2c82f68: pop    rbx
    0x2c82f69: pop    r14
    0x2c82f6b: jmp    1e29820 <GameCore::Definition::Difficulty::GetTypeHash() const@plt>
    0x2c82f70: mov    r14,rsp
    0x2c82f73: mov    rdi,r14
    0x2c82f76: mov    esi,ebx
    0x2c82f78: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82f7d: mov    rdi,r14
    0x2c82f80: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82f85: test   al,al
    0x2c82f87: je     2c82f8e
    0x2c82f89: mov    eax,DWORD PTR [rsp]
    0x2c82f8c: jmp    2c82f93
    0x2c82f8e: mov    eax,0xffffffff
    0x2c82f93: add    rsp,0x8
    0x2c82f97: pop    rbx
    0x2c82f98: pop    r14
    0x2c82f9a: ret
    */
    xp2::unimplemented(0x2c82f40);
}

// XP2 pending 0x2c82fa0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2c82fa0: push   rbp
    0x2c82fa1: push   r14
    0x2c82fa3: push   rbx
    0x2c82fa4: sub    rsp,0x10
    0x2c82fa8: mov    ebp,esi
    0x2c82faa: mov    rbx,rdi
    0x2c82fad: call   1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2c82fb2: cmp    eax,ebp
    0x2c82fb4: ja     2c83011
    0x2c82fb6: lea    r14,[rsp+0x8]
    0x2c82fbb: mov    rdi,r14
    0x2c82fbe: mov    esi,ebp
    0x2c82fc0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c82fc5: mov    rdi,r14
    0x2c82fc8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c82fcd: test   al,al
    0x2c82fcf: je     2c8300c
    0x2c82fd1: mov    rdi,rbx
    0x2c82fd4: call   1fa9930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::size() const@plt>
    0x2c82fd9: test   eax,eax
    0x2c82fdb: je     2c8300c
    0x2c82fdd: xor    ebp,ebp
    0x2c82fdf: nop
    0x2c82fe0: mov    rdi,rbx
    0x2c82fe3: mov    esi,ebp
    0x2c82fe5: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x2c82fea: test   rax,rax
    0x2c82fed: je     2c82ffd
    0x2c82fef: mov    rdi,rax
    0x2c82ff2: call   1e29820 <GameCore::Definition::Difficulty::GetTypeHash() const@plt>
    0x2c82ff7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c82ffb: je     2c83011
    0x2c82ffd: add    ebp,0x1
    0x2c83000: mov    rdi,rbx
    0x2c83003: call   1fa9930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::size() const@plt>
    0x2c83008: cmp    ebp,eax
    0x2c8300a: jb     2c82fe0
    0x2c8300c: mov    ebp,0xffffffff
    0x2c83011: mov    eax,ebp
    0x2c83013: add    rsp,0x10
    0x2c83017: pop    rbx
    0x2c83018: pop    r14
    0x2c8301a: pop    rbp
    0x2c8301b: ret
    */
    xp2::unimplemented(0x2c82fa0);
}

// XP2 pending 0x2c83020
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2c83020: push   rbp
    0x2c83021: push   r14
    0x2c83023: push   rbx
    0x2c83024: sub    rsp,0x10
    0x2c83028: mov    ebp,esi
    0x2c8302a: mov    rbx,rdi
    0x2c8302d: call   1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2c83032: cmp    eax,ebp
    0x2c83034: jbe    2c83055
    0x2c83036: mov    rdi,rbx
    0x2c83039: mov    esi,ebp
    0x2c8303b: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x2c83040: test   rax,rax
    0x2c83043: je     2c8308b
    0x2c83045: mov    rdi,rax
    0x2c83048: add    rsp,0x10
    0x2c8304c: pop    rbx
    0x2c8304d: pop    r14
    0x2c8304f: pop    rbp
    0x2c83050: jmp    1e39930 <GameCore::Definition::Difficulty::GetTypeName() const@plt>
    0x2c83055: lea    r14,[rsp+0x8]
    0x2c8305a: mov    rdi,r14
    0x2c8305d: mov    esi,ebp
    0x2c8305f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83064: mov    rdi,r14
    0x2c83067: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8306c: test   al,al
    0x2c8306e: je     2c8308b
    0x2c83070: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83074: mov    rdi,rbx
    0x2c83077: call   1e3ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::Find(unsigned int) const@plt>
    0x2c8307c: test   rax,rax
    0x2c8307f: je     2c8308b
    0x2c83081: mov    rdi,rax
    0x2c83084: call   1e39930 <GameCore::Definition::Difficulty::GetTypeName() const@plt>
    0x2c83089: jmp    2c83092
    0x2c8308b: lea    rax,[rip+0x179cc0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83092: add    rsp,0x10
    0x2c83096: pop    rbx
    0x2c83097: pop    r14
    0x2c83099: pop    rbp
    0x2c8309a: ret
    */
    xp2::unimplemented(0x2c83020);
}

// XP2 pending 0x2c830a0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & kDefinitions, GameCore::HandicapTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>, GameCore::HandicapTypes">) {
    /* XP2 assembly
    0x2c830a0: push   rbp
    0x2c830a1: push   r14
    0x2c830a3: push   rbx
    0x2c830a4: sub    rsp,0x10
    0x2c830a8: mov    ebp,esi
    0x2c830aa: mov    rbx,rdi
    0x2c830ad: call   1f68a60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::GetCount() const@plt>
    0x2c830b2: cmp    eax,ebp
    0x2c830b4: jbe    2c830d5
    0x2c830b6: mov    rdi,rbx
    0x2c830b9: mov    esi,ebp
    0x2c830bb: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x2c830c0: test   rax,rax
    0x2c830c3: je     2c8310b
    0x2c830c5: mov    rdi,rax
    0x2c830c8: add    rsp,0x10
    0x2c830cc: pop    rbx
    0x2c830cd: pop    r14
    0x2c830cf: pop    rbp
    0x2c830d0: jmp    1f4f5a0 <GameCore::Definition::Difficulty::GetName() const@plt>
    0x2c830d5: lea    r14,[rsp+0x8]
    0x2c830da: mov    rdi,r14
    0x2c830dd: mov    esi,ebp
    0x2c830df: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c830e4: mov    rdi,r14
    0x2c830e7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c830ec: test   al,al
    0x2c830ee: je     2c8310b
    0x2c830f0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c830f4: mov    rdi,rbx
    0x2c830f7: call   1e3ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::Find(unsigned int) const@plt>
    0x2c830fc: test   rax,rax
    0x2c830ff: je     2c8310b
    0x2c83101: mov    rdi,rax
    0x2c83104: call   1f4f5a0 <GameCore::Definition::Difficulty::GetName() const@plt>
    0x2c83109: jmp    2c83112
    0x2c8310b: lea    rax,[rip+0x179c40]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83112: add    rsp,0x10
    0x2c83116: pop    rbx
    0x2c83117: pop    r14
    0x2c83119: pop    rbp
    0x2c8311a: ret
    */
    xp2::unimplemented(0x2c830a0);
}

// XP2 pending 0x2c83120
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">) {
    /* XP2 assembly
    0x2c83120: push   r14
    0x2c83122: push   rbx
    0x2c83123: push   rax
    0x2c83124: mov    ebx,esi
    0x2c83126: mov    r14,rdi
    0x2c83129: call   1f5ce90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const@plt>
    0x2c8312e: cmp    eax,ebx
    0x2c83130: jbe    2c83150
    0x2c83132: mov    rdi,r14
    0x2c83135: mov    esi,ebx
    0x2c83137: call   1e6fde0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::At(unsigned int) const@plt>
    0x2c8313c: test   rax,rax
    0x2c8313f: je     2c8316e
    0x2c83141: mov    rdi,rax
    0x2c83144: add    rsp,0x8
    0x2c83148: pop    rbx
    0x2c83149: pop    r14
    0x2c8314b: jmp    1f3b9e0 <GameCore::Definition::Victory::GetTypeHash() const@plt>
    0x2c83150: mov    r14,rsp
    0x2c83153: mov    rdi,r14
    0x2c83156: mov    esi,ebx
    0x2c83158: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8315d: mov    rdi,r14
    0x2c83160: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83165: test   al,al
    0x2c83167: je     2c8316e
    0x2c83169: mov    eax,DWORD PTR [rsp]
    0x2c8316c: jmp    2c83173
    0x2c8316e: mov    eax,0xffffffff
    0x2c83173: add    rsp,0x8
    0x2c83177: pop    rbx
    0x2c83178: pop    r14
    0x2c8317a: ret
    */
    xp2::unimplemented(0x2c83120);
}

// XP2 pending 0x2c83180
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">) {
    /* XP2 assembly
    0x2c83180: push   rbp
    0x2c83181: push   r14
    0x2c83183: push   rbx
    0x2c83184: sub    rsp,0x10
    0x2c83188: mov    ebp,esi
    0x2c8318a: mov    rbx,rdi
    0x2c8318d: call   1f5ce90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const@plt>
    0x2c83192: cmp    eax,ebp
    0x2c83194: ja     2c831f1
    0x2c83196: lea    r14,[rsp+0x8]
    0x2c8319b: mov    rdi,r14
    0x2c8319e: mov    esi,ebp
    0x2c831a0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c831a5: mov    rdi,r14
    0x2c831a8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c831ad: test   al,al
    0x2c831af: je     2c831ec
    0x2c831b1: mov    rdi,rbx
    0x2c831b4: call   1e99e60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::size() const@plt>
    0x2c831b9: test   eax,eax
    0x2c831bb: je     2c831ec
    0x2c831bd: xor    ebp,ebp
    0x2c831bf: nop
    0x2c831c0: mov    rdi,rbx
    0x2c831c3: mov    esi,ebp
    0x2c831c5: call   1e6fde0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::At(unsigned int) const@plt>
    0x2c831ca: test   rax,rax
    0x2c831cd: je     2c831dd
    0x2c831cf: mov    rdi,rax
    0x2c831d2: call   1f3b9e0 <GameCore::Definition::Victory::GetTypeHash() const@plt>
    0x2c831d7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c831db: je     2c831f1
    0x2c831dd: add    ebp,0x1
    0x2c831e0: mov    rdi,rbx
    0x2c831e3: call   1e99e60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::size() const@plt>
    0x2c831e8: cmp    ebp,eax
    0x2c831ea: jb     2c831c0
    0x2c831ec: mov    ebp,0xffffffff
    0x2c831f1: mov    eax,ebp
    0x2c831f3: add    rsp,0x10
    0x2c831f7: pop    rbx
    0x2c831f8: pop    r14
    0x2c831fa: pop    rbp
    0x2c831fb: ret
    */
    xp2::unimplemented(0x2c83180);
}

// XP2 pending 0x2c83200
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">) {
    /* XP2 assembly
    0x2c83200: push   rbp
    0x2c83201: push   r14
    0x2c83203: push   rbx
    0x2c83204: sub    rsp,0x10
    0x2c83208: mov    ebp,esi
    0x2c8320a: mov    rbx,rdi
    0x2c8320d: call   1f5ce90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const@plt>
    0x2c83212: cmp    eax,ebp
    0x2c83214: jbe    2c83235
    0x2c83216: mov    rdi,rbx
    0x2c83219: mov    esi,ebp
    0x2c8321b: call   1e6fde0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::At(unsigned int) const@plt>
    0x2c83220: test   rax,rax
    0x2c83223: je     2c8326b
    0x2c83225: mov    rdi,rax
    0x2c83228: add    rsp,0x10
    0x2c8322c: pop    rbx
    0x2c8322d: pop    r14
    0x2c8322f: pop    rbp
    0x2c83230: jmp    1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x2c83235: lea    r14,[rsp+0x8]
    0x2c8323a: mov    rdi,r14
    0x2c8323d: mov    esi,ebp
    0x2c8323f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83244: mov    rdi,r14
    0x2c83247: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8324c: test   al,al
    0x2c8324e: je     2c8326b
    0x2c83250: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83254: mov    rdi,rbx
    0x2c83257: call   1e304f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::Find(unsigned int) const@plt>
    0x2c8325c: test   rax,rax
    0x2c8325f: je     2c8326b
    0x2c83261: mov    rdi,rax
    0x2c83264: call   1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x2c83269: jmp    2c83272
    0x2c8326b: lea    rax,[rip+0x179ae0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83272: add    rsp,0x10
    0x2c83276: pop    rbx
    0x2c83277: pop    r14
    0x2c83279: pop    rbp
    0x2c8327a: ret
    */
    xp2::unimplemented(0x2c83200);
}

// XP2 pending 0x2c83280
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & kDefinitions, GameCore::VictoryTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>, GameCore::VictoryTypes">) {
    /* XP2 assembly
    0x2c83280: push   rbp
    0x2c83281: push   r14
    0x2c83283: push   rbx
    0x2c83284: sub    rsp,0x10
    0x2c83288: mov    ebp,esi
    0x2c8328a: mov    rbx,rdi
    0x2c8328d: call   1f5ce90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const@plt>
    0x2c83292: cmp    eax,ebp
    0x2c83294: jbe    2c832b5
    0x2c83296: mov    rdi,rbx
    0x2c83299: mov    esi,ebp
    0x2c8329b: call   1e6fde0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::At(unsigned int) const@plt>
    0x2c832a0: test   rax,rax
    0x2c832a3: je     2c832eb
    0x2c832a5: mov    rdi,rax
    0x2c832a8: add    rsp,0x10
    0x2c832ac: pop    rbx
    0x2c832ad: pop    r14
    0x2c832af: pop    rbp
    0x2c832b0: jmp    1f07070 <GameCore::Definition::Victory::GetName() const@plt>
    0x2c832b5: lea    r14,[rsp+0x8]
    0x2c832ba: mov    rdi,r14
    0x2c832bd: mov    esi,ebp
    0x2c832bf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c832c4: mov    rdi,r14
    0x2c832c7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c832cc: test   al,al
    0x2c832ce: je     2c832eb
    0x2c832d0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c832d4: mov    rdi,rbx
    0x2c832d7: call   1e304f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::Find(unsigned int) const@plt>
    0x2c832dc: test   rax,rax
    0x2c832df: je     2c832eb
    0x2c832e1: mov    rdi,rax
    0x2c832e4: call   1f07070 <GameCore::Definition::Victory::GetName() const@plt>
    0x2c832e9: jmp    2c832f2
    0x2c832eb: lea    rax,[rip+0x179a60]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c832f2: add    rsp,0x10
    0x2c832f6: pop    rbx
    0x2c832f7: pop    r14
    0x2c832f9: pop    rbp
    0x2c832fa: ret
    */
    xp2::unimplemented(0x2c83280);
}

// XP2 pending 0x2c83300
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">) {
    /* XP2 assembly
    0x2c83300: push   r14
    0x2c83302: push   rbx
    0x2c83303: push   rax
    0x2c83304: mov    ebx,esi
    0x2c83306: mov    r14,rdi
    0x2c83309: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2c8330e: cmp    eax,ebx
    0x2c83310: jbe    2c83330
    0x2c83312: mov    rdi,r14
    0x2c83315: mov    esi,ebx
    0x2c83317: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x2c8331c: test   rax,rax
    0x2c8331f: je     2c8334e
    0x2c83321: mov    rdi,rax
    0x2c83324: add    rsp,0x8
    0x2c83328: pop    rbx
    0x2c83329: pop    r14
    0x2c8332b: jmp    1fa1b40 <GameCore::Definition::Agenda::GetTypeHash() const@plt>
    0x2c83330: mov    r14,rsp
    0x2c83333: mov    rdi,r14
    0x2c83336: mov    esi,ebx
    0x2c83338: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8333d: mov    rdi,r14
    0x2c83340: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83345: test   al,al
    0x2c83347: je     2c8334e
    0x2c83349: mov    eax,DWORD PTR [rsp]
    0x2c8334c: jmp    2c83353
    0x2c8334e: mov    eax,0xffffffff
    0x2c83353: add    rsp,0x8
    0x2c83357: pop    rbx
    0x2c83358: pop    r14
    0x2c8335a: ret
    */
    xp2::unimplemented(0x2c83300);
}

// XP2 pending 0x2c83360
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">) {
    /* XP2 assembly
    0x2c83360: push   rbp
    0x2c83361: push   r14
    0x2c83363: push   rbx
    0x2c83364: sub    rsp,0x10
    0x2c83368: mov    ebp,esi
    0x2c8336a: mov    rbx,rdi
    0x2c8336d: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2c83372: cmp    eax,ebp
    0x2c83374: ja     2c833d1
    0x2c83376: lea    r14,[rsp+0x8]
    0x2c8337b: mov    rdi,r14
    0x2c8337e: mov    esi,ebp
    0x2c83380: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83385: mov    rdi,r14
    0x2c83388: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8338d: test   al,al
    0x2c8338f: je     2c833cc
    0x2c83391: mov    rdi,rbx
    0x2c83394: call   1fa27e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::size() const@plt>
    0x2c83399: test   eax,eax
    0x2c8339b: je     2c833cc
    0x2c8339d: xor    ebp,ebp
    0x2c8339f: nop
    0x2c833a0: mov    rdi,rbx
    0x2c833a3: mov    esi,ebp
    0x2c833a5: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x2c833aa: test   rax,rax
    0x2c833ad: je     2c833bd
    0x2c833af: mov    rdi,rax
    0x2c833b2: call   1fa1b40 <GameCore::Definition::Agenda::GetTypeHash() const@plt>
    0x2c833b7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c833bb: je     2c833d1
    0x2c833bd: add    ebp,0x1
    0x2c833c0: mov    rdi,rbx
    0x2c833c3: call   1fa27e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::size() const@plt>
    0x2c833c8: cmp    ebp,eax
    0x2c833ca: jb     2c833a0
    0x2c833cc: mov    ebp,0xffffffff
    0x2c833d1: mov    eax,ebp
    0x2c833d3: add    rsp,0x10
    0x2c833d7: pop    rbx
    0x2c833d8: pop    r14
    0x2c833da: pop    rbp
    0x2c833db: ret
    */
    xp2::unimplemented(0x2c83360);
}

// XP2 pending 0x2c833e0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">) {
    /* XP2 assembly
    0x2c833e0: push   rbp
    0x2c833e1: push   r14
    0x2c833e3: push   rbx
    0x2c833e4: sub    rsp,0x10
    0x2c833e8: mov    ebp,esi
    0x2c833ea: mov    rbx,rdi
    0x2c833ed: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2c833f2: cmp    eax,ebp
    0x2c833f4: jbe    2c83415
    0x2c833f6: mov    rdi,rbx
    0x2c833f9: mov    esi,ebp
    0x2c833fb: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x2c83400: test   rax,rax
    0x2c83403: je     2c8344b
    0x2c83405: mov    rdi,rax
    0x2c83408: add    rsp,0x10
    0x2c8340c: pop    rbx
    0x2c8340d: pop    r14
    0x2c8340f: pop    rbp
    0x2c83410: jmp    1fa0130 <GameCore::Definition::Agenda::GetTypeName() const@plt>
    0x2c83415: lea    r14,[rsp+0x8]
    0x2c8341a: mov    rdi,r14
    0x2c8341d: mov    esi,ebp
    0x2c8341f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83424: mov    rdi,r14
    0x2c83427: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8342c: test   al,al
    0x2c8342e: je     2c8344b
    0x2c83430: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83434: mov    rdi,rbx
    0x2c83437: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x2c8343c: test   rax,rax
    0x2c8343f: je     2c8344b
    0x2c83441: mov    rdi,rax
    0x2c83444: call   1fa0130 <GameCore::Definition::Agenda::GetTypeName() const@plt>
    0x2c83449: jmp    2c83452
    0x2c8344b: lea    rax,[rip+0x179900]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83452: add    rsp,0x10
    0x2c83456: pop    rbx
    0x2c83457: pop    r14
    0x2c83459: pop    rbp
    0x2c8345a: ret
    */
    xp2::unimplemented(0x2c833e0);
}

// XP2 pending 0x2c83460
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>"> & kDefinitions, GameCore::AgendaTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::AgendaTypes">) {
    /* XP2 assembly
    0x2c83460: push   rbp
    0x2c83461: push   r14
    0x2c83463: push   rbx
    0x2c83464: sub    rsp,0x10
    0x2c83468: mov    ebp,esi
    0x2c8346a: mov    rbx,rdi
    0x2c8346d: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2c83472: cmp    eax,ebp
    0x2c83474: jbe    2c83495
    0x2c83476: mov    rdi,rbx
    0x2c83479: mov    esi,ebp
    0x2c8347b: call   1eeb8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::At(unsigned int) const@plt>
    0x2c83480: test   rax,rax
    0x2c83483: je     2c834cb
    0x2c83485: mov    rdi,rax
    0x2c83488: add    rsp,0x10
    0x2c8348c: pop    rbx
    0x2c8348d: pop    r14
    0x2c8348f: pop    rbp
    0x2c83490: jmp    1f660c0 <GameCore::Definition::Agenda::GetName() const@plt>
    0x2c83495: lea    r14,[rsp+0x8]
    0x2c8349a: mov    rdi,r14
    0x2c8349d: mov    esi,ebp
    0x2c8349f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c834a4: mov    rdi,r14
    0x2c834a7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c834ac: test   al,al
    0x2c834ae: je     2c834cb
    0x2c834b0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c834b4: mov    rdi,rbx
    0x2c834b7: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x2c834bc: test   rax,rax
    0x2c834bf: je     2c834cb
    0x2c834c1: mov    rdi,rax
    0x2c834c4: call   1f660c0 <GameCore::Definition::Agenda::GetName() const@plt>
    0x2c834c9: jmp    2c834d2
    0x2c834cb: lea    rax,[rip+0x179880]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c834d2: add    rsp,0x10
    0x2c834d6: pop    rbx
    0x2c834d7: pop    r14
    0x2c834d9: pop    rbp
    0x2c834da: ret
    */
    xp2::unimplemented(0x2c83460);
}

// XP2 pending 0x2c834e0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>"> & kDefinitions, GameCore::Diplomacy::Deal::Item::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2c834e0: push   r14
    0x2c834e2: push   rbx
    0x2c834e3: push   rax
    0x2c834e4: mov    ebx,esi
    0x2c834e6: mov    r14,rdi
    0x2c834e9: call   1edbdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const@plt>
    0x2c834ee: cmp    eax,ebx
    0x2c834f0: jbe    2c83510
    0x2c834f2: mov    rdi,r14
    0x2c834f5: mov    esi,ebx
    0x2c834f7: call   1fb01e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::At(unsigned int) const@plt>
    0x2c834fc: test   rax,rax
    0x2c834ff: je     2c8352e
    0x2c83501: mov    rdi,rax
    0x2c83504: add    rsp,0x8
    0x2c83508: pop    rbx
    0x2c83509: pop    r14
    0x2c8350b: jmp    1f7b6a0 <GameCore::Definition::DealItem::GetTypeHash() const@plt>
    0x2c83510: mov    r14,rsp
    0x2c83513: mov    rdi,r14
    0x2c83516: mov    esi,ebx
    0x2c83518: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8351d: mov    rdi,r14
    0x2c83520: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83525: test   al,al
    0x2c83527: je     2c8352e
    0x2c83529: mov    eax,DWORD PTR [rsp]
    0x2c8352c: jmp    2c83533
    0x2c8352e: mov    eax,0xffffffff
    0x2c83533: add    rsp,0x8
    0x2c83537: pop    rbx
    0x2c83538: pop    r14
    0x2c8353a: ret
    */
    xp2::unimplemented(0x2c834e0);
}

// XP2 pending 0x2c83540
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>"> & kDefinitions, GameCore::Diplomacy::Deal::Item::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2c83540: push   rbp
    0x2c83541: push   r14
    0x2c83543: push   rbx
    0x2c83544: sub    rsp,0x10
    0x2c83548: mov    ebp,esi
    0x2c8354a: mov    rbx,rdi
    0x2c8354d: call   1edbdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const@plt>
    0x2c83552: cmp    eax,ebp
    0x2c83554: ja     2c835b1
    0x2c83556: lea    r14,[rsp+0x8]
    0x2c8355b: mov    rdi,r14
    0x2c8355e: mov    esi,ebp
    0x2c83560: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83565: mov    rdi,r14
    0x2c83568: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8356d: test   al,al
    0x2c8356f: je     2c835ac
    0x2c83571: mov    rdi,rbx
    0x2c83574: call   1ed8010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::size() const@plt>
    0x2c83579: test   eax,eax
    0x2c8357b: je     2c835ac
    0x2c8357d: xor    ebp,ebp
    0x2c8357f: nop
    0x2c83580: mov    rdi,rbx
    0x2c83583: mov    esi,ebp
    0x2c83585: call   1fb01e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::At(unsigned int) const@plt>
    0x2c8358a: test   rax,rax
    0x2c8358d: je     2c8359d
    0x2c8358f: mov    rdi,rax
    0x2c83592: call   1f7b6a0 <GameCore::Definition::DealItem::GetTypeHash() const@plt>
    0x2c83597: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8359b: je     2c835b1
    0x2c8359d: add    ebp,0x1
    0x2c835a0: mov    rdi,rbx
    0x2c835a3: call   1ed8010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::size() const@plt>
    0x2c835a8: cmp    ebp,eax
    0x2c835aa: jb     2c83580
    0x2c835ac: mov    ebp,0xffffffff
    0x2c835b1: mov    eax,ebp
    0x2c835b3: add    rsp,0x10
    0x2c835b7: pop    rbx
    0x2c835b8: pop    r14
    0x2c835ba: pop    rbp
    0x2c835bb: ret
    */
    xp2::unimplemented(0x2c83540);
}

// XP2 pending 0x2c835c0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>"> & kDefinitions, GameCore::Diplomacy::Deal::Item::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2c835c0: push   rbp
    0x2c835c1: push   r14
    0x2c835c3: push   rbx
    0x2c835c4: sub    rsp,0x10
    0x2c835c8: mov    ebp,esi
    0x2c835ca: mov    rbx,rdi
    0x2c835cd: call   1edbdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const@plt>
    0x2c835d2: cmp    eax,ebp
    0x2c835d4: jbe    2c835f5
    0x2c835d6: mov    rdi,rbx
    0x2c835d9: mov    esi,ebp
    0x2c835db: call   1fb01e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::At(unsigned int) const@plt>
    0x2c835e0: test   rax,rax
    0x2c835e3: je     2c8362b
    0x2c835e5: mov    rdi,rax
    0x2c835e8: add    rsp,0x10
    0x2c835ec: pop    rbx
    0x2c835ed: pop    r14
    0x2c835ef: pop    rbp
    0x2c835f0: jmp    1f9c810 <GameCore::Definition::DealItem::GetTypeName() const@plt>
    0x2c835f5: lea    r14,[rsp+0x8]
    0x2c835fa: mov    rdi,r14
    0x2c835fd: mov    esi,ebp
    0x2c835ff: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83604: mov    rdi,r14
    0x2c83607: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8360c: test   al,al
    0x2c8360e: je     2c8362b
    0x2c83610: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83614: mov    rdi,rbx
    0x2c83617: call   1efa010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::Find(unsigned int) const@plt>
    0x2c8361c: test   rax,rax
    0x2c8361f: je     2c8362b
    0x2c83621: mov    rdi,rax
    0x2c83624: call   1f9c810 <GameCore::Definition::DealItem::GetTypeName() const@plt>
    0x2c83629: jmp    2c83632
    0x2c8362b: lea    rax,[rip+0x179720]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83632: add    rsp,0x10
    0x2c83636: pop    rbx
    0x2c83637: pop    r14
    0x2c83639: pop    rbp
    0x2c8363a: ret
    */
    xp2::unimplemented(0x2c835c0);
}

// XP2 pending 0x2c83640
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>"> & kDefinitions, GameCore::Diplomacy::Deal::Item::Types eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>, GameCore::Diplomacy::Deal::Item::Types">) {
    /* XP2 assembly
    0x2c83640: push   rbp
    0x2c83641: push   r14
    0x2c83643: push   rbx
    0x2c83644: sub    rsp,0x10
    0x2c83648: mov    ebp,esi
    0x2c8364a: mov    rbx,rdi
    0x2c8364d: call   1edbdd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::GetCount() const@plt>
    0x2c83652: cmp    eax,ebp
    0x2c83654: jbe    2c83675
    0x2c83656: mov    rdi,rbx
    0x2c83659: mov    esi,ebp
    0x2c8365b: call   1fb01e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::At(unsigned int) const@plt>
    0x2c83660: test   rax,rax
    0x2c83663: je     2c836ab
    0x2c83665: mov    rdi,rax
    0x2c83668: add    rsp,0x10
    0x2c8366c: pop    rbx
    0x2c8366d: pop    r14
    0x2c8366f: pop    rbp
    0x2c83670: jmp    1f85810 <GameCore::Definition::DealItem::GetName() const@plt>
    0x2c83675: lea    r14,[rsp+0x8]
    0x2c8367a: mov    rdi,r14
    0x2c8367d: mov    esi,ebp
    0x2c8367f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83684: mov    rdi,r14
    0x2c83687: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8368c: test   al,al
    0x2c8368e: je     2c836ab
    0x2c83690: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83694: mov    rdi,rbx
    0x2c83697: call   1efa010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DealItem>::Find(unsigned int) const@plt>
    0x2c8369c: test   rax,rax
    0x2c8369f: je     2c836ab
    0x2c836a1: mov    rdi,rax
    0x2c836a4: call   1f85810 <GameCore::Definition::DealItem::GetName() const@plt>
    0x2c836a9: jmp    2c836b2
    0x2c836ab: lea    rax,[rip+0x1796a0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c836b2: add    rsp,0x10
    0x2c836b6: pop    rbx
    0x2c836b7: pop    r14
    0x2c836b9: pop    rbp
    0x2c836ba: ret
    */
    xp2::unimplemented(0x2c83640);
}

// XP2 pending 0x2c836d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">) {
    /* XP2 assembly
    0x2c836d0: push   r14
    0x2c836d2: push   rbx
    0x2c836d3: push   rax
    0x2c836d4: mov    ebx,esi
    0x2c836d6: mov    r14,rdi
    0x2c836d9: call   1dff300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const@plt>
    0x2c836de: cmp    eax,ebx
    0x2c836e0: jbe    2c83700
    0x2c836e2: mov    rdi,r14
    0x2c836e5: mov    esi,ebx
    0x2c836e7: call   1f52380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::At(unsigned int) const@plt>
    0x2c836ec: test   rax,rax
    0x2c836ef: je     2c8371e
    0x2c836f1: mov    rdi,rax
    0x2c836f4: add    rsp,0x8
    0x2c836f8: pop    rbx
    0x2c836f9: pop    r14
    0x2c836fb: jmp    1f7a5f0 <GameCore::Definition::Gossip::GetTypeHash() const@plt>
    0x2c83700: mov    r14,rsp
    0x2c83703: mov    rdi,r14
    0x2c83706: mov    esi,ebx
    0x2c83708: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8370d: mov    rdi,r14
    0x2c83710: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83715: test   al,al
    0x2c83717: je     2c8371e
    0x2c83719: mov    eax,DWORD PTR [rsp]
    0x2c8371c: jmp    2c83723
    0x2c8371e: mov    eax,0xffffffff
    0x2c83723: add    rsp,0x8
    0x2c83727: pop    rbx
    0x2c83728: pop    r14
    0x2c8372a: ret
    */
    xp2::unimplemented(0x2c836d0);
}

// XP2 pending 0x2c83730
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">) {
    /* XP2 assembly
    0x2c83730: push   rbp
    0x2c83731: push   r14
    0x2c83733: push   rbx
    0x2c83734: sub    rsp,0x10
    0x2c83738: mov    ebp,esi
    0x2c8373a: mov    rbx,rdi
    0x2c8373d: call   1dff300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const@plt>
    0x2c83742: cmp    eax,ebp
    0x2c83744: ja     2c837a1
    0x2c83746: lea    r14,[rsp+0x8]
    0x2c8374b: mov    rdi,r14
    0x2c8374e: mov    esi,ebp
    0x2c83750: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83755: mov    rdi,r14
    0x2c83758: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8375d: test   al,al
    0x2c8375f: je     2c8379c
    0x2c83761: mov    rdi,rbx
    0x2c83764: call   1e48f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::size() const@plt>
    0x2c83769: test   eax,eax
    0x2c8376b: je     2c8379c
    0x2c8376d: xor    ebp,ebp
    0x2c8376f: nop
    0x2c83770: mov    rdi,rbx
    0x2c83773: mov    esi,ebp
    0x2c83775: call   1f52380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::At(unsigned int) const@plt>
    0x2c8377a: test   rax,rax
    0x2c8377d: je     2c8378d
    0x2c8377f: mov    rdi,rax
    0x2c83782: call   1f7a5f0 <GameCore::Definition::Gossip::GetTypeHash() const@plt>
    0x2c83787: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8378b: je     2c837a1
    0x2c8378d: add    ebp,0x1
    0x2c83790: mov    rdi,rbx
    0x2c83793: call   1e48f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::size() const@plt>
    0x2c83798: cmp    ebp,eax
    0x2c8379a: jb     2c83770
    0x2c8379c: mov    ebp,0xffffffff
    0x2c837a1: mov    eax,ebp
    0x2c837a3: add    rsp,0x10
    0x2c837a7: pop    rbx
    0x2c837a8: pop    r14
    0x2c837aa: pop    rbp
    0x2c837ab: ret
    */
    xp2::unimplemented(0x2c83730);
}

// XP2 pending 0x2c837b0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">) {
    /* XP2 assembly
    0x2c837b0: push   rbp
    0x2c837b1: push   r14
    0x2c837b3: push   rbx
    0x2c837b4: sub    rsp,0x10
    0x2c837b8: mov    ebp,esi
    0x2c837ba: mov    rbx,rdi
    0x2c837bd: call   1dff300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const@plt>
    0x2c837c2: cmp    eax,ebp
    0x2c837c4: jbe    2c837e5
    0x2c837c6: mov    rdi,rbx
    0x2c837c9: mov    esi,ebp
    0x2c837cb: call   1f52380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::At(unsigned int) const@plt>
    0x2c837d0: test   rax,rax
    0x2c837d3: je     2c8381b
    0x2c837d5: mov    rdi,rax
    0x2c837d8: add    rsp,0x10
    0x2c837dc: pop    rbx
    0x2c837dd: pop    r14
    0x2c837df: pop    rbp
    0x2c837e0: jmp    1f7cf00 <GameCore::Definition::Gossip::GetTypeName() const@plt>
    0x2c837e5: lea    r14,[rsp+0x8]
    0x2c837ea: mov    rdi,r14
    0x2c837ed: mov    esi,ebp
    0x2c837ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c837f4: mov    rdi,r14
    0x2c837f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c837fc: test   al,al
    0x2c837fe: je     2c8381b
    0x2c83800: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83804: mov    rdi,rbx
    0x2c83807: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x2c8380c: test   rax,rax
    0x2c8380f: je     2c8381b
    0x2c83811: mov    rdi,rax
    0x2c83814: call   1f7cf00 <GameCore::Definition::Gossip::GetTypeName() const@plt>
    0x2c83819: jmp    2c83822
    0x2c8381b: lea    rax,[rip+0x179530]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83822: add    rsp,0x10
    0x2c83826: pop    rbx
    0x2c83827: pop    r14
    0x2c83829: pop    rbp
    0x2c8382a: ret
    */
    xp2::unimplemented(0x2c837b0);
}

// XP2 pending 0x2c83830
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>"> & kDefinitions, GameCore::GossipTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>, GameCore::GossipTypes">) {
    /* XP2 assembly
    0x2c83830: push   rbp
    0x2c83831: push   r14
    0x2c83833: push   rbx
    0x2c83834: sub    rsp,0x10
    0x2c83838: mov    ebp,esi
    0x2c8383a: mov    rbx,rdi
    0x2c8383d: call   1dff300 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::GetCount() const@plt>
    0x2c83842: cmp    eax,ebp
    0x2c83844: jbe    2c83865
    0x2c83846: mov    rdi,rbx
    0x2c83849: mov    esi,ebp
    0x2c8384b: call   1f52380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::At(unsigned int) const@plt>
    0x2c83850: test   rax,rax
    0x2c83853: je     2c8389b
    0x2c83855: mov    rdi,rax
    0x2c83858: add    rsp,0x10
    0x2c8385c: pop    rbx
    0x2c8385d: pop    r14
    0x2c8385f: pop    rbp
    0x2c83860: jmp    1e67160 <GameCore::Definition::Gossip::GetDescription() const@plt>
    0x2c83865: lea    r14,[rsp+0x8]
    0x2c8386a: mov    rdi,r14
    0x2c8386d: mov    esi,ebp
    0x2c8386f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83874: mov    rdi,r14
    0x2c83877: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8387c: test   al,al
    0x2c8387e: je     2c8389b
    0x2c83880: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83884: mov    rdi,rbx
    0x2c83887: call   1e7c5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>::Find(unsigned int) const@plt>
    0x2c8388c: test   rax,rax
    0x2c8388f: je     2c8389b
    0x2c83891: mov    rdi,rax
    0x2c83894: call   1e67160 <GameCore::Definition::Gossip::GetDescription() const@plt>
    0x2c83899: jmp    2c838a2
    0x2c8389b: lea    rax,[rip+0x1794b0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c838a2: add    rsp,0x10
    0x2c838a6: pop    rbx
    0x2c838a7: pop    r14
    0x2c838a9: pop    rbp
    0x2c838aa: ret
    */
    xp2::unimplemented(0x2c83830);
}

// XP2 pending 0x2c838b0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">) {
    /* XP2 assembly
    0x2c838b0: push   r14
    0x2c838b2: push   rbx
    0x2c838b3: push   rax
    0x2c838b4: mov    ebx,esi
    0x2c838b6: mov    r14,rdi
    0x2c838b9: call   1e64620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const@plt>
    0x2c838be: cmp    eax,ebx
    0x2c838c0: jbe    2c838e0
    0x2c838c2: mov    rdi,r14
    0x2c838c5: mov    esi,ebx
    0x2c838c7: call   1e5a2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::At(unsigned int) const@plt>
    0x2c838cc: test   rax,rax
    0x2c838cf: je     2c838fe
    0x2c838d1: mov    rdi,rax
    0x2c838d4: add    rsp,0x8
    0x2c838d8: pop    rbx
    0x2c838d9: pop    r14
    0x2c838db: jmp    1f13bf0 <GameCore::Definition::Moment::GetTypeHash() const@plt>
    0x2c838e0: mov    r14,rsp
    0x2c838e3: mov    rdi,r14
    0x2c838e6: mov    esi,ebx
    0x2c838e8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c838ed: mov    rdi,r14
    0x2c838f0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c838f5: test   al,al
    0x2c838f7: je     2c838fe
    0x2c838f9: mov    eax,DWORD PTR [rsp]
    0x2c838fc: jmp    2c83903
    0x2c838fe: mov    eax,0xffffffff
    0x2c83903: add    rsp,0x8
    0x2c83907: pop    rbx
    0x2c83908: pop    r14
    0x2c8390a: ret
    */
    xp2::unimplemented(0x2c838b0);
}

// XP2 pending 0x2c83910
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">) {
    /* XP2 assembly
    0x2c83910: push   rbp
    0x2c83911: push   r14
    0x2c83913: push   rbx
    0x2c83914: sub    rsp,0x10
    0x2c83918: mov    ebp,esi
    0x2c8391a: mov    rbx,rdi
    0x2c8391d: call   1e64620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const@plt>
    0x2c83922: cmp    eax,ebp
    0x2c83924: ja     2c83981
    0x2c83926: lea    r14,[rsp+0x8]
    0x2c8392b: mov    rdi,r14
    0x2c8392e: mov    esi,ebp
    0x2c83930: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83935: mov    rdi,r14
    0x2c83938: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8393d: test   al,al
    0x2c8393f: je     2c8397c
    0x2c83941: mov    rdi,rbx
    0x2c83944: call   1e7e1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::size() const@plt>
    0x2c83949: test   eax,eax
    0x2c8394b: je     2c8397c
    0x2c8394d: xor    ebp,ebp
    0x2c8394f: nop
    0x2c83950: mov    rdi,rbx
    0x2c83953: mov    esi,ebp
    0x2c83955: call   1e5a2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::At(unsigned int) const@plt>
    0x2c8395a: test   rax,rax
    0x2c8395d: je     2c8396d
    0x2c8395f: mov    rdi,rax
    0x2c83962: call   1f13bf0 <GameCore::Definition::Moment::GetTypeHash() const@plt>
    0x2c83967: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8396b: je     2c83981
    0x2c8396d: add    ebp,0x1
    0x2c83970: mov    rdi,rbx
    0x2c83973: call   1e7e1f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::size() const@plt>
    0x2c83978: cmp    ebp,eax
    0x2c8397a: jb     2c83950
    0x2c8397c: mov    ebp,0xffffffff
    0x2c83981: mov    eax,ebp
    0x2c83983: add    rsp,0x10
    0x2c83987: pop    rbx
    0x2c83988: pop    r14
    0x2c8398a: pop    rbp
    0x2c8398b: ret
    */
    xp2::unimplemented(0x2c83910);
}

// XP2 pending 0x2c83990
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">) {
    /* XP2 assembly
    0x2c83990: push   rbp
    0x2c83991: push   r14
    0x2c83993: push   rbx
    0x2c83994: sub    rsp,0x10
    0x2c83998: mov    ebp,esi
    0x2c8399a: mov    rbx,rdi
    0x2c8399d: call   1e64620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const@plt>
    0x2c839a2: cmp    eax,ebp
    0x2c839a4: jbe    2c839c5
    0x2c839a6: mov    rdi,rbx
    0x2c839a9: mov    esi,ebp
    0x2c839ab: call   1e5a2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::At(unsigned int) const@plt>
    0x2c839b0: test   rax,rax
    0x2c839b3: je     2c839fb
    0x2c839b5: mov    rdi,rax
    0x2c839b8: add    rsp,0x10
    0x2c839bc: pop    rbx
    0x2c839bd: pop    r14
    0x2c839bf: pop    rbp
    0x2c839c0: jmp    1eaf450 <GameCore::Definition::Moment::GetTypeName() const@plt>
    0x2c839c5: lea    r14,[rsp+0x8]
    0x2c839ca: mov    rdi,r14
    0x2c839cd: mov    esi,ebp
    0x2c839cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c839d4: mov    rdi,r14
    0x2c839d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c839dc: test   al,al
    0x2c839de: je     2c839fb
    0x2c839e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c839e4: mov    rdi,rbx
    0x2c839e7: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x2c839ec: test   rax,rax
    0x2c839ef: je     2c839fb
    0x2c839f1: mov    rdi,rax
    0x2c839f4: call   1eaf450 <GameCore::Definition::Moment::GetTypeName() const@plt>
    0x2c839f9: jmp    2c83a02
    0x2c839fb: lea    rax,[rip+0x179350]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83a02: add    rsp,0x10
    0x2c83a06: pop    rbx
    0x2c83a07: pop    r14
    0x2c83a09: pop    rbp
    0x2c83a0a: ret
    */
    xp2::unimplemented(0x2c83990);
}

// XP2 pending 0x2c83a10
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>"> & kDefinitions, GameCore::MomentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>, GameCore::MomentTypes">) {
    /* XP2 assembly
    0x2c83a10: push   rbp
    0x2c83a11: push   r14
    0x2c83a13: push   rbx
    0x2c83a14: sub    rsp,0x10
    0x2c83a18: mov    ebp,esi
    0x2c83a1a: mov    rbx,rdi
    0x2c83a1d: call   1e64620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::GetCount() const@plt>
    0x2c83a22: cmp    eax,ebp
    0x2c83a24: jbe    2c83a45
    0x2c83a26: mov    rdi,rbx
    0x2c83a29: mov    esi,ebp
    0x2c83a2b: call   1e5a2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::At(unsigned int) const@plt>
    0x2c83a30: test   rax,rax
    0x2c83a33: je     2c83a7b
    0x2c83a35: mov    rdi,rax
    0x2c83a38: add    rsp,0x10
    0x2c83a3c: pop    rbx
    0x2c83a3d: pop    r14
    0x2c83a3f: pop    rbp
    0x2c83a40: jmp    1e81800 <GameCore::Definition::Moment::GetDescription() const@plt>
    0x2c83a45: lea    r14,[rsp+0x8]
    0x2c83a4a: mov    rdi,r14
    0x2c83a4d: mov    esi,ebp
    0x2c83a4f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83a54: mov    rdi,r14
    0x2c83a57: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83a5c: test   al,al
    0x2c83a5e: je     2c83a7b
    0x2c83a60: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83a64: mov    rdi,rbx
    0x2c83a67: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x2c83a6c: test   rax,rax
    0x2c83a6f: je     2c83a7b
    0x2c83a71: mov    rdi,rax
    0x2c83a74: call   1e81800 <GameCore::Definition::Moment::GetDescription() const@plt>
    0x2c83a79: jmp    2c83a82
    0x2c83a7b: lea    rax,[rip+0x1792d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83a82: add    rsp,0x10
    0x2c83a86: pop    rbx
    0x2c83a87: pop    r14
    0x2c83a89: pop    rbp
    0x2c83a8a: ret
    */
    xp2::unimplemented(0x2c83a10);
}

// XP2 pending 0x2c83c70
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x2c83c70: push   r14
    0x2c83c72: push   rbx
    0x2c83c73: push   rax
    0x2c83c74: mov    ebx,esi
    0x2c83c76: mov    r14,rdi
    0x2c83c79: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x2c83c7e: cmp    eax,ebx
    0x2c83c80: jbe    2c83ca0
    0x2c83c82: mov    rdi,r14
    0x2c83c85: mov    esi,ebx
    0x2c83c87: call   1ee5c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::At(unsigned int) const@plt>
    0x2c83c8c: test   rax,rax
    0x2c83c8f: je     2c83cbe
    0x2c83c91: mov    rdi,rax
    0x2c83c94: add    rsp,0x8
    0x2c83c98: pop    rbx
    0x2c83c99: pop    r14
    0x2c83c9b: jmp    1fac8d0 <GameCore::Definition::Continent::GetTypeHash() const@plt>
    0x2c83ca0: mov    r14,rsp
    0x2c83ca3: mov    rdi,r14
    0x2c83ca6: mov    esi,ebx
    0x2c83ca8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83cad: mov    rdi,r14
    0x2c83cb0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83cb5: test   al,al
    0x2c83cb7: je     2c83cbe
    0x2c83cb9: mov    eax,DWORD PTR [rsp]
    0x2c83cbc: jmp    2c83cc3
    0x2c83cbe: mov    eax,0xffffffff
    0x2c83cc3: add    rsp,0x8
    0x2c83cc7: pop    rbx
    0x2c83cc8: pop    r14
    0x2c83cca: ret
    */
    xp2::unimplemented(0x2c83c70);
}

// XP2 pending 0x2c83cd0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x2c83cd0: push   rbp
    0x2c83cd1: push   r14
    0x2c83cd3: push   rbx
    0x2c83cd4: sub    rsp,0x10
    0x2c83cd8: mov    ebp,esi
    0x2c83cda: mov    rbx,rdi
    0x2c83cdd: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x2c83ce2: cmp    eax,ebp
    0x2c83ce4: ja     2c83d41
    0x2c83ce6: lea    r14,[rsp+0x8]
    0x2c83ceb: mov    rdi,r14
    0x2c83cee: mov    esi,ebp
    0x2c83cf0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83cf5: mov    rdi,r14
    0x2c83cf8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83cfd: test   al,al
    0x2c83cff: je     2c83d3c
    0x2c83d01: mov    rdi,rbx
    0x2c83d04: call   1f23690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::size() const@plt>
    0x2c83d09: test   eax,eax
    0x2c83d0b: je     2c83d3c
    0x2c83d0d: xor    ebp,ebp
    0x2c83d0f: nop
    0x2c83d10: mov    rdi,rbx
    0x2c83d13: mov    esi,ebp
    0x2c83d15: call   1ee5c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::At(unsigned int) const@plt>
    0x2c83d1a: test   rax,rax
    0x2c83d1d: je     2c83d2d
    0x2c83d1f: mov    rdi,rax
    0x2c83d22: call   1fac8d0 <GameCore::Definition::Continent::GetTypeHash() const@plt>
    0x2c83d27: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c83d2b: je     2c83d41
    0x2c83d2d: add    ebp,0x1
    0x2c83d30: mov    rdi,rbx
    0x2c83d33: call   1f23690 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::size() const@plt>
    0x2c83d38: cmp    ebp,eax
    0x2c83d3a: jb     2c83d10
    0x2c83d3c: mov    ebp,0xffffffff
    0x2c83d41: mov    eax,ebp
    0x2c83d43: add    rsp,0x10
    0x2c83d47: pop    rbx
    0x2c83d48: pop    r14
    0x2c83d4a: pop    rbp
    0x2c83d4b: ret
    */
    xp2::unimplemented(0x2c83cd0);
}

// XP2 pending 0x2c83d50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x2c83d50: push   rbp
    0x2c83d51: push   r14
    0x2c83d53: push   rbx
    0x2c83d54: sub    rsp,0x10
    0x2c83d58: mov    ebp,esi
    0x2c83d5a: mov    rbx,rdi
    0x2c83d5d: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x2c83d62: cmp    eax,ebp
    0x2c83d64: jbe    2c83d85
    0x2c83d66: mov    rdi,rbx
    0x2c83d69: mov    esi,ebp
    0x2c83d6b: call   1ee5c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::At(unsigned int) const@plt>
    0x2c83d70: test   rax,rax
    0x2c83d73: je     2c83dbb
    0x2c83d75: mov    rdi,rax
    0x2c83d78: add    rsp,0x10
    0x2c83d7c: pop    rbx
    0x2c83d7d: pop    r14
    0x2c83d7f: pop    rbp
    0x2c83d80: jmp    1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x2c83d85: lea    r14,[rsp+0x8]
    0x2c83d8a: mov    rdi,r14
    0x2c83d8d: mov    esi,ebp
    0x2c83d8f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83d94: mov    rdi,r14
    0x2c83d97: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83d9c: test   al,al
    0x2c83d9e: je     2c83dbb
    0x2c83da0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83da4: mov    rdi,rbx
    0x2c83da7: call   1f836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::Find(unsigned int) const@plt>
    0x2c83dac: test   rax,rax
    0x2c83daf: je     2c83dbb
    0x2c83db1: mov    rdi,rax
    0x2c83db4: call   1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x2c83db9: jmp    2c83dc2
    0x2c83dbb: lea    rax,[rip+0x178f90]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83dc2: add    rsp,0x10
    0x2c83dc6: pop    rbx
    0x2c83dc7: pop    r14
    0x2c83dc9: pop    rbp
    0x2c83dca: ret
    */
    xp2::unimplemented(0x2c83d50);
}

// XP2 pending 0x2c83dd0
const char * GetTypeDisplayDescriptionT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>"> & kDefinitions, GameCore::ContinentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>, GameCore::ContinentTypes">) {
    /* XP2 assembly
    0x2c83dd0: push   rbp
    0x2c83dd1: push   r14
    0x2c83dd3: push   rbx
    0x2c83dd4: sub    rsp,0x10
    0x2c83dd8: mov    ebp,esi
    0x2c83dda: mov    rbx,rdi
    0x2c83ddd: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x2c83de2: cmp    eax,ebp
    0x2c83de4: jbe    2c83e05
    0x2c83de6: mov    rdi,rbx
    0x2c83de9: mov    esi,ebp
    0x2c83deb: call   1ee5c10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::At(unsigned int) const@plt>
    0x2c83df0: test   rax,rax
    0x2c83df3: je     2c83e3b
    0x2c83df5: mov    rdi,rax
    0x2c83df8: add    rsp,0x10
    0x2c83dfc: pop    rbx
    0x2c83dfd: pop    r14
    0x2c83dff: pop    rbp
    0x2c83e00: jmp    1e71800 <GameCore::Definition::Continent::GetDescription() const@plt>
    0x2c83e05: lea    r14,[rsp+0x8]
    0x2c83e0a: mov    rdi,r14
    0x2c83e0d: mov    esi,ebp
    0x2c83e0f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83e14: mov    rdi,r14
    0x2c83e17: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83e1c: test   al,al
    0x2c83e1e: je     2c83e3b
    0x2c83e20: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83e24: mov    rdi,rbx
    0x2c83e27: call   1f836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::Find(unsigned int) const@plt>
    0x2c83e2c: test   rax,rax
    0x2c83e2f: je     2c83e3b
    0x2c83e31: mov    rdi,rax
    0x2c83e34: call   1e71800 <GameCore::Definition::Continent::GetDescription() const@plt>
    0x2c83e39: jmp    2c83e42
    0x2c83e3b: lea    rax,[rip+0x178f10]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83e42: add    rsp,0x10
    0x2c83e46: pop    rbx
    0x2c83e47: pop    r14
    0x2c83e49: pop    rbp
    0x2c83e4a: ret
    */
    xp2::unimplemented(0x2c83dd0);
}

// XP2 pending 0x2c83e50
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2c83e50: push   r14
    0x2c83e52: push   rbx
    0x2c83e53: push   rax
    0x2c83e54: mov    ebx,esi
    0x2c83e56: mov    r14,rdi
    0x2c83e59: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2c83e5e: cmp    eax,ebx
    0x2c83e60: jbe    2c83e80
    0x2c83e62: mov    rdi,r14
    0x2c83e65: mov    esi,ebx
    0x2c83e67: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c83e6c: test   rax,rax
    0x2c83e6f: je     2c83e9e
    0x2c83e71: mov    rdi,rax
    0x2c83e74: add    rsp,0x8
    0x2c83e78: pop    rbx
    0x2c83e79: pop    r14
    0x2c83e7b: jmp    1f12d80 <GameCore::Definition::Government::GetTypeHash() const@plt>
    0x2c83e80: mov    r14,rsp
    0x2c83e83: mov    rdi,r14
    0x2c83e86: mov    esi,ebx
    0x2c83e88: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83e8d: mov    rdi,r14
    0x2c83e90: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83e95: test   al,al
    0x2c83e97: je     2c83e9e
    0x2c83e99: mov    eax,DWORD PTR [rsp]
    0x2c83e9c: jmp    2c83ea3
    0x2c83e9e: mov    eax,0xffffffff
    0x2c83ea3: add    rsp,0x8
    0x2c83ea7: pop    rbx
    0x2c83ea8: pop    r14
    0x2c83eaa: ret
    */
    xp2::unimplemented(0x2c83e50);
}

// XP2 pending 0x2c83eb0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2c83eb0: push   rbp
    0x2c83eb1: push   r14
    0x2c83eb3: push   rbx
    0x2c83eb4: sub    rsp,0x10
    0x2c83eb8: mov    ebp,esi
    0x2c83eba: mov    rbx,rdi
    0x2c83ebd: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2c83ec2: cmp    eax,ebp
    0x2c83ec4: ja     2c83f21
    0x2c83ec6: lea    r14,[rsp+0x8]
    0x2c83ecb: mov    rdi,r14
    0x2c83ece: mov    esi,ebp
    0x2c83ed0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83ed5: mov    rdi,r14
    0x2c83ed8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83edd: test   al,al
    0x2c83edf: je     2c83f1c
    0x2c83ee1: mov    rdi,rbx
    0x2c83ee4: call   1f71e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::size() const@plt>
    0x2c83ee9: test   eax,eax
    0x2c83eeb: je     2c83f1c
    0x2c83eed: xor    ebp,ebp
    0x2c83eef: nop
    0x2c83ef0: mov    rdi,rbx
    0x2c83ef3: mov    esi,ebp
    0x2c83ef5: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c83efa: test   rax,rax
    0x2c83efd: je     2c83f0d
    0x2c83eff: mov    rdi,rax
    0x2c83f02: call   1f12d80 <GameCore::Definition::Government::GetTypeHash() const@plt>
    0x2c83f07: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c83f0b: je     2c83f21
    0x2c83f0d: add    ebp,0x1
    0x2c83f10: mov    rdi,rbx
    0x2c83f13: call   1f71e80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::size() const@plt>
    0x2c83f18: cmp    ebp,eax
    0x2c83f1a: jb     2c83ef0
    0x2c83f1c: mov    ebp,0xffffffff
    0x2c83f21: mov    eax,ebp
    0x2c83f23: add    rsp,0x10
    0x2c83f27: pop    rbx
    0x2c83f28: pop    r14
    0x2c83f2a: pop    rbp
    0x2c83f2b: ret
    */
    xp2::unimplemented(0x2c83eb0);
}

// XP2 pending 0x2c83f30
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2c83f30: push   rbp
    0x2c83f31: push   r14
    0x2c83f33: push   rbx
    0x2c83f34: sub    rsp,0x10
    0x2c83f38: mov    ebp,esi
    0x2c83f3a: mov    rbx,rdi
    0x2c83f3d: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2c83f42: cmp    eax,ebp
    0x2c83f44: jbe    2c83f65
    0x2c83f46: mov    rdi,rbx
    0x2c83f49: mov    esi,ebp
    0x2c83f4b: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c83f50: test   rax,rax
    0x2c83f53: je     2c83f9b
    0x2c83f55: mov    rdi,rax
    0x2c83f58: add    rsp,0x10
    0x2c83f5c: pop    rbx
    0x2c83f5d: pop    r14
    0x2c83f5f: pop    rbp
    0x2c83f60: jmp    1f39c40 <GameCore::Definition::Government::GetTypeName() const@plt>
    0x2c83f65: lea    r14,[rsp+0x8]
    0x2c83f6a: mov    rdi,r14
    0x2c83f6d: mov    esi,ebp
    0x2c83f6f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83f74: mov    rdi,r14
    0x2c83f77: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83f7c: test   al,al
    0x2c83f7e: je     2c83f9b
    0x2c83f80: mov    esi,DWORD PTR [rsp+0x8]
    0x2c83f84: mov    rdi,rbx
    0x2c83f87: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c83f8c: test   rax,rax
    0x2c83f8f: je     2c83f9b
    0x2c83f91: mov    rdi,rax
    0x2c83f94: call   1f39c40 <GameCore::Definition::Government::GetTypeName() const@plt>
    0x2c83f99: jmp    2c83fa2
    0x2c83f9b: lea    rax,[rip+0x178db0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c83fa2: add    rsp,0x10
    0x2c83fa6: pop    rbx
    0x2c83fa7: pop    r14
    0x2c83fa9: pop    rbp
    0x2c83faa: ret
    */
    xp2::unimplemented(0x2c83f30);
}

// XP2 pending 0x2c83fb0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & kDefinitions, GameCore::GovernmentTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::GovernmentTypes">) {
    /* XP2 assembly
    0x2c83fb0: push   rbp
    0x2c83fb1: push   r14
    0x2c83fb3: push   rbx
    0x2c83fb4: sub    rsp,0x10
    0x2c83fb8: mov    ebp,esi
    0x2c83fba: mov    rbx,rdi
    0x2c83fbd: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2c83fc2: cmp    eax,ebp
    0x2c83fc4: jbe    2c83fe5
    0x2c83fc6: mov    rdi,rbx
    0x2c83fc9: mov    esi,ebp
    0x2c83fcb: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c83fd0: test   rax,rax
    0x2c83fd3: je     2c8401b
    0x2c83fd5: mov    rdi,rax
    0x2c83fd8: add    rsp,0x10
    0x2c83fdc: pop    rbx
    0x2c83fdd: pop    r14
    0x2c83fdf: pop    rbp
    0x2c83fe0: jmp    1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c83fe5: lea    r14,[rsp+0x8]
    0x2c83fea: mov    rdi,r14
    0x2c83fed: mov    esi,ebp
    0x2c83fef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c83ff4: mov    rdi,r14
    0x2c83ff7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c83ffc: test   al,al
    0x2c83ffe: je     2c8401b
    0x2c84000: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84004: mov    rdi,rbx
    0x2c84007: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c8400c: test   rax,rax
    0x2c8400f: je     2c8401b
    0x2c84011: mov    rdi,rax
    0x2c84014: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c84019: jmp    2c84022
    0x2c8401b: lea    rax,[rip+0x178d30]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84022: add    rsp,0x10
    0x2c84026: pop    rbx
    0x2c84027: pop    r14
    0x2c84029: pop    rbp
    0x2c8402a: ret
    */
    xp2::unimplemented(0x2c83fb0);
}

// XP2 pending 0x2c84030
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c84030: push   r14
    0x2c84032: push   rbx
    0x2c84033: push   rax
    0x2c84034: mov    ebx,esi
    0x2c84036: mov    r14,rdi
    0x2c84039: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2c8403e: cmp    eax,ebx
    0x2c84040: jbe    2c84060
    0x2c84042: mov    rdi,r14
    0x2c84045: mov    esi,ebx
    0x2c84047: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c8404c: test   rax,rax
    0x2c8404f: je     2c8407e
    0x2c84051: mov    rdi,rax
    0x2c84054: add    rsp,0x8
    0x2c84058: pop    rbx
    0x2c84059: pop    r14
    0x2c8405b: jmp    1f45e00 <GameCore::Definition::Civic::GetTypeHash() const@plt>
    0x2c84060: mov    r14,rsp
    0x2c84063: mov    rdi,r14
    0x2c84066: mov    esi,ebx
    0x2c84068: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8406d: mov    rdi,r14
    0x2c84070: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84075: test   al,al
    0x2c84077: je     2c8407e
    0x2c84079: mov    eax,DWORD PTR [rsp]
    0x2c8407c: jmp    2c84083
    0x2c8407e: mov    eax,0xffffffff
    0x2c84083: add    rsp,0x8
    0x2c84087: pop    rbx
    0x2c84088: pop    r14
    0x2c8408a: ret
    */
    xp2::unimplemented(0x2c84030);
}

// XP2 pending 0x2c84090
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c84090: push   rbp
    0x2c84091: push   r14
    0x2c84093: push   rbx
    0x2c84094: sub    rsp,0x10
    0x2c84098: mov    ebp,esi
    0x2c8409a: mov    rbx,rdi
    0x2c8409d: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2c840a2: cmp    eax,ebp
    0x2c840a4: ja     2c84101
    0x2c840a6: lea    r14,[rsp+0x8]
    0x2c840ab: mov    rdi,r14
    0x2c840ae: mov    esi,ebp
    0x2c840b0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c840b5: mov    rdi,r14
    0x2c840b8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c840bd: test   al,al
    0x2c840bf: je     2c840fc
    0x2c840c1: mov    rdi,rbx
    0x2c840c4: call   1dfe9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::size() const@plt>
    0x2c840c9: test   eax,eax
    0x2c840cb: je     2c840fc
    0x2c840cd: xor    ebp,ebp
    0x2c840cf: nop
    0x2c840d0: mov    rdi,rbx
    0x2c840d3: mov    esi,ebp
    0x2c840d5: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c840da: test   rax,rax
    0x2c840dd: je     2c840ed
    0x2c840df: mov    rdi,rax
    0x2c840e2: call   1f45e00 <GameCore::Definition::Civic::GetTypeHash() const@plt>
    0x2c840e7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c840eb: je     2c84101
    0x2c840ed: add    ebp,0x1
    0x2c840f0: mov    rdi,rbx
    0x2c840f3: call   1dfe9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::size() const@plt>
    0x2c840f8: cmp    ebp,eax
    0x2c840fa: jb     2c840d0
    0x2c840fc: mov    ebp,0xffffffff
    0x2c84101: mov    eax,ebp
    0x2c84103: add    rsp,0x10
    0x2c84107: pop    rbx
    0x2c84108: pop    r14
    0x2c8410a: pop    rbp
    0x2c8410b: ret
    */
    xp2::unimplemented(0x2c84090);
}

// XP2 pending 0x2c84110
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c84110: push   rbp
    0x2c84111: push   r14
    0x2c84113: push   rbx
    0x2c84114: sub    rsp,0x10
    0x2c84118: mov    ebp,esi
    0x2c8411a: mov    rbx,rdi
    0x2c8411d: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2c84122: cmp    eax,ebp
    0x2c84124: jbe    2c84145
    0x2c84126: mov    rdi,rbx
    0x2c84129: mov    esi,ebp
    0x2c8412b: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c84130: test   rax,rax
    0x2c84133: je     2c8417b
    0x2c84135: mov    rdi,rax
    0x2c84138: add    rsp,0x10
    0x2c8413c: pop    rbx
    0x2c8413d: pop    r14
    0x2c8413f: pop    rbp
    0x2c84140: jmp    1f35d60 <GameCore::Definition::Civic::GetTypeName() const@plt>
    0x2c84145: lea    r14,[rsp+0x8]
    0x2c8414a: mov    rdi,r14
    0x2c8414d: mov    esi,ebp
    0x2c8414f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84154: mov    rdi,r14
    0x2c84157: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8415c: test   al,al
    0x2c8415e: je     2c8417b
    0x2c84160: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84164: mov    rdi,rbx
    0x2c84167: call   1eafa00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::Find(unsigned int) const@plt>
    0x2c8416c: test   rax,rax
    0x2c8416f: je     2c8417b
    0x2c84171: mov    rdi,rax
    0x2c84174: call   1f35d60 <GameCore::Definition::Civic::GetTypeName() const@plt>
    0x2c84179: jmp    2c84182
    0x2c8417b: lea    rax,[rip+0x178bd0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84182: add    rsp,0x10
    0x2c84186: pop    rbx
    0x2c84187: pop    r14
    0x2c84189: pop    rbp
    0x2c8418a: ret
    */
    xp2::unimplemented(0x2c84110);
}

// XP2 pending 0x2c84190
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>"> & kDefinitions, GameCore::CivicTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::CivicTypes">) {
    /* XP2 assembly
    0x2c84190: push   rbp
    0x2c84191: push   r14
    0x2c84193: push   rbx
    0x2c84194: sub    rsp,0x10
    0x2c84198: mov    ebp,esi
    0x2c8419a: mov    rbx,rdi
    0x2c8419d: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2c841a2: cmp    eax,ebp
    0x2c841a4: jbe    2c841c5
    0x2c841a6: mov    rdi,rbx
    0x2c841a9: mov    esi,ebp
    0x2c841ab: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c841b0: test   rax,rax
    0x2c841b3: je     2c841fb
    0x2c841b5: mov    rdi,rax
    0x2c841b8: add    rsp,0x10
    0x2c841bc: pop    rbx
    0x2c841bd: pop    r14
    0x2c841bf: pop    rbp
    0x2c841c0: jmp    1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c841c5: lea    r14,[rsp+0x8]
    0x2c841ca: mov    rdi,r14
    0x2c841cd: mov    esi,ebp
    0x2c841cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c841d4: mov    rdi,r14
    0x2c841d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c841dc: test   al,al
    0x2c841de: je     2c841fb
    0x2c841e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c841e4: mov    rdi,rbx
    0x2c841e7: call   1eafa00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::Find(unsigned int) const@plt>
    0x2c841ec: test   rax,rax
    0x2c841ef: je     2c841fb
    0x2c841f1: mov    rdi,rax
    0x2c841f4: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c841f9: jmp    2c84202
    0x2c841fb: lea    rax,[rip+0x178b50]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84202: add    rsp,0x10
    0x2c84206: pop    rbx
    0x2c84207: pop    r14
    0x2c84209: pop    rbp
    0x2c8420a: ret
    */
    xp2::unimplemented(0x2c84190);
}

// XP2 pending 0x2c84210
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c84210: push   r14
    0x2c84212: push   rbx
    0x2c84213: push   rax
    0x2c84214: mov    ebx,esi
    0x2c84216: mov    r14,rdi
    0x2c84219: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2c8421e: cmp    eax,ebx
    0x2c84220: jbe    2c84240
    0x2c84222: mov    rdi,r14
    0x2c84225: mov    esi,ebx
    0x2c84227: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c8422c: test   rax,rax
    0x2c8422f: je     2c8425e
    0x2c84231: mov    rdi,rax
    0x2c84234: add    rsp,0x8
    0x2c84238: pop    rbx
    0x2c84239: pop    r14
    0x2c8423b: jmp    1e196f0 <GameCore::Definition::Technology::GetTypeHash() const@plt>
    0x2c84240: mov    r14,rsp
    0x2c84243: mov    rdi,r14
    0x2c84246: mov    esi,ebx
    0x2c84248: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8424d: mov    rdi,r14
    0x2c84250: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84255: test   al,al
    0x2c84257: je     2c8425e
    0x2c84259: mov    eax,DWORD PTR [rsp]
    0x2c8425c: jmp    2c84263
    0x2c8425e: mov    eax,0xffffffff
    0x2c84263: add    rsp,0x8
    0x2c84267: pop    rbx
    0x2c84268: pop    r14
    0x2c8426a: ret
    */
    xp2::unimplemented(0x2c84210);
}

// XP2 pending 0x2c84270
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c84270: push   rbp
    0x2c84271: push   r14
    0x2c84273: push   rbx
    0x2c84274: sub    rsp,0x10
    0x2c84278: mov    ebp,esi
    0x2c8427a: mov    rbx,rdi
    0x2c8427d: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2c84282: cmp    eax,ebp
    0x2c84284: ja     2c842e1
    0x2c84286: lea    r14,[rsp+0x8]
    0x2c8428b: mov    rdi,r14
    0x2c8428e: mov    esi,ebp
    0x2c84290: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84295: mov    rdi,r14
    0x2c84298: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8429d: test   al,al
    0x2c8429f: je     2c842dc
    0x2c842a1: mov    rdi,rbx
    0x2c842a4: call   1ec6fb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::size() const@plt>
    0x2c842a9: test   eax,eax
    0x2c842ab: je     2c842dc
    0x2c842ad: xor    ebp,ebp
    0x2c842af: nop
    0x2c842b0: mov    rdi,rbx
    0x2c842b3: mov    esi,ebp
    0x2c842b5: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c842ba: test   rax,rax
    0x2c842bd: je     2c842cd
    0x2c842bf: mov    rdi,rax
    0x2c842c2: call   1e196f0 <GameCore::Definition::Technology::GetTypeHash() const@plt>
    0x2c842c7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c842cb: je     2c842e1
    0x2c842cd: add    ebp,0x1
    0x2c842d0: mov    rdi,rbx
    0x2c842d3: call   1ec6fb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::size() const@plt>
    0x2c842d8: cmp    ebp,eax
    0x2c842da: jb     2c842b0
    0x2c842dc: mov    ebp,0xffffffff
    0x2c842e1: mov    eax,ebp
    0x2c842e3: add    rsp,0x10
    0x2c842e7: pop    rbx
    0x2c842e8: pop    r14
    0x2c842ea: pop    rbp
    0x2c842eb: ret
    */
    xp2::unimplemented(0x2c84270);
}

// XP2 pending 0x2c842f0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c842f0: push   rbp
    0x2c842f1: push   r14
    0x2c842f3: push   rbx
    0x2c842f4: sub    rsp,0x10
    0x2c842f8: mov    ebp,esi
    0x2c842fa: mov    rbx,rdi
    0x2c842fd: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2c84302: cmp    eax,ebp
    0x2c84304: jbe    2c84325
    0x2c84306: mov    rdi,rbx
    0x2c84309: mov    esi,ebp
    0x2c8430b: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c84310: test   rax,rax
    0x2c84313: je     2c8435b
    0x2c84315: mov    rdi,rax
    0x2c84318: add    rsp,0x10
    0x2c8431c: pop    rbx
    0x2c8431d: pop    r14
    0x2c8431f: pop    rbp
    0x2c84320: jmp    1e6a670 <GameCore::Definition::Technology::GetTypeName() const@plt>
    0x2c84325: lea    r14,[rsp+0x8]
    0x2c8432a: mov    rdi,r14
    0x2c8432d: mov    esi,ebp
    0x2c8432f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84334: mov    rdi,r14
    0x2c84337: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8433c: test   al,al
    0x2c8433e: je     2c8435b
    0x2c84340: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84344: mov    rdi,rbx
    0x2c84347: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x2c8434c: test   rax,rax
    0x2c8434f: je     2c8435b
    0x2c84351: mov    rdi,rax
    0x2c84354: call   1e6a670 <GameCore::Definition::Technology::GetTypeName() const@plt>
    0x2c84359: jmp    2c84362
    0x2c8435b: lea    rax,[rip+0x1789f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84362: add    rsp,0x10
    0x2c84366: pop    rbx
    0x2c84367: pop    r14
    0x2c84369: pop    rbp
    0x2c8436a: ret
    */
    xp2::unimplemented(0x2c842f0);
}

// XP2 pending 0x2c84370
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & kDefinitions, GameCore::TechTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::TechTypes">) {
    /* XP2 assembly
    0x2c84370: push   rbp
    0x2c84371: push   r14
    0x2c84373: push   rbx
    0x2c84374: sub    rsp,0x10
    0x2c84378: mov    ebp,esi
    0x2c8437a: mov    rbx,rdi
    0x2c8437d: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2c84382: cmp    eax,ebp
    0x2c84384: jbe    2c843a5
    0x2c84386: mov    rdi,rbx
    0x2c84389: mov    esi,ebp
    0x2c8438b: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c84390: test   rax,rax
    0x2c84393: je     2c843db
    0x2c84395: mov    rdi,rax
    0x2c84398: add    rsp,0x10
    0x2c8439c: pop    rbx
    0x2c8439d: pop    r14
    0x2c8439f: pop    rbp
    0x2c843a0: jmp    1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c843a5: lea    r14,[rsp+0x8]
    0x2c843aa: mov    rdi,r14
    0x2c843ad: mov    esi,ebp
    0x2c843af: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c843b4: mov    rdi,r14
    0x2c843b7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c843bc: test   al,al
    0x2c843be: je     2c843db
    0x2c843c0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c843c4: mov    rdi,rbx
    0x2c843c7: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x2c843cc: test   rax,rax
    0x2c843cf: je     2c843db
    0x2c843d1: mov    rdi,rax
    0x2c843d4: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c843d9: jmp    2c843e2
    0x2c843db: lea    rax,[rip+0x178970]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c843e2: add    rsp,0x10
    0x2c843e6: pop    rbx
    0x2c843e7: pop    r14
    0x2c843e9: pop    rbp
    0x2c843ea: ret
    */
    xp2::unimplemented(0x2c84370);
}

// XP2 pending 0x2c843f0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2c843f0: push   r14
    0x2c843f2: push   rbx
    0x2c843f3: push   rax
    0x2c843f4: mov    ebx,esi
    0x2c843f6: mov    r14,rdi
    0x2c843f9: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2c843fe: cmp    eax,ebx
    0x2c84400: jbe    2c84420
    0x2c84402: mov    rdi,r14
    0x2c84405: mov    esi,ebx
    0x2c84407: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2c8440c: test   rax,rax
    0x2c8440f: je     2c8443e
    0x2c84411: mov    rdi,rax
    0x2c84414: add    rsp,0x8
    0x2c84418: pop    rbx
    0x2c84419: pop    r14
    0x2c8441b: jmp    1ebf4b0 <GameCore::Definition::Religion::GetTypeHash() const@plt>
    0x2c84420: mov    r14,rsp
    0x2c84423: mov    rdi,r14
    0x2c84426: mov    esi,ebx
    0x2c84428: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8442d: mov    rdi,r14
    0x2c84430: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84435: test   al,al
    0x2c84437: je     2c8443e
    0x2c84439: mov    eax,DWORD PTR [rsp]
    0x2c8443c: jmp    2c84443
    0x2c8443e: mov    eax,0xffffffff
    0x2c84443: add    rsp,0x8
    0x2c84447: pop    rbx
    0x2c84448: pop    r14
    0x2c8444a: ret
    */
    xp2::unimplemented(0x2c843f0);
}

// XP2 pending 0x2c84450
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2c84450: push   rbp
    0x2c84451: push   r14
    0x2c84453: push   rbx
    0x2c84454: sub    rsp,0x10
    0x2c84458: mov    ebp,esi
    0x2c8445a: mov    rbx,rdi
    0x2c8445d: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2c84462: cmp    eax,ebp
    0x2c84464: ja     2c844c1
    0x2c84466: lea    r14,[rsp+0x8]
    0x2c8446b: mov    rdi,r14
    0x2c8446e: mov    esi,ebp
    0x2c84470: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84475: mov    rdi,r14
    0x2c84478: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8447d: test   al,al
    0x2c8447f: je     2c844bc
    0x2c84481: mov    rdi,rbx
    0x2c84484: call   1f3bd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::size() const@plt>
    0x2c84489: test   eax,eax
    0x2c8448b: je     2c844bc
    0x2c8448d: xor    ebp,ebp
    0x2c8448f: nop
    0x2c84490: mov    rdi,rbx
    0x2c84493: mov    esi,ebp
    0x2c84495: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2c8449a: test   rax,rax
    0x2c8449d: je     2c844ad
    0x2c8449f: mov    rdi,rax
    0x2c844a2: call   1ebf4b0 <GameCore::Definition::Religion::GetTypeHash() const@plt>
    0x2c844a7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c844ab: je     2c844c1
    0x2c844ad: add    ebp,0x1
    0x2c844b0: mov    rdi,rbx
    0x2c844b3: call   1f3bd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::size() const@plt>
    0x2c844b8: cmp    ebp,eax
    0x2c844ba: jb     2c84490
    0x2c844bc: mov    ebp,0xffffffff
    0x2c844c1: mov    eax,ebp
    0x2c844c3: add    rsp,0x10
    0x2c844c7: pop    rbx
    0x2c844c8: pop    r14
    0x2c844ca: pop    rbp
    0x2c844cb: ret
    */
    xp2::unimplemented(0x2c84450);
}

// XP2 pending 0x2c844d0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2c844d0: push   rbp
    0x2c844d1: push   r14
    0x2c844d3: push   rbx
    0x2c844d4: sub    rsp,0x10
    0x2c844d8: mov    ebp,esi
    0x2c844da: mov    rbx,rdi
    0x2c844dd: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2c844e2: cmp    eax,ebp
    0x2c844e4: jbe    2c84505
    0x2c844e6: mov    rdi,rbx
    0x2c844e9: mov    esi,ebp
    0x2c844eb: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2c844f0: test   rax,rax
    0x2c844f3: je     2c8453b
    0x2c844f5: mov    rdi,rax
    0x2c844f8: add    rsp,0x10
    0x2c844fc: pop    rbx
    0x2c844fd: pop    r14
    0x2c844ff: pop    rbp
    0x2c84500: jmp    1eb4bc0 <GameCore::Definition::Religion::GetTypeName() const@plt>
    0x2c84505: lea    r14,[rsp+0x8]
    0x2c8450a: mov    rdi,r14
    0x2c8450d: mov    esi,ebp
    0x2c8450f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84514: mov    rdi,r14
    0x2c84517: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8451c: test   al,al
    0x2c8451e: je     2c8453b
    0x2c84520: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84524: mov    rdi,rbx
    0x2c84527: call   1f42dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::Find(unsigned int) const@plt>
    0x2c8452c: test   rax,rax
    0x2c8452f: je     2c8453b
    0x2c84531: mov    rdi,rax
    0x2c84534: call   1eb4bc0 <GameCore::Definition::Religion::GetTypeName() const@plt>
    0x2c84539: jmp    2c84542
    0x2c8453b: lea    rax,[rip+0x178810]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84542: add    rsp,0x10
    0x2c84546: pop    rbx
    0x2c84547: pop    r14
    0x2c84549: pop    rbp
    0x2c8454a: ret
    */
    xp2::unimplemented(0x2c844d0);
}

// XP2 pending 0x2c84550
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & kDefinitions, GameCore::ReligionTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>, GameCore::ReligionTypes">) {
    /* XP2 assembly
    0x2c84550: push   rbp
    0x2c84551: push   r14
    0x2c84553: push   rbx
    0x2c84554: sub    rsp,0x10
    0x2c84558: mov    ebp,esi
    0x2c8455a: mov    rbx,rdi
    0x2c8455d: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2c84562: cmp    eax,ebp
    0x2c84564: jbe    2c84585
    0x2c84566: mov    rdi,rbx
    0x2c84569: mov    esi,ebp
    0x2c8456b: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2c84570: test   rax,rax
    0x2c84573: je     2c845bb
    0x2c84575: mov    rdi,rax
    0x2c84578: add    rsp,0x10
    0x2c8457c: pop    rbx
    0x2c8457d: pop    r14
    0x2c8457f: pop    rbp
    0x2c84580: jmp    1eb21f0 <GameCore::Definition::Religion::GetName() const@plt>
    0x2c84585: lea    r14,[rsp+0x8]
    0x2c8458a: mov    rdi,r14
    0x2c8458d: mov    esi,ebp
    0x2c8458f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84594: mov    rdi,r14
    0x2c84597: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8459c: test   al,al
    0x2c8459e: je     2c845bb
    0x2c845a0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c845a4: mov    rdi,rbx
    0x2c845a7: call   1f42dc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::Find(unsigned int) const@plt>
    0x2c845ac: test   rax,rax
    0x2c845af: je     2c845bb
    0x2c845b1: mov    rdi,rax
    0x2c845b4: call   1eb21f0 <GameCore::Definition::Religion::GetName() const@plt>
    0x2c845b9: jmp    2c845c2
    0x2c845bb: lea    rax,[rip+0x178790]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c845c2: add    rsp,0x10
    0x2c845c6: pop    rbx
    0x2c845c7: pop    r14
    0x2c845c9: pop    rbp
    0x2c845ca: ret
    */
    xp2::unimplemented(0x2c84550);
}

// XP2 pending 0x2c845d0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2c845d0: push   r14
    0x2c845d2: push   rbx
    0x2c845d3: push   rax
    0x2c845d4: mov    ebx,esi
    0x2c845d6: mov    r14,rdi
    0x2c845d9: call   1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2c845de: cmp    eax,ebx
    0x2c845e0: jbe    2c84600
    0x2c845e2: mov    rdi,r14
    0x2c845e5: mov    esi,ebx
    0x2c845e7: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2c845ec: test   rax,rax
    0x2c845ef: je     2c8461e
    0x2c845f1: mov    rdi,rax
    0x2c845f4: add    rsp,0x8
    0x2c845f8: pop    rbx
    0x2c845f9: pop    r14
    0x2c845fb: jmp    1ed79c0 <GameCore::Definition::Belief::GetTypeHash() const@plt>
    0x2c84600: mov    r14,rsp
    0x2c84603: mov    rdi,r14
    0x2c84606: mov    esi,ebx
    0x2c84608: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c8460d: mov    rdi,r14
    0x2c84610: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84615: test   al,al
    0x2c84617: je     2c8461e
    0x2c84619: mov    eax,DWORD PTR [rsp]
    0x2c8461c: jmp    2c84623
    0x2c8461e: mov    eax,0xffffffff
    0x2c84623: add    rsp,0x8
    0x2c84627: pop    rbx
    0x2c84628: pop    r14
    0x2c8462a: ret
    */
    xp2::unimplemented(0x2c845d0);
}

// XP2 pending 0x2c84630
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2c84630: push   rbp
    0x2c84631: push   r14
    0x2c84633: push   rbx
    0x2c84634: sub    rsp,0x10
    0x2c84638: mov    ebp,esi
    0x2c8463a: mov    rbx,rdi
    0x2c8463d: call   1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2c84642: cmp    eax,ebp
    0x2c84644: ja     2c846a1
    0x2c84646: lea    r14,[rsp+0x8]
    0x2c8464b: mov    rdi,r14
    0x2c8464e: mov    esi,ebp
    0x2c84650: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84655: mov    rdi,r14
    0x2c84658: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8465d: test   al,al
    0x2c8465f: je     2c8469c
    0x2c84661: mov    rdi,rbx
    0x2c84664: call   1ead200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::size() const@plt>
    0x2c84669: test   eax,eax
    0x2c8466b: je     2c8469c
    0x2c8466d: xor    ebp,ebp
    0x2c8466f: nop
    0x2c84670: mov    rdi,rbx
    0x2c84673: mov    esi,ebp
    0x2c84675: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2c8467a: test   rax,rax
    0x2c8467d: je     2c8468d
    0x2c8467f: mov    rdi,rax
    0x2c84682: call   1ed79c0 <GameCore::Definition::Belief::GetTypeHash() const@plt>
    0x2c84687: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8468b: je     2c846a1
    0x2c8468d: add    ebp,0x1
    0x2c84690: mov    rdi,rbx
    0x2c84693: call   1ead200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::size() const@plt>
    0x2c84698: cmp    ebp,eax
    0x2c8469a: jb     2c84670
    0x2c8469c: mov    ebp,0xffffffff
    0x2c846a1: mov    eax,ebp
    0x2c846a3: add    rsp,0x10
    0x2c846a7: pop    rbx
    0x2c846a8: pop    r14
    0x2c846aa: pop    rbp
    0x2c846ab: ret
    */
    xp2::unimplemented(0x2c84630);
}

// XP2 pending 0x2c846b0
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2c846b0: push   rbp
    0x2c846b1: push   r14
    0x2c846b3: push   rbx
    0x2c846b4: sub    rsp,0x10
    0x2c846b8: mov    ebp,esi
    0x2c846ba: mov    rbx,rdi
    0x2c846bd: call   1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2c846c2: cmp    eax,ebp
    0x2c846c4: jbe    2c846e5
    0x2c846c6: mov    rdi,rbx
    0x2c846c9: mov    esi,ebp
    0x2c846cb: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2c846d0: test   rax,rax
    0x2c846d3: je     2c8471b
    0x2c846d5: mov    rdi,rax
    0x2c846d8: add    rsp,0x10
    0x2c846dc: pop    rbx
    0x2c846dd: pop    r14
    0x2c846df: pop    rbp
    0x2c846e0: jmp    1e730a0 <GameCore::Definition::Belief::GetTypeName() const@plt>
    0x2c846e5: lea    r14,[rsp+0x8]
    0x2c846ea: mov    rdi,r14
    0x2c846ed: mov    esi,ebp
    0x2c846ef: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c846f4: mov    rdi,r14
    0x2c846f7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c846fc: test   al,al
    0x2c846fe: je     2c8471b
    0x2c84700: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84704: mov    rdi,rbx
    0x2c84707: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2c8470c: test   rax,rax
    0x2c8470f: je     2c8471b
    0x2c84711: mov    rdi,rax
    0x2c84714: call   1e730a0 <GameCore::Definition::Belief::GetTypeName() const@plt>
    0x2c84719: jmp    2c84722
    0x2c8471b: lea    rax,[rip+0x178630]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84722: add    rsp,0x10
    0x2c84726: pop    rbx
    0x2c84727: pop    r14
    0x2c84729: pop    rbp
    0x2c8472a: ret
    */
    xp2::unimplemented(0x2c846b0);
}

// XP2 pending 0x2c84730
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & kDefinitions, GameCore::BeliefTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>, GameCore::BeliefTypes">) {
    /* XP2 assembly
    0x2c84730: push   rbp
    0x2c84731: push   r14
    0x2c84733: push   rbx
    0x2c84734: sub    rsp,0x10
    0x2c84738: mov    ebp,esi
    0x2c8473a: mov    rbx,rdi
    0x2c8473d: call   1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2c84742: cmp    eax,ebp
    0x2c84744: jbe    2c84765
    0x2c84746: mov    rdi,rbx
    0x2c84749: mov    esi,ebp
    0x2c8474b: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2c84750: test   rax,rax
    0x2c84753: je     2c8479b
    0x2c84755: mov    rdi,rax
    0x2c84758: add    rsp,0x10
    0x2c8475c: pop    rbx
    0x2c8475d: pop    r14
    0x2c8475f: pop    rbp
    0x2c84760: jmp    1fb4ba0 <GameCore::Definition::Belief::GetName() const@plt>
    0x2c84765: lea    r14,[rsp+0x8]
    0x2c8476a: mov    rdi,r14
    0x2c8476d: mov    esi,ebp
    0x2c8476f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84774: mov    rdi,r14
    0x2c84777: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8477c: test   al,al
    0x2c8477e: je     2c8479b
    0x2c84780: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84784: mov    rdi,rbx
    0x2c84787: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x2c8478c: test   rax,rax
    0x2c8478f: je     2c8479b
    0x2c84791: mov    rdi,rax
    0x2c84794: call   1fb4ba0 <GameCore::Definition::Belief::GetName() const@plt>
    0x2c84799: jmp    2c847a2
    0x2c8479b: lea    rax,[rip+0x1785b0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c847a2: add    rsp,0x10
    0x2c847a6: pop    rbx
    0x2c847a7: pop    r14
    0x2c847a9: pop    rbp
    0x2c847aa: ret
    */
    xp2::unimplemented(0x2c84730);
}

// XP2 pending 0x2c847b0
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x2c847b0: push   r14
    0x2c847b2: push   rbx
    0x2c847b3: push   rax
    0x2c847b4: mov    ebx,esi
    0x2c847b6: mov    r14,rdi
    0x2c847b9: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2c847be: cmp    eax,ebx
    0x2c847c0: jbe    2c847e0
    0x2c847c2: mov    rdi,r14
    0x2c847c5: mov    esi,ebx
    0x2c847c7: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c847cc: test   rax,rax
    0x2c847cf: je     2c847fe
    0x2c847d1: mov    rdi,rax
    0x2c847d4: add    rsp,0x8
    0x2c847d8: pop    rbx
    0x2c847d9: pop    r14
    0x2c847db: jmp    1e24ad0 <GameCore::Definition::Project::GetTypeHash() const@plt>
    0x2c847e0: mov    r14,rsp
    0x2c847e3: mov    rdi,r14
    0x2c847e6: mov    esi,ebx
    0x2c847e8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c847ed: mov    rdi,r14
    0x2c847f0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c847f5: test   al,al
    0x2c847f7: je     2c847fe
    0x2c847f9: mov    eax,DWORD PTR [rsp]
    0x2c847fc: jmp    2c84803
    0x2c847fe: mov    eax,0xffffffff
    0x2c84803: add    rsp,0x8
    0x2c84807: pop    rbx
    0x2c84808: pop    r14
    0x2c8480a: ret
    */
    xp2::unimplemented(0x2c847b0);
}

// XP2 pending 0x2c84810
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x2c84810: push   rbp
    0x2c84811: push   r14
    0x2c84813: push   rbx
    0x2c84814: sub    rsp,0x10
    0x2c84818: mov    ebp,esi
    0x2c8481a: mov    rbx,rdi
    0x2c8481d: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2c84822: cmp    eax,ebp
    0x2c84824: ja     2c84881
    0x2c84826: lea    r14,[rsp+0x8]
    0x2c8482b: mov    rdi,r14
    0x2c8482e: mov    esi,ebp
    0x2c84830: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84835: mov    rdi,r14
    0x2c84838: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8483d: test   al,al
    0x2c8483f: je     2c8487c
    0x2c84841: mov    rdi,rbx
    0x2c84844: call   1f322e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::size() const@plt>
    0x2c84849: test   eax,eax
    0x2c8484b: je     2c8487c
    0x2c8484d: xor    ebp,ebp
    0x2c8484f: nop
    0x2c84850: mov    rdi,rbx
    0x2c84853: mov    esi,ebp
    0x2c84855: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c8485a: test   rax,rax
    0x2c8485d: je     2c8486d
    0x2c8485f: mov    rdi,rax
    0x2c84862: call   1e24ad0 <GameCore::Definition::Project::GetTypeHash() const@plt>
    0x2c84867: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c8486b: je     2c84881
    0x2c8486d: add    ebp,0x1
    0x2c84870: mov    rdi,rbx
    0x2c84873: call   1f322e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::size() const@plt>
    0x2c84878: cmp    ebp,eax
    0x2c8487a: jb     2c84850
    0x2c8487c: mov    ebp,0xffffffff
    0x2c84881: mov    eax,ebp
    0x2c84883: add    rsp,0x10
    0x2c84887: pop    rbx
    0x2c84888: pop    r14
    0x2c8488a: pop    rbp
    0x2c8488b: ret
    */
    xp2::unimplemented(0x2c84810);
}

// XP2 pending 0x2c84890
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x2c84890: push   rbp
    0x2c84891: push   r14
    0x2c84893: push   rbx
    0x2c84894: sub    rsp,0x10
    0x2c84898: mov    ebp,esi
    0x2c8489a: mov    rbx,rdi
    0x2c8489d: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2c848a2: cmp    eax,ebp
    0x2c848a4: jbe    2c848c5
    0x2c848a6: mov    rdi,rbx
    0x2c848a9: mov    esi,ebp
    0x2c848ab: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c848b0: test   rax,rax
    0x2c848b3: je     2c848fb
    0x2c848b5: mov    rdi,rax
    0x2c848b8: add    rsp,0x10
    0x2c848bc: pop    rbx
    0x2c848bd: pop    r14
    0x2c848bf: pop    rbp
    0x2c848c0: jmp    1f625a0 <GameCore::Definition::Project::GetTypeName() const@plt>
    0x2c848c5: lea    r14,[rsp+0x8]
    0x2c848ca: mov    rdi,r14
    0x2c848cd: mov    esi,ebp
    0x2c848cf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c848d4: mov    rdi,r14
    0x2c848d7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c848dc: test   al,al
    0x2c848de: je     2c848fb
    0x2c848e0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c848e4: mov    rdi,rbx
    0x2c848e7: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x2c848ec: test   rax,rax
    0x2c848ef: je     2c848fb
    0x2c848f1: mov    rdi,rax
    0x2c848f4: call   1f625a0 <GameCore::Definition::Project::GetTypeName() const@plt>
    0x2c848f9: jmp    2c84902
    0x2c848fb: lea    rax,[rip+0x178450]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84902: add    rsp,0x10
    0x2c84906: pop    rbx
    0x2c84907: pop    r14
    0x2c84909: pop    rbp
    0x2c8490a: ret
    */
    xp2::unimplemented(0x2c84890);
}

// XP2 pending 0x2c84910
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & kDefinitions, GameCore::ProjectTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::ProjectTypes">) {
    /* XP2 assembly
    0x2c84910: push   rbp
    0x2c84911: push   r14
    0x2c84913: push   rbx
    0x2c84914: sub    rsp,0x10
    0x2c84918: mov    ebp,esi
    0x2c8491a: mov    rbx,rdi
    0x2c8491d: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2c84922: cmp    eax,ebp
    0x2c84924: jbe    2c84945
    0x2c84926: mov    rdi,rbx
    0x2c84929: mov    esi,ebp
    0x2c8492b: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c84930: test   rax,rax
    0x2c84933: je     2c8497b
    0x2c84935: mov    rdi,rax
    0x2c84938: add    rsp,0x10
    0x2c8493c: pop    rbx
    0x2c8493d: pop    r14
    0x2c8493f: pop    rbp
    0x2c84940: jmp    1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c84945: lea    r14,[rsp+0x8]
    0x2c8494a: mov    rdi,r14
    0x2c8494d: mov    esi,ebp
    0x2c8494f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84954: mov    rdi,r14
    0x2c84957: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8495c: test   al,al
    0x2c8495e: je     2c8497b
    0x2c84960: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84964: mov    rdi,rbx
    0x2c84967: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x2c8496c: test   rax,rax
    0x2c8496f: je     2c8497b
    0x2c84971: mov    rdi,rax
    0x2c84974: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c84979: jmp    2c84982
    0x2c8497b: lea    rax,[rip+0x1783d0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84982: add    rsp,0x10
    0x2c84986: pop    rbx
    0x2c84987: pop    r14
    0x2c84989: pop    rbp
    0x2c8498a: ret
    */
    xp2::unimplemented(0x2c84910);
}

// XP2 pending 0x2c84990
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2c84990: push   r14
    0x2c84992: push   rbx
    0x2c84993: push   rax
    0x2c84994: mov    ebx,esi
    0x2c84996: mov    r14,rdi
    0x2c84999: call   1e38500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::GetCount() const@plt>
    0x2c8499e: cmp    eax,ebx
    0x2c849a0: jbe    2c849c0
    0x2c849a2: mov    rdi,r14
    0x2c849a5: mov    esi,ebx
    0x2c849a7: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x2c849ac: test   rax,rax
    0x2c849af: je     2c849de
    0x2c849b1: mov    rdi,rax
    0x2c849b4: add    rsp,0x8
    0x2c849b8: pop    rbx
    0x2c849b9: pop    r14
    0x2c849bb: jmp    1f2b1a0 <GameCore::Definition::GreatPersonIndividual::GetTypeHash() const@plt>
    0x2c849c0: mov    r14,rsp
    0x2c849c3: mov    rdi,r14
    0x2c849c6: mov    esi,ebx
    0x2c849c8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c849cd: mov    rdi,r14
    0x2c849d0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c849d5: test   al,al
    0x2c849d7: je     2c849de
    0x2c849d9: mov    eax,DWORD PTR [rsp]
    0x2c849dc: jmp    2c849e3
    0x2c849de: mov    eax,0xffffffff
    0x2c849e3: add    rsp,0x8
    0x2c849e7: pop    rbx
    0x2c849e8: pop    r14
    0x2c849ea: ret
    */
    xp2::unimplemented(0x2c84990);
}

// XP2 pending 0x2c849f0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2c849f0: push   rbp
    0x2c849f1: push   r14
    0x2c849f3: push   rbx
    0x2c849f4: sub    rsp,0x10
    0x2c849f8: mov    ebp,esi
    0x2c849fa: mov    rbx,rdi
    0x2c849fd: call   1e38500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::GetCount() const@plt>
    0x2c84a02: cmp    eax,ebp
    0x2c84a04: ja     2c84a61
    0x2c84a06: lea    r14,[rsp+0x8]
    0x2c84a0b: mov    rdi,r14
    0x2c84a0e: mov    esi,ebp
    0x2c84a10: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84a15: mov    rdi,r14
    0x2c84a18: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84a1d: test   al,al
    0x2c84a1f: je     2c84a5c
    0x2c84a21: mov    rdi,rbx
    0x2c84a24: call   1ecd210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::size() const@plt>
    0x2c84a29: test   eax,eax
    0x2c84a2b: je     2c84a5c
    0x2c84a2d: xor    ebp,ebp
    0x2c84a2f: nop
    0x2c84a30: mov    rdi,rbx
    0x2c84a33: mov    esi,ebp
    0x2c84a35: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x2c84a3a: test   rax,rax
    0x2c84a3d: je     2c84a4d
    0x2c84a3f: mov    rdi,rax
    0x2c84a42: call   1f2b1a0 <GameCore::Definition::GreatPersonIndividual::GetTypeHash() const@plt>
    0x2c84a47: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c84a4b: je     2c84a61
    0x2c84a4d: add    ebp,0x1
    0x2c84a50: mov    rdi,rbx
    0x2c84a53: call   1ecd210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::size() const@plt>
    0x2c84a58: cmp    ebp,eax
    0x2c84a5a: jb     2c84a30
    0x2c84a5c: mov    ebp,0xffffffff
    0x2c84a61: mov    eax,ebp
    0x2c84a63: add    rsp,0x10
    0x2c84a67: pop    rbx
    0x2c84a68: pop    r14
    0x2c84a6a: pop    rbp
    0x2c84a6b: ret
    */
    xp2::unimplemented(0x2c849f0);
}

// XP2 pending 0x2c84a70
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2c84a70: push   rbp
    0x2c84a71: push   r14
    0x2c84a73: push   rbx
    0x2c84a74: sub    rsp,0x10
    0x2c84a78: mov    ebp,esi
    0x2c84a7a: mov    rbx,rdi
    0x2c84a7d: call   1e38500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::GetCount() const@plt>
    0x2c84a82: cmp    eax,ebp
    0x2c84a84: jbe    2c84aa5
    0x2c84a86: mov    rdi,rbx
    0x2c84a89: mov    esi,ebp
    0x2c84a8b: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x2c84a90: test   rax,rax
    0x2c84a93: je     2c84adb
    0x2c84a95: mov    rdi,rax
    0x2c84a98: add    rsp,0x10
    0x2c84a9c: pop    rbx
    0x2c84a9d: pop    r14
    0x2c84a9f: pop    rbp
    0x2c84aa0: jmp    1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x2c84aa5: lea    r14,[rsp+0x8]
    0x2c84aaa: mov    rdi,r14
    0x2c84aad: mov    esi,ebp
    0x2c84aaf: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84ab4: mov    rdi,r14
    0x2c84ab7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84abc: test   al,al
    0x2c84abe: je     2c84adb
    0x2c84ac0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84ac4: mov    rdi,rbx
    0x2c84ac7: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x2c84acc: test   rax,rax
    0x2c84acf: je     2c84adb
    0x2c84ad1: mov    rdi,rax
    0x2c84ad4: call   1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x2c84ad9: jmp    2c84ae2
    0x2c84adb: lea    rax,[rip+0x178270]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84ae2: add    rsp,0x10
    0x2c84ae6: pop    rbx
    0x2c84ae7: pop    r14
    0x2c84ae9: pop    rbp
    0x2c84aea: ret
    */
    xp2::unimplemented(0x2c84a70);
}

// XP2 pending 0x2c84af0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & kDefinitions, GameCore::GreatPersonIndividualTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>, GameCore::GreatPersonIndividualTypes">) {
    /* XP2 assembly
    0x2c84af0: push   rbp
    0x2c84af1: push   r14
    0x2c84af3: push   rbx
    0x2c84af4: sub    rsp,0x10
    0x2c84af8: mov    ebp,esi
    0x2c84afa: mov    rbx,rdi
    0x2c84afd: call   1e38500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::GetCount() const@plt>
    0x2c84b02: cmp    eax,ebp
    0x2c84b04: jbe    2c84b25
    0x2c84b06: mov    rdi,rbx
    0x2c84b09: mov    esi,ebp
    0x2c84b0b: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x2c84b10: test   rax,rax
    0x2c84b13: je     2c84b5b
    0x2c84b15: mov    rdi,rax
    0x2c84b18: add    rsp,0x10
    0x2c84b1c: pop    rbx
    0x2c84b1d: pop    r14
    0x2c84b1f: pop    rbp
    0x2c84b20: jmp    1f0fdc0 <GameCore::Definition::GreatPersonIndividual::GetName() const@plt>
    0x2c84b25: lea    r14,[rsp+0x8]
    0x2c84b2a: mov    rdi,r14
    0x2c84b2d: mov    esi,ebp
    0x2c84b2f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84b34: mov    rdi,r14
    0x2c84b37: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84b3c: test   al,al
    0x2c84b3e: je     2c84b5b
    0x2c84b40: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84b44: mov    rdi,rbx
    0x2c84b47: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x2c84b4c: test   rax,rax
    0x2c84b4f: je     2c84b5b
    0x2c84b51: mov    rdi,rax
    0x2c84b54: call   1f0fdc0 <GameCore::Definition::GreatPersonIndividual::GetName() const@plt>
    0x2c84b59: jmp    2c84b62
    0x2c84b5b: lea    rax,[rip+0x1781f0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84b62: add    rsp,0x10
    0x2c84b66: pop    rbx
    0x2c84b67: pop    r14
    0x2c84b69: pop    rbp
    0x2c84b6a: ret
    */
    xp2::unimplemented(0x2c84af0);
}

// XP2 pending 0x2c84b70
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>"> & kDefinitions, GameCore::TurnTimerTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes">) {
    /* XP2 assembly
    0x2c84b70: push   r14
    0x2c84b72: push   rbx
    0x2c84b73: push   rax
    0x2c84b74: mov    ebx,esi
    0x2c84b76: mov    r14,rdi
    0x2c84b79: call   1ecd2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const@plt>
    0x2c84b7e: cmp    eax,ebx
    0x2c84b80: jbe    2c84ba0
    0x2c84b82: mov    rdi,r14
    0x2c84b85: mov    esi,ebx
    0x2c84b87: call   1fb6800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::At(unsigned int) const@plt>
    0x2c84b8c: test   rax,rax
    0x2c84b8f: je     2c84bbe
    0x2c84b91: mov    rdi,rax
    0x2c84b94: add    rsp,0x8
    0x2c84b98: pop    rbx
    0x2c84b99: pop    r14
    0x2c84b9b: jmp    1f56d90 <GameCore::Definition::TurnTimer::GetTypeHash() const@plt>
    0x2c84ba0: mov    r14,rsp
    0x2c84ba3: mov    rdi,r14
    0x2c84ba6: mov    esi,ebx
    0x2c84ba8: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84bad: mov    rdi,r14
    0x2c84bb0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84bb5: test   al,al
    0x2c84bb7: je     2c84bbe
    0x2c84bb9: mov    eax,DWORD PTR [rsp]
    0x2c84bbc: jmp    2c84bc3
    0x2c84bbe: mov    eax,0xffffffff
    0x2c84bc3: add    rsp,0x8
    0x2c84bc7: pop    rbx
    0x2c84bc8: pop    r14
    0x2c84bca: ret
    */
    xp2::unimplemented(0x2c84b70);
}

// XP2 pending 0x2c84bd0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>"> & kDefinitions, GameCore::TurnTimerTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes">) {
    /* XP2 assembly
    0x2c84bd0: push   rbp
    0x2c84bd1: push   r14
    0x2c84bd3: push   rbx
    0x2c84bd4: sub    rsp,0x10
    0x2c84bd8: mov    ebp,esi
    0x2c84bda: mov    rbx,rdi
    0x2c84bdd: call   1ecd2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const@plt>
    0x2c84be2: cmp    eax,ebp
    0x2c84be4: ja     2c84c41
    0x2c84be6: lea    r14,[rsp+0x8]
    0x2c84beb: mov    rdi,r14
    0x2c84bee: mov    esi,ebp
    0x2c84bf0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84bf5: mov    rdi,r14
    0x2c84bf8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84bfd: test   al,al
    0x2c84bff: je     2c84c3c
    0x2c84c01: mov    rdi,rbx
    0x2c84c04: call   1f27340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::size() const@plt>
    0x2c84c09: test   eax,eax
    0x2c84c0b: je     2c84c3c
    0x2c84c0d: xor    ebp,ebp
    0x2c84c0f: nop
    0x2c84c10: mov    rdi,rbx
    0x2c84c13: mov    esi,ebp
    0x2c84c15: call   1fb6800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::At(unsigned int) const@plt>
    0x2c84c1a: test   rax,rax
    0x2c84c1d: je     2c84c2d
    0x2c84c1f: mov    rdi,rax
    0x2c84c22: call   1f56d90 <GameCore::Definition::TurnTimer::GetTypeHash() const@plt>
    0x2c84c27: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c84c2b: je     2c84c41
    0x2c84c2d: add    ebp,0x1
    0x2c84c30: mov    rdi,rbx
    0x2c84c33: call   1f27340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::size() const@plt>
    0x2c84c38: cmp    ebp,eax
    0x2c84c3a: jb     2c84c10
    0x2c84c3c: mov    ebp,0xffffffff
    0x2c84c41: mov    eax,ebp
    0x2c84c43: add    rsp,0x10
    0x2c84c47: pop    rbx
    0x2c84c48: pop    r14
    0x2c84c4a: pop    rbp
    0x2c84c4b: ret
    */
    xp2::unimplemented(0x2c84bd0);
}

// XP2 pending 0x2c84c50
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>"> & kDefinitions, GameCore::TurnTimerTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes">) {
    /* XP2 assembly
    0x2c84c50: push   rbp
    0x2c84c51: push   r14
    0x2c84c53: push   rbx
    0x2c84c54: sub    rsp,0x10
    0x2c84c58: mov    ebp,esi
    0x2c84c5a: mov    rbx,rdi
    0x2c84c5d: call   1ecd2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const@plt>
    0x2c84c62: cmp    eax,ebp
    0x2c84c64: jbe    2c84c85
    0x2c84c66: mov    rdi,rbx
    0x2c84c69: mov    esi,ebp
    0x2c84c6b: call   1fb6800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::At(unsigned int) const@plt>
    0x2c84c70: test   rax,rax
    0x2c84c73: je     2c84cbb
    0x2c84c75: mov    rdi,rax
    0x2c84c78: add    rsp,0x10
    0x2c84c7c: pop    rbx
    0x2c84c7d: pop    r14
    0x2c84c7f: pop    rbp
    0x2c84c80: jmp    1ea6920 <GameCore::Definition::TurnTimer::GetTypeName() const@plt>
    0x2c84c85: lea    r14,[rsp+0x8]
    0x2c84c8a: mov    rdi,r14
    0x2c84c8d: mov    esi,ebp
    0x2c84c8f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84c94: mov    rdi,r14
    0x2c84c97: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84c9c: test   al,al
    0x2c84c9e: je     2c84cbb
    0x2c84ca0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84ca4: mov    rdi,rbx
    0x2c84ca7: call   1ee4930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const@plt>
    0x2c84cac: test   rax,rax
    0x2c84caf: je     2c84cbb
    0x2c84cb1: mov    rdi,rax
    0x2c84cb4: call   1ea6920 <GameCore::Definition::TurnTimer::GetTypeName() const@plt>
    0x2c84cb9: jmp    2c84cc2
    0x2c84cbb: lea    rax,[rip+0x178090]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84cc2: add    rsp,0x10
    0x2c84cc6: pop    rbx
    0x2c84cc7: pop    r14
    0x2c84cc9: pop    rbp
    0x2c84cca: ret
    */
    xp2::unimplemented(0x2c84c50);
}

// XP2 pending 0x2c84cd0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>"> & kDefinitions, GameCore::TurnTimerTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>, GameCore::TurnTimerTypes">) {
    /* XP2 assembly
    0x2c84cd0: push   rbp
    0x2c84cd1: push   r14
    0x2c84cd3: push   rbx
    0x2c84cd4: sub    rsp,0x10
    0x2c84cd8: mov    ebp,esi
    0x2c84cda: mov    rbx,rdi
    0x2c84cdd: call   1ecd2d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const@plt>
    0x2c84ce2: cmp    eax,ebp
    0x2c84ce4: jbe    2c84d05
    0x2c84ce6: mov    rdi,rbx
    0x2c84ce9: mov    esi,ebp
    0x2c84ceb: call   1fb6800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::At(unsigned int) const@plt>
    0x2c84cf0: test   rax,rax
    0x2c84cf3: je     2c84d3b
    0x2c84cf5: mov    rdi,rax
    0x2c84cf8: add    rsp,0x10
    0x2c84cfc: pop    rbx
    0x2c84cfd: pop    r14
    0x2c84cff: pop    rbp
    0x2c84d00: jmp    1efff10 <GameCore::Definition::TurnTimer::GetName() const@plt>
    0x2c84d05: lea    r14,[rsp+0x8]
    0x2c84d0a: mov    rdi,r14
    0x2c84d0d: mov    esi,ebp
    0x2c84d0f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84d14: mov    rdi,r14
    0x2c84d17: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84d1c: test   al,al
    0x2c84d1e: je     2c84d3b
    0x2c84d20: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84d24: mov    rdi,rbx
    0x2c84d27: call   1ee4930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const@plt>
    0x2c84d2c: test   rax,rax
    0x2c84d2f: je     2c84d3b
    0x2c84d31: mov    rdi,rax
    0x2c84d34: call   1efff10 <GameCore::Definition::TurnTimer::GetName() const@plt>
    0x2c84d39: jmp    2c84d42
    0x2c84d3b: lea    rax,[rip+0x178010]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84d42: add    rsp,0x10
    0x2c84d46: pop    rbx
    0x2c84d47: pop    r14
    0x2c84d49: pop    rbp
    0x2c84d4a: ret
    */
    xp2::unimplemented(0x2c84cd0);
}

// XP2 pending 0x2c84d60
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x2c84d60: push   r14
    0x2c84d62: push   rbx
    0x2c84d63: push   rax
    0x2c84d64: mov    ebx,esi
    0x2c84d66: mov    r14,rdi
    0x2c84d69: call   1ea33b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::GetCount() const@plt>
    0x2c84d6e: cmp    eax,ebx
    0x2c84d70: jbe    2c84d90
    0x2c84d72: mov    rdi,r14
    0x2c84d75: mov    esi,ebx
    0x2c84d77: call   1e76d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::At(unsigned int) const@plt>
    0x2c84d7c: test   rax,rax
    0x2c84d7f: je     2c84dae
    0x2c84d81: mov    rdi,rax
    0x2c84d84: add    rsp,0x8
    0x2c84d88: pop    rbx
    0x2c84d89: pop    r14
    0x2c84d8b: jmp    1e4dd30 <GameCore::Definition::RandomEvent::GetTypeHash() const@plt>
    0x2c84d90: mov    r14,rsp
    0x2c84d93: mov    rdi,r14
    0x2c84d96: mov    esi,ebx
    0x2c84d98: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84d9d: mov    rdi,r14
    0x2c84da0: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84da5: test   al,al
    0x2c84da7: je     2c84dae
    0x2c84da9: mov    eax,DWORD PTR [rsp]
    0x2c84dac: jmp    2c84db3
    0x2c84dae: mov    eax,0xffffffff
    0x2c84db3: add    rsp,0x8
    0x2c84db7: pop    rbx
    0x2c84db8: pop    r14
    0x2c84dba: ret
    */
    xp2::unimplemented(0x2c84d60);
}

// XP2 pending 0x2c84dc0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x2c84dc0: push   rbp
    0x2c84dc1: push   r14
    0x2c84dc3: push   rbx
    0x2c84dc4: sub    rsp,0x10
    0x2c84dc8: mov    ebp,esi
    0x2c84dca: mov    rbx,rdi
    0x2c84dcd: call   1ea33b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::GetCount() const@plt>
    0x2c84dd2: cmp    eax,ebp
    0x2c84dd4: ja     2c84e31
    0x2c84dd6: lea    r14,[rsp+0x8]
    0x2c84ddb: mov    rdi,r14
    0x2c84dde: mov    esi,ebp
    0x2c84de0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84de5: mov    rdi,r14
    0x2c84de8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84ded: test   al,al
    0x2c84def: je     2c84e2c
    0x2c84df1: mov    rdi,rbx
    0x2c84df4: call   1f6e830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::size() const@plt>
    0x2c84df9: test   eax,eax
    0x2c84dfb: je     2c84e2c
    0x2c84dfd: xor    ebp,ebp
    0x2c84dff: nop
    0x2c84e00: mov    rdi,rbx
    0x2c84e03: mov    esi,ebp
    0x2c84e05: call   1e76d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::At(unsigned int) const@plt>
    0x2c84e0a: test   rax,rax
    0x2c84e0d: je     2c84e1d
    0x2c84e0f: mov    rdi,rax
    0x2c84e12: call   1e4dd30 <GameCore::Definition::RandomEvent::GetTypeHash() const@plt>
    0x2c84e17: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c84e1b: je     2c84e31
    0x2c84e1d: add    ebp,0x1
    0x2c84e20: mov    rdi,rbx
    0x2c84e23: call   1f6e830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::size() const@plt>
    0x2c84e28: cmp    ebp,eax
    0x2c84e2a: jb     2c84e00
    0x2c84e2c: mov    ebp,0xffffffff
    0x2c84e31: mov    eax,ebp
    0x2c84e33: add    rsp,0x10
    0x2c84e37: pop    rbx
    0x2c84e38: pop    r14
    0x2c84e3a: pop    rbp
    0x2c84e3b: ret
    */
    xp2::unimplemented(0x2c84dc0);
}

// XP2 pending 0x2c84e40
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x2c84e40: push   rbp
    0x2c84e41: push   r14
    0x2c84e43: push   rbx
    0x2c84e44: sub    rsp,0x10
    0x2c84e48: mov    ebp,esi
    0x2c84e4a: mov    rbx,rdi
    0x2c84e4d: call   1ea33b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::GetCount() const@plt>
    0x2c84e52: cmp    eax,ebp
    0x2c84e54: jbe    2c84e75
    0x2c84e56: mov    rdi,rbx
    0x2c84e59: mov    esi,ebp
    0x2c84e5b: call   1e76d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::At(unsigned int) const@plt>
    0x2c84e60: test   rax,rax
    0x2c84e63: je     2c84eab
    0x2c84e65: mov    rdi,rax
    0x2c84e68: add    rsp,0x10
    0x2c84e6c: pop    rbx
    0x2c84e6d: pop    r14
    0x2c84e6f: pop    rbp
    0x2c84e70: jmp    1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x2c84e75: lea    r14,[rsp+0x8]
    0x2c84e7a: mov    rdi,r14
    0x2c84e7d: mov    esi,ebp
    0x2c84e7f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84e84: mov    rdi,r14
    0x2c84e87: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84e8c: test   al,al
    0x2c84e8e: je     2c84eab
    0x2c84e90: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84e94: mov    rdi,rbx
    0x2c84e97: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x2c84e9c: test   rax,rax
    0x2c84e9f: je     2c84eab
    0x2c84ea1: mov    rdi,rax
    0x2c84ea4: call   1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x2c84ea9: jmp    2c84eb2
    0x2c84eab: lea    rax,[rip+0x177ea0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84eb2: add    rsp,0x10
    0x2c84eb6: pop    rbx
    0x2c84eb7: pop    r14
    0x2c84eb9: pop    rbp
    0x2c84eba: ret
    */
    xp2::unimplemented(0x2c84e40);
}

// XP2 pending 0x2c84ec0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & kDefinitions, GameCore::RandomEventTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::RandomEventTypes">) {
    /* XP2 assembly
    0x2c84ec0: push   rbp
    0x2c84ec1: push   r14
    0x2c84ec3: push   rbx
    0x2c84ec4: sub    rsp,0x10
    0x2c84ec8: mov    ebp,esi
    0x2c84eca: mov    rbx,rdi
    0x2c84ecd: call   1ea33b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::GetCount() const@plt>
    0x2c84ed2: cmp    eax,ebp
    0x2c84ed4: jbe    2c84ef5
    0x2c84ed6: mov    rdi,rbx
    0x2c84ed9: mov    esi,ebp
    0x2c84edb: call   1e76d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::At(unsigned int) const@plt>
    0x2c84ee0: test   rax,rax
    0x2c84ee3: je     2c84f2b
    0x2c84ee5: mov    rdi,rax
    0x2c84ee8: add    rsp,0x10
    0x2c84eec: pop    rbx
    0x2c84eed: pop    r14
    0x2c84eef: pop    rbp
    0x2c84ef0: jmp    1f987f0 <GameCore::Definition::RandomEvent::GetName() const@plt>
    0x2c84ef5: lea    r14,[rsp+0x8]
    0x2c84efa: mov    rdi,r14
    0x2c84efd: mov    esi,ebp
    0x2c84eff: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84f04: mov    rdi,r14
    0x2c84f07: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84f0c: test   al,al
    0x2c84f0e: je     2c84f2b
    0x2c84f10: mov    esi,DWORD PTR [rsp+0x8]
    0x2c84f14: mov    rdi,rbx
    0x2c84f17: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x2c84f1c: test   rax,rax
    0x2c84f1f: je     2c84f2b
    0x2c84f21: mov    rdi,rax
    0x2c84f24: call   1f987f0 <GameCore::Definition::RandomEvent::GetName() const@plt>
    0x2c84f29: jmp    2c84f32
    0x2c84f2b: lea    rax,[rip+0x177e20]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c84f32: add    rsp,0x10
    0x2c84f36: pop    rbx
    0x2c84f37: pop    r14
    0x2c84f39: pop    rbp
    0x2c84f3a: ret
    */
    xp2::unimplemented(0x2c84ec0);
}

// XP2 pending 0x2c84f40
unsigned int GetTypeHashT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">) {
    /* XP2 assembly
    0x2c84f40: push   r14
    0x2c84f42: push   rbx
    0x2c84f43: push   rax
    0x2c84f44: mov    ebx,esi
    0x2c84f46: mov    r14,rdi
    0x2c84f49: call   1e87b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::GetCount() const@plt>
    0x2c84f4e: cmp    eax,ebx
    0x2c84f50: jbe    2c84f70
    0x2c84f52: mov    rdi,r14
    0x2c84f55: mov    esi,ebx
    0x2c84f57: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x2c84f5c: test   rax,rax
    0x2c84f5f: je     2c84f8e
    0x2c84f61: mov    rdi,rax
    0x2c84f64: add    rsp,0x8
    0x2c84f68: pop    rbx
    0x2c84f69: pop    r14
    0x2c84f6b: jmp    1e9cce0 <GameCore::Definition::UnitAbility::GetTypeHash() const@plt>
    0x2c84f70: mov    r14,rsp
    0x2c84f73: mov    rdi,r14
    0x2c84f76: mov    esi,ebx
    0x2c84f78: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84f7d: mov    rdi,r14
    0x2c84f80: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84f85: test   al,al
    0x2c84f87: je     2c84f8e
    0x2c84f89: mov    eax,DWORD PTR [rsp]
    0x2c84f8c: jmp    2c84f93
    0x2c84f8e: mov    eax,0xffffffff
    0x2c84f93: add    rsp,0x8
    0x2c84f97: pop    rbx
    0x2c84f98: pop    r14
    0x2c84f9a: ret
    */
    xp2::unimplemented(0x2c84f40);
}

// XP2 pending 0x2c84fa0
unsigned int GetTypeIndexT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">) {
    /* XP2 assembly
    0x2c84fa0: push   rbp
    0x2c84fa1: push   r14
    0x2c84fa3: push   rbx
    0x2c84fa4: sub    rsp,0x10
    0x2c84fa8: mov    ebp,esi
    0x2c84faa: mov    rbx,rdi
    0x2c84fad: call   1e87b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::GetCount() const@plt>
    0x2c84fb2: cmp    eax,ebp
    0x2c84fb4: ja     2c85011
    0x2c84fb6: lea    r14,[rsp+0x8]
    0x2c84fbb: mov    rdi,r14
    0x2c84fbe: mov    esi,ebp
    0x2c84fc0: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c84fc5: mov    rdi,r14
    0x2c84fc8: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c84fcd: test   al,al
    0x2c84fcf: je     2c8500c
    0x2c84fd1: mov    rdi,rbx
    0x2c84fd4: call   1ea2500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::size() const@plt>
    0x2c84fd9: test   eax,eax
    0x2c84fdb: je     2c8500c
    0x2c84fdd: xor    ebp,ebp
    0x2c84fdf: nop
    0x2c84fe0: mov    rdi,rbx
    0x2c84fe3: mov    esi,ebp
    0x2c84fe5: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x2c84fea: test   rax,rax
    0x2c84fed: je     2c84ffd
    0x2c84fef: mov    rdi,rax
    0x2c84ff2: call   1e9cce0 <GameCore::Definition::UnitAbility::GetTypeHash() const@plt>
    0x2c84ff7: cmp    eax,DWORD PTR [rsp+0x8]
    0x2c84ffb: je     2c85011
    0x2c84ffd: add    ebp,0x1
    0x2c85000: mov    rdi,rbx
    0x2c85003: call   1ea2500 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::size() const@plt>
    0x2c85008: cmp    ebp,eax
    0x2c8500a: jb     2c84fe0
    0x2c8500c: mov    ebp,0xffffffff
    0x2c85011: mov    eax,ebp
    0x2c85013: add    rsp,0x10
    0x2c85017: pop    rbx
    0x2c85018: pop    r14
    0x2c8501a: pop    rbp
    0x2c8501b: ret
    */
    xp2::unimplemented(0x2c84fa0);
}

// XP2 pending 0x2c85020
const char * GetTypeNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">) {
    /* XP2 assembly
    0x2c85020: push   rbp
    0x2c85021: push   r14
    0x2c85023: push   rbx
    0x2c85024: sub    rsp,0x10
    0x2c85028: mov    ebp,esi
    0x2c8502a: mov    rbx,rdi
    0x2c8502d: call   1e87b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::GetCount() const@plt>
    0x2c85032: cmp    eax,ebp
    0x2c85034: jbe    2c85055
    0x2c85036: mov    rdi,rbx
    0x2c85039: mov    esi,ebp
    0x2c8503b: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x2c85040: test   rax,rax
    0x2c85043: je     2c8508b
    0x2c85045: mov    rdi,rax
    0x2c85048: add    rsp,0x10
    0x2c8504c: pop    rbx
    0x2c8504d: pop    r14
    0x2c8504f: pop    rbp
    0x2c85050: jmp    1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x2c85055: lea    r14,[rsp+0x8]
    0x2c8505a: mov    rdi,r14
    0x2c8505d: mov    esi,ebp
    0x2c8505f: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c85064: mov    rdi,r14
    0x2c85067: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c8506c: test   al,al
    0x2c8506e: je     2c8508b
    0x2c85070: mov    esi,DWORD PTR [rsp+0x8]
    0x2c85074: mov    rdi,rbx
    0x2c85077: call   1e9ed40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::Find(unsigned int) const@plt>
    0x2c8507c: test   rax,rax
    0x2c8507f: je     2c8508b
    0x2c85081: mov    rdi,rax
    0x2c85084: call   1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x2c85089: jmp    2c85092
    0x2c8508b: lea    rax,[rip+0x177cc0]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c85092: add    rsp,0x10
    0x2c85096: pop    rbx
    0x2c85097: pop    r14
    0x2c85099: pop    rbp
    0x2c8509a: ret
    */
    xp2::unimplemented(0x2c85020);
}

// XP2 pending 0x2c850a0
const char * GetTypeDisplayNameT(const xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & kDefinitions, GameCore::UnitAbilityTypes eType, xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::UnitAbilityTypes">) {
    /* XP2 assembly
    0x2c850a0: push   rbp
    0x2c850a1: push   r14
    0x2c850a3: push   rbx
    0x2c850a4: sub    rsp,0x10
    0x2c850a8: mov    ebp,esi
    0x2c850aa: mov    rbx,rdi
    0x2c850ad: call   1e87b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::GetCount() const@plt>
    0x2c850b2: cmp    eax,ebp
    0x2c850b4: jbe    2c850d5
    0x2c850b6: mov    rdi,rbx
    0x2c850b9: mov    esi,ebp
    0x2c850bb: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x2c850c0: test   rax,rax
    0x2c850c3: je     2c8510b
    0x2c850c5: mov    rdi,rax
    0x2c850c8: add    rsp,0x10
    0x2c850cc: pop    rbx
    0x2c850cd: pop    r14
    0x2c850cf: pop    rbp
    0x2c850d0: jmp    1ea7890 <GameCore::Definition::UnitAbility::GetName() const@plt>
    0x2c850d5: lea    r14,[rsp+0x8]
    0x2c850da: mov    rdi,r14
    0x2c850dd: mov    esi,ebp
    0x2c850df: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c850e4: mov    rdi,r14
    0x2c850e7: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x2c850ec: test   al,al
    0x2c850ee: je     2c8510b
    0x2c850f0: mov    esi,DWORD PTR [rsp+0x8]
    0x2c850f4: mov    rdi,rbx
    0x2c850f7: call   1e9ed40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::Find(unsigned int) const@plt>
    0x2c850fc: test   rax,rax
    0x2c850ff: je     2c8510b
    0x2c85101: mov    rdi,rax
    0x2c85104: call   1ea7890 <GameCore::Definition::UnitAbility::GetName() const@plt>
    0x2c85109: jmp    2c85112
    0x2c8510b: lea    rax,[rip+0x177c40]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c85112: add    rsp,0x10
    0x2c85116: pop    rbx
    0x2c85117: pop    r14
    0x2c85119: pop    rbp
    0x2c8511a: ret
    */
    xp2::unimplemented(0x2c850a0);
}

} // namespace xp2::GameCore::Exports
