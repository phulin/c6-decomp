
#if 0 // XP2 scaffold
// GameCore::Exports::GameSummary
// XP2 pending 0x2c88e60
GameCore::Exports::GameSummary::GameSummary(GameCore::GameSummary::Instance * pkGameSummary) {
    /* XP2 assembly
    0x2c88e60: push   r14
    0x2c88e62: push   rbx
    0x2c88e63: push   rax
    0x2c88e64: mov    r14,rsi
    0x2c88e67: mov    rbx,rdi
    0x2c88e6a: call   1ecc840 <GameCore::Interfaces::IGameSummary1::IGameSummary1()@plt>
    0x2c88e6f: mov    rax,QWORD PTR [rip+0xe82c72]        # 3b0bae8 <vtable for GameCore::Exports::GameSummary+0x1de58>
    0x2c88e76: add    rax,0x10
    0x2c88e7a: mov    QWORD PTR [rbx],rax
    0x2c88e7d: mov    QWORD PTR [rbx+0x8],r14
    0x2c88e81: mov    DWORD PTR [rbx+0x10],0x1
    0x2c88e88: add    rsp,0x8
    0x2c88e8c: pop    rbx
    0x2c88e8d: pop    r14
    0x2c88e8f: ret
    */
    throw "TODO: reconstruct 0x2c88e60";
}
// XP2 pending 0x2c88e90
GameCore::Exports::GameSummary::~GameSummary() {
    /* XP2 assembly
    0x2c88e90: ret
    */
    throw "TODO: reconstruct 0x2c88e90";
}
// XP2 pending 0x2c88ea0
void * GameCore::Exports::GameSummary::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c88ea0: push   r15
    0x2c88ea2: push   r14
    0x2c88ea4: push   rbx
    0x2c88ea5: mov    r15,rdx
    0x2c88ea8: mov    rbx,rsi
    0x2c88eab: mov    r14,rdi
    0x2c88eae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c88eb3: mov    rcx,rdx
    0x2c88eb6: mov    rdi,rbx
    0x2c88eb9: mov    rsi,r15
    0x2c88ebc: mov    rdx,rax
    0x2c88ebf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88ec4: test   al,al
    0x2c88ec6: jne    2c88ee2
    0x2c88ec8: call   1e89af0 <GameCore::Interfaces::IGameSummary1::GetInterfaceId()@plt>
    0x2c88ecd: mov    rcx,rdx
    0x2c88ed0: mov    rdi,rbx
    0x2c88ed3: mov    rsi,r15
    0x2c88ed6: mov    rdx,rax
    0x2c88ed9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c88ede: test   al,al
    0x2c88ee0: je     2c88eec
    0x2c88ee2: mov    rdi,r14
    0x2c88ee5: call   1e59760 <GameCore::Exports::GameSummary::IncrementReference()@plt>
    0x2c88eea: jmp    2c88eef
    0x2c88eec: xor    r14d,r14d
    0x2c88eef: mov    rax,r14
    0x2c88ef2: pop    rbx
    0x2c88ef3: pop    r14
    0x2c88ef5: pop    r15
    0x2c88ef7: ret
    */
    throw "TODO: reconstruct 0x2c88ea0";
}
// XP2 pending 0x2c88f10
GameCore::FixedPoint GameCore::Exports::GameSummary::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    /* XP2 assembly
    0x2c88f10: push   rbx
    0x2c88f11: mov    rbx,rdi
    0x2c88f14: mov    rsi,QWORD PTR [rsi+0x8]
    0x2c88f18: test   rsi,rsi
    0x2c88f1b: je     2c88f27
    0x2c88f1d: mov    rdi,rbx
    0x2c88f20: call   1e72fd0 <GameCore::GameSummary::Instance::SumTurnDataForPlayer(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x2c88f25: jmp    2c88f31
    0x2c88f27: xor    esi,esi
    0x2c88f29: mov    rdi,rbx
    0x2c88f2c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c88f31: mov    rax,rbx
    0x2c88f34: pop    rbx
    0x2c88f35: ret
    */
    throw "TODO: reconstruct 0x2c88f10";
}
// XP2 pending 0x2c88f40
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetCulture() const {
    /* XP2 assembly
    0x2c88f40: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88f44: test   rdi,rdi
    0x2c88f47: je     2c88f4e
    0x2c88f49: jmp    1e0c150 <GameCore::GameSummary::Instance::GetDataSetCulture() const@plt>
    0x2c88f4e: mov    eax,0xffffffff
    0x2c88f53: ret
    */
    throw "TODO: reconstruct 0x2c88f40";
}
// XP2 pending 0x2c88f60
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalGold() const {
    /* XP2 assembly
    0x2c88f60: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88f64: test   rdi,rdi
    0x2c88f67: je     2c88f6e
    0x2c88f69: jmp    1f9c1a0 <GameCore::GameSummary::Instance::GetDataSetTotalGold() const@plt>
    0x2c88f6e: mov    eax,0xffffffff
    0x2c88f73: ret
    */
    throw "TODO: reconstruct 0x2c88f60";
}
// XP2 pending 0x2c88f80
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalCitiesBuilt() const {
    /* XP2 assembly
    0x2c88f80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88f84: test   rdi,rdi
    0x2c88f87: je     2c88f8e
    0x2c88f89: jmp    1f0b530 <GameCore::GameSummary::Instance::GetDataSetTotalCitiesBuilt() const@plt>
    0x2c88f8e: mov    eax,0xffffffff
    0x2c88f93: ret
    */
    throw "TODO: reconstruct 0x2c88f80";
}
// XP2 pending 0x2c88fa0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalDistrictsBuilt() const {
    /* XP2 assembly
    0x2c88fa0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88fa4: test   rdi,rdi
    0x2c88fa7: je     2c88fae
    0x2c88fa9: jmp    1f485e0 <GameCore::GameSummary::Instance::GetDataSetTotalDistrictsBuilt() const@plt>
    0x2c88fae: mov    eax,0xffffffff
    0x2c88fb3: ret
    */
    throw "TODO: reconstruct 0x2c88fa0";
}
// XP2 pending 0x2c88fc0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalWondersBuilt() const {
    /* XP2 assembly
    0x2c88fc0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88fc4: test   rdi,rdi
    0x2c88fc7: je     2c88fce
    0x2c88fc9: jmp    1f2b410 <GameCore::GameSummary::Instance::GetDataSetTotalWondersBuilt() const@plt>
    0x2c88fce: mov    eax,0xffffffff
    0x2c88fd3: ret
    */
    throw "TODO: reconstruct 0x2c88fc0";
}
// XP2 pending 0x2c88fe0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalBuildingsBuilt() const {
    /* XP2 assembly
    0x2c88fe0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c88fe4: test   rdi,rdi
    0x2c88fe7: je     2c88fee
    0x2c88fe9: jmp    1e04ee0 <GameCore::GameSummary::Instance::GetDataSetTotalBuildingsBuilt() const@plt>
    0x2c88fee: mov    eax,0xffffffff
    0x2c88ff3: ret
    */
    throw "TODO: reconstruct 0x2c88fe0";
}
// XP2 pending 0x2c89000
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalCitiesCaptured() const {
    /* XP2 assembly
    0x2c89000: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89004: test   rdi,rdi
    0x2c89007: je     2c8900e
    0x2c89009: jmp    1e7b870 <GameCore::GameSummary::Instance::GetDataSetTotalCitiesCaptured() const@plt>
    0x2c8900e: mov    eax,0xffffffff
    0x2c89013: ret
    */
    throw "TODO: reconstruct 0x2c89000";
}
// XP2 pending 0x2c89020
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalCitiesLost() const {
    /* XP2 assembly
    0x2c89020: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89024: test   rdi,rdi
    0x2c89027: je     2c8902e
    0x2c89029: jmp    1eb73b0 <GameCore::GameSummary::Instance::GetDataSetTotalCitiesLost() const@plt>
    0x2c8902e: mov    eax,0xffffffff
    0x2c89033: ret
    */
    throw "TODO: reconstruct 0x2c89020";
}
// XP2 pending 0x2c89040
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalCitiesDestroyed() const {
    /* XP2 assembly
    0x2c89040: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89044: test   rdi,rdi
    0x2c89047: je     2c8904e
    0x2c89049: jmp    1e38710 <GameCore::GameSummary::Instance::GetDataSetTotalCitiesDestroyed() const@plt>
    0x2c8904e: mov    eax,0xffffffff
    0x2c89053: ret
    */
    throw "TODO: reconstruct 0x2c89040";
}
// XP2 pending 0x2c89060
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalWarsDeclared() const {
    /* XP2 assembly
    0x2c89060: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89064: test   rdi,rdi
    0x2c89067: je     2c8906e
    0x2c89069: jmp    1e67f10 <GameCore::GameSummary::Instance::GetDataSetTotalWarsDeclared() const@plt>
    0x2c8906e: mov    eax,0xffffffff
    0x2c89073: ret
    */
    throw "TODO: reconstruct 0x2c89060";
}
// XP2 pending 0x2c89080
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalWarsAgainstPlayer() const {
    /* XP2 assembly
    0x2c89080: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89084: test   rdi,rdi
    0x2c89087: je     2c8908e
    0x2c89089: jmp    1e682e0 <GameCore::GameSummary::Instance::GetDataSetTotalWarsAgainstPlayer() const@plt>
    0x2c8908e: mov    eax,0xffffffff
    0x2c89093: ret
    */
    throw "TODO: reconstruct 0x2c89080";
}
// XP2 pending 0x2c890a0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalWarsWon() const {
    /* XP2 assembly
    0x2c890a0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c890a4: test   rdi,rdi
    0x2c890a7: je     2c890ae
    0x2c890a9: jmp    1e42f20 <GameCore::GameSummary::Instance::GetDataSetTotalWarsWon() const@plt>
    0x2c890ae: mov    eax,0xffffffff
    0x2c890b3: ret
    */
    throw "TODO: reconstruct 0x2c890a0";
}
// XP2 pending 0x2c890c0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalCombats() const {
    /* XP2 assembly
    0x2c890c0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c890c4: test   rdi,rdi
    0x2c890c7: je     2c890ce
    0x2c890c9: jmp    1e6b9a0 <GameCore::GameSummary::Instance::GetDataSetTotalCombats() const@plt>
    0x2c890ce: mov    eax,0xffffffff
    0x2c890d3: ret
    */
    throw "TODO: reconstruct 0x2c890c0";
}
// XP2 pending 0x2c890e0
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalUnitsDestroyed() const {
    /* XP2 assembly
    0x2c890e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c890e4: test   rdi,rdi
    0x2c890e7: je     2c890ee
    0x2c890e9: jmp    1f415e0 <GameCore::GameSummary::Instance::GetDataSetTotalUnitsDestroyed() const@plt>
    0x2c890ee: mov    eax,0xffffffff
    0x2c890f3: ret
    */
    throw "TODO: reconstruct 0x2c890e0";
}
// XP2 pending 0x2c89100
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalPlayerUnitsDestroyed() const {
    /* XP2 assembly
    0x2c89100: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89104: test   rdi,rdi
    0x2c89107: je     2c8910e
    0x2c89109: jmp    1e453d0 <GameCore::GameSummary::Instance::GetDataSetTotalPlayerUnitsDestroyed() const@plt>
    0x2c8910e: mov    eax,0xffffffff
    0x2c89113: ret
    */
    throw "TODO: reconstruct 0x2c89100";
}
// XP2 pending 0x2c89120
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalReligionsFounded() const {
    /* XP2 assembly
    0x2c89120: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89124: test   rdi,rdi
    0x2c89127: je     2c8912e
    0x2c89129: jmp    1e9dd20 <GameCore::GameSummary::Instance::GetDataSetTotalReligionsFounded() const@plt>
    0x2c8912e: mov    eax,0xffffffff
    0x2c89133: ret
    */
    throw "TODO: reconstruct 0x2c89120";
}
// XP2 pending 0x2c89140
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetTotalPantheonsFounded() const {
    /* XP2 assembly
    0x2c89140: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89144: test   rdi,rdi
    0x2c89147: je     2c8914e
    0x2c89149: jmp    1e68680 <GameCore::GameSummary::Instance::GetDataSetTotalPantheonsFounded() const@plt>
    0x2c8914e: mov    eax,0xffffffff
    0x2c89153: ret
    */
    throw "TODO: reconstruct 0x2c89140";
}
// XP2 pending 0x2c89160
GameCore::GameSummary::DataSetType GameCore::Exports::GameSummary::GetDataSetGreatPeopleEarned() const {
    /* XP2 assembly
    0x2c89160: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c89164: test   rdi,rdi
    0x2c89167: je     2c8916e
    0x2c89169: jmp    1f00760 <GameCore::GameSummary::Instance::GetDataSetGreatPeopleEarned() const@plt>
    0x2c8916e: mov    eax,0xffffffff
    0x2c89173: ret
    */
    throw "TODO: reconstruct 0x2c89160";
}
// XP2 pending 0x2c88f00
void GameCore::Exports::GameSummary::Destroy() {
    /* XP2 assembly
    0x2c88f00: jmp    1e40ff0 <GameCore::Exports::GameSummary::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c88f00";
}
// XP2 pending 0x2c891c0
unsigned int GameCore::Exports::GameSummary::IncrementReference() {
    /* XP2 assembly
    0x2c891c0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c891c3: add    eax,0x1
    0x2c891c6: mov    DWORD PTR [rdi+0x10],eax
    0x2c891c9: ret
    */
    throw "TODO: reconstruct 0x2c891c0";
}
// XP2 pending 0x2c891d0
unsigned int GameCore::Exports::GameSummary::DecrementReference() {
    /* XP2 assembly
    0x2c891d0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c891d3: cmp    eax,0x1
    0x2c891d6: jne    2c891e5
    0x2c891d8: push   rax
    0x2c891d9: call   1e4bd90 <GameCore::Exports::GameSummary::operator delete(void*)@plt>
    0x2c891de: xor    eax,eax
    0x2c891e0: add    rsp,0x8
    0x2c891e4: ret
    0x2c891e5: add    eax,0xffffffff
    0x2c891e8: mov    DWORD PTR [rdi+0x10],eax
    0x2c891eb: ret
    */
    throw "TODO: reconstruct 0x2c891d0";
}
// XP2 pending 0x2c88e40
void GameCore::Exports::GameSummary::operator delete(void * p) {
    /* XP2 assembly
    0x2c88e40: push   rax
    0x2c88e41: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c88e46: pop    rax
    0x2c88e47: ret
    0x2c88e48: mov    rdi,rax
    0x2c88e4b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c88e40";
}
// XP2 pending 0x2c88e50
void * GameCore::Exports::GameSummary::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c88e50: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c88e50";
}
#endif // XP2 scaffold
