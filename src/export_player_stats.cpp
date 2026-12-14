
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerStats
// XP2 pending 0x2c90380
GameCore::Exports::PlayerStats::PlayerStats(const GameCore::Player::Stats & stats) {
    /* XP2 assembly
    0x2c90380: push   r14
    0x2c90382: push   rbx
    0x2c90383: push   rax
    0x2c90384: mov    r14,rsi
    0x2c90387: mov    rbx,rdi
    0x2c9038a: call   1ea1950 <GameCore::Interfaces::IPlayerStats1::IPlayerStats1()@plt>
    0x2c9038f: mov    rax,QWORD PTR [rip+0xe869d2]        # 3b16d68 <vtable for GameCore::Exports::PlayerStats+0x275a8>
    0x2c90396: add    rax,0x10
    0x2c9039a: mov    QWORD PTR [rbx],rax
    0x2c9039d: mov    DWORD PTR [rbx+0x8],0x1
    0x2c903a4: mov    QWORD PTR [rbx+0x10],r14
    0x2c903a8: add    rsp,0x8
    0x2c903ac: pop    rbx
    0x2c903ad: pop    r14
    0x2c903af: ret
    */
    throw "TODO: reconstruct 0x2c90380";
}
// XP2 pending 0x2c903b0
void * GameCore::Exports::PlayerStats::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c903b0: push   r15
    0x2c903b2: push   r14
    0x2c903b4: push   rbx
    0x2c903b5: mov    r15,rdx
    0x2c903b8: mov    rbx,rsi
    0x2c903bb: mov    r14,rdi
    0x2c903be: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c903c3: mov    rcx,rdx
    0x2c903c6: mov    rdi,rbx
    0x2c903c9: mov    rsi,r15
    0x2c903cc: mov    rdx,rax
    0x2c903cf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c903d4: test   al,al
    0x2c903d6: jne    2c903f2
    0x2c903d8: call   1fb21e0 <GameCore::Interfaces::IPlayerStats1::GetInterfaceId()@plt>
    0x2c903dd: mov    rcx,rdx
    0x2c903e0: mov    rdi,rbx
    0x2c903e3: mov    rsi,r15
    0x2c903e6: mov    rdx,rax
    0x2c903e9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c903ee: test   al,al
    0x2c903f0: je     2c903fc
    0x2c903f2: mov    rdi,r14
    0x2c903f5: call   1f1bd40 <GameCore::Exports::PlayerStats::IncrementReference()@plt>
    0x2c903fa: jmp    2c903ff
    0x2c903fc: xor    r14d,r14d
    0x2c903ff: mov    rax,r14
    0x2c90402: pop    rbx
    0x2c90403: pop    r14
    0x2c90405: pop    r15
    0x2c90407: ret
    */
    throw "TODO: reconstruct 0x2c903b0";
}
// XP2 pending 0x2c90420
int GameCore::Exports::PlayerStats::GetTotalCitiesLostToDisloyalty() const {
    /* XP2 assembly
    0x2c90420: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90424: jmp    1e41ad0 <GameCore::Player::Stats::GetTotalCitiesLostToDisloyalty() const@plt>
    */
    throw "TODO: reconstruct 0x2c90420";
}
// XP2 pending 0x2c90430
int GameCore::Exports::PlayerStats::GetTotalCitiesGainedFromDisloyalty() const {
    /* XP2 assembly
    0x2c90430: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90434: jmp    1ec9b30 <GameCore::Player::Stats::GetTotalCitiesGainedFromDisloyalty() const@plt>
    */
    throw "TODO: reconstruct 0x2c90430";
}
// XP2 pending 0x2c90440
int GameCore::Exports::PlayerStats::GetTotalNumberOfAlliancesFormed() const {
    /* XP2 assembly
    0x2c90440: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90444: jmp    1f687f0 <GameCore::Player::Stats::GetTotalNumberOfAlliancesFormed() const@plt>
    */
    throw "TODO: reconstruct 0x2c90440";
}
// XP2 pending 0x2c90450
int GameCore::Exports::PlayerStats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    /* XP2 assembly
    0x2c90450: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90454: jmp    1f4bc50 <GameCore::Player::Stats::GetTotalNumberOfEmergencyAlliancesFormed() const@plt>
    */
    throw "TODO: reconstruct 0x2c90450";
}
// XP2 pending 0x2c90460
int GameCore::Exports::PlayerStats::GetTotalGovernorsAppointed() const {
    /* XP2 assembly
    0x2c90460: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90464: jmp    1f8e3d0 <GameCore::Player::Stats::GetTotalGovernorsAppointed() const@plt>
    */
    throw "TODO: reconstruct 0x2c90460";
}
// XP2 pending 0x2c90470
int GameCore::Exports::PlayerStats::GetTotalGovernorAssignments() const {
    /* XP2 assembly
    0x2c90470: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90474: jmp    1ed4130 <GameCore::Player::Stats::GetTotalGovernorAssignments() const@plt>
    */
    throw "TODO: reconstruct 0x2c90470";
}
// XP2 pending 0x2c90480
int GameCore::Exports::PlayerStats::GetFertilityAddedByDroughts() const {
    /* XP2 assembly
    0x2c90480: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90484: jmp    1fb8260 <GameCore::Player::Stats::GetFertilityAddedByDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c90480";
}
// XP2 pending 0x2c90490
int GameCore::Exports::PlayerStats::GetTilesDamagedByDroughts() const {
    /* XP2 assembly
    0x2c90490: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90494: jmp    1f86ac0 <GameCore::Player::Stats::GetTilesDamagedByDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c90490";
}
// XP2 pending 0x2c904a0
int GameCore::Exports::PlayerStats::GetPopulationLostByDroughts() const {
    /* XP2 assembly
    0x2c904a0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904a4: jmp    1ea9b60 <GameCore::Player::Stats::GetPopulationLostByDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c904a0";
}
// XP2 pending 0x2c904b0
int GameCore::Exports::PlayerStats::GetUnitsKilledByDroughts() const {
    /* XP2 assembly
    0x2c904b0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904b4: jmp    1e41110 <GameCore::Player::Stats::GetUnitsKilledByDroughts() const@plt>
    */
    throw "TODO: reconstruct 0x2c904b0";
}
// XP2 pending 0x2c904c0
int GameCore::Exports::PlayerStats::GetFertilityAddedByFloods() const {
    /* XP2 assembly
    0x2c904c0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904c4: jmp    1f37920 <GameCore::Player::Stats::GetFertilityAddedByFloods() const@plt>
    */
    throw "TODO: reconstruct 0x2c904c0";
}
// XP2 pending 0x2c904d0
int GameCore::Exports::PlayerStats::GetTilesDamagedByFloods() const {
    /* XP2 assembly
    0x2c904d0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904d4: jmp    1ebcfa0 <GameCore::Player::Stats::GetTilesDamagedByFloods() const@plt>
    */
    throw "TODO: reconstruct 0x2c904d0";
}
// XP2 pending 0x2c904e0
int GameCore::Exports::PlayerStats::GetPopulationLostByFloods() const {
    /* XP2 assembly
    0x2c904e0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904e4: jmp    1fb04e0 <GameCore::Player::Stats::GetPopulationLostByFloods() const@plt>
    */
    throw "TODO: reconstruct 0x2c904e0";
}
// XP2 pending 0x2c904f0
int GameCore::Exports::PlayerStats::GetUnitsKilledByFloods() const {
    /* XP2 assembly
    0x2c904f0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c904f4: jmp    1f02590 <GameCore::Player::Stats::GetUnitsKilledByFloods() const@plt>
    */
    throw "TODO: reconstruct 0x2c904f0";
}
// XP2 pending 0x2c90500
int GameCore::Exports::PlayerStats::GetFertilityAddedByStorms() const {
    /* XP2 assembly
    0x2c90500: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90504: jmp    1f02d10 <GameCore::Player::Stats::GetFertilityAddedByStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c90500";
}
// XP2 pending 0x2c90510
int GameCore::Exports::PlayerStats::GetTilesDamagedByStorms() const {
    /* XP2 assembly
    0x2c90510: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90514: jmp    1e42ee0 <GameCore::Player::Stats::GetTilesDamagedByStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c90510";
}
// XP2 pending 0x2c90520
int GameCore::Exports::PlayerStats::GetPopulationLostByStorms() const {
    /* XP2 assembly
    0x2c90520: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90524: jmp    1e78600 <GameCore::Player::Stats::GetPopulationLostByStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c90520";
}
// XP2 pending 0x2c90530
int GameCore::Exports::PlayerStats::GetUnitsKilledByStorms() const {
    /* XP2 assembly
    0x2c90530: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90534: jmp    1ef3d60 <GameCore::Player::Stats::GetUnitsKilledByStorms() const@plt>
    */
    throw "TODO: reconstruct 0x2c90530";
}
// XP2 pending 0x2c90540
int GameCore::Exports::PlayerStats::GetFertilityAddedByVolcanos() const {
    /* XP2 assembly
    0x2c90540: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90544: jmp    1ee4130 <GameCore::Player::Stats::GetFertilityAddedByVolcanos() const@plt>
    */
    throw "TODO: reconstruct 0x2c90540";
}
// XP2 pending 0x2c90550
int GameCore::Exports::PlayerStats::GetTilesDamagedByVolcanos() const {
    /* XP2 assembly
    0x2c90550: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90554: jmp    1eeec30 <GameCore::Player::Stats::GetTilesDamagedByVolcanos() const@plt>
    */
    throw "TODO: reconstruct 0x2c90550";
}
// XP2 pending 0x2c90560
int GameCore::Exports::PlayerStats::GetPopulationLostByVolcanos() const {
    /* XP2 assembly
    0x2c90560: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90564: jmp    1e00560 <GameCore::Player::Stats::GetPopulationLostByVolcanos() const@plt>
    */
    throw "TODO: reconstruct 0x2c90560";
}
// XP2 pending 0x2c90570
int GameCore::Exports::PlayerStats::GetUnitsKilledByVolcanos() const {
    /* XP2 assembly
    0x2c90570: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90574: jmp    1f28c70 <GameCore::Player::Stats::GetUnitsKilledByVolcanos() const@plt>
    */
    throw "TODO: reconstruct 0x2c90570";
}
// XP2 pending 0x2c90410
void GameCore::Exports::PlayerStats::Destroy() {
    /* XP2 assembly
    0x2c90410: jmp    1f00090 <GameCore::Exports::PlayerStats::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c90410";
}
// XP2 pending 0x2c905a0
unsigned int GameCore::Exports::PlayerStats::IncrementReference() {
    /* XP2 assembly
    0x2c905a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c905a3: add    eax,0x1
    0x2c905a6: mov    DWORD PTR [rdi+0x8],eax
    0x2c905a9: ret
    */
    throw "TODO: reconstruct 0x2c905a0";
}
// XP2 pending 0x2c905b0
unsigned int GameCore::Exports::PlayerStats::DecrementReference() {
    /* XP2 assembly
    0x2c905b0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c905b3: cmp    eax,0x1
    0x2c905b6: jne    2c905c5
    0x2c905b8: push   rax
    0x2c905b9: call   1e9b920 <GameCore::Exports::PlayerStats::operator delete(void*)@plt>
    0x2c905be: xor    eax,eax
    0x2c905c0: add    rsp,0x8
    0x2c905c4: ret
    0x2c905c5: add    eax,0xffffffff
    0x2c905c8: mov    DWORD PTR [rdi+0x8],eax
    0x2c905cb: ret
    */
    throw "TODO: reconstruct 0x2c905b0";
}
// XP2 pending 0x2c90360
void GameCore::Exports::PlayerStats::operator delete(void * p) {
    /* XP2 assembly
    0x2c90360: push   rax
    0x2c90361: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c90366: pop    rax
    0x2c90367: ret
    0x2c90368: mov    rdi,rax
    0x2c9036b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c90360";
}
// XP2 pending 0x2c90370
void * GameCore::Exports::PlayerStats::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c90370: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c90370";
}
#endif // XP2 scaffold
