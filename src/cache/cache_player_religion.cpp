
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Religion
// XP2 pending 0x27e55e0
GameCore::Cache::Player::Religion::Religion(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27e55e0: push   r15
    0x27e55e2: push   r14
    0x27e55e4: push   r12
    0x27e55e6: push   rbx
    0x27e55e7: sub    rsp,0x18
    0x27e55eb: mov    rbx,rdi
    0x27e55ee: mov    QWORD PTR [rbx],rsi
    0x27e55f1: lea    r14,[rbx+0x8]
    0x27e55f5: lea    r15,[rsp+0x10]
    0x27e55fa: xor    esi,esi
    0x27e55fc: mov    rdi,r15
    0x27e55ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e5604: lea    r12,[rsp+0x8]
    0x27e5609: xor    esi,esi
    0x27e560b: mov    rdi,r12
    0x27e560e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e5613: mov    esi,0x1
    0x27e5618: mov    rdi,r14
    0x27e561b: mov    rdx,r15
    0x27e561e: mov    rcx,r12
    0x27e5621: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27e5626: add    rbx,0x68
    0x27e562a: mov    rdi,rbx
    0x27e562d: call   1e56fb0 <GameCore::PlayerReligion::Reflection::Variants1::Variants1()@plt>
    0x27e5632: add    rsp,0x18
    0x27e5636: pop    rbx
    0x27e5637: pop    r12
    0x27e5639: pop    r14
    0x27e563b: pop    r15
    0x27e563d: ret
    0x27e563e: mov    rbx,rax
    0x27e5641: mov    rdi,r14
    0x27e5644: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e5649: mov    rdi,rbx
    0x27e564c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e55e0";
}
// XP2 pending 0x27e5660
GameCore::Cache::Player::Religion::~Religion() {
    /* XP2 assembly
    0x27e5660: add    rdi,0x8
    0x27e5664: jmp    1e5eba0 <GameAttribute::~GameAttribute()@plt>
    */
    throw "TODO: reconstruct 0x27e5660";
}
// XP2 pending 0x27e5670
void GameCore::Cache::Player::Religion::Initialize(const GameCore::Player::Religion * pkReligion, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27e5670: xor    edx,edx
    0x27e5672: xor    ecx,ecx
    0x27e5674: jmp    1e7a1f0 <GameCore::Cache::Player::Religion::Update(GameCore::Player::Religion const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27e5670";
}
// XP2 pending 0x27e5780
void GameCore::Cache::Player::Religion::Uninitialize() {
    /* XP2 assembly
    0x27e5780: ret
    */
    throw "TODO: reconstruct 0x27e5780";
}
// XP2 pending 0x27e5680
void GameCore::Cache::Player::Religion::Update(const GameCore::Player::Religion * pkReligion, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27e5680: push   r15
    0x27e5682: push   r14
    0x27e5684: push   rbx
    0x27e5685: sub    rsp,0xc0
    0x27e568c: mov    r14,rsi
    0x27e568f: mov    rbx,rdi
    0x27e5692: test   ecx,ecx
    0x27e5694: je     27e56fc
    0x27e5696: lea    rdi,[rsp+0x30]
    0x27e569b: mov    edx,0x1
    0x27e56a0: mov    rsi,r14
    0x27e56a3: call   1e0cd50 <GameCore::Player::Religion::CalculateFaithYield(bool) const@plt>
    0x27e56a8: lea    rsi,[rbx+0x8]
    0x27e56ac: lea    rdi,[rsp+0x18]
    0x27e56b1: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27e56b6: mov    rdi,rsp
    0x27e56b9: lea    rsi,[rsp+0x30]
    0x27e56be: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27e56c3: lea    rdi,[rsp+0x90]
    0x27e56cb: call   1e56fb0 <GameCore::PlayerReligion::Reflection::Variants1::Variants1()@plt>
    0x27e56d0: lea    rsi,[rsp+0x90]
    0x27e56d8: mov    rdi,r14
    0x27e56db: call   1e57030 <GameCore::Cache::Player::Religion::Fill(GameCore::Player::Religion const*, GameCore::PlayerReligion::Reflection::Variants1*)@plt>
    0x27e56e0: mov    rdi,rsp
    0x27e56e3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27e56e8: lea    rdi,[rsp+0x18]
    0x27e56ed: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27e56f2: lea    rdi,[rsp+0x30]
    0x27e56f7: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e56fc: lea    rsi,[rbx+0x68]
    0x27e5700: mov    rdi,r14
    0x27e5703: call   1e57030 <GameCore::Cache::Player::Religion::Fill(GameCore::Player::Religion const*, GameCore::PlayerReligion::Reflection::Variants1*)@plt>
    0x27e5708: lea    r15,[rsp+0x30]
    0x27e570d: mov    edx,0x1
    0x27e5712: mov    rdi,r15
    0x27e5715: mov    rsi,r14
    0x27e5718: call   1e0cd50 <GameCore::Player::Religion::CalculateFaithYield(bool) const@plt>
    0x27e571d: add    rbx,0x8
    0x27e5721: mov    rdi,rbx
    0x27e5724: mov    rsi,r15
    0x27e5727: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27e572c: lea    rdi,[rsp+0x30]
    0x27e5731: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e5736: add    rsp,0xc0
    0x27e573d: pop    rbx
    0x27e573e: pop    r14
    0x27e5740: pop    r15
    0x27e5742: ret
    0x27e5743: mov    rbx,rax
    0x27e5746: jmp    27e575a
    0x27e5748: jmp    27e574a
    0x27e574a: mov    rbx,rax
    0x27e574d: jmp    27e5764
    0x27e574f: mov    rbx,rax
    0x27e5752: mov    rdi,rsp
    0x27e5755: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27e575a: lea    rdi,[rsp+0x18]
    0x27e575f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27e5764: lea    rdi,[rsp+0x30]
    0x27e5769: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e576e: mov    rdi,rbx
    0x27e5771: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e5680";
}
// XP2 pending 0x27e5880
void GameCore::Cache::Player::Religion::Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e5880: push   r14
    0x27e5882: push   rbx
    0x27e5883: push   rax
    0x27e5884: mov    r14,rsi
    0x27e5887: mov    rbx,rdi
    0x27e588a: lea    rsi,[r14+0x8]
    0x27e588e: lea    rdi,[rbx+0x68]
    0x27e5892: call   1f90070 <GameCore::PlayerReligion::Reflection::Variants1::operator=(GameCore::PlayerReligion::Reflection::Variants1 const&)@plt>
    0x27e5897: add    r14,0x38
    0x27e589b: add    rbx,0x8
    0x27e589f: mov    rdi,rbx
    0x27e58a2: mov    rsi,r14
    0x27e58a5: add    rsp,0x8
    0x27e58a9: pop    rbx
    0x27e58aa: pop    r14
    0x27e58ac: jmp    1edb2b0 <GameAttribute::operator=(GameAttribute const&)@plt>
    */
    throw "TODO: reconstruct 0x27e5880";
}
// XP2 pending 0x27e58c0
GameCore::FixedPoint GameCore::Cache::Player::Religion::GetFaithYield() const {
    /* XP2 assembly
    0x27e58c0: push   rbx
    0x27e58c1: mov    rbx,rdi
    0x27e58c4: add    rsi,0x8
    0x27e58c8: call   1f54110 <GameAttribute::Value() const@plt>
    0x27e58cd: mov    rax,rbx
    0x27e58d0: pop    rbx
    0x27e58d1: ret
    */
    throw "TODO: reconstruct 0x27e58c0";
}
// XP2 pending 0x27e58e0
std::__1::string GameCore::Cache::Player::Religion::GetFaithYieldToolTip() const {
    /* XP2 assembly
    0x27e58e0: push   rbx
    0x27e58e1: mov    rbx,rdi
    0x27e58e4: add    rsi,0x8
    0x27e58e8: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27e58ed: mov    rax,rbx
    0x27e58f0: pop    rbx
    0x27e58f1: ret
    */
    throw "TODO: reconstruct 0x27e58e0";
}
// XP2 pending 0x27e5900
GameCore::FixedPoint GameCore::Cache::Player::Religion::GetFaithBalance() const {
    /* XP2 assembly
    0x27e5900: push   rbx
    0x27e5901: mov    rbx,rdi
    0x27e5904: add    rsi,0x6c
    0x27e5908: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27e590d: mov    rax,rbx
    0x27e5910: pop    rbx
    0x27e5911: ret
    */
    throw "TODO: reconstruct 0x27e5900";
}
// XP2 pending 0x27e5920
GameCore::ReligionTypes GameCore::Cache::Player::Religion::GetReligionTypeCreated() const {
    /* XP2 assembly
    0x27e5920: mov    eax,DWORD PTR [rdi+0x70]
    0x27e5923: ret
    */
    throw "TODO: reconstruct 0x27e5920";
}
// XP2 pending 0x27e5930
GameCore::BeliefTypes GameCore::Cache::Player::Religion::GetPantheon() const {
    /* XP2 assembly
    0x27e5930: mov    eax,DWORD PTR [rdi+0x74]
    0x27e5933: ret
    */
    throw "TODO: reconstruct 0x27e5930";
}
// XP2 pending 0x27e5950
bool GameCore::Cache::Player::Religion::HasReligiousFoundingUnit() const {
    /* XP2 assembly
    0x27e5950: mov    al,BYTE PTR [rdi+0x78]
    0x27e5953: ret
    */
    throw "TODO: reconstruct 0x27e5950";
}
// XP2 pending 0x27e5980
int GameCore::Cache::Player::Religion::GetNumBeliefsEarned() const {
    /* XP2 assembly
    0x27e5980: mov    eax,DWORD PTR [rdi+0x80]
    0x27e5986: ret
    */
    throw "TODO: reconstruct 0x27e5980";
}
// XP2 pending 0x27e5940
bool GameCore::Cache::Player::Religion::CanCreatePantheon() const {
    /* XP2 assembly
    0x27e5940: mov    al,BYTE PTR [rdi+0x90]
    0x27e5946: ret
    */
    throw "TODO: reconstruct 0x27e5940";
}
// XP2 pending 0x27e5990
GameCore::Player::CityID GameCore::Cache::Player::Religion::GetHolyCityID() const {
    /* XP2 assembly
    0x27e5990: push   rbx
    0x27e5991: mov    rbx,rdi
    0x27e5994: add    rsi,0x88
    0x27e599b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27e59a0: mov    rax,rbx
    0x27e59a3: pop    rbx
    0x27e59a4: ret
    */
    throw "TODO: reconstruct 0x27e5990";
}
// XP2 pending 0x27e5960
bool GameCore::Cache::Player::Religion::HasLaunchedInquisition() const {
    /* XP2 assembly
    0x27e5960: mov    al,BYTE PTR [rdi+0x79]
    0x27e5963: ret
    */
    throw "TODO: reconstruct 0x27e5960";
}
// XP2 pending 0x27e5970
GameCore::ReligionTypes GameCore::Cache::Player::Religion::GetReligionInMajorityOfCities() const {
    /* XP2 assembly
    0x27e5970: mov    eax,DWORD PTR [rdi+0x7c]
    0x27e5973: ret
    */
    throw "TODO: reconstruct 0x27e5970";
}
// XP2 pending 0x27e59b0
bool GameCore::Cache::Player::Religion::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x27e59b0: push   rbp
    0x27e59b1: push   r15
    0x27e59b3: push   r14
    0x27e59b5: push   rbx
    0x27e59b6: push   rax
    0x27e59b7: mov    r15d,ecx
    0x27e59ba: mov    r14d,esi
    0x27e59bd: mov    rbx,rdi
    0x27e59c0: mov    rdi,rsp
    0x27e59c3: mov    esi,edx
    0x27e59c5: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27e59ca: mov    edi,DWORD PTR [rsp]
    0x27e59cd: call   1f45e20 <GameCore::BuildingTypes GameCore::Types::GetIndexT<GameCore::BuildingTypes>(GameCore::HashID)@plt>
    0x27e59d2: mov    ebp,eax
    0x27e59d4: cmp    ebp,0xffffffff
    0x27e59d7: je     27e59ff
    0x27e59d9: mov    rdi,QWORD PTR [rbx]
    0x27e59dc: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e59e1: mov    edi,eax
    0x27e59e3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e59e8: mov    rdi,rax
    0x27e59eb: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e59f0: mov    rdi,rax
    0x27e59f3: mov    esi,r14d
    0x27e59f6: mov    edx,ebp
    0x27e59f8: call   1ea15e0 <GameCore::Player::Religion::CanAffordBuilding(unsigned int, GameCore::BuildingTypes) const@plt>
    0x27e59fd: jmp    27e5a6a
    0x27e59ff: mov    edi,DWORD PTR [rsp]
    0x27e5a02: call   1ec9f00 <GameCore::UnitTypes GameCore::Types::GetIndexT<GameCore::UnitTypes>(GameCore::HashID)@plt>
    0x27e5a07: mov    ebp,eax
    0x27e5a09: cmp    ebp,0xffffffff
    0x27e5a0c: je     27e5a37
    0x27e5a0e: mov    rdi,QWORD PTR [rbx]
    0x27e5a11: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e5a16: mov    edi,eax
    0x27e5a18: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e5a1d: mov    rdi,rax
    0x27e5a20: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e5a25: mov    rdi,rax
    0x27e5a28: mov    esi,r14d
    0x27e5a2b: mov    edx,ebp
    0x27e5a2d: mov    ecx,r15d
    0x27e5a30: call   1f01de0 <GameCore::Player::Religion::CanAffordUnit(unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x27e5a35: jmp    27e5a6a
    0x27e5a37: mov    edi,DWORD PTR [rsp]
    0x27e5a3a: call   1f3f850 <GameCore::DistrictTypes GameCore::Types::GetIndexT<GameCore::DistrictTypes>(GameCore::HashID)@plt>
    0x27e5a3f: mov    ebp,eax
    0x27e5a41: cmp    ebp,0xffffffff
    0x27e5a44: je     27e5a75
    0x27e5a46: mov    rdi,QWORD PTR [rbx]
    0x27e5a49: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e5a4e: mov    edi,eax
    0x27e5a50: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e5a55: mov    rdi,rax
    0x27e5a58: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e5a5d: mov    rdi,rax
    0x27e5a60: mov    esi,r14d
    0x27e5a63: mov    edx,ebp
    0x27e5a65: call   1e1fea0 <GameCore::Player::Religion::CanAffordDistrict(unsigned int, GameCore::DistrictTypes) const@plt>
    0x27e5a6a: add    rsp,0x8
    0x27e5a6e: pop    rbx
    0x27e5a6f: pop    r14
    0x27e5a71: pop    r15
    0x27e5a73: pop    rbp
    0x27e5a74: ret
    0x27e5a75: xor    eax,eax
    0x27e5a77: jmp    27e5a6a
    */
    throw "TODO: reconstruct 0x27e59b0";
}
// XP2 pending 0x27e5790
void GameCore::Cache::Player::Religion::Fill(const GameCore::Player::Religion * pkReligion, GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27e5790: push   r15
    0x27e5792: push   r14
    0x27e5794: push   rbx
    0x27e5795: sub    rsp,0x10
    0x27e5799: mov    r14,rsi
    0x27e579c: mov    rbx,rdi
    0x27e579f: lea    r15,[rsp+0x8]
    0x27e57a4: mov    rdi,r15
    0x27e57a7: mov    rsi,rbx
    0x27e57aa: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x27e57af: mov    rdi,r14
    0x27e57b2: mov    rsi,r15
    0x27e57b5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27e57ba: lea    r15,[rsp+0x8]
    0x27e57bf: mov    rdi,r15
    0x27e57c2: mov    rsi,rbx
    0x27e57c5: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x27e57ca: lea    rdi,[r14+0x4]
    0x27e57ce: mov    rsi,r15
    0x27e57d1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27e57d6: mov    rdi,rbx
    0x27e57d9: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x27e57de: mov    DWORD PTR [r14+0x8],eax
    0x27e57e2: mov    rdi,rbx
    0x27e57e5: call   1fb8ca8 <GameCore::Player::Religion::GetPantheon() const@plt>
    0x27e57ea: mov    DWORD PTR [r14+0xc],eax
    0x27e57ee: mov    rdi,rbx
    0x27e57f1: call   1faa710 <GameCore::Player::Religion::HasReligiousFoundingUnit() const@plt>
    0x27e57f6: mov    BYTE PTR [r14+0x10],al
    0x27e57fa: mov    rdi,rbx
    0x27e57fd: call   1fb8e70 <GameCore::Player::Religion::HasLaunchedInquisition() const@plt>
    0x27e5802: mov    BYTE PTR [r14+0x11],al
    0x27e5806: mov    rdi,rbx
    0x27e5809: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x27e580e: mov    DWORD PTR [r14+0x14],eax
    0x27e5812: mov    rdi,rbx
    0x27e5815: call   1e90ad0 <GameCore::Player::Religion::GetNumBeliefsEarned() const@plt>
    0x27e581a: mov    DWORD PTR [r14+0x18],eax
    0x27e581e: mov    esi,0x1
    0x27e5823: mov    rdi,rbx
    0x27e5826: call   1fb8c38 <GameCore::Player::Religion::CanCreatePantheon(bool) const@plt>
    0x27e582b: mov    BYTE PTR [r14+0x28],al
    0x27e582f: mov    rdi,rbx
    0x27e5832: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x27e5837: test   rax,rax
    0x27e583a: je     27e5853
    0x27e583c: mov    rdi,rbx
    0x27e583f: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x27e5844: lea    rdi,[rsp+0x8]
    0x27e5849: mov    rsi,rax
    0x27e584c: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x27e5851: jmp    27e585d
    0x27e5853: lea    rdi,[rsp+0x8]
    0x27e5858: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27e585d: add    r14,0x20
    0x27e5861: lea    rsi,[rsp+0x8]
    0x27e5866: mov    rdi,r14
    0x27e5869: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x27e586e: add    rsp,0x10
    0x27e5872: pop    rbx
    0x27e5873: pop    r14
    0x27e5875: pop    r15
    0x27e5877: ret
    */
    throw "TODO: reconstruct 0x27e5790";
}
#endif // XP2 scaffold
