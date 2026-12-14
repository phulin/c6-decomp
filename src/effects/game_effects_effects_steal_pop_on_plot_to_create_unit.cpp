
#if 0 // XP2 scaffold
// GameEffects::Effects::StealPopOnPlotToCreateUnit
// XP2 pending 0x2434d70
GameEffects::Effects::StealPopOnPlotToCreateUnit::~StealPopOnPlotToCreateUnit() {
    /* XP2 assembly
    0x2434d70: push   rbx
    0x2434d71: mov    rbx,rdi
    0x2434d74: mov    rax,QWORD PTR [rip+0x16e05bd]        # 3b15338 <vtable for GameEffects::Effects::StealPopOnPlotToCreateUnit+0xcaa90>
    0x2434d7b: add    rax,0x10
    0x2434d7f: mov    QWORD PTR [rbx],rax
    0x2434d82: lea    rdi,[rbx+0x18]
    0x2434d86: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2434d8b: mov    rdi,rbx
    0x2434d8e: pop    rbx
    0x2434d8f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2434d70";
}
// XP2 pending 0x2434da0
GameEffects::Effects::StealPopOnPlotToCreateUnit::~StealPopOnPlotToCreateUnit() {
    /* XP2 assembly
    0x2434da0: push   rbx
    0x2434da1: mov    rbx,rdi
    0x2434da4: call   1e8b1c0 <GameEffects::Effects::StealPopOnPlotToCreateUnit::~StealPopOnPlotToCreateUnit()@plt>
    0x2434da9: mov    rdi,rbx
    0x2434dac: pop    rbx
    0x2434dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434da0";
}
// XP2 pending 0x24fa6f0
GameEffects::Effects::StealPopOnPlotToCreateUnit::StealPopOnPlotToCreateUnit() {
    /* XP2 assembly
    0x24fa6f0: push   rbx
    0x24fa6f1: mov    rbx,rdi
    0x24fa6f4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24fa6f9: mov    rax,QWORD PTR [rip+0x161ac38]        # 3b15338 <vtable for GameEffects::Effects::StealPopOnPlotToCreateUnit+0xcaa90>
    0x24fa700: add    rax,0x10
    0x24fa704: mov    QWORD PTR [rbx],rax
    0x24fa707: xorps  xmm0,xmm0
    0x24fa70a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x24fa70e: pop    rbx
    0x24fa70f: ret
    */
    throw "TODO: reconstruct 0x24fa6f0";
}
// XP2 pending 0x2371170
const char * GameEffects::Effects::StealPopOnPlotToCreateUnit::GetTypeName() {
    /* XP2 assembly
    0x2371170: lea    rax,[rip+0xb2a6f1]        # 2e9b868 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6138>
    0x2371177: ret
    */
    throw "TODO: reconstruct 0x2371170";
}
// XP2 pending 0x2371180
void GameEffects::Effects::StealPopOnPlotToCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2371180: ret
    */
    throw "TODO: reconstruct 0x2371180";
}
// XP2 pending 0x2371190
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2371190: push   r14
    0x2371192: push   rbx
    0x2371193: sub    rsp,0x78
    0x2371197: mov    r14,rsi
    0x237119a: mov    rbx,rdi
    0x237119d: lea    rdi,[rsp+0x18]
    0x23711a2: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23711a7: lea    rsi,[rip+0xb988cc]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23711ae: lea    rdi,[rsp+0x68]
    0x23711b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23711b8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x23711bd: mov    rsi,QWORD PTR [rsp+0x68]
    0x23711c2: mov    rdx,QWORD PTR [rsp+0x70]
    0x23711c7: lea    rdi,[rsp+0x18]
    0x23711cc: mov    r8d,0xffffffff
    0x23711d2: mov    rcx,rax
    0x23711d5: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x23711da: mov    DWORD PTR [rbx+0x8],eax
    0x23711dd: lea    rsi,[rip+0xb29db6]        # 2e9af9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586a>
    0x23711e4: lea    rdi,[rsp+0x58]
    0x23711e9: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23711ee: mov    rsi,QWORD PTR [rsp+0x58]
    0x23711f3: mov    rdx,QWORD PTR [rsp+0x60]
    0x23711f8: lea    rdi,[rsp+0x18]
    0x23711fd: mov    ecx,0x1
    0x2371202: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2371207: mov    BYTE PTR [rbx+0xc],al
    0x237120a: lea    rsi,[rip+0xb29dbc]        # 2e9afcd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x589d>
    0x2371211: lea    rdi,[rsp+0x48]
    0x2371216: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237121b: mov    rsi,QWORD PTR [rsp+0x48]
    0x2371220: mov    rdx,QWORD PTR [rsp+0x50]
    0x2371225: lea    rdi,[rsp+0x18]
    0x237122a: xor    ecx,ecx
    0x237122c: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x2371231: mov    BYTE PTR [rbx+0xd],al
    0x2371234: lea    rsi,[rip+0xb2797b]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x237123b: lea    rdi,[rsp+0x38]
    0x2371240: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2371245: mov    rdi,rsp
    0x2371248: xor    esi,esi
    0x237124a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237124f: mov    rdx,QWORD PTR [rsp+0x38]
    0x2371254: mov    rcx,QWORD PTR [rsp+0x40]
    0x2371259: lea    rdi,[rsp+0x8]
    0x237125e: lea    rsi,[rsp+0x18]
    0x2371263: mov    r8,rsp
    0x2371266: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237126b: lea    rdi,[rsp+0x8]
    0x2371270: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2371275: mov    DWORD PTR [rbx+0x10],eax
    0x2371278: mov    rax,QWORD PTR [r14+0x18]
    0x237127c: mov    QWORD PTR [rsp+0x8],rax
    0x2371281: mov    rcx,QWORD PTR [r14+0x20]
    0x2371285: mov    QWORD PTR [rsp+0x10],rcx
    0x237128a: test   rcx,rcx
    0x237128d: je     2371298
    0x237128f: lock add QWORD PTR [rcx+0x8],0x1
    0x2371298: mov    rcx,QWORD PTR [rbx+0x18]
    0x237129c: mov    QWORD PTR [rsp+0x8],rcx
    0x23712a1: mov    QWORD PTR [rbx+0x18],rax
    0x23712a5: mov    rax,QWORD PTR [rsp+0x10]
    0x23712aa: mov    rcx,QWORD PTR [rbx+0x20]
    0x23712ae: mov    QWORD PTR [rsp+0x10],rcx
    0x23712b3: mov    QWORD PTR [rbx+0x20],rax
    0x23712b7: lea    rdi,[rsp+0x8]
    0x23712bc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23712c1: lea    rdi,[rsp+0x18]
    0x23712c6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23712cb: mov    al,0x1
    0x23712cd: add    rsp,0x78
    0x23712d1: pop    rbx
    0x23712d2: pop    r14
    0x23712d4: ret
    0x23712d5: jmp    23712d9
    0x23712d7: jmp    23712d9
    0x23712d9: mov    rbx,rax
    0x23712dc: lea    rdi,[rsp+0x18]
    0x23712e1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23712e6: mov    rdi,rbx
    0x23712e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2371190";
}
// XP2 pending 0x23712f0
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x23712f0: push   rbp
    0x23712f1: push   r15
    0x23712f3: push   r14
    0x23712f5: push   r13
    0x23712f7: push   r12
    0x23712f9: push   rbx
    0x23712fa: sub    rsp,0x88
    0x2371301: mov    rbp,rsi
    0x2371304: mov    r14,rdi
    0x2371307: mov    rdi,QWORD PTR [r14+0x18]
    0x237130b: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2371310: mov    rbx,rax
    0x2371313: mov    rdi,QWORD PTR [rbp+0x0]
    0x2371317: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x237131c: mov    r12,rax
    0x237131f: xor    r15d,r15d
    0x2371322: test   rbx,rbx
    0x2371325: je     23714f7
    0x237132b: test   r12,r12
    0x237132e: je     23714f7
    0x2371334: mov    rax,QWORD PTR [rbx]
    0x2371337: mov    rdi,rbx
    0x237133a: call   QWORD PTR [rax+0x8]
    0x237133d: test   rax,rax
    0x2371340: je     23714f4
    0x2371346: cmp    BYTE PTR [r14+0xc],0x0
    0x237134b: je     237136f
    0x237134d: mov    rax,QWORD PTR [rbx]
    0x2371350: mov    rdi,rbx
    0x2371353: call   QWORD PTR [rax+0x8]
    0x2371356: mov    rdi,rax
    0x2371359: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x237135e: mov    esi,DWORD PTR [r14+0x8]
    0x2371362: mov    rdi,rax
    0x2371365: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x237136a: mov    r13d,eax
    0x237136d: jmp    2371373
    0x237136f: mov    r13d,DWORD PTR [r14+0x8]
    0x2371373: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2371378: mov    esi,DWORD PTR [r14+0x8]
    0x237137c: mov    rdi,rax
    0x237137f: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2371384: mov    rbp,rax
    0x2371387: mov    rax,QWORD PTR [r12]
    0x237138b: lea    r15,[rsp+0x8]
    0x2371390: mov    rdi,r15
    0x2371393: mov    rsi,r12
    0x2371396: call   QWORD PTR [rax+0x10]
    0x2371399: mov    rdi,r15
    0x237139c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x23713a1: mov    r15b,0x1
    0x23713a4: test   rbp,rbp
    0x23713a7: je     23714f7
    0x23713ad: test   al,al
    0x23713af: je     23714f7
    0x23713b5: mov    rax,QWORD PTR [r12]
    0x23713b9: mov    rdi,r12
    0x23713bc: call   QWORD PTR [rax]
    0x23713be: test   rax,rax
    0x23713c1: je     23714f4
    0x23713c7: mov    DWORD PTR [rsp],r13d
    0x23713cb: mov    rax,QWORD PTR [r12]
    0x23713cf: mov    rdi,r12
    0x23713d2: call   QWORD PTR [rax]
    0x23713d4: mov    rcx,QWORD PTR [rax]
    0x23713d7: mov    rdi,rax
    0x23713da: call   QWORD PTR [rcx+0x38]
    0x23713dd: lea    rbp,[rsp+0x8]
    0x23713e2: mov    rdi,rbp
    0x23713e5: mov    rsi,rax
    0x23713e8: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x23713ed: mov    rdi,rbp
    0x23713f0: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x23713f5: mov    r13,rax
    0x23713f8: test   r13,r13
    0x23713fb: je     23714f4
    0x2371401: mov    rdi,r13
    0x2371404: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2371409: mov    esi,DWORD PTR [r14+0x10]
    0x237140d: cmp    eax,esi
    0x237140f: jle    23714f4
    0x2371415: neg    esi
    0x2371417: mov    rdi,r13
    0x237141a: call   1fb89e0 <GameCore::City::Instance::ChangePopulation(int)@plt>
    0x237141f: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2371424: mov    rbp,rax
    0x2371427: mov    rax,QWORD PTR [rbp+0x0]
    0x237142b: mov    r13,QWORD PTR [rax+0x58]
    0x237142f: mov    rax,QWORD PTR [rbx]
    0x2371432: mov    rdi,rbx
    0x2371435: call   QWORD PTR [rax]
    0x2371437: mov    rbx,rax
    0x237143a: mov    rax,QWORD PTR [r12]
    0x237143e: lea    rdi,[rsp+0x18]
    0x2371443: mov    rsi,r12
    0x2371446: call   QWORD PTR [rax+0x10]
    0x2371449: mov    rdi,rbp
    0x237144c: mov    rsi,rbx
    0x237144f: mov    edx,DWORD PTR [rsp]
    0x2371452: lea    rcx,[rsp+0x18]
    0x2371457: call   r13
    0x237145a: mov    r13,rax
    0x237145d: test   r13,r13
    0x2371460: je     23714f7
    0x2371466: cmp    BYTE PTR [r14+0xd],0x0
    0x237146b: je     2371614
    0x2371471: lea    r14,[rsp+0x8]
    0x2371476: mov    rdi,r14
    0x2371479: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x237147e: mov    rdi,r13
    0x2371481: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2371486: mov    rbp,rax
    0x2371489: mov    rax,QWORD PTR [r12]
    0x237148d: lea    rbx,[rsp+0x10]
    0x2371492: mov    rdi,rbx
    0x2371495: mov    rsi,r12
    0x2371498: call   QWORD PTR [rax+0x10]
    0x237149b: mov    QWORD PTR [rsp+0x70],0x0
    0x23714a4: lea    r9,[rsp+0x50]
    0x23714a9: mov    edx,0x10
    0x23714ae: mov    r8d,0x7fffffff
    0x23714b4: mov    rdi,rbp
    0x23714b7: mov    rsi,rbx
    0x23714ba: mov    rcx,r14
    0x23714bd: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x23714c2: mov    ebx,eax
    0x23714c4: lea    rdi,[rsp+0x50]
    0x23714c9: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x23714ce: cmp    ebx,0x2
    0x23714d1: jne    237150c
    0x23714d3: mov    rdi,r13
    0x23714d6: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x23714db: lea    rsi,[rsp+0x8]
    0x23714e0: mov    edx,0x1
    0x23714e5: xor    ecx,ecx
    0x23714e7: mov    rdi,rax
    0x23714ea: call   1f06230 <GameCore::Unit::Placement::Set(GameCore::Formation::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x23714ef: jmp    2371614
    0x23714f4: xor    r15d,r15d
    0x23714f7: mov    eax,r15d
    0x23714fa: add    rsp,0x88
    0x2371501: pop    rbx
    0x2371502: pop    r12
    0x2371504: pop    r13
    0x2371506: pop    r14
    0x2371508: pop    r15
    0x237150a: pop    rbp
    0x237150b: ret
    0x237150c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2371511: mov    rcx,QWORD PTR [rax]
    0x2371514: mov    rdi,rax
    0x2371517: call   QWORD PTR [rcx+0xc0]
    0x237151d: mov    rbx,rax
    0x2371520: mov    rdi,r13
    0x2371523: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2371528: mov    rbp,rax
    0x237152b: mov    rdi,r13
    0x237152e: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2371533: mov    rdi,rbx
    0x2371536: mov    rsi,rbp
    0x2371539: mov    edx,eax
    0x237153b: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2371540: mov    rbx,rax
    0x2371543: mov    rdi,rbx
    0x2371546: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x237154b: mov    rbp,rax
    0x237154e: mov    rdi,rbx
    0x2371551: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2371556: cmp    rbp,rax
    0x2371559: je     2371614
    0x237155f: mov    QWORD PTR [rsp],rbx
    0x2371563: mov    r14,r13
    0x2371566: xor    r13d,r13d
    0x2371569: mov    rdi,rbp
    0x237156c: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2371571: mov    ebx,eax
    0x2371573: mov    rdi,r14
    0x2371576: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x237157b: xor    ecx,ecx
    0x237157d: cmp    ebx,eax
    0x237157f: sete   cl
    0x2371582: add    r13d,ecx
    0x2371585: add    rbp,0x8
    0x2371589: mov    rdi,QWORD PTR [rsp]
    0x237158d: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2371592: cmp    rbp,rax
    0x2371595: jne    2371569
    0x2371597: cmp    r13d,0x1
    0x237159b: mov    r13,r14
    0x237159e: jbe    2371614
    0x23715a0: mov    rax,QWORD PTR [r12]
    0x23715a4: lea    rbx,[rsp+0x10]
    0x23715a9: mov    rdi,rbx
    0x23715ac: mov    rsi,r12
    0x23715af: call   QWORD PTR [rax+0x10]
    0x23715b2: mov    QWORD PTR [rsp+0x40],0x0
    0x23715bb: lea    r8,[rsp+0x20]
    0x23715c0: mov    edx,0x3
    0x23715c5: mov    ecx,0x1
    0x23715ca: mov    rdi,r13
    0x23715cd: mov    rsi,rbx
    0x23715d0: call   1fa2940 <GameCore::Unit::Placement::FindAlternateLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, bool, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x23715d5: mov    rbx,rax
    0x23715d8: lea    rdi,[rsp+0x20]
    0x23715dd: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x23715e2: test   rbx,rbx
    0x23715e5: je     2371614
    0x23715e7: mov    rdi,r13
    0x23715ea: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x23715ef: mov    rbp,rax
    0x23715f2: lea    r14,[rsp+0x10]
    0x23715f7: mov    rdi,r14
    0x23715fa: mov    rsi,rbx
    0x23715fd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2371602: mov    edx,0x1
    0x2371607: xor    ecx,ecx
    0x2371609: mov    rdi,rbp
    0x237160c: mov    rsi,r14
    0x237160f: jmp    23714ea
    0x2371614: mov    rdi,r13
    0x2371617: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x237161c: mov    rdi,rax
    0x237161f: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2371624: test   al,al
    0x2371626: jne    23714f7
    0x237162c: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2371631: mov    rcx,QWORD PTR [rax]
    0x2371634: xor    edx,edx
    0x2371636: mov    rdi,rax
    0x2371639: mov    rsi,r13
    0x237163c: call   QWORD PTR [rcx+0x70]
    0x237163f: jmp    23714f7
    0x2371644: mov    rbx,rax
    0x2371647: lea    rdi,[rsp+0x20]
    0x237164c: jmp    2371656
    0x237164e: mov    rbx,rax
    0x2371651: lea    rdi,[rsp+0x50]
    0x2371656: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x237165b: mov    rdi,rbx
    0x237165e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23712f0";
}
// XP2 pending 0x2371670
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x2371670: xor    eax,eax
    0x2371672: ret
    */
    throw "TODO: reconstruct 0x2371670";
}
// XP2 pending 0x2371680
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::SupportsRemove() const {
    /* XP2 assembly
    0x2371680: xor    eax,eax
    0x2371682: ret
    */
    throw "TODO: reconstruct 0x2371680";
}
#endif // XP2 scaffold
