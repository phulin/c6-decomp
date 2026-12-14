
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerReligion
// XP2 pending 0x2c8ff50
GameCore::Exports::PlayerReligion::PlayerReligion(GameCore::Player::Religion * pkReligion) {
    /* XP2 assembly
    0x2c8ff50: push   r14
    0x2c8ff52: push   rbx
    0x2c8ff53: push   rax
    0x2c8ff54: mov    r14,rsi
    0x2c8ff57: mov    rbx,rdi
    0x2c8ff5a: call   1f3ee70 <GameCore::Interfaces::IPlayerReligion1::IPlayerReligion1()@plt>
    0x2c8ff5f: mov    rax,QWORD PTR [rip+0xe813aa]        # 3b11310 <vtable for GameCore::Exports::PlayerReligion+0x21c10>
    0x2c8ff66: add    rax,0x10
    0x2c8ff6a: mov    QWORD PTR [rbx],rax
    0x2c8ff6d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8ff71: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8ff79: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8ff80: add    rsp,0x8
    0x2c8ff84: pop    rbx
    0x2c8ff85: pop    r14
    0x2c8ff87: ret
    */
    throw "TODO: reconstruct 0x2c8ff50";
}
// XP2 pending 0x2c8ff90
GameCore::Exports::PlayerReligion::PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion) {
    /* XP2 assembly
    0x2c8ff90: push   r14
    0x2c8ff92: push   rbx
    0x2c8ff93: push   rax
    0x2c8ff94: mov    r14,rsi
    0x2c8ff97: mov    rbx,rdi
    0x2c8ff9a: call   1f3ee70 <GameCore::Interfaces::IPlayerReligion1::IPlayerReligion1()@plt>
    0x2c8ff9f: mov    rax,QWORD PTR [rip+0xe8136a]        # 3b11310 <vtable for GameCore::Exports::PlayerReligion+0x21c10>
    0x2c8ffa6: add    rax,0x10
    0x2c8ffaa: mov    QWORD PTR [rbx],rax
    0x2c8ffad: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8ffb5: mov    QWORD PTR [rbx+0x10],r14
    0x2c8ffb9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8ffc0: add    rsp,0x8
    0x2c8ffc4: pop    rbx
    0x2c8ffc5: pop    r14
    0x2c8ffc7: ret
    */
    throw "TODO: reconstruct 0x2c8ff90";
}
// XP2 pending 0x2c8ffd0
GameCore::Exports::PlayerReligion::~PlayerReligion() {
    /* XP2 assembly
    0x2c8ffd0: ret
    */
    throw "TODO: reconstruct 0x2c8ffd0";
}
// XP2 pending 0x2c8ffe0
void * GameCore::Exports::PlayerReligion::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8ffe0: push   r15
    0x2c8ffe2: push   r14
    0x2c8ffe4: push   rbx
    0x2c8ffe5: mov    r15,rdx
    0x2c8ffe8: mov    rbx,rsi
    0x2c8ffeb: mov    r14,rdi
    0x2c8ffee: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8fff3: mov    rcx,rdx
    0x2c8fff6: mov    rdi,rbx
    0x2c8fff9: mov    rsi,r15
    0x2c8fffc: mov    rdx,rax
    0x2c8ffff: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c90004: test   al,al
    0x2c90006: jne    2c90022
    0x2c90008: call   1f18b40 <GameCore::Interfaces::IPlayerReligion1::GetInterfaceId()@plt>
    0x2c9000d: mov    rcx,rdx
    0x2c90010: mov    rdi,rbx
    0x2c90013: mov    rsi,r15
    0x2c90016: mov    rdx,rax
    0x2c90019: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9001e: test   al,al
    0x2c90020: je     2c9002c
    0x2c90022: mov    rdi,r14
    0x2c90025: call   1f32c30 <GameCore::Exports::PlayerReligion::IncrementReference()@plt>
    0x2c9002a: jmp    2c9002f
    0x2c9002c: xor    r14d,r14d
    0x2c9002f: mov    rax,r14
    0x2c90032: pop    rbx
    0x2c90033: pop    r14
    0x2c90035: pop    r15
    0x2c90037: ret
    */
    throw "TODO: reconstruct 0x2c8ffe0";
}
// XP2 pending 0x2c90050
GameCore::FixedPoint GameCore::Exports::PlayerReligion::GetFaithYield() const {
    /* XP2 assembly
    0x2c90050: push   rbx
    0x2c90051: mov    rbx,rdi
    0x2c90054: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90058: test   rax,rax
    0x2c9005b: je     2c9006a
    0x2c9005d: mov    rdi,rbx
    0x2c90060: mov    rsi,rax
    0x2c90063: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x2c90068: jmp    2c90076
    0x2c9006a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c9006e: mov    rdi,rbx
    0x2c90071: call   1fb8ca0 <GameCore::Cache::Player::Religion::GetFaithYield() const@plt>
    0x2c90076: mov    rax,rbx
    0x2c90079: pop    rbx
    0x2c9007a: ret
    */
    throw "TODO: reconstruct 0x2c90050";
}
// XP2 pending 0x2c90080
GameCore::FixedPoint GameCore::Exports::PlayerReligion::GetFaithBalance() const {
    /* XP2 assembly
    0x2c90080: push   rbx
    0x2c90081: mov    rbx,rdi
    0x2c90084: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90088: test   rax,rax
    0x2c9008b: je     2c9009a
    0x2c9008d: mov    rdi,rbx
    0x2c90090: mov    rsi,rax
    0x2c90093: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2c90098: jmp    2c900a6
    0x2c9009a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c9009e: mov    rdi,rbx
    0x2c900a1: call   1fb8dc8 <GameCore::Cache::Player::Religion::GetFaithBalance() const@plt>
    0x2c900a6: mov    rax,rbx
    0x2c900a9: pop    rbx
    0x2c900aa: ret
    */
    throw "TODO: reconstruct 0x2c90080";
}
// XP2 pending 0x2c900b0
bool GameCore::Exports::PlayerReligion::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x2c900b0: push   rbp
    0x2c900b1: push   r15
    0x2c900b3: push   r14
    0x2c900b5: push   r13
    0x2c900b7: push   r12
    0x2c900b9: push   rbx
    0x2c900ba: sub    rsp,0x18
    0x2c900be: mov    r15d,esi
    0x2c900c1: mov    r12,rdi
    0x2c900c4: mov    DWORD PTR [rsp+0x4],edx
    0x2c900c8: cmp    QWORD PTR [r12+0x8],0x0
    0x2c900ce: je     2c90151
    0x2c900d4: mov    DWORD PTR [rsp+0x14],ecx
    0x2c900d8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c900dd: mov    r13,rax
    0x2c900e0: mov    rdi,r13
    0x2c900e3: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x2c900e8: mov    rbx,rax
    0x2c900eb: mov    rdi,r13
    0x2c900ee: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2c900f3: mov    rbp,rax
    0x2c900f6: lea    rax,[rsp+0x4]
    0x2c900fb: mov    QWORD PTR [rsp+0x8],rax
    0x2c90100: cmp    rbx,rbp
    0x2c90103: je     2c90128
    0x2c90105: lea    r14,[rsp+0x8]
    0x2c9010a: nop    WORD PTR [rax+rax*1+0x0]
    0x2c90110: mov    rsi,QWORD PTR [rbx]
    0x2c90113: mov    rdi,r14
    0x2c90116: call   2c902b0 <GameCore::Exports::PlayerReligion::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const::$_0::operator()(GameCore::Definition::Building const*) const>
    0x2c9011b: test   al,al
    0x2c9011d: jne    2c90128
    0x2c9011f: add    rbx,0x8
    0x2c90123: cmp    rbp,rbx
    0x2c90126: jne    2c90110
    0x2c90128: mov    rdi,r13
    0x2c9012b: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2c90130: cmp    rbx,rax
    0x2c90133: je     2c9016c
    0x2c90135: mov    rdi,QWORD PTR [rbx]
    0x2c90138: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2c9013d: mov    rdi,QWORD PTR [r12+0x8]
    0x2c90142: mov    esi,r15d
    0x2c90145: mov    edx,eax
    0x2c90147: call   1ea15e0 <GameCore::Player::Religion::CanAffordBuilding(unsigned int, GameCore::BuildingTypes) const@plt>
    0x2c9014c: jmp    2c901e0
    0x2c90151: mov    rdi,QWORD PTR [r12+0x10]
    0x2c90156: mov    esi,r15d
    0x2c90159: add    rsp,0x18
    0x2c9015d: pop    rbx
    0x2c9015e: pop    r12
    0x2c90160: pop    r13
    0x2c90162: pop    r14
    0x2c90164: pop    r15
    0x2c90166: pop    rbp
    0x2c90167: jmp    1eb5c90 <GameCore::Cache::Player::Religion::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x2c9016c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c90171: mov    r13,rax
    0x2c90174: mov    rdi,r13
    0x2c90177: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2c9017c: mov    rbx,rax
    0x2c9017f: mov    rdi,r13
    0x2c90182: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2c90187: mov    rbp,rax
    0x2c9018a: lea    rax,[rsp+0x4]
    0x2c9018f: mov    QWORD PTR [rsp+0x8],rax
    0x2c90194: cmp    rbx,rbp
    0x2c90197: je     2c901b8
    0x2c90199: lea    r14,[rsp+0x8]
    0x2c9019e: xchg   ax,ax
    0x2c901a0: mov    rsi,QWORD PTR [rbx]
    0x2c901a3: mov    rdi,r14
    0x2c901a6: call   2c902d0 <GameCore::Exports::PlayerReligion::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const::$_1::operator()(GameCore::Definition::Unit const*) const>
    0x2c901ab: test   al,al
    0x2c901ad: jne    2c901b8
    0x2c901af: add    rbx,0x8
    0x2c901b3: cmp    rbp,rbx
    0x2c901b6: jne    2c901a0
    0x2c901b8: mov    rdi,r13
    0x2c901bb: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2c901c0: cmp    rbx,rax
    0x2c901c3: je     2c901ef
    0x2c901c5: mov    rdi,QWORD PTR [rbx]
    0x2c901c8: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2c901cd: mov    rdi,QWORD PTR [r12+0x8]
    0x2c901d2: mov    esi,r15d
    0x2c901d5: mov    edx,eax
    0x2c901d7: mov    ecx,DWORD PTR [rsp+0x14]
    0x2c901db: call   1f01de0 <GameCore::Player::Religion::CanAffordUnit(unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x2c901e0: add    rsp,0x18
    0x2c901e4: pop    rbx
    0x2c901e5: pop    r12
    0x2c901e7: pop    r13
    0x2c901e9: pop    r14
    0x2c901eb: pop    r15
    0x2c901ed: pop    rbp
    0x2c901ee: ret
    0x2c901ef: xor    eax,eax
    0x2c901f1: jmp    2c901e0
    */
    throw "TODO: reconstruct 0x2c900b0";
}
// XP2 pending 0x2c90200
void GameCore::Exports::PlayerReligion::FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const {
    /* XP2 assembly
    0x2c90200: push   r15
    0x2c90202: push   r14
    0x2c90204: push   rbx
    0x2c90205: sub    rsp,0x10
    0x2c90209: mov    r14,rsi
    0x2c9020c: mov    rbx,rdi
    0x2c9020f: mov    rsi,QWORD PTR [rbx+0x8]
    0x2c90213: lea    r15,[rsp+0x8]
    0x2c90218: mov    rdi,r15
    0x2c9021b: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x2c90220: mov    rdi,r14
    0x2c90223: mov    rsi,r15
    0x2c90226: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c9022b: mov    rsi,QWORD PTR [rbx+0x8]
    0x2c9022f: mov    r15,rsp
    0x2c90232: mov    rdi,r15
    0x2c90235: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2c9023a: lea    rdi,[r14+0x4]
    0x2c9023e: mov    rsi,r15
    0x2c90241: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2c90246: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c9024a: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2c9024f: mov    DWORD PTR [r14+0x8],eax
    0x2c90253: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90257: call   1fb8ca8 <GameCore::Player::Religion::GetPantheon() const@plt>
    0x2c9025c: mov    DWORD PTR [r14+0xc],eax
    0x2c90260: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90264: call   1faa710 <GameCore::Player::Religion::HasReligiousFoundingUnit() const@plt>
    0x2c90269: mov    BYTE PTR [r14+0x10],al
    0x2c9026d: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90271: call   1fb8e70 <GameCore::Player::Religion::HasLaunchedInquisition() const@plt>
    0x2c90276: mov    BYTE PTR [r14+0x11],al
    0x2c9027a: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c9027e: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2c90283: mov    DWORD PTR [r14+0x14],eax
    0x2c90287: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c9028b: call   1e90ad0 <GameCore::Player::Religion::GetNumBeliefsEarned() const@plt>
    0x2c90290: mov    DWORD PTR [r14+0x18],eax
    0x2c90294: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90298: mov    esi,0x1
    0x2c9029d: call   1fb8c38 <GameCore::Player::Religion::CanCreatePantheon(bool) const@plt>
    0x2c902a2: mov    BYTE PTR [r14+0x28],al
    0x2c902a6: add    rsp,0x10
    0x2c902aa: pop    rbx
    0x2c902ab: pop    r14
    0x2c902ad: pop    r15
    0x2c902af: ret
    */
    throw "TODO: reconstruct 0x2c90200";
}
// XP2 pending 0x2c90040
void GameCore::Exports::PlayerReligion::Destroy() {
    /* XP2 assembly
    0x2c90040: jmp    1f350f0 <GameCore::Exports::PlayerReligion::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c90040";
}
// XP2 pending 0x2c90330
unsigned int GameCore::Exports::PlayerReligion::IncrementReference() {
    /* XP2 assembly
    0x2c90330: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90333: add    eax,0x1
    0x2c90336: mov    DWORD PTR [rdi+0x18],eax
    0x2c90339: ret
    */
    throw "TODO: reconstruct 0x2c90330";
}
// XP2 pending 0x2c90340
unsigned int GameCore::Exports::PlayerReligion::DecrementReference() {
    /* XP2 assembly
    0x2c90340: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90343: cmp    eax,0x1
    0x2c90346: jne    2c90355
    0x2c90348: push   rax
    0x2c90349: call   1f5d630 <GameCore::Exports::PlayerReligion::operator delete(void*)@plt>
    0x2c9034e: xor    eax,eax
    0x2c90350: add    rsp,0x8
    0x2c90354: ret
    0x2c90355: add    eax,0xffffffff
    0x2c90358: mov    DWORD PTR [rdi+0x18],eax
    0x2c9035b: ret
    */
    throw "TODO: reconstruct 0x2c90340";
}
// XP2 pending 0x2c8ff30
void GameCore::Exports::PlayerReligion::operator delete(void * p) {
    /* XP2 assembly
    0x2c8ff30: push   rax
    0x2c8ff31: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8ff36: pop    rax
    0x2c8ff37: ret
    0x2c8ff38: mov    rdi,rax
    0x2c8ff3b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8ff30";
}
// XP2 pending 0x2c8ff40
void * GameCore::Exports::PlayerReligion::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8ff40: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8ff40";
}
#endif // XP2 scaffold
