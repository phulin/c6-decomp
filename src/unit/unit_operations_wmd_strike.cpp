
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WMDStrike
// XP2 pending 0x2db9f70
GameCore::Unit::Operations::WMDStrike::~WMDStrike() {
    /* XP2 assembly
    0x2db9f70: push   rbx
    0x2db9f71: mov    rbx,rdi
    0x2db9f74: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db9f79: mov    rdi,rbx
    0x2db9f7c: pop    rbx
    0x2db9f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db9f70";
}
// XP2 pending 0x2db93b0
void GameCore::Unit::Operations::WMDStrike::Register() {
    /* XP2 assembly
    0x2db93b0: push   r14
    0x2db93b2: push   rbx
    0x2db93b3: push   rax
    0x2db93b4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db93b9: mov    rbx,rax
    0x2db93bc: mov    rax,QWORD PTR [rbx]
    0x2db93bf: mov    r14,QWORD PTR [rax+0xb8]
    0x2db93c6: call   1f71800 <GameCore::Unit::Operations::WMDStrike::Create()@plt>
    0x2db93cb: mov    rdi,rbx
    0x2db93ce: mov    rsi,rax
    0x2db93d1: mov    rax,r14
    0x2db93d4: add    rsp,0x8
    0x2db93d8: pop    rbx
    0x2db93d9: pop    r14
    0x2db93db: jmp    rax
    */
    throw "TODO: reconstruct 0x2db93b0";
}
// XP2 pending 0x2db93e0
GameCore::Unit::Operations::WMDStrike * GameCore::Unit::Operations::WMDStrike::Create() {
    /* XP2 assembly
    0x2db93e0: push   rbx
    0x2db93e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2db93e6: lea    rdx,[rip+0x1df7f8]        # 2f98be5 <typeinfo name for GameCore::Unit::Operations::Upgrade+0x25>
    0x2db93ed: mov    edi,0x10
    0x2db93f2: mov    ecx,0x22
    0x2db93f7: mov    r8d,0x33
    0x2db93fd: xor    r9d,r9d
    0x2db9400: mov    esi,eax
    0x2db9402: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2db9407: mov    rbx,rax
    0x2db940a: mov    rdi,rbx
    0x2db940d: call   1ecf820 <GameCore::Unit::Operations::WMDStrike::WMDStrike()@plt>
    0x2db9412: mov    rax,rbx
    0x2db9415: pop    rbx
    0x2db9416: ret
    */
    throw "TODO: reconstruct 0x2db93e0";
}
// XP2 pending 0x2db9e00
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::WMDStrike::GetOperationHash() {
    /* XP2 assembly
    0x2db9e00: mov    eax,0x98eca9ea
    0x2db9e05: ret
    */
    throw "TODO: reconstruct 0x2db9e00";
}
// XP2 pending 0x2db9420
GameCore::UnitOperationTypes GameCore::Unit::Operations::WMDStrike::GetOperationType() {
    /* XP2 assembly
    0x2db9420: push   r14
    0x2db9422: push   rbx
    0x2db9423: push   rax
    0x2db9424: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2db9429: mov    rbx,rax
    0x2db942c: mov    rax,QWORD PTR [rbx]
    0x2db942f: mov    r14,QWORD PTR [rax+0xa0]
    0x2db9436: call   1ec8600 <GameCore::Unit::Operations::WMDStrike::GetOperationHash()@plt>
    0x2db943b: mov    rdi,rbx
    0x2db943e: mov    esi,eax
    0x2db9440: mov    rax,r14
    0x2db9443: add    rsp,0x8
    0x2db9447: pop    rbx
    0x2db9448: pop    r14
    0x2db944a: jmp    rax
    */
    throw "TODO: reconstruct 0x2db9420";
}
// XP2 pending 0x2db95c0
GameCore::Unit::Operations::WMDStrike::WMDStrike() {
    /* XP2 assembly
    0x2db95c0: push   rbx
    0x2db95c1: mov    rbx,rdi
    0x2db95c4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2db95c9: mov    rax,QWORD PTR [rip+0xd56930]        # 3b0ff00 <vtable for GameCore::Unit::Operations::WMDStrike+0xdde0>
    0x2db95d0: add    rax,0x10
    0x2db95d4: mov    QWORD PTR [rbx],rax
    0x2db95d7: call   1ec8600 <GameCore::Unit::Operations::WMDStrike::GetOperationHash()@plt>
    0x2db95dc: mov    DWORD PTR [rbx+0xc],eax
    0x2db95df: pop    rbx
    0x2db95e0: ret
    */
    throw "TODO: reconstruct 0x2db95c0";
}
// XP2 pending 0x2db95f0
bool GameCore::Unit::Operations::WMDStrike::Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData) {
    /* XP2 assembly
    0x2db95f0: push   rbp
    0x2db95f1: push   r15
    0x2db95f3: push   r14
    0x2db95f5: push   r12
    0x2db95f7: push   rbx
    0x2db95f8: sub    rsp,0x10
    0x2db95fc: mov    r14,rcx
    0x2db95ff: mov    rbx,rdx
    0x2db9602: mov    r15,rsi
    0x2db9605: mov    rbp,rdi
    0x2db9608: mov    rax,QWORD PTR [rbp+0x0]
    0x2db960c: mov    rsi,QWORD PTR [rbx+0x8]
    0x2db9610: call   QWORD PTR [rax+0x90]
    0x2db9616: mov    r12d,DWORD PTR [rax+0x14]
    0x2db961a: mov    rax,QWORD PTR [rbp+0x0]
    0x2db961e: mov    rsi,QWORD PTR [rbx+0x8]
    0x2db9622: mov    rdi,rbp
    0x2db9625: call   QWORD PTR [rax+0x90]
    0x2db962b: lea    rsi,[rax+0xc]
    0x2db962f: lea    rbx,[rsp+0x8]
    0x2db9634: mov    rdi,rbx
    0x2db9637: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2db963c: mov    rdi,r15
    0x2db963f: mov    rsi,rbx
    0x2db9642: mov    edx,r12d
    0x2db9645: call   1ea77a0 <GameCore::Combat::Manager::WMDStrikeInto(GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::WMDTypes)@plt>
    0x2db964a: mov    BYTE PTR [r14+0x10],0x1
    0x2db964f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2db9654: mov    rdi,rax
    0x2db9657: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2db965c: mov    rbp,rax
    0x2db965f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2db9664: lea    rbp,[rbp+0x15c0]
    0x2db966b: mov    rcx,QWORD PTR [rax]
    0x2db966e: mov    rdi,rax
    0x2db9671: mov    rsi,rbx
    0x2db9674: call   QWORD PTR [rcx+0x78]
    0x2db9677: mov    rdi,rbp
    0x2db967a: mov    rsi,r15
    0x2db967d: mov    rdx,rax
    0x2db9680: mov    ecx,r12d
    0x2db9683: call   1edabc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes)@plt>
    0x2db9688: xor    eax,eax
    0x2db968a: add    rsp,0x10
    0x2db968e: pop    rbx
    0x2db968f: pop    r12
    0x2db9691: pop    r14
    0x2db9693: pop    r15
    0x2db9695: pop    rbp
    0x2db9696: ret
    */
    throw "TODO: reconstruct 0x2db95f0";
}
// XP2 pending 0x2db96a0
bool GameCore::Unit::Operations::WMDStrike::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2db96a0: push   rbp
    0x2db96a1: push   r15
    0x2db96a3: push   r14
    0x2db96a5: push   r13
    0x2db96a7: push   r12
    0x2db96a9: push   rbx
    0x2db96aa: sub    rsp,0x1e8
    0x2db96b1: mov    r15,r9
    0x2db96b4: mov    ebp,r8d
    0x2db96b7: mov    r13,rdx
    0x2db96ba: mov    r12,rsi
    0x2db96bd: mov    r14,rdi
    0x2db96c0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2db96c5: mov    rdi,rax
    0x2db96c8: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2db96cd: test   r12,r12
    0x2db96d0: je     2db9840
    0x2db96d6: mov    rdi,r12
    0x2db96d9: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2db96de: test   al,al
    0x2db96e0: je     2db9840
    0x2db96e6: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2db96eb: xor    edx,edx
    0x2db96ed: mov    rdi,rax
    0x2db96f0: mov    rsi,r12
    0x2db96f3: call   1e17b80 <GameCore::Rules::Combat::Instance::CanUseWMD(GameCore::Unit::Instance const*, GameCore::Combat::Results*)@plt>
    0x2db96f8: mov    ebx,eax
    0x2db96fa: test   bl,bl
    0x2db96fc: je     2db9842
    0x2db9702: test   bpl,bpl
    0x2db9705: jne    2db9842
    0x2db970b: mov    rsi,QWORD PTR [r13+0x8]
    0x2db970f: test   rsi,rsi
    0x2db9712: je     2db9840
    0x2db9718: mov    rax,QWORD PTR [r14]
    0x2db971b: mov    rdi,r14
    0x2db971e: call   QWORD PTR [rax+0x90]
    0x2db9724: mov    ebx,DWORD PTR [rax+0x14]
    0x2db9727: cmp    ebx,0xffffffff
    0x2db972a: je     2db9840
    0x2db9730: mov    rdi,r12
    0x2db9733: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db9738: mov    ebp,eax
    0x2db973a: cmp    ebp,0xffffffff
    0x2db973d: je     2db9840
    0x2db9743: mov    edi,ebp
    0x2db9745: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db974a: mov    rdi,rax
    0x2db974d: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x2db9752: mov    rdi,rax
    0x2db9755: mov    esi,ebx
    0x2db9757: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x2db975c: test   eax,eax
    0x2db975e: jle    2db97d9
    0x2db9760: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2db9765: xor    edx,edx
    0x2db9767: xor    ecx,ecx
    0x2db9769: mov    rdi,rax
    0x2db976c: mov    rsi,r12
    0x2db976f: call   1f1d700 <GameCore::Rules::Combat::Instance::CanDeployWMD(GameCore::Unit::Instance const*, int, GameCore::Combat::Results*)@plt>
    0x2db9774: test   al,al
    0x2db9776: je     2db9807
    0x2db977c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2db9781: mov    QWORD PTR [rsp+0x58],rax
    0x2db9786: mov    rdi,r12
    0x2db9789: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2db978e: lea    rdi,[rsp+0x50]
    0x2db9793: mov    rsi,rax
    0x2db9796: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2db979b: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2db97a0: mov    rdi,rax
    0x2db97a3: mov    esi,ebx
    0x2db97a5: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x2db97aa: mov    QWORD PTR [rsp+0x38],rax
    0x2db97af: mov    rdi,rax
    0x2db97b2: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x2db97b7: mov    DWORD PTR [rsp+0x44],eax
    0x2db97bb: mov    rdi,r12
    0x2db97be: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2db97c3: cmp    eax,0x1
    0x2db97c6: jne    2db9856
    0x2db97cc: mov    rdi,r12
    0x2db97cf: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2db97d4: jmp    2db9860
    0x2db97d9: test   r15,r15
    0x2db97dc: je     2db9840
    0x2db97de: lea    rsi,[rip+0x15ef8d]        # 2f18772 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0x102>
    0x2db97e5: lea    rbx,[rsp+0xc0]
    0x2db97ed: mov    rdi,rbx
    0x2db97f0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db97f5: mov    esi,0x87150719
    0x2db97fa: mov    rdi,r15
    0x2db97fd: mov    rdx,rbx
    0x2db9800: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2db9805: jmp    2db9833
    0x2db9807: test   r15,r15
    0x2db980a: je     2db9840
    0x2db980c: lea    rsi,[rip+0x1df467]        # 2f98c7a <typeinfo name for GameCore::Unit::Operations::Upgrade+0xba>
    0x2db9813: lea    rbx,[rsp+0xc0]
    0x2db981b: mov    rdi,rbx
    0x2db981e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db9823: mov    esi,0x87150719
    0x2db9828: mov    rdi,r15
    0x2db982b: mov    rdx,rbx
    0x2db982e: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2db9833: lea    rdi,[rsp+0xc0]
    0x2db983b: call   1e2f960 <Localization::String::~String()@plt>
    0x2db9840: xor    ebx,ebx
    0x2db9842: mov    eax,ebx
    0x2db9844: add    rsp,0x1e8
    0x2db984b: pop    rbx
    0x2db984c: pop    r12
    0x2db984e: pop    r13
    0x2db9850: pop    r14
    0x2db9852: pop    r15
    0x2db9854: pop    rbp
    0x2db9855: ret
    0x2db9856: mov    rdi,QWORD PTR [rsp+0x38]
    0x2db985b: call   1ed8690 <GameCore::Definition::WMD::GetICBMStrikeRange() const@plt>
    0x2db9860: mov    r12d,eax
    0x2db9863: mov    edi,ebp
    0x2db9865: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2db986a: mov    QWORD PTR [rsp+0x38],rax
    0x2db986f: mov    rax,QWORD PTR [r14]
    0x2db9872: mov    rsi,QWORD PTR [r13+0x8]
    0x2db9876: mov    rdi,r14
    0x2db9879: call   QWORD PTR [rax+0x90]
    0x2db987f: lea    rsi,[rax+0xc]
    0x2db9883: lea    rbp,[rsp+0x48]
    0x2db9888: mov    rdi,rbp
    0x2db988b: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2db9890: mov    rdi,QWORD PTR [r13+0x8]
    0x2db9894: call   1e50a90 <GameCore::SharedParameters::Instance::GetModifiers() const@plt>
    0x2db9899: mov    rdi,rbp
    0x2db989c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2db98a1: test   al,al
    0x2db98a3: je     2db992b
    0x2db98a9: lea    rsi,[rsp+0x50]
    0x2db98ae: lea    rdx,[rsp+0x48]
    0x2db98b3: mov    rbp,QWORD PTR [rsp+0x58]
    0x2db98b8: mov    rdi,rbp
    0x2db98bb: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2db98c0: cmp    eax,r12d
    0x2db98c3: jg     2db9840
    0x2db98c9: cmp    eax,DWORD PTR [rsp+0x44]
    0x2db98cd: jle    2db9840
    0x2db98d3: lea    rsi,[rsp+0x48]
    0x2db98d8: mov    rdi,QWORD PTR [rsp+0x38]
    0x2db98dd: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2db98e2: test   al,al
    0x2db98e4: je     2db9840
    0x2db98ea: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x2db98ef: mov    r14,rax
    0x2db98f2: mov    rdi,QWORD PTR [rsp+0x38]
    0x2db98f7: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2db98fc: mov    r15d,eax
    0x2db98ff: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9903: lea    rsi,[rsp+0x48]
    0x2db9908: mov    rdi,rbp
    0x2db990b: call   QWORD PTR [rax+0x78]
    0x2db990e: mov    rdi,r14
    0x2db9911: mov    esi,r15d
    0x2db9914: mov    edx,ebx
    0x2db9916: mov    rcx,rax
    0x2db9919: call   1f1a300 <GameCore::Rules::Combat::Instance::CanWMDStrikePlot(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)@plt>
    0x2db991e: test   al,al
    0x2db9920: je     2db9840
    0x2db9926: jmp    2db9a1d
    0x2db992b: test   r15,r15
    0x2db992e: mov    r13,QWORD PTR [rsp+0x58]
    0x2db9933: je     2db9a1d
    0x2db9939: mov    ebp,DWORD PTR [rsp+0x44]
    0x2db993d: add    ebp,0x1
    0x2db9940: lea    r14,[rsp+0xc0]
    0x2db9948: mov    rdi,r14
    0x2db994b: call   1faf1c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::Vector()@plt>
    0x2db9950: mov    QWORD PTR [rsp+0x60],r14
    0x2db9955: mov    QWORD PTR [rsp+0x68],r13
    0x2db995a: mov    DWORD PTR [rsp+0x70],r12d
    0x2db995f: mov    DWORD PTR [rsp+0x74],ebp
    0x2db9963: lea    rax,[rsp+0x50]
    0x2db9968: mov    QWORD PTR [rsp+0x78],rax
    0x2db996d: mov    rax,QWORD PTR [rsp+0x38]
    0x2db9972: mov    QWORD PTR [rsp+0x80],rax
    0x2db997a: mov    DWORD PTR [rsp+0x88],ebx
    0x2db9981: movups xmm0,XMMWORD PTR [rsp+0x60]
    0x2db9986: movups xmm1,XMMWORD PTR [rsp+0x70]
    0x2db998b: movups xmm2,XMMWORD PTR [rsp+0x80]
    0x2db9993: movups XMMWORD PTR [rsp+0x20],xmm2
    0x2db9998: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2db999d: movups XMMWORD PTR [rsp],xmm0
    0x2db99a1: lea    rdi,[rsp+0x90]
    0x2db99a9: call   2db9a80 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Operations::WMDStrike::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Operations::Operation const&, GameCore::Map::Plot::Instance const*, bool, Data::TypedVariantMap*) const::$_0, void>(GameCore::Unit::Operations::WMDStrike::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Operations::Operation const&, GameCore::Map::Plot::Instance const*, bool, Data::TypedVariantMap*) const::$_0)>
    0x2db99ae: lea    rsi,[rsp+0x50]
    0x2db99b3: lea    rcx,[rsp+0x90]
    0x2db99bb: mov    rdi,r13
    0x2db99be: mov    edx,r12d
    0x2db99c1: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2db99c6: lea    rdi,[rsp+0x90]
    0x2db99ce: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2db99d3: lea    rdi,[rsp+0xc0]
    0x2db99db: call   1e79940 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::size() const@plt>
    0x2db99e0: test   eax,eax
    0x2db99e2: je     2db9a24
    0x2db99e4: mov    rax,QWORD PTR [r15]
    0x2db99e7: mov    r14,QWORD PTR [rax+0xf0]
    0x2db99ee: lea    rbx,[rsp+0xc0]
    0x2db99f6: mov    rdi,rbx
    0x2db99f9: call   1f79420 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::front()@plt>
    0x2db99fe: mov    rbp,rax
    0x2db9a01: mov    rdi,rbx
    0x2db9a04: call   1e79940 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::size() const@plt>
    0x2db9a09: mov    bl,0x1
    0x2db9a0b: mov    esi,0x7341ab55
    0x2db9a10: mov    rdi,r15
    0x2db9a13: mov    rdx,rbp
    0x2db9a16: mov    ecx,eax
    0x2db9a18: call   r14
    0x2db9a1b: jmp    2db9a26
    0x2db9a1d: mov    bl,0x1
    0x2db9a1f: jmp    2db9842
    0x2db9a24: xor    ebx,ebx
    0x2db9a26: lea    rdi,[rsp+0xc0]
    0x2db9a2e: call   1e87760 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::~Vector()@plt>
    0x2db9a33: jmp    2db9842
    0x2db9a38: mov    rbx,rax
    0x2db9a3b: lea    rdi,[rsp+0x90]
    0x2db9a43: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2db9a48: jmp    2db9a4d
    0x2db9a4a: mov    rbx,rax
    0x2db9a4d: lea    rdi,[rsp+0xc0]
    0x2db9a55: call   1e87760 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 64u, 51u, 0u> >::~Vector()@plt>
    0x2db9a5a: mov    rdi,rbx
    0x2db9a5d: call   1f76d40 <_Unwind_Resume@plt>
    0x2db9a62: jmp    2db9a64
    0x2db9a64: mov    rbx,rax
    0x2db9a67: lea    rdi,[rsp+0xc0]
    0x2db9a6f: call   1e2f960 <Localization::String::~String()@plt>
    0x2db9a74: mov    rdi,rbx
    0x2db9a77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db96a0";
}
// XP2 pending 0x2db9bc0
GameCore::SharedParameters::InstanceRef GameCore::Unit::Operations::WMDStrike::MakeParameters() const {
    /* XP2 assembly
    0x2db9bc0: push   rbp
    0x2db9bc1: push   r14
    0x2db9bc3: push   rbx
    0x2db9bc4: mov    rbx,rdi
    0x2db9bc7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2db9bcc: mov    r14d,eax
    0x2db9bcf: lea    rdx,[rip+0x1df00f]        # 2f98be5 <typeinfo name for GameCore::Unit::Operations::Upgrade+0x25>
    0x2db9bd6: mov    edi,0x18
    0x2db9bdb: mov    ecx,0x11c
    0x2db9be0: mov    r8d,0x33
    0x2db9be6: xor    r9d,r9d
    0x2db9be9: mov    esi,r14d
    0x2db9bec: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2db9bf1: mov    rbp,rax
    0x2db9bf4: xorps  xmm0,xmm0
    0x2db9bf7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2db9bfb: mov    QWORD PTR [rbp+0x10],0x0
    0x2db9c03: mov    rdi,rbp
    0x2db9c06: call   1eef360 <GameCore::Unit::Operations::WMDStrike::ClassParameters::ClassParameters()@plt>
    0x2db9c0b: xor    edx,edx
    0x2db9c0d: mov    rdi,rbx
    0x2db9c10: mov    rsi,rbp
    0x2db9c13: call   1f3c310 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Operations::WMDStrike::ClassParameters>(GameCore::Unit::Operations::WMDStrike::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Operations::WMDStrike::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2db9c18: mov    rax,rbx
    0x2db9c1b: pop    rbx
    0x2db9c1c: pop    r14
    0x2db9c1e: pop    rbp
    0x2db9c1f: ret
    0x2db9c20: mov    rbx,rax
    0x2db9c23: lea    rdx,[rip+0x1defbb]        # 2f98be5 <typeinfo name for GameCore::Unit::Operations::Upgrade+0x25>
    0x2db9c2a: mov    ecx,0x11c
    0x2db9c2f: mov    r8d,0x33
    0x2db9c35: xor    r9d,r9d
    0x2db9c38: mov    rdi,rbp
    0x2db9c3b: mov    esi,r14d
    0x2db9c3e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2db9c43: mov    rdi,rbx
    0x2db9c46: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db9bc0";
}
// XP2 pending 0x2db9f90
GameCore::Unit::Operations::WMDStrike::ClassParameters * GameCore::Unit::Operations::WMDStrike::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2db9f90: mov    rax,rsi
    0x2db9f93: ret
    */
    throw "TODO: reconstruct 0x2db9f90";
}
// XP2 pending 0x2db9fa0
const GameCore::Unit::Operations::WMDStrike::ClassParameters * GameCore::Unit::Operations::WMDStrike::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2db9fa0: mov    rax,rsi
    0x2db9fa3: ret
    */
    throw "TODO: reconstruct 0x2db9fa0";
}
// XP2 pending 0x2db9ad0
bool GameCore::Unit::Operations::WMDStrike::MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2db9ad0: push   rbp
    0x2db9ad1: push   r15
    0x2db9ad3: push   r14
    0x2db9ad5: push   r13
    0x2db9ad7: push   r12
    0x2db9ad9: push   rbx
    0x2db9ada: sub    rsp,0x28
    0x2db9ade: mov    r13,rdx
    0x2db9ae1: mov    r15,rsi
    0x2db9ae4: mov    r14d,edi
    0x2db9ae7: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2db9aec: mov    rbp,rax
    0x2db9aef: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9af3: mov    rbx,QWORD PTR [rax+0x98]
    0x2db9afa: call   1ec8600 <GameCore::Unit::Operations::WMDStrike::GetOperationHash()@plt>
    0x2db9aff: mov    rdi,rbp
    0x2db9b02: mov    esi,eax
    0x2db9b04: call   rbx
    0x2db9b06: mov    rbp,rax
    0x2db9b09: test   rbp,rbp
    0x2db9b0c: je     2db9ba3
    0x2db9b12: mov    rdi,rbp
    0x2db9b15: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2db9b1a: mov    DWORD PTR [r13+0x0],eax
    0x2db9b1e: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b22: mov    r12,rsp
    0x2db9b25: mov    rdi,r12
    0x2db9b28: mov    rsi,rbp
    0x2db9b2b: call   QWORD PTR [rax+0x80]
    0x2db9b31: mov    rax,QWORD PTR [rsp]
    0x2db9b35: mov    rcx,QWORD PTR [rsp+0x8]
    0x2db9b3a: xorps  xmm0,xmm0
    0x2db9b3d: movaps XMMWORD PTR [rsp],xmm0
    0x2db9b41: mov    rdx,QWORD PTR [r13+0x8]
    0x2db9b45: mov    QWORD PTR [rsp+0x18],rdx
    0x2db9b4a: mov    QWORD PTR [r13+0x8],rax
    0x2db9b4e: mov    rax,QWORD PTR [r13+0x10]
    0x2db9b52: mov    QWORD PTR [rsp+0x20],rax
    0x2db9b57: mov    QWORD PTR [r13+0x10],rcx
    0x2db9b5b: lea    rdi,[rsp+0x18]
    0x2db9b60: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2db9b65: mov    rdi,r12
    0x2db9b68: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2db9b6d: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b71: mov    rsi,QWORD PTR [r13+0x8]
    0x2db9b75: mov    rdi,rbp
    0x2db9b78: call   QWORD PTR [rax+0x88]
    0x2db9b7e: lea    rdi,[rax+0xc]
    0x2db9b82: mov    rsi,r15
    0x2db9b85: call   1eb8300 <GameCore::SharedParameters::Location0::SetAsLocation0(GameCore::PlotCoord const&)@plt>
    0x2db9b8a: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b8e: mov    rsi,QWORD PTR [r13+0x8]
    0x2db9b92: mov    rdi,rbp
    0x2db9b95: call   QWORD PTR [rax+0x88]
    0x2db9b9b: mov    DWORD PTR [rax+0x14],r14d
    0x2db9b9f: mov    al,0x1
    0x2db9ba1: jmp    2db9ba5
    0x2db9ba3: xor    eax,eax
    0x2db9ba5: add    rsp,0x28
    0x2db9ba9: pop    rbx
    0x2db9baa: pop    r12
    0x2db9bac: pop    r13
    0x2db9bae: pop    r14
    0x2db9bb0: pop    r15
    0x2db9bb2: pop    rbp
    0x2db9bb3: ret
    */
    throw "TODO: reconstruct 0x2db9ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WMDStrike::ClassParameters
// XP2 pending 0x2db9eb0
GameCore::Unit::Operations::WMDStrike::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2db9eb0: push   rbx
    0x2db9eb1: mov    rbx,rdi
    0x2db9eb4: lea    rdi,[rbx+0xc]
    0x2db9eb8: call   1faf990 <GameCore::SharedParameters::Location0::Location0()@plt>
    0x2db9ebd: mov    rdi,rbx
    0x2db9ec0: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2db9ec5: mov    rax,QWORD PTR [rip+0xd5640c]        # 3b102d8 <vtable for GameCore::Unit::Operations::WMDStrike::ClassParameters+0xe0e0>
    0x2db9ecc: add    rax,0x10
    0x2db9ed0: mov    QWORD PTR [rbx],rax
    0x2db9ed3: pop    rbx
    0x2db9ed4: ret
    */
    throw "TODO: reconstruct 0x2db9eb0";
}
// XP2 pending 0x2db9f50
GameCore::Unit::Operations::WMDStrike::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2db9f50: push   rbx
    0x2db9f51: mov    rbx,rdi
    0x2db9f54: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2db9f59: mov    rdi,rbx
    0x2db9f5c: pop    rbx
    0x2db9f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db9f50";
}
// XP2 pending 0x2db94a0
bool GameCore::Unit::Operations::WMDStrike::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2db94a0: push   r14
    0x2db94a2: push   rbx
    0x2db94a3: push   rax
    0x2db94a4: mov    rbx,rsi
    0x2db94a7: mov    r14,rdi
    0x2db94aa: lea    rsi,[rsp+0x4]
    0x2db94af: mov    rdi,rbx
    0x2db94b2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2db94b7: lea    rsi,[r14+0x8]
    0x2db94bb: mov    rdi,rbx
    0x2db94be: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2db94c3: lea    rsi,[r14+0x14]
    0x2db94c7: mov    rdi,rbx
    0x2db94ca: call   1e9f1f0 <Serialization::operator>>(Serialization::IStream&, GameCore::WMDTypes&)@plt>
    0x2db94cf: lea    rsi,[r14+0xc]
    0x2db94d3: mov    rdi,rbx
    0x2db94d6: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x2db94db: mov    al,0x1
    0x2db94dd: add    rsp,0x8
    0x2db94e1: pop    rbx
    0x2db94e2: pop    r14
    0x2db94e4: ret
    */
    throw "TODO: reconstruct 0x2db94a0";
}
// XP2 pending 0x2db9450
bool GameCore::Unit::Operations::WMDStrike::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2db9450: push   r14
    0x2db9452: push   rbx
    0x2db9453: push   rax
    0x2db9454: mov    rbx,rsi
    0x2db9457: mov    r14,rdi
    0x2db945a: lea    rsi,[rip+0x1df84f]        # 2f98cb0 <GameCore::Unit::Operations::CurrentVersion>
    0x2db9461: mov    rdi,rbx
    0x2db9464: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2db9469: lea    rsi,[r14+0x8]
    0x2db946d: mov    rdi,rbx
    0x2db9470: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2db9475: lea    rsi,[r14+0x14]
    0x2db9479: mov    rdi,rbx
    0x2db947c: call   1e62180 <Serialization::operator<<(Serialization::OStream&, GameCore::WMDTypes const&)@plt>
    0x2db9481: lea    rsi,[r14+0xc]
    0x2db9485: mov    rdi,rbx
    0x2db9488: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x2db948d: mov    al,0x1
    0x2db948f: add    rsp,0x8
    0x2db9493: pop    rbx
    0x2db9494: pop    r14
    0x2db9496: ret
    */
    throw "TODO: reconstruct 0x2db9450";
}
// XP2 pending 0x2db94f0
bool GameCore::Unit::Operations::WMDStrike::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x2db94f0: push   r14
    0x2db94f2: push   rbx
    0x2db94f3: push   rax
    0x2db94f4: mov    r14,rsi
    0x2db94f7: mov    rbx,rdi
    0x2db94fa: mov    rax,QWORD PTR [r14]
    0x2db94fd: mov    esi,0xdc096efa
    0x2db9502: mov    rdi,r14
    0x2db9505: call   QWORD PTR [rax+0x60]
    0x2db9508: test   rax,rax
    0x2db950b: je     2db951e
    0x2db950d: mov    rdi,rax
    0x2db9510: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x2db9515: mov    edi,DWORD PTR [rax]
    0x2db9517: call   1f15330 <GameCore::Types::GetIndex(GameCore::WMDTypes)@plt>
    0x2db951c: jmp    2db9523
    0x2db951e: mov    eax,0xffffffff
    0x2db9523: mov    DWORD PTR [rbx+0x14],eax
    0x2db9526: add    rbx,0xc
    0x2db952a: mov    esi,0x53777b05
    0x2db952f: mov    edx,0x4a6c4a44
    0x2db9534: mov    rdi,r14
    0x2db9537: mov    rcx,rbx
    0x2db953a: call   1e9e9f0 <GameCore::SharedParameters::SingleLocation::Read(Data::TypedVariantMap const&, unsigned int, unsigned int, GameCore::PlotCoord*)@plt>
    0x2db953f: mov    al,0x1
    0x2db9541: add    rsp,0x8
    0x2db9545: pop    rbx
    0x2db9546: pop    r14
    0x2db9548: ret
    */
    throw "TODO: reconstruct 0x2db94f0";
}
// XP2 pending 0x2db9550
AutoVariableString GameCore::Unit::Operations::WMDStrike::ClassParameters::toString() const {
    /* XP2 assembly
    0x2db9550: push   rbp
    0x2db9551: push   r14
    0x2db9553: push   rbx
    0x2db9554: sub    rsp,0x10
    0x2db9558: mov    rbx,rsi
    0x2db955b: mov    r14,rdi
    0x2db955e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2db9563: mov    esi,0x80
    0x2db9568: mov    rdi,r14
    0x2db956b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2db9570: mov    ebp,DWORD PTR [rbx+0x14]
    0x2db9573: mov    edi,ebp
    0x2db9575: call   1f45850 <GameCore::Types::GetName(GameCore::WMDTypes)@plt>
    0x2db957a: mov    rcx,rax
    0x2db957d: mov    eax,DWORD PTR [rbx+0x8]
    0x2db9580: mov    r8d,DWORD PTR [rbx+0xc]
    0x2db9584: mov    r9d,DWORD PTR [rbx+0x10]
    0x2db9588: mov    DWORD PTR [rsp],eax
    0x2db958b: lea    rsi,[rip+0x1df6b8]        # 2f98c4a <typeinfo name for GameCore::Unit::Operations::Upgrade+0x8a>
    0x2db9592: xor    eax,eax
    0x2db9594: mov    rdi,r14
    0x2db9597: mov    edx,ebp
    0x2db9599: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2db959e: mov    rax,r14
    0x2db95a1: add    rsp,0x10
    0x2db95a5: pop    rbx
    0x2db95a6: pop    r14
    0x2db95a8: pop    rbp
    0x2db95a9: ret
    0x2db95aa: mov    rbx,rax
    0x2db95ad: mov    rdi,r14
    0x2db95b0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2db95b5: mov    rdi,rbx
    0x2db95b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db9550";
}
#endif // XP2 scaffold
