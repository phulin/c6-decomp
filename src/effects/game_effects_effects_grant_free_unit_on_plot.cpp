
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitOnPlot
// XP2 pending 0x24345e0
GameEffects::Effects::GrantFreeUnitOnPlot::~GrantFreeUnitOnPlot() {
    /* XP2 assembly
    0x24345e0: push   rbx
    0x24345e1: mov    rbx,rdi
    0x24345e4: mov    rax,QWORD PTR [rip+0x16e2d25]        # 3b17310 <vtable for GameEffects::Effects::GrantFreeUnitOnPlot+0xceb98>
    0x24345eb: add    rax,0x10
    0x24345ef: mov    QWORD PTR [rbx],rax
    0x24345f2: lea    rdi,[rbx+0x10]
    0x24345f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24345fb: mov    rdi,rbx
    0x24345fe: pop    rbx
    0x24345ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24345e0";
}
// XP2 pending 0x2434610
GameEffects::Effects::GrantFreeUnitOnPlot::~GrantFreeUnitOnPlot() {
    /* XP2 assembly
    0x2434610: push   rbx
    0x2434611: mov    rbx,rdi
    0x2434614: call   1f10560 <GameEffects::Effects::GrantFreeUnitOnPlot::~GrantFreeUnitOnPlot()@plt>
    0x2434619: mov    rdi,rbx
    0x243461c: pop    rbx
    0x243461d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434610";
}
// XP2 pending 0x24e8710
GameEffects::Effects::GrantFreeUnitOnPlot::GrantFreeUnitOnPlot() {
    /* XP2 assembly
    0x24e8710: push   rbx
    0x24e8711: mov    rbx,rdi
    0x24e8714: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24e8719: mov    rax,QWORD PTR [rip+0x162ebf0]        # 3b17310 <vtable for GameEffects::Effects::GrantFreeUnitOnPlot+0xceb98>
    0x24e8720: add    rax,0x10
    0x24e8724: mov    QWORD PTR [rbx],rax
    0x24e8727: xorps  xmm0,xmm0
    0x24e872a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24e872e: pop    rbx
    0x24e872f: ret
    */
    throw "TODO: reconstruct 0x24e8710";
}
// XP2 pending 0x236b530
const char * GameEffects::Effects::GrantFreeUnitOnPlot::GetTypeName() {
    /* XP2 assembly
    0x236b530: lea    rax,[rip+0xb2fa77]        # 2e9afae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x587e>
    0x236b537: ret
    */
    throw "TODO: reconstruct 0x236b530";
}
// XP2 pending 0x236b540
void GameEffects::Effects::GrantFreeUnitOnPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b540: ret
    */
    throw "TODO: reconstruct 0x236b540";
}
// XP2 pending 0x236b550
bool GameEffects::Effects::GrantFreeUnitOnPlot::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x236b550: push   r14
    0x236b552: push   rbx
    0x236b553: sub    rsp,0x68
    0x236b557: mov    r14,rsi
    0x236b55a: mov    rbx,rdi
    0x236b55d: lea    rdi,[rsp+0x48]
    0x236b562: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x236b567: lea    rsi,[rip+0xb9e50c]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236b56e: lea    rdi,[rsp+0x38]
    0x236b573: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236b578: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x236b57d: mov    rsi,QWORD PTR [rsp+0x38]
    0x236b582: mov    rdx,QWORD PTR [rsp+0x40]
    0x236b587: lea    rdi,[rsp+0x48]
    0x236b58c: mov    r8d,0xffffffff
    0x236b592: mov    rcx,rax
    0x236b595: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x236b59a: mov    DWORD PTR [rbx+0x8],eax
    0x236b59d: lea    rsi,[rip+0xb2f9f6]        # 2e9af9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586a>
    0x236b5a4: lea    rdi,[rsp+0x28]
    0x236b5a9: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236b5ae: mov    rsi,QWORD PTR [rsp+0x28]
    0x236b5b3: mov    rdx,QWORD PTR [rsp+0x30]
    0x236b5b8: lea    rdi,[rsp+0x48]
    0x236b5bd: mov    ecx,0x1
    0x236b5c2: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x236b5c7: mov    BYTE PTR [rbx+0xc],al
    0x236b5ca: lea    rsi,[rip+0xb2f9fc]        # 2e9afcd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x589d>
    0x236b5d1: lea    rdi,[rsp+0x18]
    0x236b5d6: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236b5db: mov    rsi,QWORD PTR [rsp+0x18]
    0x236b5e0: mov    rdx,QWORD PTR [rsp+0x20]
    0x236b5e5: lea    rdi,[rsp+0x48]
    0x236b5ea: xor    ecx,ecx
    0x236b5ec: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x236b5f1: mov    BYTE PTR [rbx+0xd],al
    0x236b5f4: mov    rax,QWORD PTR [r14+0x18]
    0x236b5f8: mov    QWORD PTR [rsp+0x8],rax
    0x236b5fd: mov    rcx,QWORD PTR [r14+0x20]
    0x236b601: mov    QWORD PTR [rsp+0x10],rcx
    0x236b606: test   rcx,rcx
    0x236b609: je     236b614
    0x236b60b: lock add QWORD PTR [rcx+0x8],0x1
    0x236b614: mov    rcx,QWORD PTR [rbx+0x10]
    0x236b618: mov    QWORD PTR [rsp+0x8],rcx
    0x236b61d: mov    QWORD PTR [rbx+0x10],rax
    0x236b621: mov    rax,QWORD PTR [rsp+0x10]
    0x236b626: mov    rcx,QWORD PTR [rbx+0x18]
    0x236b62a: mov    QWORD PTR [rsp+0x10],rcx
    0x236b62f: mov    QWORD PTR [rbx+0x18],rax
    0x236b633: lea    rdi,[rsp+0x8]
    0x236b638: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x236b63d: lea    rdi,[rsp+0x48]
    0x236b642: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236b647: mov    al,0x1
    0x236b649: add    rsp,0x68
    0x236b64d: pop    rbx
    0x236b64e: pop    r14
    0x236b650: ret
    0x236b651: mov    rbx,rax
    0x236b654: lea    rdi,[rsp+0x48]
    0x236b659: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236b65e: mov    rdi,rbx
    0x236b661: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236b550";
}
// XP2 pending 0x236b670
bool GameEffects::Effects::GrantFreeUnitOnPlot::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x236b670: push   rbp
    0x236b671: push   r15
    0x236b673: push   r14
    0x236b675: push   r13
    0x236b677: push   r12
    0x236b679: push   rbx
    0x236b67a: sub    rsp,0x88
    0x236b681: mov    rbp,rsi
    0x236b684: mov    r13,rdi
    0x236b687: mov    rdi,QWORD PTR [r13+0x10]
    0x236b68b: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x236b690: mov    rbx,rax
    0x236b693: mov    rdi,QWORD PTR [rbp+0x0]
    0x236b697: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x236b69c: mov    r12,rax
    0x236b69f: xor    r15d,r15d
    0x236b6a2: test   rbx,rbx
    0x236b6a5: je     236b940
    0x236b6ab: test   r12,r12
    0x236b6ae: je     236b940
    0x236b6b4: mov    rax,QWORD PTR [rbx]
    0x236b6b7: mov    rdi,rbx
    0x236b6ba: call   QWORD PTR [rax+0x8]
    0x236b6bd: test   rax,rax
    0x236b6c0: je     236b6eb
    0x236b6c2: cmp    BYTE PTR [r13+0xc],0x0
    0x236b6c7: je     236b6f3
    0x236b6c9: mov    rax,QWORD PTR [rbx]
    0x236b6cc: mov    rdi,rbx
    0x236b6cf: call   QWORD PTR [rax+0x8]
    0x236b6d2: mov    rdi,rax
    0x236b6d5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x236b6da: mov    esi,DWORD PTR [r13+0x8]
    0x236b6de: mov    rdi,rax
    0x236b6e1: call   1e77590 <GameCore::Player::Units::GetBuildUnit(GameCore::UnitTypes) const@plt>
    0x236b6e6: mov    r14d,eax
    0x236b6e9: jmp    236b6f7
    0x236b6eb: xor    r15d,r15d
    0x236b6ee: jmp    236b940
    0x236b6f3: mov    r14d,DWORD PTR [r13+0x8]
    0x236b6f7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x236b6fc: mov    esi,DWORD PTR [r13+0x8]
    0x236b700: mov    rdi,rax
    0x236b703: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x236b708: mov    rbp,rax
    0x236b70b: mov    rax,QWORD PTR [r12]
    0x236b70f: lea    r15,[rsp+0x8]
    0x236b714: mov    rdi,r15
    0x236b717: mov    rsi,r12
    0x236b71a: call   QWORD PTR [rax+0x10]
    0x236b71d: mov    rdi,r15
    0x236b720: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x236b725: mov    r15b,0x1
    0x236b728: test   rbp,rbp
    0x236b72b: je     236b940
    0x236b731: test   al,al
    0x236b733: je     236b940
    0x236b739: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x236b73e: mov    rbp,rax
    0x236b741: mov    rax,QWORD PTR [rbp+0x0]
    0x236b745: mov    rax,QWORD PTR [rax+0x58]
    0x236b749: mov    QWORD PTR [rsp+0x10],rax
    0x236b74e: mov    rax,QWORD PTR [rbx]
    0x236b751: mov    rdi,rbx
    0x236b754: call   QWORD PTR [rax]
    0x236b756: mov    rbx,rax
    0x236b759: mov    rax,QWORD PTR [r12]
    0x236b75d: lea    rdi,[rsp+0x18]
    0x236b762: mov    rsi,r12
    0x236b765: call   QWORD PTR [rax+0x10]
    0x236b768: mov    rdi,rbp
    0x236b76b: mov    rsi,rbx
    0x236b76e: mov    edx,r14d
    0x236b771: lea    rcx,[rsp+0x18]
    0x236b776: call   QWORD PTR [rsp+0x10]
    0x236b77a: mov    r14,rax
    0x236b77d: test   r14,r14
    0x236b780: je     236b940
    0x236b786: cmp    BYTE PTR [r13+0xd],0x0
    0x236b78b: je     236b919
    0x236b791: lea    r13,[rsp+0x8]
    0x236b796: mov    rdi,r13
    0x236b799: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x236b79e: mov    rdi,r14
    0x236b7a1: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x236b7a6: mov    rbp,rax
    0x236b7a9: mov    rax,QWORD PTR [r12]
    0x236b7ad: mov    rbx,rsp
    0x236b7b0: mov    rdi,rbx
    0x236b7b3: mov    rsi,r12
    0x236b7b6: call   QWORD PTR [rax+0x10]
    0x236b7b9: mov    QWORD PTR [rsp+0x70],0x0
    0x236b7c2: lea    r9,[rsp+0x50]
    0x236b7c7: mov    edx,0x10
    0x236b7cc: mov    r8d,0x7fffffff
    0x236b7d2: mov    rdi,rbp
    0x236b7d5: mov    rsi,rbx
    0x236b7d8: mov    rcx,r13
    0x236b7db: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x236b7e0: mov    ebx,eax
    0x236b7e2: lea    rdi,[rsp+0x50]
    0x236b7e7: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x236b7ec: cmp    ebx,0x2
    0x236b7ef: jne    236b812
    0x236b7f1: mov    rdi,r14
    0x236b7f4: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x236b7f9: lea    rsi,[rsp+0x8]
    0x236b7fe: mov    edx,0x1
    0x236b803: xor    ecx,ecx
    0x236b805: mov    rdi,rax
    0x236b808: call   1f06230 <GameCore::Unit::Placement::Set(GameCore::Formation::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x236b80d: jmp    236b919
    0x236b812: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x236b817: mov    rcx,QWORD PTR [rax]
    0x236b81a: mov    rdi,rax
    0x236b81d: call   QWORD PTR [rcx+0xc0]
    0x236b823: mov    rbx,rax
    0x236b826: mov    rdi,r14
    0x236b829: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x236b82e: mov    rbp,rax
    0x236b831: mov    rdi,r14
    0x236b834: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x236b839: mov    rdi,rbx
    0x236b83c: mov    rsi,rbp
    0x236b83f: mov    edx,eax
    0x236b841: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x236b846: mov    r13,rax
    0x236b849: mov    rdi,r13
    0x236b84c: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x236b851: mov    rbp,rax
    0x236b854: mov    rdi,r13
    0x236b857: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x236b85c: cmp    rbp,rax
    0x236b85f: je     236b919
    0x236b865: mov    r15,r14
    0x236b868: xor    r14d,r14d
    0x236b86b: nop    DWORD PTR [rax+rax*1+0x0]
    0x236b870: mov    rdi,rbp
    0x236b873: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x236b878: mov    ebx,eax
    0x236b87a: mov    rdi,r15
    0x236b87d: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x236b882: xor    ecx,ecx
    0x236b884: cmp    ebx,eax
    0x236b886: sete   cl
    0x236b889: add    r14d,ecx
    0x236b88c: add    rbp,0x8
    0x236b890: mov    rdi,r13
    0x236b893: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x236b898: cmp    rbp,rax
    0x236b89b: jne    236b870
    0x236b89d: cmp    r14d,0x1
    0x236b8a1: mov    r14,r15
    0x236b8a4: mov    r15b,0x1
    0x236b8a7: jbe    236b919
    0x236b8a9: mov    rax,QWORD PTR [r12]
    0x236b8ad: mov    rbx,rsp
    0x236b8b0: mov    rdi,rbx
    0x236b8b3: mov    rsi,r12
    0x236b8b6: call   QWORD PTR [rax+0x10]
    0x236b8b9: mov    QWORD PTR [rsp+0x40],0x0
    0x236b8c2: lea    r8,[rsp+0x20]
    0x236b8c7: mov    edx,0x3
    0x236b8cc: mov    ecx,0x1
    0x236b8d1: mov    rdi,r14
    0x236b8d4: mov    rsi,rbx
    0x236b8d7: call   1fa2940 <GameCore::Unit::Placement::FindAlternateLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, bool, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x236b8dc: mov    rbx,rax
    0x236b8df: lea    rdi,[rsp+0x20]
    0x236b8e4: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x236b8e9: test   rbx,rbx
    0x236b8ec: je     236b919
    0x236b8ee: mov    rdi,r14
    0x236b8f1: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x236b8f6: mov    rbp,rax
    0x236b8f9: mov    r12,rsp
    0x236b8fc: mov    rdi,r12
    0x236b8ff: mov    rsi,rbx
    0x236b902: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x236b907: mov    edx,0x1
    0x236b90c: xor    ecx,ecx
    0x236b90e: mov    rdi,rbp
    0x236b911: mov    rsi,r12
    0x236b914: jmp    236b808
    0x236b919: mov    rdi,r14
    0x236b91c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x236b921: mov    rdi,rax
    0x236b924: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x236b929: test   al,al
    0x236b92b: jne    236b940
    0x236b92d: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x236b932: mov    rcx,QWORD PTR [rax]
    0x236b935: xor    edx,edx
    0x236b937: mov    rdi,rax
    0x236b93a: mov    rsi,r14
    0x236b93d: call   QWORD PTR [rcx+0x70]
    0x236b940: mov    eax,r15d
    0x236b943: add    rsp,0x88
    0x236b94a: pop    rbx
    0x236b94b: pop    r12
    0x236b94d: pop    r13
    0x236b94f: pop    r14
    0x236b951: pop    r15
    0x236b953: pop    rbp
    0x236b954: ret
    0x236b955: mov    rbx,rax
    0x236b958: lea    rdi,[rsp+0x20]
    0x236b95d: jmp    236b967
    0x236b95f: mov    rbx,rax
    0x236b962: lea    rdi,[rsp+0x50]
    0x236b967: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x236b96c: mov    rdi,rbx
    0x236b96f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236b670";
}
// XP2 pending 0x236b980
bool GameEffects::Effects::GrantFreeUnitOnPlot::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    /* XP2 assembly
    0x236b980: xor    eax,eax
    0x236b982: ret
    */
    throw "TODO: reconstruct 0x236b980";
}
// XP2 pending 0x236b990
bool GameEffects::Effects::GrantFreeUnitOnPlot::SupportsRemove() const {
    /* XP2 assembly
    0x236b990: xor    eax,eax
    0x236b992: ret
    */
    throw "TODO: reconstruct 0x236b990";
}
#endif // XP2 scaffold
