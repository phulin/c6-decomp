
#if 0 // XP2 scaffold
// GameCore::Cache::District::Instance
// XP2 pending 0x27d1e80
GameCore::Cache::District::Instance::~Instance() {
    /* XP2 assembly
    0x27d1e80: add    rdi,0x18
    0x27d1e84: jmp    1e644d0 <GameCore::District::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27d1e80";
}
// XP2 pending 0x2728100
GameCore::Cache::District::Instance::Instance() {
    /* XP2 assembly
    0x2728100: push   rbx
    0x2728101: mov    rbx,rdi
    0x2728104: call   1f82180 <GameCore::District::Reflection::Constants1::Constants1()@plt>
    0x2728109: add    rbx,0x18
    0x272810d: mov    rdi,rbx
    0x2728110: pop    rbx
    0x2728111: jmp    1ebcaa0 <GameCore::District::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2728100";
}
// XP2 pending 0x2728120
void GameCore::Cache::District::Instance::Initialize(const GameCore::District::Instance * pkDistrict, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2728120: push   r14
    0x2728122: push   rbx
    0x2728123: push   rax
    0x2728124: mov    r14,rsi
    0x2728127: mov    rbx,rdi
    0x272812a: mov    rdi,r14
    0x272812d: mov    rsi,rbx
    0x2728130: call   1ec8490 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Constants1*)@plt>
    0x2728135: lea    rsi,[rbx+0x18]
    0x2728139: xor    edx,edx
    0x272813b: mov    rdi,r14
    0x272813e: add    rsp,0x8
    0x2728142: pop    rbx
    0x2728143: pop    r14
    0x2728145: jmp    1fb4a80 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Variants1*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2728120";
}
// XP2 pending 0x2728250
void GameCore::Cache::District::Instance::Uninitialize() {
    /* XP2 assembly
    0x2728250: add    rdi,0x40
    0x2728254: jmp    1e5af70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2728250";
}
// XP2 pending 0x2728260
void GameCore::Cache::District::Instance::Update(const GameCore::District::Instance * pkDistrict, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2728260: push   r15
    0x2728262: push   r14
    0x2728264: push   rbx
    0x2728265: sub    rsp,0x60
    0x2728269: mov    r14,rsi
    0x272826c: mov    rbx,rdi
    0x272826f: test   ecx,ecx
    0x2728271: je     27282ae
    0x2728273: lea    r15,[rsp+0x48]
    0x2728278: mov    rdi,r15
    0x272827b: call   1f82180 <GameCore::District::Reflection::Constants1::Constants1()@plt>
    0x2728280: lea    rdi,[rsp+0x8]
    0x2728285: call   1ebcaa0 <GameCore::District::Reflection::Variants1::Variants1()@plt>
    0x272828a: mov    rdi,r14
    0x272828d: mov    rsi,r15
    0x2728290: call   1ec8490 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Constants1*)@plt>
    0x2728295: lea    rsi,[rsp+0x8]
    0x272829a: xor    edx,edx
    0x272829c: mov    rdi,r14
    0x272829f: call   1fb4a80 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Variants1*, bool)@plt>
    0x27282a4: lea    rdi,[rsp+0x8]
    0x27282a9: call   1e644d0 <GameCore::District::Reflection::Variants1::~Variants1()@plt>
    0x27282ae: mov    rdi,r14
    0x27282b1: mov    rsi,rbx
    0x27282b4: call   1ec8490 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Constants1*)@plt>
    0x27282b9: add    rbx,0x18
    0x27282bd: xor    edx,edx
    0x27282bf: mov    rdi,r14
    0x27282c2: mov    rsi,rbx
    0x27282c5: call   1fb4a80 <GameCore::Cache::District::Instance::Fill(GameCore::District::Instance const*, GameCore::District::Reflection::Variants1*, bool)@plt>
    0x27282ca: add    rsp,0x60
    0x27282ce: pop    rbx
    0x27282cf: pop    r14
    0x27282d1: pop    r15
    0x27282d3: ret
    0x27282d4: mov    rbx,rax
    0x27282d7: lea    rdi,[rsp+0x8]
    0x27282dc: call   1e644d0 <GameCore::District::Reflection::Variants1::~Variants1()@plt>
    0x27282e1: mov    rdi,rbx
    0x27282e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2728260";
}
// XP2 pending 0x27282f0
void GameCore::Cache::District::Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27282f0: mov    al,BYTE PTR [rsi+0x14]
    0x27282f3: mov    BYTE PTR [rdi+0x10],al
    0x27282f6: movups xmm0,XMMWORD PTR [rsi+0x4]
    0x27282fa: movups XMMWORD PTR [rdi],xmm0
    0x27282fd: add    rsi,0x18
    0x2728301: add    rdi,0x18
    0x2728305: jmp    1e5d180 <GameCore::District::Reflection::Variants1::operator=(GameCore::District::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27282f0";
}
// XP2 pending 0x2781ff0
int GameCore::Cache::District::Instance::GetX() const {
    /* XP2 assembly
    0x2781ff0: mov    eax,DWORD PTR [rdi+0x4]
    0x2781ff3: ret
    */
    throw "TODO: reconstruct 0x2781ff0";
}
// XP2 pending 0x2782000
int GameCore::Cache::District::Instance::GetY() const {
    /* XP2 assembly
    0x2782000: mov    eax,DWORD PTR [rdi+0x8]
    0x2782003: ret
    */
    throw "TODO: reconstruct 0x2782000";
}
// XP2 pending 0x2715cf0
GameCore::PlotCoord GameCore::Cache::District::Instance::GetLocation() const {
    /* XP2 assembly
    0x2715cf0: push   rbx
    0x2715cf1: mov    rbx,rdi
    0x2715cf4: add    rsi,0x4
    0x2715cf8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2715cfd: mov    rax,rbx
    0x2715d00: pop    rbx
    0x2715d01: ret
    */
    throw "TODO: reconstruct 0x2715cf0";
}
// XP2 pending 0x271b360
uint GameCore::Cache::District::Instance::GetID() const {
    /* XP2 assembly
    0x271b360: mov    eax,DWORD PTR [rdi]
    0x271b362: ret
    */
    throw "TODO: reconstruct 0x271b360";
}
// XP2 pending 0x2728750
GameCore::Player::DistrictID GameCore::Cache::District::Instance::GetComponentID() const {
    /* XP2 assembly
    0x2728750: push   rbx
    0x2728751: mov    rbx,rdi
    0x2728754: mov    edx,DWORD PTR [rsi]
    0x2728756: mov    esi,DWORD PTR [rsi+0x18]
    0x2728759: call   1fb84a0 <GameCore::Player::DistrictID::DistrictID(GameCore::PlayerTypes, unsigned int)@plt>
    0x272875e: mov    rax,rbx
    0x2728761: pop    rbx
    0x2728762: ret
    */
    throw "TODO: reconstruct 0x2728750";
}
// XP2 pending 0x2770c50
GameCore::Player::CityID GameCore::Cache::District::Instance::GetCityID() const {
    /* XP2 assembly
    0x2770c50: push   rbx
    0x2770c51: mov    rbx,rdi
    0x2770c54: mov    eax,DWORD PTR [rsi+0x18]
    0x2770c57: mov    edx,DWORD PTR [rsi+0x1c]
    0x2770c5a: mov    esi,eax
    0x2770c5c: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2770c61: mov    rax,rbx
    0x2770c64: pop    rbx
    0x2770c65: ret
    */
    throw "TODO: reconstruct 0x2770c50";
}
// XP2 pending 0x2715cd0
bool GameCore::Cache::District::Instance::IsComplete() const {
    /* XP2 assembly
    0x2715cd0: mov    al,BYTE PTR [rdi+0x34]
    0x2715cd3: ret
    */
    throw "TODO: reconstruct 0x2715cd0";
}
// XP2 pending 0x2770c40
bool GameCore::Cache::District::Instance::IsCityCenter() const {
    /* XP2 assembly
    0x2770c40: mov    al,BYTE PTR [rdi+0x10]
    0x2770c43: ret
    */
    throw "TODO: reconstruct 0x2770c40";
}
// XP2 pending 0x2715ce0
bool GameCore::Cache::District::Instance::IsPillaged() const {
    /* XP2 assembly
    0x2715ce0: mov    al,BYTE PTR [rdi+0x35]
    0x2715ce3: ret
    */
    throw "TODO: reconstruct 0x2715ce0";
}
// XP2 pending 0x27822e0
bool GameCore::Cache::District::Instance::IsUnderSiege() const {
    /* XP2 assembly
    0x27822e0: mov    al,BYTE PTR [rdi+0x36]
    0x27822e3: ret
    */
    throw "TODO: reconstruct 0x27822e0";
}
// XP2 pending 0x2728320
int GameCore::Cache::District::Instance::GetDamage(GameCore::DefenseTypes eDefenseType) const {
    /* XP2 assembly
    0x2728320: cmp    esi,0x6da56a3d
    0x2728326: je     2728339
    0x2728328: mov    eax,0xffffffff
    0x272832d: cmp    esi,0x5e97d629
    0x2728333: jne    272833c
    0x2728335: mov    eax,DWORD PTR [rdi+0x20]
    0x2728338: ret
    0x2728339: mov    eax,DWORD PTR [rdi+0x24]
    0x272833c: ret
    */
    throw "TODO: reconstruct 0x2728320";
}
// XP2 pending 0x2728340
int GameCore::Cache::District::Instance::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    /* XP2 assembly
    0x2728340: push   rbp
    0x2728341: push   rbx
    0x2728342: push   rax
    0x2728343: mov    ebp,esi
    0x2728345: mov    rax,rdi
    0x2728348: mov    rbx,rsp
    0x272834b: mov    rdi,rbx
    0x272834e: mov    rsi,rax
    0x2728351: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2728356: mov    rdi,rbx
    0x2728359: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x272835e: test   rax,rax
    0x2728361: je     272836f
    0x2728363: mov    rdi,rax
    0x2728366: mov    esi,ebp
    0x2728368: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x272836d: jmp    2728374
    0x272836f: mov    eax,0xffffffff
    0x2728374: add    rsp,0x8
    0x2728378: pop    rbx
    0x2728379: pop    rbp
    0x272837a: ret
    */
    throw "TODO: reconstruct 0x2728340";
}
// XP2 pending 0x2728380
GameCore::FixedPoint GameCore::Cache::District::Instance::GetBaseDefenseStrength() const {
    /* XP2 assembly
    0x2728380: push   r14
    0x2728382: push   rbx
    0x2728383: push   rax
    0x2728384: mov    rbx,rdi
    0x2728387: mov    r14,rsp
    0x272838a: mov    rdi,r14
    0x272838d: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2728392: mov    rdi,r14
    0x2728395: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x272839a: test   rax,rax
    0x272839d: je     27283ac
    0x272839f: mov    rdi,rbx
    0x27283a2: mov    rsi,rax
    0x27283a5: call   1f1bca0 <GameCore::District::Instance::GetBaseDefenseStrength() const@plt>
    0x27283aa: jmp    27283b9
    0x27283ac: mov    esi,0xffffffff
    0x27283b1: mov    rdi,rbx
    0x27283b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27283b9: mov    rax,rbx
    0x27283bc: add    rsp,0x8
    0x27283c0: pop    rbx
    0x27283c1: pop    r14
    0x27283c3: ret
    */
    throw "TODO: reconstruct 0x2728380";
}
// XP2 pending 0x27283d0
GameCore::FixedPoint GameCore::Cache::District::Instance::GetDefenseStrength() const {
    /* XP2 assembly
    0x27283d0: push   r14
    0x27283d2: push   rbx
    0x27283d3: push   rax
    0x27283d4: mov    rbx,rdi
    0x27283d7: mov    r14,rsp
    0x27283da: mov    rdi,r14
    0x27283dd: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x27283e2: mov    rdi,r14
    0x27283e5: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x27283ea: test   rax,rax
    0x27283ed: je     27283fe
    0x27283ef: xor    edx,edx
    0x27283f1: mov    rdi,rbx
    0x27283f4: mov    rsi,rax
    0x27283f7: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x27283fc: jmp    272840b
    0x27283fe: mov    esi,0xffffffff
    0x2728403: mov    rdi,rbx
    0x2728406: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x272840b: mov    rax,rbx
    0x272840e: add    rsp,0x8
    0x2728412: pop    rbx
    0x2728413: pop    r14
    0x2728415: ret
    */
    throw "TODO: reconstruct 0x27283d0";
}
// XP2 pending 0x2728420
GameCore::FixedPoint GameCore::Cache::District::Instance::GetAttackStrength() const {
    /* XP2 assembly
    0x2728420: push   r14
    0x2728422: push   rbx
    0x2728423: push   rax
    0x2728424: mov    rbx,rdi
    0x2728427: mov    r14,rsp
    0x272842a: mov    rdi,r14
    0x272842d: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2728432: mov    rdi,r14
    0x2728435: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x272843a: test   rax,rax
    0x272843d: je     272844e
    0x272843f: xor    edx,edx
    0x2728441: mov    rdi,rbx
    0x2728444: mov    rsi,rax
    0x2728447: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x272844c: jmp    272845b
    0x272844e: mov    esi,0xffffffff
    0x2728453: mov    rdi,rbx
    0x2728456: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x272845b: mov    rax,rbx
    0x272845e: add    rsp,0x8
    0x2728462: pop    rbx
    0x2728463: pop    r14
    0x2728465: ret
    */
    throw "TODO: reconstruct 0x2728420";
}
// XP2 pending 0x2728470
bool GameCore::Cache::District::Instance::CanAttack() const {
    /* XP2 assembly
    0x2728470: push   rbx
    0x2728471: sub    rsp,0x10
    0x2728475: mov    rax,rdi
    0x2728478: lea    rbx,[rsp+0x8]
    0x272847d: mov    rdi,rbx
    0x2728480: mov    rsi,rax
    0x2728483: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x2728488: mov    rdi,rbx
    0x272848b: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2728490: test   rax,rax
    0x2728493: je     272849f
    0x2728495: mov    rdi,rax
    0x2728498: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x272849d: jmp    27284a1
    0x272849f: xor    eax,eax
    0x27284a1: add    rsp,0x10
    0x27284a5: pop    rbx
    0x27284a6: ret
    */
    throw "TODO: reconstruct 0x2728470";
}
// XP2 pending 0x2728610
int GameCore::Cache::District::Instance::GetAirUnitCount() const {
    /* XP2 assembly
    0x2728610: add    rdi,0x40
    0x2728614: jmp    1ea3d70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2728610";
}
// XP2 pending 0x2728620
bool GameCore::Cache::District::Instance::GetAirUnits(GameCore::Cache::District::Instance::ComponentIDArray & kUnitList) {
    /* XP2 assembly
    0x2728620: push   rbp
    0x2728621: push   r15
    0x2728623: push   r14
    0x2728625: push   r13
    0x2728627: push   r12
    0x2728629: push   rbx
    0x272862a: push   rax
    0x272862b: mov    r14,rsi
    0x272862e: mov    r15,rdi
    0x2728631: lea    r12,[r15+0x40]
    0x2728635: mov    rdi,r12
    0x2728638: call   1f8e450 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x272863d: mov    rbx,rax
    0x2728640: mov    rdi,r12
    0x2728643: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2728648: cmp    rbx,rax
    0x272864b: je     27286e5
    0x2728651: mov    r13,rsp
    0x2728654: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2728660: mov    rdi,rbx
    0x2728663: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2728668: cmp    eax,0x1
    0x272866b: jne    27286d0
    0x272866d: mov    rdi,r15
    0x2728670: call   1fb8b78 <GameCore::Cache::District::Instance::GetOwner() const@plt>
    0x2728675: mov    edi,eax
    0x2728677: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x272867c: mov    rdi,rax
    0x272867f: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2728684: mov    rbp,rax
    0x2728687: mov    rdi,rbx
    0x272868a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x272868f: mov    rdi,rbp
    0x2728692: mov    esi,eax
    0x2728694: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2728699: mov    rbp,rax
    0x272869c: test   rbp,rbp
    0x272869f: je     27286d0
    0x27286a1: mov    rdi,rbp
    0x27286a4: call   1fb9138 <GameCore::Cache::Unit::Instance::IsDelayedDeath() const@plt>
    0x27286a9: test   al,al
    0x27286ab: jne    27286d0
    0x27286ad: mov    rdi,rbp
    0x27286b0: call   1e561f0 <GameCore::Cache::Unit::Instance::GetDomain() const@plt>
    0x27286b5: cmp    eax,0x1
    0x27286b8: jne    27286d0
    0x27286ba: mov    rdi,r13
    0x27286bd: mov    rsi,rbp
    0x27286c0: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27286c5: mov    rdi,r14
    0x27286c8: mov    rsi,r13
    0x27286cb: call   1e419d0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::ComponentID&&)@plt>
    0x27286d0: add    rbx,0x8
    0x27286d4: mov    rdi,r12
    0x27286d7: call   1fa8980 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27286dc: cmp    rbx,rax
    0x27286df: jne    2728660
    0x27286e5: mov    rdi,r14
    0x27286e8: call   1ea3d70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27286ed: test   eax,eax
    0x27286ef: setne  al
    0x27286f2: add    rsp,0x8
    0x27286f6: pop    rbx
    0x27286f7: pop    r12
    0x27286f9: pop    r13
    0x27286fb: pop    r14
    0x27286fd: pop    r15
    0x27286ff: pop    rbp
    0x2728700: ret
    */
    throw "TODO: reconstruct 0x2728620";
}
// XP2 pending 0x2728710
int GameCore::Cache::District::Instance::GetAirSlots() const {
    /* XP2 assembly
    0x2728710: mov    eax,DWORD PTR [rdi+0x38]
    0x2728713: ret
    */
    throw "TODO: reconstruct 0x2728710";
}
// XP2 pending 0x27284b0
GameCore::FixedPoint GameCore::Cache::District::Instance::GetYield(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x27284b0: push   rbp
    0x27284b1: push   r14
    0x27284b3: push   rbx
    0x27284b4: sub    rsp,0x10
    0x27284b8: mov    r14d,edx
    0x27284bb: mov    rbx,rdi
    0x27284be: lea    rbp,[rsp+0x8]
    0x27284c3: mov    rdi,rbp
    0x27284c6: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x27284cb: mov    rdi,rbp
    0x27284ce: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x27284d3: test   rax,rax
    0x27284d6: je     27284ea
    0x27284d8: mov    rdi,rax
    0x27284db: mov    esi,r14d
    0x27284de: call   1fb9358 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x27284e3: mov    rdi,rbx
    0x27284e6: mov    esi,eax
    0x27284e8: jmp    27284f2
    0x27284ea: mov    esi,0xffffffff
    0x27284ef: mov    rdi,rbx
    0x27284f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27284f7: mov    rax,rbx
    0x27284fa: add    rsp,0x10
    0x27284fe: pop    rbx
    0x27284ff: pop    r14
    0x2728501: pop    rbp
    0x2728502: ret
    */
    throw "TODO: reconstruct 0x27284b0";
}
// XP2 pending 0x2728510
GameCore::FixedPoint GameCore::Cache::District::Instance::GetAdjacencyYield(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2728510: push   rbp
    0x2728511: push   r14
    0x2728513: push   rbx
    0x2728514: sub    rsp,0x10
    0x2728518: mov    r14d,edx
    0x272851b: mov    rbx,rdi
    0x272851e: lea    rbp,[rsp+0x8]
    0x2728523: mov    rdi,rbp
    0x2728526: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x272852b: mov    rdi,rbp
    0x272852e: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2728533: test   rax,rax
    0x2728536: je     272854f
    0x2728538: mov    edx,0x1
    0x272853d: mov    rdi,rax
    0x2728540: mov    esi,r14d
    0x2728543: call   1f653e0 <GameCore::District::Instance::GetAdjacencyYield(GameCore::YieldTypes, bool) const@plt>
    0x2728548: mov    rdi,rbx
    0x272854b: mov    esi,eax
    0x272854d: jmp    2728557
    0x272854f: mov    esi,0xffffffff
    0x2728554: mov    rdi,rbx
    0x2728557: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x272855c: mov    rax,rbx
    0x272855f: add    rsp,0x10
    0x2728563: pop    rbx
    0x2728564: pop    r14
    0x2728566: pop    rbp
    0x2728567: ret
    */
    throw "TODO: reconstruct 0x2728510";
}
// XP2 pending 0x2728570
GameCore::FixedPoint GameCore::Cache::District::Instance::GetBaseYield(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2728570: push   rbp
    0x2728571: push   r14
    0x2728573: push   rbx
    0x2728574: sub    rsp,0x10
    0x2728578: mov    r14d,edx
    0x272857b: mov    rbx,rdi
    0x272857e: lea    rbp,[rsp+0x8]
    0x2728583: mov    rdi,rbp
    0x2728586: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x272858b: mov    rdi,rbp
    0x272858e: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2728593: test   rax,rax
    0x2728596: je     27285aa
    0x2728598: mov    rdi,rax
    0x272859b: mov    esi,r14d
    0x272859e: call   1f59ab0 <GameCore::District::Instance::GetBaseYield(GameCore::YieldTypes) const@plt>
    0x27285a3: mov    rdi,rbx
    0x27285a6: mov    esi,eax
    0x27285a8: jmp    27285b2
    0x27285aa: mov    esi,0xffffffff
    0x27285af: mov    rdi,rbx
    0x27285b2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27285b7: mov    rax,rbx
    0x27285ba: add    rsp,0x10
    0x27285be: pop    rbx
    0x27285bf: pop    r14
    0x27285c1: pop    rbp
    0x27285c2: ret
    */
    throw "TODO: reconstruct 0x2728570";
}
// XP2 pending 0x27285d0
int GameCore::Cache::District::Instance::GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x27285d0: push   rbp
    0x27285d1: push   rbx
    0x27285d2: push   rax
    0x27285d3: mov    ebp,esi
    0x27285d5: mov    rax,rdi
    0x27285d8: mov    rbx,rsp
    0x27285db: mov    rdi,rbx
    0x27285de: mov    rsi,rax
    0x27285e1: call   1f74100 <GameCore::Cache::District::Instance::GetComponentID() const@plt>
    0x27285e6: mov    rdi,rbx
    0x27285e9: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x27285ee: test   rax,rax
    0x27285f1: je     27285ff
    0x27285f3: mov    rdi,rax
    0x27285f6: mov    esi,ebp
    0x27285f8: call   1f37140 <GameCore::District::Instance::GetYieldIncludingBuildings(GameCore::YieldTypes) const@plt>
    0x27285fd: jmp    2728604
    0x27285ff: mov    eax,0xffffffff
    0x2728604: add    rsp,0x8
    0x2728608: pop    rbx
    0x2728609: pop    rbp
    0x272860a: ret
    */
    throw "TODO: reconstruct 0x27285d0";
}
// XP2 pending 0x2715cc0
GameCore::DistrictTypes GameCore::Cache::District::Instance::GetType() const {
    /* XP2 assembly
    0x2715cc0: mov    eax,DWORD PTR [rdi+0xc]
    0x2715cc3: ret
    */
    throw "TODO: reconstruct 0x2715cc0";
}
// XP2 pending 0x2728310
GameCore::PlayerTypes GameCore::Cache::District::Instance::GetOwner() const {
    /* XP2 assembly
    0x2728310: mov    eax,DWORD PTR [rdi+0x18]
    0x2728313: ret
    */
    throw "TODO: reconstruct 0x2728310";
}
// XP2 pending 0x277ebe0
int GameCore::Cache::District::Instance::GetExtraRegionalRange() const {
    /* XP2 assembly
    0x277ebe0: mov    eax,DWORD PTR [rdi+0x2c]
    0x277ebe3: ret
    */
    throw "TODO: reconstruct 0x277ebe0";
}
// XP2 pending 0x27822d0
int GameCore::Cache::District::Instance::GetExtraRegionalEntertainment() const {
    /* XP2 assembly
    0x27822d0: mov    eax,DWORD PTR [rdi+0x30]
    0x27822d3: ret
    */
    throw "TODO: reconstruct 0x27822d0";
}
// XP2 pending 0x2728150
void GameCore::Cache::District::Instance::Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2728150: push   rbx
    0x2728151: mov    rbx,rsi
    0x2728154: mov    eax,DWORD PTR [rdi+0xa8]
    0x272815a: mov    DWORD PTR [rbx],eax
    0x272815c: mov    rax,QWORD PTR [rdi+0xc8]
    0x2728163: mov    QWORD PTR [rbx+0x4],rax
    0x2728167: mov    eax,DWORD PTR [rdi+0xf8]
    0x272816d: mov    DWORD PTR [rbx+0xc],eax
    0x2728170: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2728175: mov    esi,DWORD PTR [rbx+0xc]
    0x2728178: mov    rdi,rax
    0x272817b: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2728180: mov    rdi,rax
    0x2728183: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x2728188: cmp    eax,0x8a32007d
    0x272818d: sete   BYTE PTR [rbx+0x10]
    0x2728191: pop    rbx
    0x2728192: ret
    */
    throw "TODO: reconstruct 0x2728150";
}
// XP2 pending 0x27281a0
void GameCore::Cache::District::Instance::Fill(const GameCore::District::Instance * pkDistrict, GameCore::District::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27281a0: push   r14
    0x27281a2: push   rbx
    0x27281a3: push   rax
    0x27281a4: mov    rbx,rsi
    0x27281a7: mov    r14,rdi
    0x27281aa: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x27281af: mov    DWORD PTR [rbx],eax
    0x27281b1: mov    eax,DWORD PTR [r14+0xe0]
    0x27281b8: mov    DWORD PTR [rbx+0x4],eax
    0x27281bb: mov    eax,DWORD PTR [r14+0x320]
    0x27281c2: mov    DWORD PTR [rbx+0x8],eax
    0x27281c5: mov    eax,DWORD PTR [r14+0x338]
    0x27281cc: mov    DWORD PTR [rbx+0xc],eax
    0x27281cf: mov    eax,DWORD PTR [r14+0x368]
    0x27281d6: mov    DWORD PTR [rbx+0x10],eax
    0x27281d9: mov    eax,DWORD PTR [r14+0x278]
    0x27281e0: mov    DWORD PTR [rbx+0x14],eax
    0x27281e3: mov    eax,DWORD PTR [r14+0x290]
    0x27281ea: mov    DWORD PTR [rbx+0x18],eax
    0x27281ed: mov    al,BYTE PTR [r14+0x400]
    0x27281f4: mov    BYTE PTR [rbx+0x1c],al
    0x27281f7: mov    al,BYTE PTR [r14+0x448]
    0x27281fe: mov    BYTE PTR [rbx+0x1e],al
    0x2728201: mov    rdi,r14
    0x2728204: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x2728209: mov    rdi,r14
    0x272820c: call   1fb8d68 <GameCore::District::Instance::IsPillaged() const@plt>
    0x2728211: mov    BYTE PTR [rbx+0x1d],al
    0x2728214: mov    rdi,r14
    0x2728217: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x272821c: mov    BYTE PTR [rbx+0x1c],al
    0x272821f: mov    rdi,r14
    0x2728222: call   1e16fc0 <GameCore::District::Instance::GetAirSlots() const@plt>
    0x2728227: mov    DWORD PTR [rbx+0x20],eax
    0x272822a: add    rbx,0x28
    0x272822e: mov    rdi,rbx
    0x2728231: call   1e5af70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2728236: mov    rdi,r14
    0x2728239: mov    rsi,rbx
    0x272823c: add    rsp,0x8
    0x2728240: pop    rbx
    0x2728241: pop    r14
    0x2728243: jmp    1e14570 <GameCore::District::Instance::GetAirUnits(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    */
    throw "TODO: reconstruct 0x27281a0";
}
#endif // XP2 scaffold
