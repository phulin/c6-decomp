
#if 0 // XP2 scaffold
// GameCore::Cache::City::Growth
// XP2 pending 0x2719ae0
GameCore::Cache::City::Growth::Growth(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2719ae0: mov    QWORD PTR [rdi],rsi
    0x2719ae3: add    rdi,0x8
    0x2719ae7: jmp    1e99350 <GameCore::Cache::City::Growth::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2719ae0";
}
// XP2 pending 0x2719af0
void GameCore::Cache::City::Growth::Initialize(const GameCore::City::Growth * pkCityGrowth, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2719af0: lea    rax,[rdi+0x8]
    0x2719af4: mov    rdi,rsi
    0x2719af7: mov    rsi,rax
    0x2719afa: jmp    1ef4020 <GameCore::Cache::City::Growth::Fill(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2719af0";
}
// XP2 pending 0x2719e70
void GameCore::Cache::City::Growth::Update(const GameCore::City::Growth * pkCityGrowth, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2719e70: push   r14
    0x2719e72: push   rbx
    0x2719e73: push   rax
    0x2719e74: mov    r14,rsi
    0x2719e77: mov    rbx,rdi
    0x2719e7a: test   ecx,ecx
    0x2719e7c: je     2719e86
    0x2719e7e: mov    rdi,r14
    0x2719e81: call   1eb2b80 <GameCore::Cache::City::Growth::Check(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values const&)@plt>
    0x2719e86: add    rbx,0x8
    0x2719e8a: mov    rdi,r14
    0x2719e8d: mov    rsi,rbx
    0x2719e90: add    rsp,0x8
    0x2719e94: pop    rbx
    0x2719e95: pop    r14
    0x2719e97: jmp    1ef4020 <GameCore::Cache::City::Growth::Fill(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2719e70";
}
// XP2 pending 0x2719ed0
void GameCore::Cache::City::Growth::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x2719ed0: push   rax
    0x2719ed1: cmp    DWORD PTR [rsi+0xa0],0x3
    0x2719ed8: jne    2719eea
    0x2719eda: add    rsi,0xa4
    0x2719ee1: add    rdi,0x8
    0x2719ee5: call   1e5b760 <GameCore::Cache::City::Growth::Values::operator=(GameCore::Cache::City::Growth::Values const&)@plt>
    0x2719eea: pop    rax
    0x2719eeb: ret
    */
    throw "TODO: reconstruct 0x2719ed0";
}
// XP2 pending 0x2719ef0
GameCore::Cache::City::Instance * GameCore::Cache::City::Growth::GetCity() const {
    /* XP2 assembly
    0x2719ef0: mov    rax,QWORD PTR [rdi]
    0x2719ef3: ret
    */
    throw "TODO: reconstruct 0x2719ef0";
}
// XP2 pending 0x2719f00
int GameCore::Cache::City::Growth::GetTurnsUntilGrowth() const {
    /* XP2 assembly
    0x2719f00: mov    eax,DWORD PTR [rdi+0x8]
    0x2719f03: ret
    */
    throw "TODO: reconstruct 0x2719f00";
}
// XP2 pending 0x2719f10
int GameCore::Cache::City::Growth::GetTurnsUntilStarvation() const {
    /* XP2 assembly
    0x2719f10: mov    eax,DWORD PTR [rdi+0xc]
    0x2719f13: ret
    */
    throw "TODO: reconstruct 0x2719f10";
}
// XP2 pending 0x2719f20
GameCore::FixedPoint GameCore::Cache::City::Growth::GetFoodSurplus() const {
    /* XP2 assembly
    0x2719f20: push   rbx
    0x2719f21: mov    rbx,rdi
    0x2719f24: add    rsi,0x10
    0x2719f28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719f2d: mov    rax,rbx
    0x2719f30: pop    rbx
    0x2719f31: ret
    */
    throw "TODO: reconstruct 0x2719f20";
}
// XP2 pending 0x2719f40
GameCore::FixedPoint GameCore::Cache::City::Growth::GetHousingGrowthModifier() const {
    /* XP2 assembly
    0x2719f40: push   rbx
    0x2719f41: mov    rbx,rdi
    0x2719f44: add    rsi,0x14
    0x2719f48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719f4d: mov    rax,rbx
    0x2719f50: pop    rbx
    0x2719f51: ret
    */
    throw "TODO: reconstruct 0x2719f40";
}
// XP2 pending 0x2719f60
GameCore::FixedPoint GameCore::Cache::City::Growth::GetHappinessGrowthModifier() const {
    /* XP2 assembly
    0x2719f60: push   rbx
    0x2719f61: mov    rbx,rdi
    0x2719f64: add    rsi,0x18
    0x2719f68: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719f6d: mov    rax,rbx
    0x2719f70: pop    rbx
    0x2719f71: ret
    */
    throw "TODO: reconstruct 0x2719f60";
}
// XP2 pending 0x2719f80
GameCore::FixedPoint GameCore::Cache::City::Growth::GetOtherGrowthModifier() const {
    /* XP2 assembly
    0x2719f80: push   rbx
    0x2719f81: mov    rbx,rdi
    0x2719f84: add    rsi,0x1c
    0x2719f88: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719f8d: mov    rax,rbx
    0x2719f90: pop    rbx
    0x2719f91: ret
    */
    throw "TODO: reconstruct 0x2719f80";
}
// XP2 pending 0x2719fa0
GameCore::FixedPoint GameCore::Cache::City::Growth::GetOccupationGrowthModifier() const {
    /* XP2 assembly
    0x2719fa0: push   rbx
    0x2719fa1: mov    rbx,rdi
    0x2719fa4: add    rsi,0x20
    0x2719fa8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719fad: mov    rax,rbx
    0x2719fb0: pop    rbx
    0x2719fb1: ret
    */
    throw "TODO: reconstruct 0x2719fa0";
}
// XP2 pending 0x2719fc0
GameCore::FixedPoint GameCore::Cache::City::Growth::GetLoyaltyGrowthModifier() const {
    /* XP2 assembly
    0x2719fc0: push   rbx
    0x2719fc1: mov    rbx,rdi
    0x2719fc4: add    rsi,0x24
    0x2719fc8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719fcd: mov    rax,rbx
    0x2719fd0: pop    rbx
    0x2719fd1: ret
    */
    throw "TODO: reconstruct 0x2719fc0";
}
// XP2 pending 0x2719fe0
GameCore::FixedPoint GameCore::Cache::City::Growth::GetOverallGrowthModifier() const {
    /* XP2 assembly
    0x2719fe0: push   rbx
    0x2719fe1: mov    rbx,rdi
    0x2719fe4: add    rsi,0x28
    0x2719fe8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2719fed: mov    rax,rbx
    0x2719ff0: pop    rbx
    0x2719ff1: ret
    */
    throw "TODO: reconstruct 0x2719fe0";
}
// XP2 pending 0x271a000
int GameCore::Cache::City::Growth::GetHousing() const {
    /* XP2 assembly
    0x271a000: mov    eax,DWORD PTR [rdi+0x2c]
    0x271a003: ret
    */
    throw "TODO: reconstruct 0x271a000";
}
// XP2 pending 0x271a010
int GameCore::Cache::City::Growth::GetHousingFromWater() const {
    /* XP2 assembly
    0x271a010: mov    eax,DWORD PTR [rdi+0x30]
    0x271a013: ret
    */
    throw "TODO: reconstruct 0x271a010";
}
// XP2 pending 0x271a020
int GameCore::Cache::City::Growth::GetHousingFromBuildings() const {
    /* XP2 assembly
    0x271a020: mov    eax,DWORD PTR [rdi+0x34]
    0x271a023: ret
    */
    throw "TODO: reconstruct 0x271a020";
}
// XP2 pending 0x271a030
int GameCore::Cache::City::Growth::GetHousingFromImprovements() const {
    /* XP2 assembly
    0x271a030: mov    eax,DWORD PTR [rdi+0x38]
    0x271a033: ret
    */
    throw "TODO: reconstruct 0x271a030";
}
// XP2 pending 0x271a040
int GameCore::Cache::City::Growth::GetHousingFromDistricts() const {
    /* XP2 assembly
    0x271a040: mov    eax,DWORD PTR [rdi+0x3c]
    0x271a043: ret
    */
    throw "TODO: reconstruct 0x271a040";
}
// XP2 pending 0x271a050
int GameCore::Cache::City::Growth::GetHousingFromCivics() const {
    /* XP2 assembly
    0x271a050: mov    eax,DWORD PTR [rdi+0x40]
    0x271a053: ret
    */
    throw "TODO: reconstruct 0x271a050";
}
// XP2 pending 0x271a060
int GameCore::Cache::City::Growth::GetHousingFromGreatPeople() const {
    /* XP2 assembly
    0x271a060: mov    eax,DWORD PTR [rdi+0x44]
    0x271a063: ret
    */
    throw "TODO: reconstruct 0x271a060";
}
// XP2 pending 0x271a070
int GameCore::Cache::City::Growth::GetHousingFromStartingEra() const {
    /* XP2 assembly
    0x271a070: mov    eax,DWORD PTR [rdi+0x48]
    0x271a073: ret
    */
    throw "TODO: reconstruct 0x271a070";
}
// XP2 pending 0x271a080
int GameCore::Cache::City::Growth::GetHousingFromGreatWorks() const {
    /* XP2 assembly
    0x271a080: mov    eax,DWORD PTR [rdi+0x4c]
    0x271a083: ret
    */
    throw "TODO: reconstruct 0x271a080";
}
// XP2 pending 0x271a090
int GameCore::Cache::City::Growth::GetAmenitiesNeeded() const {
    /* XP2 assembly
    0x271a090: mov    eax,DWORD PTR [rdi+0x50]
    0x271a093: ret
    */
    throw "TODO: reconstruct 0x271a090";
}
// XP2 pending 0x271a0a0
int GameCore::Cache::City::Growth::GetAmenities() const {
    /* XP2 assembly
    0x271a0a0: mov    eax,DWORD PTR [rdi+0x54]
    0x271a0a3: ret
    */
    throw "TODO: reconstruct 0x271a0a0";
}
// XP2 pending 0x271a0b0
int GameCore::Cache::City::Growth::GetAmenitiesFromLuxuries() const {
    /* XP2 assembly
    0x271a0b0: mov    eax,DWORD PTR [rdi+0x58]
    0x271a0b3: ret
    */
    throw "TODO: reconstruct 0x271a0b0";
}
// XP2 pending 0x271a0c0
int GameCore::Cache::City::Growth::GetAmenitiesFromEntertainment() const {
    /* XP2 assembly
    0x271a0c0: mov    eax,DWORD PTR [rdi+0x5c]
    0x271a0c3: ret
    */
    throw "TODO: reconstruct 0x271a0c0";
}
// XP2 pending 0x271a0d0
int GameCore::Cache::City::Growth::GetAmenitiesFromCivics() const {
    /* XP2 assembly
    0x271a0d0: mov    eax,DWORD PTR [rdi+0x60]
    0x271a0d3: ret
    */
    throw "TODO: reconstruct 0x271a0d0";
}
// XP2 pending 0x271a0e0
int GameCore::Cache::City::Growth::GetAmenitiesFromGreatPeople() const {
    /* XP2 assembly
    0x271a0e0: mov    eax,DWORD PTR [rdi+0x64]
    0x271a0e3: ret
    */
    throw "TODO: reconstruct 0x271a0e0";
}
// XP2 pending 0x271a0f0
int GameCore::Cache::City::Growth::GetAmenitiesFromCityStates() const {
    /* XP2 assembly
    0x271a0f0: mov    eax,DWORD PTR [rdi+0x68]
    0x271a0f3: ret
    */
    throw "TODO: reconstruct 0x271a0f0";
}
// XP2 pending 0x271a100
int GameCore::Cache::City::Growth::GetAmenitiesFromReligion() const {
    /* XP2 assembly
    0x271a100: mov    eax,DWORD PTR [rdi+0x6c]
    0x271a103: ret
    */
    throw "TODO: reconstruct 0x271a100";
}
// XP2 pending 0x271a110
int GameCore::Cache::City::Growth::GetAmenitiesFromNationalParks() const {
    /* XP2 assembly
    0x271a110: mov    eax,DWORD PTR [rdi+0x70]
    0x271a113: ret
    */
    throw "TODO: reconstruct 0x271a110";
}
// XP2 pending 0x271a120
int GameCore::Cache::City::Growth::GetAmenitiesFromStartingEra() const {
    /* XP2 assembly
    0x271a120: mov    eax,DWORD PTR [rdi+0x74]
    0x271a123: ret
    */
    throw "TODO: reconstruct 0x271a120";
}
// XP2 pending 0x271a130
int GameCore::Cache::City::Growth::GetAmenitiesFromImprovements() const {
    /* XP2 assembly
    0x271a130: mov    eax,DWORD PTR [rdi+0x78]
    0x271a133: ret
    */
    throw "TODO: reconstruct 0x271a130";
}
// XP2 pending 0x271a140
int GameCore::Cache::City::Growth::GetAmenitiesLostFromWarWeariness() const {
    /* XP2 assembly
    0x271a140: mov    eax,DWORD PTR [rdi+0x7c]
    0x271a143: ret
    */
    throw "TODO: reconstruct 0x271a140";
}
// XP2 pending 0x271a150
int GameCore::Cache::City::Growth::GetAmenitiesLostFromBankruptcy() const {
    /* XP2 assembly
    0x271a150: mov    eax,DWORD PTR [rdi+0x80]
    0x271a156: ret
    */
    throw "TODO: reconstruct 0x271a150";
}
// XP2 pending 0x271a160
int GameCore::Cache::City::Growth::GetAmenitiesFromGovernors() const {
    /* XP2 assembly
    0x271a160: mov    eax,DWORD PTR [rdi+0x84]
    0x271a166: ret
    */
    throw "TODO: reconstruct 0x271a160";
}
// XP2 pending 0x271a170
int GameCore::Cache::City::Growth::GetAmenitiesFromDistricts() const {
    /* XP2 assembly
    0x271a170: mov    eax,DWORD PTR [rdi+0x88]
    0x271a176: ret
    */
    throw "TODO: reconstruct 0x271a170";
}
// XP2 pending 0x271a180
int GameCore::Cache::City::Growth::GetAmenitiesFromNaturalWonders() const {
    /* XP2 assembly
    0x271a180: mov    eax,DWORD PTR [rdi+0x8c]
    0x271a186: ret
    */
    throw "TODO: reconstruct 0x271a180";
}
// XP2 pending 0x271a190
int GameCore::Cache::City::Growth::GetAmenitiesFromTraits() const {
    /* XP2 assembly
    0x271a190: mov    eax,DWORD PTR [rdi+0x90]
    0x271a196: ret
    */
    throw "TODO: reconstruct 0x271a190";
}
// XP2 pending 0x271a1a0
GameCore::HappinessTypes GameCore::Cache::City::Growth::GetHappiness() const {
    /* XP2 assembly
    0x271a1a0: mov    eax,DWORD PTR [rdi+0x94]
    0x271a1a6: ret
    */
    throw "TODO: reconstruct 0x271a1a0";
}
// XP2 pending 0x271a1b0
GameCore::FixedPoint GameCore::Cache::City::Growth::GetHappinessNonFoodYieldModifier() const {
    /* XP2 assembly
    0x271a1b0: push   rbx
    0x271a1b1: mov    rbx,rdi
    0x271a1b4: add    rsi,0x98
    0x271a1bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271a1c0: mov    rax,rbx
    0x271a1c3: pop    rbx
    0x271a1c4: ret
    */
    throw "TODO: reconstruct 0x271a1b0";
}
// XP2 pending 0x271a1d0
GameCore::FixedPoint GameCore::Cache::City::Growth::GetFood() const {
    /* XP2 assembly
    0x271a1d0: push   rbx
    0x271a1d1: mov    rbx,rdi
    0x271a1d4: add    rsi,0x9c
    0x271a1db: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271a1e0: mov    rax,rbx
    0x271a1e3: pop    rbx
    0x271a1e4: ret
    */
    throw "TODO: reconstruct 0x271a1d0";
}
// XP2 pending 0x271a1f0
int GameCore::Cache::City::Growth::GetGrowthThreshold() const {
    /* XP2 assembly
    0x271a1f0: mov    eax,DWORD PTR [rdi+0xa0]
    0x271a1f6: ret
    */
    throw "TODO: reconstruct 0x271a1f0";
}
// XP2 pending 0x2719b00
void GameCore::Cache::City::Growth::Fill(const GameCore::City::Growth * pkCityGrowth, GameCore::Cache::City::Growth::Values & kValues) {
    /* XP2 assembly
    0x2719b00: push   rbp
    0x2719b01: push   r15
    0x2719b03: push   r14
    0x2719b05: push   r13
    0x2719b07: push   r12
    0x2719b09: push   rbx
    0x2719b0a: sub    rsp,0x28
    0x2719b0e: mov    rbp,rsi
    0x2719b11: mov    rbx,rdi
    0x2719b14: call   1fb9318 <GameCore::City::Growth::GetTurnsUntilGrowth() const@plt>
    0x2719b19: mov    DWORD PTR [rbp+0x0],eax
    0x2719b1c: mov    rdi,rbx
    0x2719b1f: call   1e38d20 <GameCore::City::Growth::GetTurnsUntilStarvation() const@plt>
    0x2719b24: mov    DWORD PTR [rbp+0x4],eax
    0x2719b27: mov    r14,rsp
    0x2719b2a: mov    rdi,r14
    0x2719b2d: mov    rsi,rbx
    0x2719b30: call   1fb97c8 <GameCore::City::Growth::GetFoodSurplus() const@plt>
    0x2719b35: lea    rdi,[rbp+0x8]
    0x2719b39: mov    rsi,r14
    0x2719b3c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719b41: mov    r14,rsp
    0x2719b44: mov    rdi,r14
    0x2719b47: mov    rsi,rbx
    0x2719b4a: call   1ee3b90 <GameCore::City::Growth::GetHousingGrowthModifier() const@plt>
    0x2719b4f: lea    rdi,[rbp+0xc]
    0x2719b53: mov    rsi,r14
    0x2719b56: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719b5b: mov    r14,rsp
    0x2719b5e: mov    rdi,r14
    0x2719b61: mov    rsi,rbx
    0x2719b64: call   1f65d00 <GameCore::City::Growth::GetHappinessGrowthModifier() const@plt>
    0x2719b69: lea    rdi,[rbp+0x10]
    0x2719b6d: mov    rsi,r14
    0x2719b70: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719b75: mov    r14,rsp
    0x2719b78: mov    rdi,r14
    0x2719b7b: mov    rsi,rbx
    0x2719b7e: call   1e40650 <GameCore::City::Growth::GetOtherGrowthModifier() const@plt>
    0x2719b83: lea    rdi,[rbp+0x14]
    0x2719b87: mov    rsi,r14
    0x2719b8a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719b8f: mov    r14,rsp
    0x2719b92: mov    rdi,r14
    0x2719b95: mov    rsi,rbx
    0x2719b98: call   1eb16b0 <GameCore::City::Growth::GetOccupationGrowthModifier() const@plt>
    0x2719b9d: lea    rdi,[rbp+0x18]
    0x2719ba1: mov    rsi,r14
    0x2719ba4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719ba9: mov    r14,rsp
    0x2719bac: mov    rdi,r14
    0x2719baf: mov    rsi,rbx
    0x2719bb2: call   1e768d0 <GameCore::City::Growth::GetLoyaltyGrowthModifier() const@plt>
    0x2719bb7: lea    rdi,[rbp+0x1c]
    0x2719bbb: mov    rsi,r14
    0x2719bbe: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719bc3: mov    r14,rsp
    0x2719bc6: mov    rdi,r14
    0x2719bc9: mov    rsi,rbx
    0x2719bcc: call   1e4e200 <GameCore::City::Growth::GetOverallGrowthModifier() const@plt>
    0x2719bd1: lea    rdi,[rbp+0x20]
    0x2719bd5: mov    rsi,r14
    0x2719bd8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719bdd: mov    rdi,rbx
    0x2719be0: call   1fb9310 <GameCore::City::Growth::GetHousing() const@plt>
    0x2719be5: mov    DWORD PTR [rbp+0x24],eax
    0x2719be8: mov    rdi,rbx
    0x2719beb: call   1fb8f90 <GameCore::City::Growth::GetHousingFromWater() const@plt>
    0x2719bf0: mov    DWORD PTR [rbp+0x28],eax
    0x2719bf3: mov    rdi,rbx
    0x2719bf6: call   1fb8f38 <GameCore::City::Growth::GetHousingFromBuildings() const@plt>
    0x2719bfb: mov    DWORD PTR [rbp+0x2c],eax
    0x2719bfe: mov    rdi,rbx
    0x2719c01: call   1fb8980 <GameCore::City::Growth::GetHousingFromImprovements() const@plt>
    0x2719c06: mov    DWORD PTR [rbp+0x30],eax
    0x2719c09: mov    rdi,rbx
    0x2719c0c: call   1fb9238 <GameCore::City::Growth::GetHousingFromDistricts() const@plt>
    0x2719c11: mov    DWORD PTR [rbp+0x34],eax
    0x2719c14: mov    rdi,rbx
    0x2719c17: call   1fb91f8 <GameCore::City::Growth::GetHousingFromCivics() const@plt>
    0x2719c1c: mov    DWORD PTR [rbp+0x38],eax
    0x2719c1f: mov    rdi,rbx
    0x2719c22: call   1e2dff0 <GameCore::City::Growth::GetHousingFromGreatPeople() const@plt>
    0x2719c27: mov    DWORD PTR [rbp+0x3c],eax
    0x2719c2a: mov    rdi,rbx
    0x2719c2d: call   1edf0f0 <GameCore::City::Growth::GetHousingFromStartingEra() const@plt>
    0x2719c32: mov    DWORD PTR [rbp+0x40],eax
    0x2719c35: mov    rdi,rbx
    0x2719c38: call   1e14310 <GameCore::City::Growth::GetHousingFromGreatWorks() const@plt>
    0x2719c3d: mov    DWORD PTR [rbp+0x44],eax
    0x2719c40: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2719c45: mov    r14,rax
    0x2719c48: mov    rdi,rbx
    0x2719c4b: call   1e27cd0 <GameCore::City::Growth::GetCity() const@plt>
    0x2719c50: mov    rdi,rax
    0x2719c53: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2719c58: mov    rdi,r14
    0x2719c5b: mov    esi,eax
    0x2719c5d: call   1ecea80 <GameCore::Rules::Economic::Instance::GetAmenitiesNeeded(int)@plt>
    0x2719c62: mov    DWORD PTR [rbp+0x48],eax
    0x2719c65: mov    rdi,rbx
    0x2719c68: call   1fb87b0 <GameCore::City::Growth::GetAmenities() const@plt>
    0x2719c6d: mov    DWORD PTR [rbp+0x4c],eax
    0x2719c70: mov    rdi,rbx
    0x2719c73: call   1fb9040 <GameCore::City::Growth::GetAmenitiesFromLuxuries() const@plt>
    0x2719c78: mov    DWORD PTR [rbp+0x50],eax
    0x2719c7b: mov    rdi,rbx
    0x2719c7e: call   1fb92b0 <GameCore::City::Growth::GetAmenitiesFromEntertainment() const@plt>
    0x2719c83: mov    r14d,eax
    0x2719c86: mov    rdi,rbx
    0x2719c89: call   1f8f650 <GameCore::City::Growth::GetAmenitiesFromEntertainmentModified() const@plt>
    0x2719c8e: add    eax,r14d
    0x2719c91: mov    DWORD PTR [rbp+0x54],eax
    0x2719c94: mov    rdi,rbx
    0x2719c97: call   1fb8b30 <GameCore::City::Growth::GetAmenitiesFromCivics() const@plt>
    0x2719c9c: mov    DWORD PTR [rbp+0x58],eax
    0x2719c9f: mov    rdi,rbx
    0x2719ca2: call   1e09280 <GameCore::City::Growth::GetAmenitiesFromGreatPeople() const@plt>
    0x2719ca7: mov    DWORD PTR [rbp+0x5c],eax
    0x2719caa: mov    rdi,rbx
    0x2719cad: call   1e40430 <GameCore::City::Growth::GetAmenitiesFromCityStates() const@plt>
    0x2719cb2: mov    DWORD PTR [rbp+0x60],eax
    0x2719cb5: mov    rdi,rbx
    0x2719cb8: call   1f4f6e0 <GameCore::City::Growth::GetAmenitiesFromReligion() const@plt>
    0x2719cbd: mov    DWORD PTR [rbp+0x64],eax
    0x2719cc0: mov    rdi,rbx
    0x2719cc3: call   1ed2ff0 <GameCore::City::Growth::GetAmenitiesFromStartingEra() const@plt>
    0x2719cc8: mov    DWORD PTR [rbp+0x6c],eax
    0x2719ccb: mov    rdi,rbx
    0x2719cce: call   1e2f0c0 <GameCore::City::Growth::GetAmenitiesFromImprovements() const@plt>
    0x2719cd3: mov    DWORD PTR [rbp+0x70],eax
    0x2719cd6: mov    rdi,rbx
    0x2719cd9: call   1f9b2d0 <GameCore::City::Growth::GetAmenitiesFromNationalParks() const@plt>
    0x2719cde: mov    DWORD PTR [rbp+0x68],eax
    0x2719ce1: mov    rdi,rbx
    0x2719ce4: call   1edada0 <GameCore::City::Growth::GetAmenitiesLostFromWarWeariness() const@plt>
    0x2719ce9: mov    DWORD PTR [rbp+0x74],eax
    0x2719cec: mov    rdi,rbx
    0x2719cef: call   1e27cd0 <GameCore::City::Growth::GetCity() const@plt>
    0x2719cf4: mov    rdi,rax
    0x2719cf7: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2719cfc: mov    edi,eax
    0x2719cfe: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2719d03: mov    rdi,rax
    0x2719d06: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2719d0b: mov    rdi,rax
    0x2719d0e: call   1f7e710 <GameCore::Player::Treasury::GetBankruptcyAmenities() const@plt>
    0x2719d13: mov    DWORD PTR [rbp+0x78],eax
    0x2719d16: mov    rdi,rbx
    0x2719d19: call   1f77f40 <GameCore::City::Growth::GetAmenitiesFromGovernors() const@plt>
    0x2719d1e: mov    DWORD PTR [rbp+0x7c],eax
    0x2719d21: mov    rdi,rbx
    0x2719d24: call   1e009e0 <GameCore::City::Growth::GetAmenitiesFromDistricts() const@plt>
    0x2719d29: mov    DWORD PTR [rbp+0x80],eax
    0x2719d2f: mov    rdi,rbx
    0x2719d32: call   1f568f0 <GameCore::City::Growth::GetAmenitiesFromNaturalWonders() const@plt>
    0x2719d37: mov    DWORD PTR [rbp+0x84],eax
    0x2719d3d: mov    rdi,rbx
    0x2719d40: call   1f22140 <GameCore::City::Growth::GetAmenitiesFromTraits() const@plt>
    0x2719d45: mov    DWORD PTR [rbp+0x88],eax
    0x2719d4b: mov    QWORD PTR [rsp+0x10],rbx
    0x2719d50: mov    rdi,rbx
    0x2719d53: call   1fb9258 <GameCore::City::Growth::GetHappiness() const@plt>
    0x2719d58: mov    QWORD PTR [rsp+0x8],rbp
    0x2719d5d: mov    DWORD PTR [rbp+0x8c],eax
    0x2719d63: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2719d68: mov    rbp,rax
    0x2719d6b: mov    rdi,rbp
    0x2719d6e: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x2719d73: mov    rbx,rax
    0x2719d76: mov    rdi,rbp
    0x2719d79: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x2719d7e: mov    rbp,rax
    0x2719d81: cmp    rbx,rbp
    0x2719d84: je     2719e0e
    0x2719d8a: mov    rax,QWORD PTR [rsp+0x8]
    0x2719d8f: lea    rax,[rax+0x90]
    0x2719d96: mov    QWORD PTR [rsp+0x20],rax
    0x2719d9b: mov    QWORD PTR [rsp+0x18],rbp
    0x2719da0: mov    rdi,QWORD PTR [rbx]
    0x2719da3: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2719da8: mov    r14d,eax
    0x2719dab: cmp    r14d,0xffffffff
    0x2719daf: je     2719e05
    0x2719db1: mov    rax,QWORD PTR [rip+0x13fc9f8]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x2719db8: cmp    r14d,DWORD PTR [rax]
    0x2719dbb: je     2719e05
    0x2719dbd: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2719dc2: mov    r12,rax
    0x2719dc5: mov    rbp,QWORD PTR [rsp+0x10]
    0x2719dca: mov    rdi,rbp
    0x2719dcd: call   1e27cd0 <GameCore::City::Growth::GetCity() const@plt>
    0x2719dd2: mov    r13,rax
    0x2719dd5: mov    rdi,rbp
    0x2719dd8: call   1fb9258 <GameCore::City::Growth::GetHappiness() const@plt>
    0x2719ddd: mov    r15,rsp
    0x2719de0: mov    rdi,r15
    0x2719de3: mov    rsi,r12
    0x2719de6: mov    rbp,QWORD PTR [rsp+0x18]
    0x2719deb: mov    rdx,r13
    0x2719dee: mov    ecx,eax
    0x2719df0: mov    r8d,r14d
    0x2719df3: call   1e89990 <GameCore::Rules::Economic::Instance::GetHappinessNonFoodYieldModifier(GameCore::City::Instance const&, GameCore::HappinessTypes, GameCore::YieldTypes)@plt>
    0x2719df8: mov    rdi,QWORD PTR [rsp+0x20]
    0x2719dfd: mov    rsi,r15
    0x2719e00: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719e05: add    rbx,0x8
    0x2719e09: cmp    rbp,rbx
    0x2719e0c: jne    2719da0
    0x2719e0e: mov    r14,rsp
    0x2719e11: mov    rdi,r14
    0x2719e14: mov    rbx,QWORD PTR [rsp+0x10]
    0x2719e19: mov    rsi,rbx
    0x2719e1c: call   1f21990 <GameCore::City::Growth::GetFood() const@plt>
    0x2719e21: mov    rbp,QWORD PTR [rsp+0x8]
    0x2719e26: lea    rdi,[rbp+0x94]
    0x2719e2d: mov    rsi,r14
    0x2719e30: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2719e35: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2719e3a: mov    r14,rax
    0x2719e3d: mov    rdi,rbx
    0x2719e40: call   1e27cd0 <GameCore::City::Growth::GetCity() const@plt>
    0x2719e45: mov    rdi,rax
    0x2719e48: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2719e4d: mov    rdi,r14
    0x2719e50: mov    esi,eax
    0x2719e52: call   1e7c5f0 <GameCore::Rules::Economic::Instance::GetGrowthThreshold(int)@plt>
    0x2719e57: mov    DWORD PTR [rbp+0x98],eax
    0x2719e5d: add    rsp,0x28
    0x2719e61: pop    rbx
    0x2719e62: pop    r12
    0x2719e64: pop    r13
    0x2719e66: pop    r14
    0x2719e68: pop    r15
    0x2719e6a: pop    rbp
    0x2719e6b: ret
    */
    throw "TODO: reconstruct 0x2719b00";
}
// XP2 pending 0x2719ea0
void GameCore::Cache::City::Growth::Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues) {
    /* XP2 assembly
    0x2719ea0: push   r14
    0x2719ea2: push   rbx
    0x2719ea3: sub    rsp,0xa8
    0x2719eaa: mov    rbx,rdi
    0x2719ead: lea    r14,[rsp+0x8]
    0x2719eb2: mov    rdi,r14
    0x2719eb5: call   1e99350 <GameCore::Cache::City::Growth::Values::Values()@plt>
    0x2719eba: mov    rdi,rbx
    0x2719ebd: mov    rsi,r14
    0x2719ec0: call   1ef4020 <GameCore::Cache::City::Growth::Fill(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values&)@plt>
    0x2719ec5: add    rsp,0xa8
    0x2719ecc: pop    rbx
    0x2719ecd: pop    r14
    0x2719ecf: ret
    */
    throw "TODO: reconstruct 0x2719ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Growth::Values
// XP2 pending 0x2718070
GameCore::Cache::City::Growth::Values::Values() {
    /* XP2 assembly
    0x2718070: jmp    1e57b00 <GameCore::CityGrowth::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2718070";
}
// XP2 pending 0x271a200
GameCore::Cache::City::Growth::Values & GameCore::Cache::City::Growth::Values::operator=(const GameCore::Cache::City::Growth::Values &) {
    /* XP2 assembly
    0x271a200: push   rbx
    0x271a201: mov    rbx,rdi
    0x271a204: call   1ece2f0 <GameCore::CityGrowth::Reflection::Variants1::operator=(GameCore::CityGrowth::Reflection::Variants1 const&)@plt>
    0x271a209: mov    rax,rbx
    0x271a20c: pop    rbx
    0x271a20d: ret
    */
    throw "TODO: reconstruct 0x271a200";
}
#endif // XP2 scaffold
