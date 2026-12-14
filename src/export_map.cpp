
#if 0 // XP2 scaffold
// GameCore::Exports::Map
// XP2 pending 0x2c89920
GameCore::Exports::Map::Map(GameCore::Map::Instance * pkMap) {
    /* XP2 assembly
    0x2c89920: push   r14
    0x2c89922: push   rbx
    0x2c89923: push   rax
    0x2c89924: mov    r14,rsi
    0x2c89927: mov    rbx,rdi
    0x2c8992a: call   1ecc3e0 <GameCore::Interfaces::IMap1::IMap1()@plt>
    0x2c8992f: mov    rax,QWORD PTR [rip+0xe8eb4a]        # 3b18480 <vtable for GameCore::Exports::Map+0x2a4b0>
    0x2c89936: add    rax,0x10
    0x2c8993a: mov    QWORD PTR [rbx],rax
    0x2c8993d: mov    QWORD PTR [rbx+0x8],r14
    0x2c89941: mov    QWORD PTR [rbx+0x10],0x0
    0x2c89949: mov    DWORD PTR [rbx+0x18],0x1
    0x2c89950: add    rsp,0x8
    0x2c89954: pop    rbx
    0x2c89955: pop    r14
    0x2c89957: ret
    */
    throw "TODO: reconstruct 0x2c89920";
}
// XP2 pending 0x2c89960
GameCore::Exports::Map::Map(const GameCore::Cache::Map::Instance * pkMap) {
    /* XP2 assembly
    0x2c89960: push   r14
    0x2c89962: push   rbx
    0x2c89963: push   rax
    0x2c89964: mov    r14,rsi
    0x2c89967: mov    rbx,rdi
    0x2c8996a: call   1ecc3e0 <GameCore::Interfaces::IMap1::IMap1()@plt>
    0x2c8996f: mov    rax,QWORD PTR [rip+0xe8eb0a]        # 3b18480 <vtable for GameCore::Exports::Map+0x2a4b0>
    0x2c89976: add    rax,0x10
    0x2c8997a: mov    QWORD PTR [rbx],rax
    0x2c8997d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c89985: mov    QWORD PTR [rbx+0x10],r14
    0x2c89989: mov    DWORD PTR [rbx+0x18],0x1
    0x2c89990: add    rsp,0x8
    0x2c89994: pop    rbx
    0x2c89995: pop    r14
    0x2c89997: ret
    */
    throw "TODO: reconstruct 0x2c89960";
}
// XP2 pending 0x2c899a0
GameCore::Exports::Map::~Map() {
    /* XP2 assembly
    0x2c899a0: ret
    */
    throw "TODO: reconstruct 0x2c899a0";
}
// XP2 pending 0x2c899b0
void * GameCore::Exports::Map::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c899b0: push   r15
    0x2c899b2: push   r14
    0x2c899b4: push   rbx
    0x2c899b5: mov    r15,rdx
    0x2c899b8: mov    rbx,rsi
    0x2c899bb: mov    r14,rdi
    0x2c899be: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c899c3: mov    rcx,rdx
    0x2c899c6: mov    rdi,rbx
    0x2c899c9: mov    rsi,r15
    0x2c899cc: mov    rdx,rax
    0x2c899cf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c899d4: test   al,al
    0x2c899d6: jne    2c899f2
    0x2c899d8: call   1f3cdd0 <GameCore::Interfaces::IMap1::GetInterfaceId()@plt>
    0x2c899dd: mov    rcx,rdx
    0x2c899e0: mov    rdi,rbx
    0x2c899e3: mov    rsi,r15
    0x2c899e6: mov    rdx,rax
    0x2c899e9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c899ee: test   al,al
    0x2c899f0: je     2c899fc
    0x2c899f2: mov    rdi,r14
    0x2c899f5: call   1f33520 <GameCore::Exports::Map::IncrementReference()@plt>
    0x2c899fa: jmp    2c899ff
    0x2c899fc: xor    r14d,r14d
    0x2c899ff: mov    rax,r14
    0x2c89a02: pop    rbx
    0x2c89a03: pop    r14
    0x2c89a05: pop    r15
    0x2c89a07: ret
    */
    throw "TODO: reconstruct 0x2c899b0";
}
// XP2 pending 0x2c89a20
GameCore::Interfaces::ICvUnknown * GameCore::Exports::Map::EditComponent(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c89a20: push   r14
    0x2c89a22: push   rbx
    0x2c89a23: push   rax
    0x2c89a24: mov    r14,rdx
    0x2c89a27: mov    rbx,rsi
    0x2c89a2a: cmp    QWORD PTR [rdi+0x8],0x0
    0x2c89a2f: je     2c89aa9
    0x2c89a31: call   1f361a0 <GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()@plt>
    0x2c89a36: mov    rcx,rdx
    0x2c89a39: mov    rdi,rbx
    0x2c89a3c: mov    rsi,r14
    0x2c89a3f: mov    rdx,rax
    0x2c89a42: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89a47: test   al,al
    0x2c89a49: je     2c89a6d
    0x2c89a4b: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2c89a50: mov    r14,rax
    0x2c89a53: mov    edi,0x20
    0x2c89a58: call   1e21600 <GameCore::Exports::MapTerrainManager::operator new(unsigned long)@plt>
    0x2c89a5d: mov    rbx,rax
    0x2c89a60: mov    rdi,rbx
    0x2c89a63: mov    rsi,r14
    0x2c89a66: call   1e04de0 <GameCore::Exports::MapTerrainManager::MapTerrainManager(GameCore::Map::Terrain::Manager const*)@plt>
    0x2c89a6b: jmp    2c89aab
    0x2c89a6d: call   1fa34b0 <GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()@plt>
    0x2c89a72: mov    rcx,rdx
    0x2c89a75: mov    rdi,rbx
    0x2c89a78: mov    rsi,r14
    0x2c89a7b: mov    rdx,rax
    0x2c89a7e: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89a83: test   al,al
    0x2c89a85: je     2c89aa9
    0x2c89a87: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2c89a8c: mov    r14,rax
    0x2c89a8f: mov    edi,0x20
    0x2c89a94: call   1e145d0 <GameCore::Exports::MapRiverManager::operator new(unsigned long)@plt>
    0x2c89a99: mov    rbx,rax
    0x2c89a9c: mov    rdi,rbx
    0x2c89a9f: mov    rsi,r14
    0x2c89aa2: call   1f0d8c0 <GameCore::Exports::MapRiverManager::MapRiverManager(GameCore::Map::River::Manager const*)@plt>
    0x2c89aa7: jmp    2c89aab
    0x2c89aa9: xor    ebx,ebx
    0x2c89aab: mov    rax,rbx
    0x2c89aae: add    rsp,0x8
    0x2c89ab2: pop    rbx
    0x2c89ab3: pop    r14
    0x2c89ab5: ret
    0x2c89ab6: mov    r14,rax
    0x2c89ab9: mov    rdi,rbx
    0x2c89abc: call   1ec05f0 <GameCore::Exports::MapRiverManager::operator delete(void*)@plt>
    0x2c89ac1: mov    rdi,r14
    0x2c89ac4: call   1f76d40 <_Unwind_Resume@plt>
    0x2c89ac9: mov    r14,rax
    0x2c89acc: mov    rdi,rbx
    0x2c89acf: call   1e72e50 <GameCore::Exports::MapTerrainManager::operator delete(void*)@plt>
    0x2c89ad4: mov    rdi,r14
    0x2c89ad7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89a20";
}
// XP2 pending 0x2c89ae0
const GameCore::Interfaces::ICvUnknown * GameCore::Exports::Map::GetComponent(Types::GUID guidInterface) const {
    /* XP2 assembly
    0x2c89ae0: push   r15
    0x2c89ae2: push   r14
    0x2c89ae4: push   rbx
    0x2c89ae5: mov    r14,rdx
    0x2c89ae8: mov    r15,rsi
    0x2c89aeb: mov    rbx,rdi
    0x2c89aee: cmp    QWORD PTR [rbx+0x8],0x0
    0x2c89af3: je     2c89b35
    0x2c89af5: call   1f7eda0 <GameCore::Interfaces::IMapCityPlots1::GetInterfaceId()@plt>
    0x2c89afa: mov    rcx,rdx
    0x2c89afd: mov    rdi,r15
    0x2c89b00: mov    rsi,r14
    0x2c89b03: mov    rdx,rax
    0x2c89b06: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89b0b: test   al,al
    0x2c89b0d: je     2c89b84
    0x2c89b0f: mov    edi,0x20
    0x2c89b14: call   1fb5d50 <GameCore::Exports::MapCityPlots::operator new(unsigned long)@plt>
    0x2c89b19: mov    r15,rax
    0x2c89b1c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c89b20: call   1f6b730 <GameCore::Map::Instance::GetCityPlots()@plt>
    0x2c89b25: mov    rdi,r15
    0x2c89b28: mov    rsi,rax
    0x2c89b2b: call   1e359a0 <GameCore::Exports::MapCityPlots::MapCityPlots(GameCore::Map::CityPlots const*)@plt>
    0x2c89b30: jmp    2c89cfc
    0x2c89b35: cmp    QWORD PTR [rbx+0x10],0x0
    0x2c89b3a: je     2c89cf9
    0x2c89b40: call   1f7eda0 <GameCore::Interfaces::IMapCityPlots1::GetInterfaceId()@plt>
    0x2c89b45: mov    rcx,rdx
    0x2c89b48: mov    rdi,r15
    0x2c89b4b: mov    rsi,r14
    0x2c89b4e: mov    rdx,rax
    0x2c89b51: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89b56: test   al,al
    0x2c89b58: je     2c89c02
    0x2c89b5e: mov    edi,0x20
    0x2c89b63: call   1fb5d50 <GameCore::Exports::MapCityPlots::operator new(unsigned long)@plt>
    0x2c89b68: mov    r15,rax
    0x2c89b6b: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c89b6f: call   1e32ae0 <GameCore::Cache::Map::Instance::GetCityPlots() const@plt>
    0x2c89b74: mov    rdi,r15
    0x2c89b77: mov    rsi,rax
    0x2c89b7a: call   1e4ff90 <GameCore::Exports::MapCityPlots::MapCityPlots(GameCore::Cache::Map::CityPlots const*)@plt>
    0x2c89b7f: jmp    2c89cfc
    0x2c89b84: call   1f361a0 <GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()@plt>
    0x2c89b89: mov    rcx,rdx
    0x2c89b8c: mov    rdi,r15
    0x2c89b8f: mov    rsi,r14
    0x2c89b92: mov    rdx,rax
    0x2c89b95: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89b9a: test   al,al
    0x2c89b9c: je     2c89bc3
    0x2c89b9e: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2c89ba3: mov    rbx,rax
    0x2c89ba6: mov    edi,0x20
    0x2c89bab: call   1e21600 <GameCore::Exports::MapTerrainManager::operator new(unsigned long)@plt>
    0x2c89bb0: mov    r15,rax
    0x2c89bb3: mov    rdi,r15
    0x2c89bb6: mov    rsi,rbx
    0x2c89bb9: call   1e04de0 <GameCore::Exports::MapTerrainManager::MapTerrainManager(GameCore::Map::Terrain::Manager const*)@plt>
    0x2c89bbe: jmp    2c89cfc
    0x2c89bc3: call   1f23b40 <GameCore::Interfaces::IMapFeatureManager1::GetInterfaceId()@plt>
    0x2c89bc8: mov    rcx,rdx
    0x2c89bcb: mov    rdi,r15
    0x2c89bce: mov    rsi,r14
    0x2c89bd1: mov    rdx,rax
    0x2c89bd4: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89bd9: test   al,al
    0x2c89bdb: je     2c89c41
    0x2c89bdd: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2c89be2: mov    rbx,rax
    0x2c89be5: mov    edi,0x20
    0x2c89bea: call   1e7b9b0 <GameCore::Exports::MapFeatureManager::operator new(unsigned long)@plt>
    0x2c89bef: mov    r15,rax
    0x2c89bf2: mov    rdi,r15
    0x2c89bf5: mov    rsi,rbx
    0x2c89bf8: call   1f4a650 <GameCore::Exports::MapFeatureManager::MapFeatureManager(GameCore::Map::Feature::Manager const*)@plt>
    0x2c89bfd: jmp    2c89cfc
    0x2c89c02: call   1f361a0 <GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()@plt>
    0x2c89c07: mov    rcx,rdx
    0x2c89c0a: mov    rdi,r15
    0x2c89c0d: mov    rsi,r14
    0x2c89c10: mov    rdx,rax
    0x2c89c13: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89c18: test   al,al
    0x2c89c1a: je     2c89c81
    0x2c89c1c: call   1ecbe60 <GameCore::Cache::Map::Terrain::Manager::Edit()@plt>
    0x2c89c21: mov    rbx,rax
    0x2c89c24: mov    edi,0x20
    0x2c89c29: call   1e21600 <GameCore::Exports::MapTerrainManager::operator new(unsigned long)@plt>
    0x2c89c2e: mov    r15,rax
    0x2c89c31: mov    rdi,r15
    0x2c89c34: mov    rsi,rbx
    0x2c89c37: call   1f0c1d0 <GameCore::Exports::MapTerrainManager::MapTerrainManager(GameCore::Cache::Map::Terrain::Manager const*)@plt>
    0x2c89c3c: jmp    2c89cfc
    0x2c89c41: call   1fa34b0 <GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()@plt>
    0x2c89c46: mov    rcx,rdx
    0x2c89c49: mov    rdi,r15
    0x2c89c4c: mov    rsi,r14
    0x2c89c4f: mov    rdx,rax
    0x2c89c52: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89c57: test   al,al
    0x2c89c59: je     2c89cf9
    0x2c89c5f: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2c89c64: mov    rbx,rax
    0x2c89c67: mov    edi,0x20
    0x2c89c6c: call   1e145d0 <GameCore::Exports::MapRiverManager::operator new(unsigned long)@plt>
    0x2c89c71: mov    r15,rax
    0x2c89c74: mov    rdi,r15
    0x2c89c77: mov    rsi,rbx
    0x2c89c7a: call   1f0d8c0 <GameCore::Exports::MapRiverManager::MapRiverManager(GameCore::Map::River::Manager const*)@plt>
    0x2c89c7f: jmp    2c89cfc
    0x2c89c81: call   1f23b40 <GameCore::Interfaces::IMapFeatureManager1::GetInterfaceId()@plt>
    0x2c89c86: mov    rcx,rdx
    0x2c89c89: mov    rdi,r15
    0x2c89c8c: mov    rsi,r14
    0x2c89c8f: mov    rdx,rax
    0x2c89c92: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89c97: test   al,al
    0x2c89c99: je     2c89cbd
    0x2c89c9b: call   1eec000 <GameCore::Cache::Map::Feature::Manager::Edit()@plt>
    0x2c89ca0: mov    rbx,rax
    0x2c89ca3: mov    edi,0x20
    0x2c89ca8: call   1e7b9b0 <GameCore::Exports::MapFeatureManager::operator new(unsigned long)@plt>
    0x2c89cad: mov    r15,rax
    0x2c89cb0: mov    rdi,r15
    0x2c89cb3: mov    rsi,rbx
    0x2c89cb6: call   1f6dcd0 <GameCore::Exports::MapFeatureManager::MapFeatureManager(GameCore::Cache::Map::Feature::Manager const*)@plt>
    0x2c89cbb: jmp    2c89cfc
    0x2c89cbd: call   1fa34b0 <GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()@plt>
    0x2c89cc2: mov    rcx,rdx
    0x2c89cc5: mov    rdi,r15
    0x2c89cc8: mov    rsi,r14
    0x2c89ccb: mov    rdx,rax
    0x2c89cce: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89cd3: test   al,al
    0x2c89cd5: je     2c89cf9
    0x2c89cd7: call   1e04b10 <GameCore::Cache::Map::River::Manager::Edit()@plt>
    0x2c89cdc: mov    rbx,rax
    0x2c89cdf: mov    edi,0x20
    0x2c89ce4: call   1e145d0 <GameCore::Exports::MapRiverManager::operator new(unsigned long)@plt>
    0x2c89ce9: mov    r15,rax
    0x2c89cec: mov    rdi,r15
    0x2c89cef: mov    rsi,rbx
    0x2c89cf2: call   1f4ad70 <GameCore::Exports::MapRiverManager::MapRiverManager(GameCore::Cache::Map::River::Manager const*)@plt>
    0x2c89cf7: jmp    2c89cfc
    0x2c89cf9: xor    r15d,r15d
    0x2c89cfc: mov    rax,r15
    0x2c89cff: pop    rbx
    0x2c89d00: pop    r14
    0x2c89d02: pop    r15
    0x2c89d04: ret
    0x2c89d05: jmp    2c89d09
    0x2c89d07: jmp    2c89d1e
    0x2c89d09: mov    r14,rax
    0x2c89d0c: mov    rdi,r15
    0x2c89d0f: call   1ec05f0 <GameCore::Exports::MapRiverManager::operator delete(void*)@plt>
    0x2c89d14: mov    rdi,r14
    0x2c89d17: call   1f76d40 <_Unwind_Resume@plt>
    0x2c89d1c: jmp    2c89d33
    0x2c89d1e: mov    r14,rax
    0x2c89d21: mov    rdi,r15
    0x2c89d24: call   1ee2ba0 <GameCore::Exports::MapFeatureManager::operator delete(void*)@plt>
    0x2c89d29: mov    rdi,r14
    0x2c89d2c: call   1f76d40 <_Unwind_Resume@plt>
    0x2c89d31: jmp    2c89d46
    0x2c89d33: mov    r14,rax
    0x2c89d36: mov    rdi,r15
    0x2c89d39: call   1e72e50 <GameCore::Exports::MapTerrainManager::operator delete(void*)@plt>
    0x2c89d3e: mov    rdi,r14
    0x2c89d41: call   1f76d40 <_Unwind_Resume@plt>
    0x2c89d46: mov    r14,rax
    0x2c89d49: mov    rdi,r15
    0x2c89d4c: call   1e22d90 <GameCore::Exports::MapCityPlots::operator delete(void*)@plt>
    0x2c89d51: mov    rdi,r14
    0x2c89d54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89ae0";
}
// XP2 pending 0x2c89d60
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(uint uiPlotIndex) {
    /* XP2 assembly
    0x2c89d60: push   r14
    0x2c89d62: push   rbx
    0x2c89d63: push   rax
    0x2c89d64: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89d68: mov    rax,QWORD PTR [rdi]
    0x2c89d6b: call   QWORD PTR [rax+0x40]
    0x2c89d6e: mov    rbx,rax
    0x2c89d71: test   rbx,rbx
    0x2c89d74: je     2c89d90
    0x2c89d76: mov    edi,0x20
    0x2c89d7b: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89d80: mov    r14,rax
    0x2c89d83: mov    rdi,r14
    0x2c89d86: mov    rsi,rbx
    0x2c89d89: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89d8e: jmp    2c89d93
    0x2c89d90: xor    r14d,r14d
    0x2c89d93: mov    rax,r14
    0x2c89d96: add    rsp,0x8
    0x2c89d9a: pop    rbx
    0x2c89d9b: pop    r14
    0x2c89d9d: ret
    0x2c89d9e: mov    rbx,rax
    0x2c89da1: mov    rdi,r14
    0x2c89da4: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c89da9: mov    rdi,rbx
    0x2c89dac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89d60";
}
// XP2 pending 0x2c89dc0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2c89dc0: push   r15
    0x2c89dc2: push   r14
    0x2c89dc4: push   rbx
    0x2c89dc5: mov    rax,rdi
    0x2c89dc8: mov    rdi,QWORD PTR [rax+0x8]
    0x2c89dcc: test   rdi,rdi
    0x2c89dcf: je     2c89df9
    0x2c89dd1: mov    rax,QWORD PTR [rdi]
    0x2c89dd4: call   QWORD PTR [rax+0x48]
    0x2c89dd7: mov    rbx,rax
    0x2c89dda: test   rbx,rbx
    0x2c89ddd: je     2c89e25
    0x2c89ddf: mov    edi,0x20
    0x2c89de4: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89de9: mov    r15,rax
    0x2c89dec: mov    rdi,r15
    0x2c89def: mov    rsi,rbx
    0x2c89df2: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89df7: jmp    2c89e28
    0x2c89df9: mov    rdi,QWORD PTR [rax+0x10]
    0x2c89dfd: mov    rax,QWORD PTR [rdi]
    0x2c89e00: call   QWORD PTR [rax+0x48]
    0x2c89e03: mov    rbx,rax
    0x2c89e06: test   rbx,rbx
    0x2c89e09: je     2c89e25
    0x2c89e0b: mov    edi,0x20
    0x2c89e10: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89e15: mov    r15,rax
    0x2c89e18: mov    rdi,r15
    0x2c89e1b: mov    rsi,rbx
    0x2c89e1e: call   1f9dfd0 <GameCore::Exports::Plot::Plot(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2c89e23: jmp    2c89e28
    0x2c89e25: xor    r15d,r15d
    0x2c89e28: mov    rax,r15
    0x2c89e2b: pop    rbx
    0x2c89e2c: pop    r14
    0x2c89e2e: pop    r15
    0x2c89e30: ret
    0x2c89e31: jmp    2c89e33
    0x2c89e33: mov    r14,rax
    0x2c89e36: mov    rdi,r15
    0x2c89e39: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c89e3e: mov    rdi,r14
    0x2c89e41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89dc0";
}
// XP2 pending 0x2c89e50
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(int iX, int iY) {
    /* XP2 assembly
    0x2c89e50: push   r14
    0x2c89e52: push   rbx
    0x2c89e53: push   rax
    0x2c89e54: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89e58: mov    rax,QWORD PTR [rdi]
    0x2c89e5b: call   QWORD PTR [rax+0x60]
    0x2c89e5e: mov    rbx,rax
    0x2c89e61: test   rbx,rbx
    0x2c89e64: je     2c89e80
    0x2c89e66: mov    edi,0x20
    0x2c89e6b: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89e70: mov    r14,rax
    0x2c89e73: mov    rdi,r14
    0x2c89e76: mov    rsi,rbx
    0x2c89e79: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89e7e: jmp    2c89e83
    0x2c89e80: xor    r14d,r14d
    0x2c89e83: mov    rax,r14
    0x2c89e86: add    rsp,0x8
    0x2c89e8a: pop    rbx
    0x2c89e8b: pop    r14
    0x2c89e8d: ret
    0x2c89e8e: mov    rbx,rax
    0x2c89e91: mov    rdi,r14
    0x2c89e94: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c89e99: mov    rdi,rbx
    0x2c89e9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89e50";
}
// XP2 pending 0x2c89eb0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(int iX, int iY) const {
    /* XP2 assembly
    0x2c89eb0: push   r15
    0x2c89eb2: push   r14
    0x2c89eb4: push   rbx
    0x2c89eb5: mov    rax,rdi
    0x2c89eb8: mov    rdi,QWORD PTR [rax+0x8]
    0x2c89ebc: test   rdi,rdi
    0x2c89ebf: je     2c89ee9
    0x2c89ec1: mov    rax,QWORD PTR [rdi]
    0x2c89ec4: call   QWORD PTR [rax+0x60]
    0x2c89ec7: mov    rbx,rax
    0x2c89eca: test   rbx,rbx
    0x2c89ecd: je     2c89f15
    0x2c89ecf: mov    edi,0x20
    0x2c89ed4: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89ed9: mov    r15,rax
    0x2c89edc: mov    rdi,r15
    0x2c89edf: mov    rsi,rbx
    0x2c89ee2: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89ee7: jmp    2c89f18
    0x2c89ee9: mov    rdi,QWORD PTR [rax+0x10]
    0x2c89eed: mov    rax,QWORD PTR [rdi]
    0x2c89ef0: call   QWORD PTR [rax+0x68]
    0x2c89ef3: mov    rbx,rax
    0x2c89ef6: test   rbx,rbx
    0x2c89ef9: je     2c89f15
    0x2c89efb: mov    edi,0x20
    0x2c89f00: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89f05: mov    r15,rax
    0x2c89f08: mov    rdi,r15
    0x2c89f0b: mov    rsi,rbx
    0x2c89f0e: call   1f9dfd0 <GameCore::Exports::Plot::Plot(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2c89f13: jmp    2c89f18
    0x2c89f15: xor    r15d,r15d
    0x2c89f18: mov    rax,r15
    0x2c89f1b: pop    rbx
    0x2c89f1c: pop    r14
    0x2c89f1e: pop    r15
    0x2c89f20: ret
    0x2c89f21: jmp    2c89f23
    0x2c89f23: mov    r14,rax
    0x2c89f26: mov    rdi,r15
    0x2c89f29: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c89f2e: mov    rdi,r14
    0x2c89f31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89eb0";
}
// XP2 pending 0x2c89f40
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditPlot(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2c89f40: push   r14
    0x2c89f42: push   rbx
    0x2c89f43: push   rax
    0x2c89f44: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89f48: mov    rax,QWORD PTR [rdi]
    0x2c89f4b: call   QWORD PTR [rax+0x70]
    0x2c89f4e: mov    rbx,rax
    0x2c89f51: test   rbx,rbx
    0x2c89f54: je     2c89f70
    0x2c89f56: mov    edi,0x20
    0x2c89f5b: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89f60: mov    r14,rax
    0x2c89f63: mov    rdi,r14
    0x2c89f66: mov    rsi,rbx
    0x2c89f69: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89f6e: jmp    2c89f73
    0x2c89f70: xor    r14d,r14d
    0x2c89f73: mov    rax,r14
    0x2c89f76: add    rsp,0x8
    0x2c89f7a: pop    rbx
    0x2c89f7b: pop    r14
    0x2c89f7d: ret
    0x2c89f7e: mov    rbx,rax
    0x2c89f81: mov    rdi,r14
    0x2c89f84: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c89f89: mov    rdi,rbx
    0x2c89f8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89f40";
}
// XP2 pending 0x2c89fa0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetPlot(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c89fa0: push   r15
    0x2c89fa2: push   r14
    0x2c89fa4: push   rbx
    0x2c89fa5: mov    rax,rdi
    0x2c89fa8: mov    rdi,QWORD PTR [rax+0x8]
    0x2c89fac: test   rdi,rdi
    0x2c89faf: je     2c89fd9
    0x2c89fb1: mov    rax,QWORD PTR [rdi]
    0x2c89fb4: call   QWORD PTR [rax+0x70]
    0x2c89fb7: mov    rbx,rax
    0x2c89fba: test   rbx,rbx
    0x2c89fbd: je     2c8a005
    0x2c89fbf: mov    edi,0x20
    0x2c89fc4: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89fc9: mov    r15,rax
    0x2c89fcc: mov    rdi,r15
    0x2c89fcf: mov    rsi,rbx
    0x2c89fd2: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c89fd7: jmp    2c8a008
    0x2c89fd9: mov    rdi,QWORD PTR [rax+0x10]
    0x2c89fdd: mov    rax,QWORD PTR [rdi]
    0x2c89fe0: call   QWORD PTR [rax+0x78]
    0x2c89fe3: mov    rbx,rax
    0x2c89fe6: test   rbx,rbx
    0x2c89fe9: je     2c8a005
    0x2c89feb: mov    edi,0x20
    0x2c89ff0: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c89ff5: mov    r15,rax
    0x2c89ff8: mov    rdi,r15
    0x2c89ffb: mov    rsi,rbx
    0x2c89ffe: call   1f9dfd0 <GameCore::Exports::Plot::Plot(GameCore::Cache::Map::Plot::Instance const*)@plt>
    0x2c8a003: jmp    2c8a008
    0x2c8a005: xor    r15d,r15d
    0x2c8a008: mov    rax,r15
    0x2c8a00b: pop    rbx
    0x2c8a00c: pop    r14
    0x2c8a00e: pop    r15
    0x2c8a010: ret
    0x2c8a011: jmp    2c8a013
    0x2c8a013: mov    r14,rax
    0x2c8a016: mov    rdi,r15
    0x2c8a019: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c8a01e: mov    rdi,r14
    0x2c8a021: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c89fa0";
}
// XP2 pending 0x2c8a030
GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) {
    /* XP2 assembly
    0x2c8a030: push   r14
    0x2c8a032: push   rbx
    0x2c8a033: push   rax
    0x2c8a034: mov    eax,edx
    0x2c8a036: mov    rcx,rsi
    0x2c8a039: mov    rbx,rdi
    0x2c8a03c: mov    rsi,QWORD PTR [rbx+0x8]
    0x2c8a040: mov    r14,rsp
    0x2c8a043: mov    rdi,r14
    0x2c8a046: mov    rdx,rcx
    0x2c8a049: mov    ecx,eax
    0x2c8a04b: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2c8a050: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a054: mov    rax,QWORD PTR [rdi]
    0x2c8a057: mov    rsi,r14
    0x2c8a05a: call   QWORD PTR [rax+0x70]
    0x2c8a05d: mov    rbx,rax
    0x2c8a060: test   rbx,rbx
    0x2c8a063: je     2c8a07f
    0x2c8a065: mov    edi,0x20
    0x2c8a06a: call   1e9db70 <GameCore::Exports::Plot::operator new(unsigned long)@plt>
    0x2c8a06f: mov    r14,rax
    0x2c8a072: mov    rdi,r14
    0x2c8a075: mov    rsi,rbx
    0x2c8a078: call   1f36400 <GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance*)@plt>
    0x2c8a07d: jmp    2c8a082
    0x2c8a07f: xor    r14d,r14d
    0x2c8a082: mov    rax,r14
    0x2c8a085: add    rsp,0x8
    0x2c8a089: pop    rbx
    0x2c8a08a: pop    r14
    0x2c8a08c: ret
    0x2c8a08d: mov    rbx,rax
    0x2c8a090: mov    rdi,r14
    0x2c8a093: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c8a098: mov    rdi,rbx
    0x2c8a09b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8a030";
}
// XP2 pending 0x2c8a0a0
const GameCore::Interfaces::IPlot1 * GameCore::Exports::Map::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    /* XP2 assembly
    0x2c8a0a0: push   rbp
    0x2c8a0a1: push   r14
    0x2c8a0a3: push   rbx
    0x2c8a0a4: sub    rsp,0x10
    0x2c8a0a8: mov    r14d,edx
    0x2c8a0ab: mov    rbp,rsi
    0x2c8a0ae: mov    rbx,rdi
    0x2c8a0b1: lea    rdi,[rsp+0x8]
    0x2c8a0b6: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8a0bb: cmp    QWORD PTR [rbx+0x8],0x0
    0x2c8a0c0: je     2c8a0c8
    0x2c8a0c2: mov    rsi,QWORD PTR [rbx+0x8]
    0x2c8a0c6: jmp    2c8a0cc
    0x2c8a0c8: mov    rsi,QWORD PTR [rbx+0x10]
    0x2c8a0cc: mov    rdi,rsp
    0x2c8a0cf: mov    rdx,rbp
    0x2c8a0d2: mov    ecx,r14d
    0x2c8a0d5: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2c8a0da: mov    rax,QWORD PTR [rsp]
    0x2c8a0de: mov    QWORD PTR [rsp+0x8],rax
    0x2c8a0e3: lea    rsi,[rsp+0x8]
    0x2c8a0e8: mov    rdi,rbx
    0x2c8a0eb: call   1e28970 <GameCore::Exports::Map::GetPlot(GameCore::PlotCoord const&) const@plt>
    0x2c8a0f0: add    rsp,0x10
    0x2c8a0f4: pop    rbx
    0x2c8a0f5: pop    r14
    0x2c8a0f7: pop    rbp
    0x2c8a0f8: ret
    */
    throw "TODO: reconstruct 0x2c8a0a0";
}
// XP2 pending 0x2c8a100
int GameCore::Exports::Map::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    /* XP2 assembly
    0x2c8a100: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8a104: test   rax,rax
    0x2c8a107: je     2c8a111
    0x2c8a109: mov    rdi,rax
    0x2c8a10c: jmp    1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2c8a111: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8a115: jmp    1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    */
    throw "TODO: reconstruct 0x2c8a100";
}
// XP2 pending 0x2c8a170
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(int iPlotX, int iPlotY) const {
    /* XP2 assembly
    0x2c8a170: push   rbp
    0x2c8a171: push   r15
    0x2c8a173: push   r14
    0x2c8a175: push   r13
    0x2c8a177: push   r12
    0x2c8a179: push   rbx
    0x2c8a17a: sub    rsp,0x18
    0x2c8a17e: mov    r13d,edx
    0x2c8a181: mov    rbp,rsi
    0x2c8a184: mov    rax,rdi
    0x2c8a187: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a18b: test   rdi,rdi
    0x2c8a18e: mov    QWORD PTR [rsp+0x10],rax
    0x2c8a193: mov    DWORD PTR [rsp+0xc],ecx
    0x2c8a197: je     2c8a208
    0x2c8a199: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a19e: mov    r12d,eax
    0x2c8a1a1: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a1a5: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2c8a1aa: mov    ebx,eax
    0x2c8a1ac: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a1b0: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2c8a1b5: mov    r14d,eax
    0x2c8a1b8: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a1bc: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2c8a1c1: mov    r15d,eax
    0x2c8a1c4: movzx  edx,r14b
    0x2c8a1c8: mov    edi,r13d
    0x2c8a1cb: mov    esi,r12d
    0x2c8a1ce: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a1d3: mov    ebp,eax
    0x2c8a1d5: movzx  edx,r15b
    0x2c8a1d9: mov    edi,DWORD PTR [rsp+0xc]
    0x2c8a1dd: mov    esi,ebx
    0x2c8a1df: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a1e4: test   ebp,ebp
    0x2c8a1e6: js     2c8a260
    0x2c8a1e8: cmp    eax,ebx
    0x2c8a1ea: jge    2c8a260
    0x2c8a1ec: cmp    ebp,r12d
    0x2c8a1ef: jge    2c8a260
    0x2c8a1f1: test   eax,eax
    0x2c8a1f3: js     2c8a260
    0x2c8a1f5: mov    rbx,QWORD PTR [rsp+0x10]
    0x2c8a1fa: mov    rdi,rbx
    0x2c8a1fd: mov    esi,ebp
    0x2c8a1ff: mov    edx,eax
    0x2c8a201: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c8a206: jmp    2c8a26d
    0x2c8a208: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a20c: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a211: mov    r12d,eax
    0x2c8a214: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a218: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2c8a21d: mov    r14d,eax
    0x2c8a220: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a224: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2c8a229: mov    ebx,eax
    0x2c8a22b: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a22f: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2c8a234: mov    r15d,eax
    0x2c8a237: movzx  edx,bl
    0x2c8a23a: mov    edi,r13d
    0x2c8a23d: mov    esi,r12d
    0x2c8a240: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a245: mov    ebp,eax
    0x2c8a247: movzx  edx,r15b
    0x2c8a24b: mov    edi,DWORD PTR [rsp+0xc]
    0x2c8a24f: mov    esi,r14d
    0x2c8a252: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a257: test   ebp,ebp
    0x2c8a259: js     2c8a260
    0x2c8a25b: cmp    eax,r14d
    0x2c8a25e: jl     2c8a1ec
    0x2c8a260: mov    rbx,QWORD PTR [rsp+0x10]
    0x2c8a265: mov    rdi,rbx
    0x2c8a268: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8a26d: mov    rax,rbx
    0x2c8a270: add    rsp,0x18
    0x2c8a274: pop    rbx
    0x2c8a275: pop    r12
    0x2c8a277: pop    r13
    0x2c8a279: pop    r14
    0x2c8a27b: pop    r15
    0x2c8a27d: pop    rbp
    0x2c8a27e: ret
    */
    throw "TODO: reconstruct 0x2c8a170";
}
// XP2 pending 0x2c8a280
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2c8a280: push   rbp
    0x2c8a281: push   r15
    0x2c8a283: push   r14
    0x2c8a285: push   r13
    0x2c8a287: push   r12
    0x2c8a289: push   rbx
    0x2c8a28a: sub    rsp,0x18
    0x2c8a28e: mov    rbp,rsi
    0x2c8a291: mov    rax,rdi
    0x2c8a294: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a298: mov    r13d,DWORD PTR [rdx]
    0x2c8a29b: mov    ecx,DWORD PTR [rdx+0x4]
    0x2c8a29e: test   rdi,rdi
    0x2c8a2a1: mov    QWORD PTR [rsp+0x10],rax
    0x2c8a2a6: mov    DWORD PTR [rsp+0xc],ecx
    0x2c8a2aa: je     2c8a31b
    0x2c8a2ac: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a2b1: mov    r12d,eax
    0x2c8a2b4: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a2b8: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2c8a2bd: mov    ebx,eax
    0x2c8a2bf: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a2c3: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2c8a2c8: mov    r14d,eax
    0x2c8a2cb: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c8a2cf: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2c8a2d4: mov    r15d,eax
    0x2c8a2d7: movzx  edx,r14b
    0x2c8a2db: mov    edi,r13d
    0x2c8a2de: mov    esi,r12d
    0x2c8a2e1: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a2e6: mov    ebp,eax
    0x2c8a2e8: movzx  edx,r15b
    0x2c8a2ec: mov    edi,DWORD PTR [rsp+0xc]
    0x2c8a2f0: mov    esi,ebx
    0x2c8a2f2: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a2f7: test   ebp,ebp
    0x2c8a2f9: js     2c8a373
    0x2c8a2fb: cmp    eax,ebx
    0x2c8a2fd: jge    2c8a373
    0x2c8a2ff: cmp    ebp,r12d
    0x2c8a302: jge    2c8a373
    0x2c8a304: test   eax,eax
    0x2c8a306: js     2c8a373
    0x2c8a308: mov    rbx,QWORD PTR [rsp+0x10]
    0x2c8a30d: mov    rdi,rbx
    0x2c8a310: mov    esi,ebp
    0x2c8a312: mov    edx,eax
    0x2c8a314: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c8a319: jmp    2c8a380
    0x2c8a31b: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a31f: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a324: mov    r12d,eax
    0x2c8a327: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a32b: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2c8a330: mov    r14d,eax
    0x2c8a333: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a337: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2c8a33c: mov    ebx,eax
    0x2c8a33e: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c8a342: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2c8a347: mov    r15d,eax
    0x2c8a34a: movzx  edx,bl
    0x2c8a34d: mov    edi,r13d
    0x2c8a350: mov    esi,r12d
    0x2c8a353: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a358: mov    ebp,eax
    0x2c8a35a: movzx  edx,r15b
    0x2c8a35e: mov    edi,DWORD PTR [rsp+0xc]
    0x2c8a362: mov    esi,r14d
    0x2c8a365: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x2c8a36a: test   ebp,ebp
    0x2c8a36c: js     2c8a373
    0x2c8a36e: cmp    eax,r14d
    0x2c8a371: jl     2c8a2ff
    0x2c8a373: mov    rbx,QWORD PTR [rsp+0x10]
    0x2c8a378: mov    rdi,rbx
    0x2c8a37b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8a380: mov    rax,rbx
    0x2c8a383: add    rsp,0x18
    0x2c8a387: pop    rbx
    0x2c8a388: pop    r12
    0x2c8a38a: pop    r13
    0x2c8a38c: pop    r14
    0x2c8a38e: pop    r15
    0x2c8a390: pop    rbp
    0x2c8a391: ret
    */
    throw "TODO: reconstruct 0x2c8a280";
}
// XP2 pending 0x2c8a3a0
GameCore::PlotCoord GameCore::Exports::Map::GetPlotCoord(int iIndex) const {
    /* XP2 assembly
    0x2c8a3a0: push   rbp
    0x2c8a3a1: push   r15
    0x2c8a3a3: push   r14
    0x2c8a3a5: push   rbx
    0x2c8a3a6: push   rax
    0x2c8a3a7: mov    ebp,edx
    0x2c8a3a9: mov    rbx,rsi
    0x2c8a3ac: mov    r14,rdi
    0x2c8a3af: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a3b3: test   rdi,rdi
    0x2c8a3b6: je     2c8a3de
    0x2c8a3b8: test   ebp,ebp
    0x2c8a3ba: js     2c8a421
    0x2c8a3bc: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2c8a3c1: cmp    eax,ebp
    0x2c8a3c3: jle    2c8a421
    0x2c8a3c5: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a3c9: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a3ce: mov    ecx,eax
    0x2c8a3d0: mov    eax,ebp
    0x2c8a3d2: cdq
    0x2c8a3d3: idiv   ecx
    0x2c8a3d5: mov    r15d,edx
    0x2c8a3d8: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a3dc: jmp    2c8a406
    0x2c8a3de: test   ebp,ebp
    0x2c8a3e0: js     2c8a421
    0x2c8a3e2: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8a3e6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2c8a3eb: cmp    eax,ebp
    0x2c8a3ed: jle    2c8a421
    0x2c8a3ef: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8a3f3: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a3f8: mov    ecx,eax
    0x2c8a3fa: mov    eax,ebp
    0x2c8a3fc: cdq
    0x2c8a3fd: idiv   ecx
    0x2c8a3ff: mov    r15d,edx
    0x2c8a402: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8a406: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a40b: mov    ecx,eax
    0x2c8a40d: mov    eax,ebp
    0x2c8a40f: cdq
    0x2c8a410: idiv   ecx
    0x2c8a412: mov    rdi,r14
    0x2c8a415: mov    esi,r15d
    0x2c8a418: mov    edx,eax
    0x2c8a41a: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c8a41f: jmp    2c8a429
    0x2c8a421: mov    rdi,r14
    0x2c8a424: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8a429: mov    rax,r14
    0x2c8a42c: add    rsp,0x8
    0x2c8a430: pop    rbx
    0x2c8a431: pop    r14
    0x2c8a433: pop    r15
    0x2c8a435: pop    rbp
    0x2c8a436: ret
    */
    throw "TODO: reconstruct 0x2c8a3a0";
}
// XP2 pending 0x2c8a150
GameCore::DirectionTypes GameCore::Exports::Map::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    /* XP2 assembly
    0x2c8a150: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8a154: test   rax,rax
    0x2c8a157: je     2c8a161
    0x2c8a159: mov    rdi,rax
    0x2c8a15c: jmp    1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2c8a161: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8a165: jmp    1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    */
    throw "TODO: reconstruct 0x2c8a150";
}
// XP2 pending 0x2c8a120
GameCore::PlotCoord GameCore::Exports::Map::GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    /* XP2 assembly
    0x2c8a120: push   rbx
    0x2c8a121: mov    rbx,rdi
    0x2c8a124: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8a128: test   rax,rax
    0x2c8a12b: je     2c8a135
    0x2c8a12d: mov    rdi,rbx
    0x2c8a130: mov    rsi,rax
    0x2c8a133: jmp    2c8a13c
    0x2c8a135: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8a139: mov    rdi,rbx
    0x2c8a13c: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2c8a141: mov    rax,rbx
    0x2c8a144: pop    rbx
    0x2c8a145: ret
    */
    throw "TODO: reconstruct 0x2c8a120";
}
// XP2 pending 0x2c8a440
uint32 GameCore::Exports::Map::GetPlotIndex(GameCore::PlotCoord kCoord) const {
    /* XP2 assembly
    0x2c8a440: push   rbp
    0x2c8a441: push   r14
    0x2c8a443: push   rbx
    0x2c8a444: sub    rsp,0x10
    0x2c8a448: mov    rbx,rsi
    0x2c8a44b: mov    r14,rdi
    0x2c8a44e: cmp    QWORD PTR [r14+0x8],0x0
    0x2c8a453: je     2c8a486
    0x2c8a455: lea    rdi,[rsp+0x8]
    0x2c8a45a: mov    rsi,r14
    0x2c8a45d: mov    rdx,rbx
    0x2c8a460: call   1fa5050 <GameCore::Exports::Map::GetPlotCoord(GameCore::PlotCoord const&) const@plt>
    0x2c8a465: mov    rax,QWORD PTR [rsp+0x8]
    0x2c8a46a: mov    QWORD PTR [rbx],rax
    0x2c8a46d: mov    rdi,rbx
    0x2c8a470: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2c8a475: mov    ecx,eax
    0x2c8a477: xor    eax,eax
    0x2c8a479: test   cl,cl
    0x2c8a47b: je     2c8a4bf
    0x2c8a47d: mov    ebp,DWORD PTR [rbx+0x4]
    0x2c8a480: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8a484: jmp    2c8a4b5
    0x2c8a486: lea    rdi,[rsp+0x8]
    0x2c8a48b: mov    rsi,r14
    0x2c8a48e: mov    rdx,rbx
    0x2c8a491: call   1fa5050 <GameCore::Exports::Map::GetPlotCoord(GameCore::PlotCoord const&) const@plt>
    0x2c8a496: mov    rax,QWORD PTR [rsp+0x8]
    0x2c8a49b: mov    QWORD PTR [rbx],rax
    0x2c8a49e: mov    rdi,rbx
    0x2c8a4a1: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2c8a4a6: mov    ecx,eax
    0x2c8a4a8: xor    eax,eax
    0x2c8a4aa: test   cl,cl
    0x2c8a4ac: je     2c8a4bf
    0x2c8a4ae: mov    ebp,DWORD PTR [rbx+0x4]
    0x2c8a4b1: mov    rdi,QWORD PTR [r14+0x10]
    0x2c8a4b5: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2c8a4ba: imul   eax,ebp
    0x2c8a4bd: add    eax,DWORD PTR [rbx]
    0x2c8a4bf: add    rsp,0x10
    0x2c8a4c3: pop    rbx
    0x2c8a4c4: pop    r14
    0x2c8a4c6: pop    rbp
    0x2c8a4c7: ret
    */
    throw "TODO: reconstruct 0x2c8a440";
}
// XP2 pending 0x2c8a4d0
int GameCore::Exports::Map::GetPlotCount() const {
    /* XP2 assembly
    0x2c8a4d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8a4d4: test   rax,rax
    0x2c8a4d7: je     2c8a4e1
    0x2c8a4d9: mov    rdi,rax
    0x2c8a4dc: jmp    1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2c8a4e1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8a4e5: jmp    1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c8a4d0";
}
// XP2 pending 0x2c8a4f0
GameCore::Interfaces::IMapUnits1 * GameCore::Exports::Map::EditUnits() {
    /* XP2 assembly
    0x2c8a4f0: push   r14
    0x2c8a4f2: push   rbx
    0x2c8a4f3: push   rax
    0x2c8a4f4: mov    rbx,rdi
    0x2c8a4f7: mov    edi,0x20
    0x2c8a4fc: call   1e74140 <GameCore::Exports::MapUnits::operator new(unsigned long)@plt>
    0x2c8a501: mov    r14,rax
    0x2c8a504: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a508: mov    rax,QWORD PTR [rdi]
    0x2c8a50b: call   QWORD PTR [rax+0xc0]
    0x2c8a511: mov    rdi,r14
    0x2c8a514: mov    rsi,rax
    0x2c8a517: call   1efda40 <GameCore::Exports::MapUnits::MapUnits(GameCore::Map::UnitContainer const*)@plt>
    0x2c8a51c: mov    rax,r14
    0x2c8a51f: add    rsp,0x8
    0x2c8a523: pop    rbx
    0x2c8a524: pop    r14
    0x2c8a526: ret
    0x2c8a527: mov    rbx,rax
    0x2c8a52a: mov    rdi,r14
    0x2c8a52d: call   1f3f2d0 <GameCore::Exports::MapUnits::operator delete(void*)@plt>
    0x2c8a532: mov    rdi,rbx
    0x2c8a535: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8a4f0";
}
// XP2 pending 0x2c8a540
const GameCore::Interfaces::IMapUnits1 * GameCore::Exports::Map::GetUnits() const {
    /* XP2 assembly
    0x2c8a540: push   r15
    0x2c8a542: push   r14
    0x2c8a544: push   rbx
    0x2c8a545: mov    rbx,rdi
    0x2c8a548: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8a54c: mov    edi,0x20
    0x2c8a551: call   1e74140 <GameCore::Exports::MapUnits::operator new(unsigned long)@plt>
    0x2c8a556: mov    r15,rax
    0x2c8a559: cmp    r14,0x0
    0x2c8a55d: je     2c8a579
    0x2c8a55f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a563: mov    rax,QWORD PTR [rdi]
    0x2c8a566: call   QWORD PTR [rax+0xc0]
    0x2c8a56c: mov    rdi,r15
    0x2c8a56f: mov    rsi,rax
    0x2c8a572: call   1efda40 <GameCore::Exports::MapUnits::MapUnits(GameCore::Map::UnitContainer const*)@plt>
    0x2c8a577: jmp    2c8a591
    0x2c8a579: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8a57d: mov    rax,QWORD PTR [rdi]
    0x2c8a580: call   QWORD PTR [rax+0xc0]
    0x2c8a586: mov    rdi,r15
    0x2c8a589: mov    rsi,rax
    0x2c8a58c: call   1f45380 <GameCore::Exports::MapUnits::MapUnits(GameCore::Cache::Map::UnitContainer const*)@plt>
    0x2c8a591: mov    rax,r15
    0x2c8a594: pop    rbx
    0x2c8a595: pop    r14
    0x2c8a597: pop    r15
    0x2c8a599: ret
    0x2c8a59a: jmp    2c8a59c
    0x2c8a59c: mov    r14,rax
    0x2c8a59f: mov    rdi,r15
    0x2c8a5a2: call   1f3f2d0 <GameCore::Exports::MapUnits::operator delete(void*)@plt>
    0x2c8a5a7: mov    rdi,r14
    0x2c8a5aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8a540";
}
// XP2 pending 0x2c8a5b0
GameCore::Interfaces::IMapCities1 * GameCore::Exports::Map::EditCities() {
    /* XP2 assembly
    0x2c8a5b0: push   r14
    0x2c8a5b2: push   rbx
    0x2c8a5b3: push   rax
    0x2c8a5b4: mov    rbx,rdi
    0x2c8a5b7: mov    edi,0x20
    0x2c8a5bc: call   1f67050 <GameCore::Exports::MapCities::operator new(unsigned long)@plt>
    0x2c8a5c1: mov    r14,rax
    0x2c8a5c4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a5c8: mov    rax,QWORD PTR [rdi]
    0x2c8a5cb: call   QWORD PTR [rax+0xd0]
    0x2c8a5d1: mov    rdi,r14
    0x2c8a5d4: mov    rsi,rax
    0x2c8a5d7: call   1f4edf0 <GameCore::Exports::MapCities::MapCities(GameCore::Map::CityContainer const*)@plt>
    0x2c8a5dc: mov    rax,r14
    0x2c8a5df: add    rsp,0x8
    0x2c8a5e3: pop    rbx
    0x2c8a5e4: pop    r14
    0x2c8a5e6: ret
    0x2c8a5e7: mov    rbx,rax
    0x2c8a5ea: mov    rdi,r14
    0x2c8a5ed: call   1e53fc0 <GameCore::Exports::MapCities::operator delete(void*)@plt>
    0x2c8a5f2: mov    rdi,rbx
    0x2c8a5f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8a5b0";
}
// XP2 pending 0x2c8a600
const GameCore::Interfaces::IMapCities1 * GameCore::Exports::Map::GetCities() const {
    /* XP2 assembly
    0x2c8a600: push   r15
    0x2c8a602: push   r14
    0x2c8a604: push   rbx
    0x2c8a605: mov    rbx,rdi
    0x2c8a608: mov    r14,QWORD PTR [rbx+0x8]
    0x2c8a60c: mov    edi,0x20
    0x2c8a611: call   1f67050 <GameCore::Exports::MapCities::operator new(unsigned long)@plt>
    0x2c8a616: mov    r15,rax
    0x2c8a619: cmp    r14,0x0
    0x2c8a61d: je     2c8a639
    0x2c8a61f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8a623: mov    rax,QWORD PTR [rdi]
    0x2c8a626: call   QWORD PTR [rax+0xd0]
    0x2c8a62c: mov    rdi,r15
    0x2c8a62f: mov    rsi,rax
    0x2c8a632: call   1f4edf0 <GameCore::Exports::MapCities::MapCities(GameCore::Map::CityContainer const*)@plt>
    0x2c8a637: jmp    2c8a651
    0x2c8a639: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8a63d: mov    rax,QWORD PTR [rdi]
    0x2c8a640: call   QWORD PTR [rax+0xd0]
    0x2c8a646: mov    rdi,r15
    0x2c8a649: mov    rsi,rax
    0x2c8a64c: call   1eeac90 <GameCore::Exports::MapCities::MapCities(GameCore::Cache::Map::CityContainer const*)@plt>
    0x2c8a651: mov    rax,r15
    0x2c8a654: pop    rbx
    0x2c8a655: pop    r14
    0x2c8a657: pop    r15
    0x2c8a659: ret
    0x2c8a65a: jmp    2c8a65c
    0x2c8a65c: mov    r14,rax
    0x2c8a65f: mov    rdi,r15
    0x2c8a662: call   1e53fc0 <GameCore::Exports::MapCities::operator delete(void*)@plt>
    0x2c8a667: mov    rdi,r14
    0x2c8a66a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c8a600";
}
// XP2 pending 0x2c8a670
const GameCore::Player::ComponentID GameCore::Exports::Map::GetCity(int iX, int iY) const {
    /* XP2 assembly
    0x2c8a670: push   rbp
    0x2c8a671: push   r14
    0x2c8a673: push   rbx
    0x2c8a674: mov    r14d,ecx
    0x2c8a677: mov    ebp,edx
    0x2c8a679: mov    rbx,rdi
    0x2c8a67c: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8a680: mov    rax,QWORD PTR [rdi]
    0x2c8a683: call   QWORD PTR [rax+0xd0]
    0x2c8a689: mov    rdi,rbx
    0x2c8a68c: mov    rsi,rax
    0x2c8a68f: mov    edx,ebp
    0x2c8a691: mov    ecx,r14d
    0x2c8a694: call   1e28270 <GameCore::Map::CityContainer::GetCity(int, int) const@plt>
    0x2c8a699: mov    rax,rbx
    0x2c8a69c: pop    rbx
    0x2c8a69d: pop    r14
    0x2c8a69f: pop    rbp
    0x2c8a6a0: ret
    */
    throw "TODO: reconstruct 0x2c8a670";
}
// XP2 pending 0x2c8a6b0
const GameCore::Player::ComponentID GameCore::Exports::Map::GetDistrict(int iX, int iY) const {
    /* XP2 assembly
    0x2c8a6b0: push   rbp
    0x2c8a6b1: push   r14
    0x2c8a6b3: push   rbx
    0x2c8a6b4: mov    r14d,ecx
    0x2c8a6b7: mov    ebp,edx
    0x2c8a6b9: mov    rbx,rdi
    0x2c8a6bc: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8a6c0: mov    rax,QWORD PTR [rdi]
    0x2c8a6c3: call   QWORD PTR [rax+0xd0]
    0x2c8a6c9: mov    rdi,rbx
    0x2c8a6cc: mov    rsi,rax
    0x2c8a6cf: mov    edx,ebp
    0x2c8a6d1: mov    ecx,r14d
    0x2c8a6d4: call   1f60a20 <GameCore::Map::CityContainer::GetDistrict(int, int) const@plt>
    0x2c8a6d9: mov    rax,rbx
    0x2c8a6dc: pop    rbx
    0x2c8a6dd: pop    r14
    0x2c8a6df: pop    rbp
    0x2c8a6e0: ret
    */
    throw "TODO: reconstruct 0x2c8a6b0";
}
// XP2 pending 0x2c8a6f0
const GameCore::Map::ComponentIDFixedVector & GameCore::Exports::Map::GetUnits(int iX, int iY, uint uiLayerID) const {
    /* XP2 assembly
    0x2c8a6f0: push   rbp
    0x2c8a6f1: push   r14
    0x2c8a6f3: push   rbx
    0x2c8a6f4: mov    r14d,ecx
    0x2c8a6f7: mov    ebp,edx
    0x2c8a6f9: mov    ebx,esi
    0x2c8a6fb: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8a6ff: mov    rax,QWORD PTR [rdi]
    0x2c8a702: call   QWORD PTR [rax+0xc0]
    0x2c8a708: mov    rdi,rax
    0x2c8a70b: mov    esi,ebx
    0x2c8a70d: mov    edx,ebp
    0x2c8a70f: mov    ecx,r14d
    0x2c8a712: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x2c8a717: pop    rbx
    0x2c8a718: pop    r14
    0x2c8a71a: pop    rbp
    0x2c8a71b: ret
    */
    throw "TODO: reconstruct 0x2c8a6f0";
}
// XP2 pending 0x2c8a720
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c8a720: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8a724: test   rax,rax
    0x2c8a727: je     2c8a731
    0x2c8a729: mov    rdi,rax
    0x2c8a72c: jmp    1f08e60 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Constants1*)@plt>
    0x2c8a731: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8a735: jmp    1e34b50 <GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Constants1*) const@plt>
    */
    throw "TODO: reconstruct 0x2c8a720";
}
// XP2 pending 0x2c8a740
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Counts1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c8a740: mov    rax,rdi
    0x2c8a743: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8a747: test   rdi,rdi
    0x2c8a74a: je     2c8a753
    0x2c8a74c: xor    edx,edx
    0x2c8a74e: jmp    1e39d80 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Counts1*, bool)@plt>
    0x2c8a753: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8a757: xor    edx,edx
    0x2c8a759: jmp    1e278b0 <GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Counts1*, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c8a740";
}
// XP2 pending 0x2c8a760
void GameCore::Exports::Map::FillCache(GameCore::Map::Reflection::Resources1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c8a760: mov    rax,rdi
    0x2c8a763: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8a767: test   rdi,rdi
    0x2c8a76a: je     2c8a773
    0x2c8a76c: xor    edx,edx
    0x2c8a76e: jmp    1e16470 <GameCore::Cache::Map::Instance::Fill(GameCore::Map::Instance const*, GameCore::Map::Reflection::Resources1*, bool)@plt>
    0x2c8a773: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8a777: xor    edx,edx
    0x2c8a779: jmp    1f83cd0 <GameCore::Cache::Map::Instance::Get(GameCore::Map::Reflection::Resources1*, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c8a760";
}
// XP2 pending 0x2c89a10
void GameCore::Exports::Map::Destroy() {
    /* XP2 assembly
    0x2c89a10: jmp    1ef15e0 <GameCore::Exports::Map::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c89a10";
}
// XP2 pending 0x2c8a7c0
unsigned int GameCore::Exports::Map::IncrementReference() {
    /* XP2 assembly
    0x2c8a7c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8a7c3: add    eax,0x1
    0x2c8a7c6: mov    DWORD PTR [rdi+0x18],eax
    0x2c8a7c9: ret
    */
    throw "TODO: reconstruct 0x2c8a7c0";
}
// XP2 pending 0x2c8a7d0
unsigned int GameCore::Exports::Map::DecrementReference() {
    /* XP2 assembly
    0x2c8a7d0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8a7d3: cmp    eax,0x1
    0x2c8a7d6: jne    2c8a7e5
    0x2c8a7d8: push   rax
    0x2c8a7d9: call   1fb7f20 <GameCore::Exports::Map::operator delete(void*)@plt>
    0x2c8a7de: xor    eax,eax
    0x2c8a7e0: add    rsp,0x8
    0x2c8a7e4: ret
    0x2c8a7e5: add    eax,0xffffffff
    0x2c8a7e8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8a7eb: ret
    */
    throw "TODO: reconstruct 0x2c8a7d0";
}
// XP2 pending 0x2c89900
void GameCore::Exports::Map::operator delete(void * p) {
    /* XP2 assembly
    0x2c89900: push   rax
    0x2c89901: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c89906: pop    rax
    0x2c89907: ret
    0x2c89908: mov    rdi,rax
    0x2c8990b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c89900";
}
// XP2 pending 0x2c89910
void * GameCore::Exports::Map::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c89910: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c89910";
}
#endif // XP2 scaffold
