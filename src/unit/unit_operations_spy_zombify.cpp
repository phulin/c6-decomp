
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyZombify
// XP2 pending 0x2db76b0
GameCore::Unit::Operations::SpyZombify::~SpyZombify() {
    /* XP2 assembly
    0x2db76b0: push   rbx
    0x2db76b1: mov    rbx,rdi
    0x2db76b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db76b9: mov    rdi,rbx
    0x2db76bc: pop    rbx
    0x2db76bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db76b0";
}
// XP2 pending 0x2db63b0
void GameCore::Unit::Operations::SpyZombify::Register() {
    /* XP2 assembly
    0x2db63b0: push   r14
    0x2db63b2: push   rbx
    0x2db63b3: push   rax
    0x2db63b4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db63b9: mov    rbx,rax
    0x2db63bc: mov    rax,QWORD PTR [rbx]
    0x2db63bf: mov    r14,QWORD PTR [rax+0xb8]
    0x2db63c6: call   1eb00d0 <GameCore::Unit::Operations::SpyZombify::Create()@plt>
    0x2db63cb: mov    rdi,rbx
    0x2db63ce: mov    rsi,rax
    0x2db63d1: mov    rax,r14
    0x2db63d4: add    rsp,0x8
    0x2db63d8: pop    rbx
    0x2db63d9: pop    r14
    0x2db63db: jmp    rax
    */
    throw "TODO: reconstruct 0x2db63b0";
}
// XP2 pending 0x2db63e0
GameCore::Unit::Operations::SpyZombify * GameCore::Unit::Operations::SpyZombify::Create() {
    /* XP2 assembly
    0x2db63e0: push   rbp
    0x2db63e1: push   r14
    0x2db63e3: push   rbx
    0x2db63e4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2db63e9: mov    ebp,eax
    0x2db63eb: lea    rdx,[rip+0x1e2427]        # 2f98819 <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x29>
    0x2db63f2: mov    edi,0x10
    0x2db63f7: mov    ecx,0x27
    0x2db63fc: mov    r8d,0x33
    0x2db6402: xor    r9d,r9d
    0x2db6405: mov    esi,ebp
    0x2db6407: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2db640c: mov    rbx,rax
    0x2db640f: mov    rdi,rbx
    0x2db6412: call   1ed1020 <GameCore::Unit::Operations::SpyZombify::SpyZombify()@plt>
    0x2db6417: mov    rax,rbx
    0x2db641a: pop    rbx
    0x2db641b: pop    r14
    0x2db641d: pop    rbp
    0x2db641e: ret
    0x2db641f: mov    r14,rax
    0x2db6422: lea    rdx,[rip+0x1e23f0]        # 2f98819 <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x29>
    0x2db6429: mov    ecx,0x27
    0x2db642e: mov    r8d,0x33
    0x2db6434: xor    r9d,r9d
    0x2db6437: mov    rdi,rbx
    0x2db643a: mov    esi,ebp
    0x2db643c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2db6441: mov    rdi,r14
    0x2db6444: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db63e0";
}
// XP2 pending 0x2db76a0
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::SpyZombify::GetOperationHash() {
    /* XP2 assembly
    0x2db76a0: mov    eax,0x8c676517
    0x2db76a5: ret
    */
    throw "TODO: reconstruct 0x2db76a0";
}
// XP2 pending 0x2db6450
GameCore::UnitOperationTypes GameCore::Unit::Operations::SpyZombify::GetOperationType() {
    /* XP2 assembly
    0x2db6450: push   r14
    0x2db6452: push   rbx
    0x2db6453: push   rax
    0x2db6454: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2db6459: mov    rbx,rax
    0x2db645c: mov    rax,QWORD PTR [rbx]
    0x2db645f: mov    r14,QWORD PTR [rax+0xa0]
    0x2db6466: call   1efbff0 <GameCore::Unit::Operations::SpyZombify::GetOperationHash()@plt>
    0x2db646b: mov    rdi,rbx
    0x2db646e: mov    esi,eax
    0x2db6470: mov    rax,r14
    0x2db6473: add    rsp,0x8
    0x2db6477: pop    rbx
    0x2db6478: pop    r14
    0x2db647a: jmp    rax
    */
    throw "TODO: reconstruct 0x2db6450";
}
// XP2 pending 0x2db6480
GameCore::Unit::Operations::SpyZombify::SpyZombify() {
    /* XP2 assembly
    0x2db6480: push   rbx
    0x2db6481: mov    rbx,rdi
    0x2db6484: call   1e0d240 <GameCore::Unit::Operations::SpyBaseHandler::SpyBaseHandler()@plt>
    0x2db6489: mov    rax,QWORD PTR [rip+0xd565d8]        # 3b0ca68 <vtable for GameCore::Unit::Operations::SpyZombify+0xae68>
    0x2db6490: add    rax,0x10
    0x2db6494: mov    QWORD PTR [rbx],rax
    0x2db6497: call   1efbff0 <GameCore::Unit::Operations::SpyZombify::GetOperationHash()@plt>
    0x2db649c: mov    DWORD PTR [rbx+0xc],eax
    0x2db649f: pop    rbx
    0x2db64a0: ret
    */
    throw "TODO: reconstruct 0x2db6480";
}
// XP2 pending 0x2db64b0
bool GameCore::Unit::Operations::SpyZombify::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2db64b0: push   rbp
    0x2db64b1: push   r15
    0x2db64b3: push   r14
    0x2db64b5: push   r12
    0x2db64b7: push   rbx
    0x2db64b8: sub    rsp,0x230
    0x2db64bf: mov    r14,r9
    0x2db64c2: mov    r12,rcx
    0x2db64c5: mov    rbp,rsi
    0x2db64c8: mov    r15,rdi
    0x2db64cb: test   rbp,rbp
    0x2db64ce: je     2db668d
    0x2db64d4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2db64d9: mov    rbx,rax
    0x2db64dc: mov    rdi,rbp
    0x2db64df: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2db64e4: mov    rdi,rbx
    0x2db64e7: mov    esi,eax
    0x2db64e9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2db64ee: test   rax,rax
    0x2db64f1: je     2db6503
    0x2db64f3: mov    rdi,rax
    0x2db64f6: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2db64fb: test   al,al
    0x2db64fd: je     2db668d
    0x2db6503: mov    rdi,rbp
    0x2db6506: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2db650b: mov    rdi,rax
    0x2db650e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2db6513: test   al,al
    0x2db6515: je     2db668d
    0x2db651b: mov    rdi,r12
    0x2db651e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2db6523: mov    ebx,eax
    0x2db6525: mov    rdi,rbp
    0x2db6528: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db652d: cmp    ebx,eax
    0x2db652f: je     2db668d
    0x2db6535: mov    rdi,r12
    0x2db6538: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2db653d: test   al,al
    0x2db653f: je     2db668d
    0x2db6545: mov    rdi,r12
    0x2db6548: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2db654d: mov    edi,eax
    0x2db654f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db6554: mov    rdi,rax
    0x2db6557: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2db655c: mov    rbx,rax
    0x2db655f: mov    rdi,rbp
    0x2db6562: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db6567: mov    rdi,rbx
    0x2db656a: mov    esi,eax
    0x2db656c: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2db6571: test   al,al
    0x2db6573: jne    2db668d
    0x2db6579: lea    rbx,[rsp+0x8]
    0x2db657e: mov    rdi,rbx
    0x2db6581: mov    rsi,r12
    0x2db6584: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2db6589: mov    rdi,rbx
    0x2db658c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2db6591: test   al,al
    0x2db6593: je     2db668d
    0x2db6599: mov    rax,QWORD PTR [r12]
    0x2db659d: mov    rdi,r12
    0x2db65a0: call   QWORD PTR [rax+0x38]
    0x2db65a3: lea    rbx,[rsp+0x8]
    0x2db65a8: mov    rdi,rbx
    0x2db65ab: mov    rsi,rax
    0x2db65ae: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db65b3: mov    rdi,rbx
    0x2db65b6: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2db65bb: mov    rbx,rax
    0x2db65be: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db65c3: mov    rbp,rax
    0x2db65c6: mov    rax,QWORD PTR [r15]
    0x2db65c9: mov    rdi,r15
    0x2db65cc: call   QWORD PTR [rax+0x10]
    0x2db65cf: mov    rdi,rbp
    0x2db65d2: mov    esi,eax
    0x2db65d4: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db65d9: test   rax,rax
    0x2db65dc: je     2db668d
    0x2db65e2: mov    rdi,rax
    0x2db65e5: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x2db65ea: test   rax,rax
    0x2db65ed: je     2db668d
    0x2db65f3: mov    rdi,rax
    0x2db65f6: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x2db65fb: mov    r15d,eax
    0x2db65fe: mov    bpl,0x1
    0x2db6601: test   r14,r14
    0x2db6604: je     2db668f
    0x2db660a: lea    rdi,[rsp+0x8]
    0x2db660f: call   1ec33b0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::Vector()@plt>
    0x2db6614: mov    rdi,rbx
    0x2db6617: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2db661c: mov    edx,0x1
    0x2db6621: mov    rdi,rax
    0x2db6624: mov    esi,r15d
    0x2db6627: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x2db662c: mov    rdi,rax
    0x2db662f: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x2db6634: mov    rdi,rax
    0x2db6637: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2db663c: mov    DWORD PTR [rsp+0x4],eax
    0x2db6640: lea    rdi,[rsp+0x8]
    0x2db6645: lea    rsi,[rsp+0x4]
    0x2db664a: call   1e891a0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::push_back(unsigned int&&)@plt>
    0x2db664f: mov    rax,QWORD PTR [r14]
    0x2db6652: mov    r12,QWORD PTR [rax+0xf0]
    0x2db6659: lea    r15,[rsp+0x8]
    0x2db665e: mov    rdi,r15
    0x2db6661: call   1f898d0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::begin()@plt>
    0x2db6666: mov    rbx,rax
    0x2db6669: mov    rdi,r15
    0x2db666c: call   1eff200 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::size() const@plt>
    0x2db6671: mov    esi,0x7341ab55
    0x2db6676: mov    rdi,r14
    0x2db6679: mov    rdx,rbx
    0x2db667c: mov    ecx,eax
    0x2db667e: call   r12
    0x2db6681: lea    rdi,[rsp+0x8]
    0x2db6686: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2db668b: jmp    2db668f
    0x2db668d: xor    ebp,ebp
    0x2db668f: mov    eax,ebp
    0x2db6691: add    rsp,0x230
    0x2db6698: pop    rbx
    0x2db6699: pop    r12
    0x2db669b: pop    r14
    0x2db669d: pop    r15
    0x2db669f: pop    rbp
    0x2db66a0: ret
    0x2db66a1: jmp    2db66a3
    0x2db66a3: mov    rbx,rax
    0x2db66a6: lea    rdi,[rsp+0x8]
    0x2db66ab: call   1e157c0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >::~Vector()@plt>
    0x2db66b0: mov    rdi,rbx
    0x2db66b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db64b0";
}
// XP2 pending 0x2db66c0
void GameCore::Unit::Operations::SpyZombify::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2db66c0: push   rbp
    0x2db66c1: push   r15
    0x2db66c3: push   r14
    0x2db66c5: push   r13
    0x2db66c7: push   r12
    0x2db66c9: push   rbx
    0x2db66ca: sub    rsp,0x18
    0x2db66ce: mov    QWORD PTR [rsp],rcx
    0x2db66d2: mov    rbx,rsi
    0x2db66d5: mov    r14,rdi
    0x2db66d8: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db66dd: mov    rbp,rax
    0x2db66e0: mov    rax,QWORD PTR [r14]
    0x2db66e3: mov    rdi,r14
    0x2db66e6: call   QWORD PTR [rax+0x10]
    0x2db66e9: mov    r13d,eax
    0x2db66ec: mov    rax,QWORD PTR [r14]
    0x2db66ef: mov    rdi,r14
    0x2db66f2: call   QWORD PTR [rax+0x10]
    0x2db66f5: mov    rdi,rbp
    0x2db66f8: mov    esi,eax
    0x2db66fa: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db66ff: mov    rdi,rax
    0x2db6702: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x2db6707: mov    r12,rax
    0x2db670a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db670f: mov    rdi,rax
    0x2db6712: mov    esi,r13d
    0x2db6715: mov    rdx,rbx
    0x2db6718: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db671d: mov    r15d,eax
    0x2db6720: mov    rdi,rbx
    0x2db6723: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db6728: mov    rdi,rax
    0x2db672b: mov    esi,r13d
    0x2db672e: call   1ef2940 <GameCore::Unit::Espionage::SetOperation(GameCore::UnitOperationTypes)@plt>
    0x2db6733: mov    rdi,rbx
    0x2db6736: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db673b: mov    rbp,rax
    0x2db673e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2db6743: mov    rdi,rax
    0x2db6746: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2db674b: lea    esi,[rax+r15*1]
    0x2db674f: mov    rdi,rbp
    0x2db6752: call   1eb13b0 <GameCore::Unit::Espionage::SetOperationEndTurn(int)@plt>
    0x2db6757: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db675c: mov    rbp,rax
    0x2db675f: mov    rdi,r12
    0x2db6762: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x2db6767: mov    rdi,rbp
    0x2db676a: mov    rsi,rbx
    0x2db676d: mov    edx,eax
    0x2db676f: call   1ea57d0 <GameCore::Rules::Espionage::Instance::JumpToDistrict(GameCore::Unit::Instance*, GameCore::DistrictTypes)@plt>
    0x2db6774: mov    rdi,rbx
    0x2db6777: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2db677c: mov    rdi,rbx
    0x2db677f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db6784: mov    edi,eax
    0x2db6786: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2db678b: mov    rdi,rax
    0x2db678e: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2db6793: mov    rbp,rax
    0x2db6796: mov    rdi,rbx
    0x2db6799: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db679e: mov    rdi,rax
    0x2db67a1: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2db67a6: mov    rdi,rbp
    0x2db67a9: mov    esi,eax
    0x2db67ab: call   1fb8a38 <GameCore::Player::Diplomacy::RecheckVisibilityOn(GameCore::PlayerTypes)@plt>
    0x2db67b0: mov    rax,QWORD PTR [rsp]
    0x2db67b4: mov    BYTE PTR [rax+0x1],0x1
    0x2db67b8: mov    rax,QWORD PTR [r14]
    0x2db67bb: mov    rdi,r14
    0x2db67be: call   QWORD PTR [rax+0x10]
    0x2db67c1: lea    rdi,[rsp+0x8]
    0x2db67c6: mov    esi,0x3d4006f2
    0x2db67cb: mov    edx,eax
    0x2db67cd: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2db67d2: lea    rbp,[rsp+0x10]
    0x2db67d7: mov    rdi,rbp
    0x2db67da: mov    rsi,rbx
    0x2db67dd: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2db67e2: mov    rdi,QWORD PTR [rsp+0x8]
    0x2db67e7: xor    edx,edx
    0x2db67e9: mov    rsi,rbp
    0x2db67ec: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2db67f1: add    rsp,0x18
    0x2db67f5: pop    rbx
    0x2db67f6: pop    r12
    0x2db67f8: pop    r13
    0x2db67fa: pop    r14
    0x2db67fc: pop    r15
    0x2db67fe: pop    rbp
    0x2db67ff: ret
    */
    throw "TODO: reconstruct 0x2db66c0";
}
// XP2 pending 0x2db6800
bool GameCore::Unit::Operations::SpyZombify::Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData) {
    /* XP2 assembly
    0x2db6800: push   rbx
    0x2db6801: mov    rbx,rcx
    0x2db6804: mov    rdi,rsi
    0x2db6807: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2db680c: mov    BYTE PTR [rbx+0x10],0x0
    0x2db6810: xor    eax,eax
    0x2db6812: pop    rbx
    0x2db6813: ret
    */
    throw "TODO: reconstruct 0x2db6800";
}
// XP2 pending 0x2db6820
bool GameCore::Unit::Operations::SpyZombify::CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData) {
    /* XP2 assembly
    0x2db6820: mov    BYTE PTR [rcx+0x10],0x0
    0x2db6824: mov    al,0x1
    0x2db6826: ret
    */
    throw "TODO: reconstruct 0x2db6820";
}
// XP2 pending 0x2db6830
bool GameCore::Unit::Operations::SpyZombify::TurnStartCheck(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2db6830: push   r15
    0x2db6832: push   r14
    0x2db6834: push   r12
    0x2db6836: push   rbx
    0x2db6837: push   rax
    0x2db6838: mov    r15,rsi
    0x2db683b: mov    r14,rdi
    0x2db683e: test   r15,r15
    0x2db6841: je     2db68e6
    0x2db6847: mov    rdi,r15
    0x2db684a: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db684f: mov    rcx,QWORD PTR [rax]
    0x2db6852: mov    rdi,rax
    0x2db6855: call   QWORD PTR [rcx+0x38]
    0x2db6858: mov    rbx,rsp
    0x2db685b: mov    rdi,rbx
    0x2db685e: mov    rsi,rax
    0x2db6861: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db6866: mov    rdi,rbx
    0x2db6869: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2db686e: mov    rbx,rax
    0x2db6871: test   rbx,rbx
    0x2db6874: je     2db68e6
    0x2db6876: mov    rdi,r15
    0x2db6879: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db687e: mov    edi,eax
    0x2db6880: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db6885: mov    rdi,rax
    0x2db6888: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2db688d: mov    r12,rax
    0x2db6890: mov    rdi,rbx
    0x2db6893: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db6898: mov    rdi,r12
    0x2db689b: mov    esi,eax
    0x2db689d: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x2db68a2: test   al,al
    0x2db68a4: je     2db68c3
    0x2db68a6: mov    rax,QWORD PTR [r14]
    0x2db68a9: mov    rdi,r14
    0x2db68ac: call   QWORD PTR [rax+0x10]
    0x2db68af: mov    ebx,eax
    0x2db68b1: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db68b6: mov    rdi,rax
    0x2db68b9: mov    esi,ebx
    0x2db68bb: mov    rdx,r15
    0x2db68be: call   1ea33c0 <GameCore::Rules::Espionage::Instance::AbortMission(GameCore::UnitOperationTypes, GameCore::Unit::Instance*)@plt>
    0x2db68c3: mov    rdi,r15
    0x2db68c6: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2db68cb: mov    rdi,rax
    0x2db68ce: call   1e694d0 <GameCore::Unit::Espionage::GetOperationEndTurn() const@plt>
    0x2db68d3: mov    ebx,eax
    0x2db68d5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2db68da: mov    rdi,rax
    0x2db68dd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2db68e2: cmp    ebx,eax
    0x2db68e4: jle    2db68ea
    0x2db68e6: xor    eax,eax
    0x2db68e8: jmp    2db68fb
    0x2db68ea: mov    rax,QWORD PTR [r14]
    0x2db68ed: mov    rdi,r14
    0x2db68f0: mov    rsi,r15
    0x2db68f3: call   QWORD PTR [rax+0xc8]
    0x2db68f9: mov    al,0x1
    0x2db68fb: add    rsp,0x8
    0x2db68ff: pop    rbx
    0x2db6900: pop    r12
    0x2db6902: pop    r14
    0x2db6904: pop    r15
    0x2db6906: ret
    */
    throw "TODO: reconstruct 0x2db6830";
}
// XP2 pending 0x2db6910
int GameCore::Unit::Operations::SpyZombify::GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db6910: push   rbp
    0x2db6911: push   rbx
    0x2db6912: push   rax
    0x2db6913: mov    rbx,rsi
    0x2db6916: mov    rax,QWORD PTR [rdi]
    0x2db6919: call   QWORD PTR [rax+0x10]
    0x2db691c: mov    ebp,eax
    0x2db691e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6923: mov    rdi,rax
    0x2db6926: mov    esi,ebp
    0x2db6928: mov    rdx,rbx
    0x2db692b: add    rsp,0x8
    0x2db692f: pop    rbx
    0x2db6930: pop    rbp
    0x2db6931: jmp    1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x2db6910";
}
// XP2 pending 0x2db6940
Localization::String GameCore::Unit::Operations::SpyZombify::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db6940: push   rbp
    0x2db6941: push   r15
    0x2db6943: push   r14
    0x2db6945: push   rbx
    0x2db6946: sub    rsp,0x108
    0x2db694d: mov    r14,rdx
    0x2db6950: mov    rbp,rsi
    0x2db6953: mov    r15,rdi
    0x2db6956: lea    rsi,[rip+0x1e1821]        # 2f9817e <typeinfo name for GameCore::Unit::Operations::SpyListeningPost+0x9e>
    0x2db695d: lea    rdi,[rsp+0x88]
    0x2db6965: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db696a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db696f: mov    rbx,rax
    0x2db6972: mov    rax,QWORD PTR [rbp+0x0]
    0x2db6976: mov    rdi,rbp
    0x2db6979: call   QWORD PTR [rax+0x10]
    0x2db697c: mov    ebp,eax
    0x2db697e: lea    rdi,[rsp+0x8]
    0x2db6983: lea    rsi,[rsp+0x88]
    0x2db698b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db6990: lea    r8,[rsp+0x8]
    0x2db6995: mov    rdi,r15
    0x2db6998: mov    rsi,rbx
    0x2db699b: mov    edx,ebp
    0x2db699d: mov    rcx,r14
    0x2db69a0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db69a5: lea    rdi,[rsp+0x8]
    0x2db69aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69af: lea    rdi,[rsp+0x88]
    0x2db69b7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69bc: mov    rax,r15
    0x2db69bf: add    rsp,0x108
    0x2db69c6: pop    rbx
    0x2db69c7: pop    r14
    0x2db69c9: pop    r15
    0x2db69cb: pop    rbp
    0x2db69cc: ret
    0x2db69cd: mov    rbx,rax
    0x2db69d0: lea    rdi,[rsp+0x8]
    0x2db69d5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69da: jmp    2db69df
    0x2db69dc: mov    rbx,rax
    0x2db69df: lea    rdi,[rsp+0x88]
    0x2db69e7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db69ec: mov    rdi,rbx
    0x2db69ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db6940";
}
// XP2 pending 0x2db6a00
Localization::String GameCore::Unit::Operations::SpyZombify::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db6a00: push   r15
    0x2db6a02: push   r14
    0x2db6a04: push   rbx
    0x2db6a05: sub    rsp,0x80
    0x2db6a0c: mov    rbx,rsi
    0x2db6a0f: mov    r15,rdi
    0x2db6a12: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db6a17: mov    r14,rax
    0x2db6a1a: mov    rax,QWORD PTR [rbx]
    0x2db6a1d: mov    rdi,rbx
    0x2db6a20: call   QWORD PTR [rax+0x10]
    0x2db6a23: mov    rdi,r14
    0x2db6a26: mov    esi,eax
    0x2db6a28: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db6a2d: test   rax,rax
    0x2db6a30: je     2db6a5e
    0x2db6a32: mov    rdi,r15
    0x2db6a35: call   1eeb740 <Localization::String::String()@plt>
    0x2db6a3a: lea    rsi,[rip+0x1e1e3e]        # 2f9887f <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x8f>
    0x2db6a41: mov    rdi,rsp
    0x2db6a44: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6a49: mov    rsi,rsp
    0x2db6a4c: mov    rdi,r15
    0x2db6a4f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6a54: mov    rdi,rsp
    0x2db6a57: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a5c: jmp    2db6a6d
    0x2db6a5e: lea    rsi,[rip+0x462ed]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db6a65: mov    rdi,r15
    0x2db6a68: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db6a6d: mov    rax,r15
    0x2db6a70: add    rsp,0x80
    0x2db6a77: pop    rbx
    0x2db6a78: pop    r14
    0x2db6a7a: pop    r15
    0x2db6a7c: ret
    0x2db6a7d: mov    r14,rax
    0x2db6a80: mov    rdi,rsp
    0x2db6a83: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a88: jmp    2db6a8d
    0x2db6a8a: mov    r14,rax
    0x2db6a8d: mov    rdi,r15
    0x2db6a90: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6a95: mov    rdi,r14
    0x2db6a98: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db6a00";
}
// XP2 pending 0x2db7620
bool GameCore::Unit::Operations::SpyZombify::Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode) {
    /* XP2 assembly
    0x2db7620: push   r15
    0x2db7622: push   r14
    0x2db7624: push   rbx
    0x2db7625: mov    r14,rdx
    0x2db7628: mov    rbx,rsi
    0x2db762b: mov    r15,rdi
    0x2db762e: mov    rdi,rbx
    0x2db7631: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2db7636: mov    rdi,rax
    0x2db7639: call   1ed0500 <GameCore::Unit::Espionage::IsEscapingSpy() const@plt>
    0x2db763e: test   al,al
    0x2db7640: jne    2db7680
    0x2db7642: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db7647: mov    edx,0xffffffff
    0x2db764c: mov    rdi,rax
    0x2db764f: mov    rsi,rbx
    0x2db7652: call   1f3a580 <GameCore::Rules::Espionage::Instance::JumpToCityCenter(GameCore::Unit::Instance*, GameCore::UnitOperationTypes)@plt>
    0x2db7657: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db765c: mov    rcx,QWORD PTR [rax]
    0x2db765f: mov    edx,0x6b25012e
    0x2db7664: mov    rdi,rax
    0x2db7667: mov    rsi,rbx
    0x2db766a: call   QWORD PTR [rcx+0xc8]
    0x2db7670: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db7675: mov    rdi,rax
    0x2db7678: mov    rsi,rbx
    0x2db767b: call   1ee0b60 <GameCore::Rules::Espionage::Instance::ResetSpyData(GameCore::Unit::Instance*)@plt>
    0x2db7680: mov    rdi,r15
    0x2db7683: mov    rsi,rbx
    0x2db7686: mov    rdx,r14
    0x2db7689: pop    rbx
    0x2db768a: pop    r14
    0x2db768c: pop    r15
    0x2db768e: jmp    1f2e1c0 <GameCore::Unit::Operations::BaseHandler::Deactivate(GameCore::Unit::Instance*, GameCore::Unit::Operations::Node const&)@plt>
    */
    throw "TODO: reconstruct 0x2db7620";
}
// XP2 pending 0x2db6aa0
void GameCore::Unit::Operations::SpyZombify::ResolveOperation(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2db6aa0: push   rbp
    0x2db6aa1: push   r15
    0x2db6aa3: push   r14
    0x2db6aa5: push   r13
    0x2db6aa7: push   r12
    0x2db6aa9: push   rbx
    0x2db6aaa: sub    rsp,0x1c8
    0x2db6ab1: mov    r14,rsi
    0x2db6ab4: mov    r15,rdi
    0x2db6ab7: mov    rax,QWORD PTR [r15]
    0x2db6aba: call   QWORD PTR [rax+0x10]
    0x2db6abd: mov    r12d,eax
    0x2db6ac0: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6ac5: mov    rbp,rax
    0x2db6ac8: mov    rdi,r14
    0x2db6acb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2db6ad0: lea    rbx,[rsp+0x1c0]
    0x2db6ad8: mov    rdi,rbx
    0x2db6adb: mov    rsi,rax
    0x2db6ade: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2db6ae3: mov    rdi,rbp
    0x2db6ae6: mov    rsi,rbx
    0x2db6ae9: call   1e8dbc0 <GameCore::Rules::Espionage::Instance::GetCounterSpy(GameCore::PlotCoord)@plt>
    0x2db6aee: mov    rbp,rax
    0x2db6af1: mov    rdi,r14
    0x2db6af4: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db6af9: mov    rcx,QWORD PTR [rax]
    0x2db6afc: mov    rdi,rax
    0x2db6aff: call   QWORD PTR [rcx+0x38]
    0x2db6b02: lea    rbx,[rsp+0x140]
    0x2db6b0a: mov    rdi,rbx
    0x2db6b0d: mov    rsi,rax
    0x2db6b10: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db6b15: mov    rdi,rbx
    0x2db6b18: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db6b1d: mov    r13,rax
    0x2db6b20: mov    rdi,r14
    0x2db6b23: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db6b28: mov    rdi,rax
    0x2db6b2b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2db6b30: test   r13,r13
    0x2db6b33: je     2db6c02
    0x2db6b39: mov    DWORD PTR [rsp+0x14],eax
    0x2db6b3d: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6b42: mov    rdi,rax
    0x2db6b45: mov    esi,r12d
    0x2db6b48: mov    rdx,r14
    0x2db6b4b: mov    rcx,rbp
    0x2db6b4e: call   1e03110 <GameCore::Rules::Espionage::Instance::GetEspionageResult(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*)@plt>
    0x2db6b53: mov    ebx,eax
    0x2db6b55: mov    rdi,r14
    0x2db6b58: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db6b5d: mov    rdi,rax
    0x2db6b60: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2db6b65: test   al,al
    0x2db6b67: je     2db6b97
    0x2db6b69: mov    rdi,r14
    0x2db6b6c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db6b71: mov    rdi,rax
    0x2db6b74: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2db6b79: mov    edi,eax
    0x2db6b7b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db6b80: mov    rdi,rax
    0x2db6b83: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2db6b88: xor    ecx,ecx
    0x2db6b8a: test   al,al
    0x2db6b8c: cmove  ecx,ebx
    0x2db6b8f: cmp    ebx,0x1
    0x2db6b92: cmovne ecx,ebx
    0x2db6b95: mov    ebx,ecx
    0x2db6b97: cmp    ebx,0x5
    0x2db6b9a: mov    QWORD PTR [rsp+0x8],rbx
    0x2db6b9f: ja     2db719b
    0x2db6ba5: mov    eax,ebx
    0x2db6ba7: lea    rcx,[rip+0x1e1c22]        # 2f987d0 <typeinfo name for GameCore::Unit::Operations::SpyTravelNewCity+0x30>
    0x2db6bae: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2db6bb2: add    rax,rcx
    0x2db6bb5: jmp    rax
    0x2db6bb7: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6bbc: mov    rbx,rax
    0x2db6bbf: mov    rdi,r13
    0x2db6bc2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db6bc7: mov    rdi,rbx
    0x2db6bca: mov    rbx,QWORD PTR [rsp+0x8]
    0x2db6bcf: mov    rsi,r14
    0x2db6bd2: mov    edx,eax
    0x2db6bd4: call   1f6bb10 <GameCore::Rules::Espionage::Shared::Instance::AwardCounterYield(GameCore::Unit::Instance*, GameCore::PlayerTypes)@plt>
    0x2db6bd9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6bde: mov    rdi,rax
    0x2db6be1: mov    esi,r12d
    0x2db6be4: mov    rdx,r14
    0x2db6be7: mov    rcx,rbp
    0x2db6bea: call   1e97c80 <GameCore::Rules::Espionage::Instance::KillSpy(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*)@plt>
    0x2db6bef: test   rbp,rbp
    0x2db6bf2: je     2db719b
    0x2db6bf8: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6bfd: jmp    2db6c8d
    0x2db6c02: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db6c07: mov    rcx,QWORD PTR [rax]
    0x2db6c0a: mov    edx,0x6b25012e
    0x2db6c0f: mov    rdi,rax
    0x2db6c12: mov    rsi,r14
    0x2db6c15: call   QWORD PTR [rcx+0xc8]
    0x2db6c1b: mov    rdi,r14
    0x2db6c1e: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db6c23: mov    esi,0xffffffff
    0x2db6c28: mov    rdi,rax
    0x2db6c2b: call   1ef2940 <GameCore::Unit::Espionage::SetOperation(GameCore::UnitOperationTypes)@plt>
    0x2db6c30: mov    rdi,r14
    0x2db6c33: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db6c38: xor    esi,esi
    0x2db6c3a: mov    rdi,rax
    0x2db6c3d: call   1eb13b0 <GameCore::Unit::Espionage::SetOperationEndTurn(int)@plt>
    0x2db6c42: jmp    2db728d
    0x2db6c47: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6c4c: mov    rbx,rax
    0x2db6c4f: mov    rdi,r13
    0x2db6c52: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db6c57: mov    rdi,rbx
    0x2db6c5a: mov    rbx,QWORD PTR [rsp+0x8]
    0x2db6c5f: mov    rsi,r14
    0x2db6c62: mov    edx,eax
    0x2db6c64: call   1f6bb10 <GameCore::Rules::Espionage::Shared::Instance::AwardCounterYield(GameCore::Unit::Instance*, GameCore::PlayerTypes)@plt>
    0x2db6c69: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6c6e: mov    rdi,rax
    0x2db6c71: mov    esi,r12d
    0x2db6c74: mov    rdx,r14
    0x2db6c77: mov    rcx,rbp
    0x2db6c7a: call   1ef39e0 <GameCore::Rules::Espionage::Instance::CaptureSpy(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*)@plt>
    0x2db6c7f: test   rbp,rbp
    0x2db6c82: je     2db719b
    0x2db6c88: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6c8d: mov    rdi,rax
    0x2db6c90: mov    esi,r12d
    0x2db6c93: mov    edx,ebx
    0x2db6c95: mov    rcx,rbp
    0x2db6c98: call   1f4b5b0 <GameCore::Rules::Espionage::Instance::RewardCounterSpy(GameCore::UnitOperationTypes, GameCore::Rules::EspionageResultTypes, GameCore::Unit::Instance*)@plt>
    0x2db6c9d: jmp    2db719b
    0x2db6ca2: mov    rdi,r14
    0x2db6ca5: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db6caa: mov    esi,0x1
    0x2db6caf: mov    rdi,rax
    0x2db6cb2: call   1fa4920 <GameCore::Unit::Espionage::SetIsEscaping(bool)@plt>
    0x2db6cb7: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db6cbc: mov    rcx,QWORD PTR [rax]
    0x2db6cbf: mov    edx,0x24a74eb
    0x2db6cc4: mov    rdi,rax
    0x2db6cc7: mov    rsi,r14
    0x2db6cca: call   QWORD PTR [rcx+0xc8]
    0x2db6cd0: mov    rdi,r14
    0x2db6cd3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db6cd8: mov    edi,eax
    0x2db6cda: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2db6cdf: mov    rdi,rax
    0x2db6ce2: call   1e1fa90 <GameCore::Player::Instance::EditEspionage()@plt>
    0x2db6ce7: mov    rdi,rax
    0x2db6cea: call   1e982c0 <GameCore::Player::Espionage::CheckNotifications()@plt>
    0x2db6cef: jmp    2db719b
    0x2db6cf4: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6cf9: mov    rdi,rax
    0x2db6cfc: mov    esi,r12d
    0x2db6cff: mov    rdx,r14
    0x2db6d02: call   1f40830 <GameCore::Rules::Espionage::Instance::ResetFailedSpy(GameCore::UnitOperationTypes, GameCore::Unit::Instance*)@plt>
    0x2db6d07: jmp    2db719b
    0x2db6d0c: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db6d11: mov    rdi,rax
    0x2db6d14: mov    esi,r12d
    0x2db6d17: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db6d1c: mov    rdi,rax
    0x2db6d1f: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x2db6d24: mov    rax,QWORD PTR [r15]
    0x2db6d27: mov    rdi,r15
    0x2db6d2a: mov    rsi,r14
    0x2db6d2d: call   QWORD PTR [rax+0xd0]
    0x2db6d33: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6d38: mov    rdi,rax
    0x2db6d3b: mov    rsi,r14
    0x2db6d3e: call   1fa5590 <GameCore::Rules::Espionage::Instance::LevelUpSpy(GameCore::Unit::Instance*)@plt>
    0x2db6d43: lea    rdi,[rsp+0x140]
    0x2db6d4b: call   1eeb740 <Localization::String::String()@plt>
    0x2db6d50: lea    rsi,[rip+0x1e1b57]        # 2f988ae <typeinfo name for GameCore::Unit::Operations::SpyZombify+0xbe>
    0x2db6d57: lea    rdi,[rsp+0xc0]
    0x2db6d5f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6d64: lea    rdi,[rsp+0x140]
    0x2db6d6c: lea    rsi,[rsp+0xc0]
    0x2db6d74: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6d79: lea    rdi,[rsp+0xc0]
    0x2db6d81: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6d86: mov    rax,QWORD PTR [r14]
    0x2db6d89: mov    rdi,r14
    0x2db6d8c: call   QWORD PTR [rax+0x30]
    0x2db6d8f: lea    rdi,[rsp+0x140]
    0x2db6d97: mov    rsi,rax
    0x2db6d9a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db6d9f: mov    rax,QWORD PTR [r13+0x0]
    0x2db6da3: mov    rdi,r13
    0x2db6da6: call   QWORD PTR [rax+0x30]
    0x2db6da9: lea    rdi,[rsp+0x140]
    0x2db6db1: mov    rsi,rax
    0x2db6db4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db6db9: lea    rdi,[rsp+0xc0]
    0x2db6dc1: call   1eeb740 <Localization::String::String()@plt>
    0x2db6dc6: lea    rsi,[rip+0x1e1b0f]        # 2f988dc <typeinfo name for GameCore::Unit::Operations::SpyZombify+0xec>
    0x2db6dcd: lea    rdi,[rsp+0x40]
    0x2db6dd2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6dd7: lea    rdi,[rsp+0xc0]
    0x2db6ddf: lea    rsi,[rsp+0x40]
    0x2db6de4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6de9: lea    rdi,[rsp+0x40]
    0x2db6dee: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6df3: mov    rdi,r14
    0x2db6df6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db6dfb: mov    ebp,eax
    0x2db6dfd: lea    rdi,[rsp+0x20]
    0x2db6e02: mov    esi,0xeeb7c6d5
    0x2db6e07: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2db6e0c: lea    rdi,[rsp+0x40]
    0x2db6e11: mov    rsi,r14
    0x2db6e14: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2db6e19: mov    rdx,QWORD PTR [rsp+0x20]
    0x2db6e1e: lea    rdi,[rsp+0x30]
    0x2db6e23: lea    rcx,[rsp+0x40]
    0x2db6e28: lea    r8,[rsp+0xc0]
    0x2db6e30: lea    r9,[rsp+0x140]
    0x2db6e38: mov    esi,ebp
    0x2db6e3a: call   1f1d6a0 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, Localization::String&, Localization::String&)@plt>
    0x2db6e3f: lea    rsi,[rip+0x1e1ac4]        # 2f9890a <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x11a>
    0x2db6e46: lea    rdi,[rsp+0x40]
    0x2db6e4b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6e50: lea    rdi,[rsp+0x140]
    0x2db6e58: lea    rsi,[rsp+0x40]
    0x2db6e5d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6e62: lea    rdi,[rsp+0x40]
    0x2db6e67: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6e6c: mov    rax,QWORD PTR [r13+0x0]
    0x2db6e70: mov    rdi,r13
    0x2db6e73: call   QWORD PTR [rax+0x30]
    0x2db6e76: lea    rdi,[rsp+0x140]
    0x2db6e7e: mov    rsi,rax
    0x2db6e81: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db6e86: lea    rsi,[rip+0x1e1ab1]        # 2f9893e <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x14e>
    0x2db6e8d: lea    rdi,[rsp+0x40]
    0x2db6e92: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6e97: lea    rdi,[rsp+0xc0]
    0x2db6e9f: lea    rsi,[rsp+0x40]
    0x2db6ea4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db6ea9: lea    rdi,[rsp+0x40]
    0x2db6eae: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6eb3: mov    rdi,r13
    0x2db6eb6: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db6ebb: mov    ebp,eax
    0x2db6ebd: lea    rdi,[rsp+0x18]
    0x2db6ec2: mov    esi,0xff110dd1
    0x2db6ec7: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2db6ecc: mov    rdi,r14
    0x2db6ecf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2db6ed4: mov    rdx,QWORD PTR [rsp+0x18]
    0x2db6ed9: lea    rdi,[rsp+0x40]
    0x2db6ede: lea    r8,[rsp+0xc0]
    0x2db6ee6: lea    r9,[rsp+0x140]
    0x2db6eee: mov    esi,ebp
    0x2db6ef0: mov    rcx,rax
    0x2db6ef3: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2db6ef8: mov    rdi,r14
    0x2db6efb: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db6f00: mov    esi,0x1
    0x2db6f05: mov    rdi,rax
    0x2db6f08: call   1fa4920 <GameCore::Unit::Espionage::SetIsEscaping(bool)@plt>
    0x2db6f0d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db6f12: mov    rcx,QWORD PTR [rax]
    0x2db6f15: mov    edx,0x24a74eb
    0x2db6f1a: mov    rdi,rax
    0x2db6f1d: mov    rsi,r14
    0x2db6f20: call   QWORD PTR [rcx+0xc8]
    0x2db6f26: mov    rdi,r14
    0x2db6f29: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db6f2e: mov    edi,eax
    0x2db6f30: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db6f35: mov    rdi,rax
    0x2db6f38: call   1e1fa90 <GameCore::Player::Instance::EditEspionage()@plt>
    0x2db6f3d: mov    rdi,rax
    0x2db6f40: call   1e982c0 <GameCore::Player::Espionage::CheckNotifications()@plt>
    0x2db6f45: lea    rdi,[rsp+0xc0]
    0x2db6f4d: call   1e2f960 <Localization::String::~String()@plt>
    0x2db6f52: jmp    2db718e
    0x2db6f57: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db6f5c: mov    rdi,rax
    0x2db6f5f: mov    esi,r12d
    0x2db6f62: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db6f67: mov    rdi,rax
    0x2db6f6a: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x2db6f6f: mov    rax,QWORD PTR [r15]
    0x2db6f72: mov    rdi,r15
    0x2db6f75: mov    rsi,r14
    0x2db6f78: call   QWORD PTR [rax+0xd0]
    0x2db6f7e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6f83: mov    edx,0xffffffff
    0x2db6f88: mov    rdi,rax
    0x2db6f8b: mov    rsi,r14
    0x2db6f8e: call   1f3a580 <GameCore::Rules::Espionage::Instance::JumpToCityCenter(GameCore::Unit::Instance*, GameCore::UnitOperationTypes)@plt>
    0x2db6f93: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6f98: mov    rdi,rax
    0x2db6f9b: mov    rsi,r14
    0x2db6f9e: call   1fa5590 <GameCore::Rules::Espionage::Instance::LevelUpSpy(GameCore::Unit::Instance*)@plt>
    0x2db6fa3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2db6fa8: mov    rcx,QWORD PTR [rax]
    0x2db6fab: mov    edx,0x6b25012e
    0x2db6fb0: mov    rdi,rax
    0x2db6fb3: mov    rsi,r14
    0x2db6fb6: call   QWORD PTR [rcx+0xc8]
    0x2db6fbc: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db6fc1: mov    rdi,rax
    0x2db6fc4: mov    rsi,r14
    0x2db6fc7: call   1ee0b60 <GameCore::Rules::Espionage::Instance::ResetSpyData(GameCore::Unit::Instance*)@plt>
    0x2db6fcc: lea    rdi,[rsp+0x140]
    0x2db6fd4: call   1eeb740 <Localization::String::String()@plt>
    0x2db6fd9: lea    rsi,[rip+0x1e18ce]        # 2f988ae <typeinfo name for GameCore::Unit::Operations::SpyZombify+0xbe>
    0x2db6fe0: lea    rdi,[rsp+0xc0]
    0x2db6fe8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db6fed: lea    rdi,[rsp+0x140]
    0x2db6ff5: lea    rsi,[rsp+0xc0]
    0x2db6ffd: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db7002: lea    rdi,[rsp+0xc0]
    0x2db700a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db700f: mov    rax,QWORD PTR [r14]
    0x2db7012: mov    rdi,r14
    0x2db7015: call   QWORD PTR [rax+0x30]
    0x2db7018: lea    rdi,[rsp+0x140]
    0x2db7020: mov    rsi,rax
    0x2db7023: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db7028: mov    rax,QWORD PTR [r13+0x0]
    0x2db702c: mov    rdi,r13
    0x2db702f: call   QWORD PTR [rax+0x30]
    0x2db7032: lea    rdi,[rsp+0x140]
    0x2db703a: mov    rsi,rax
    0x2db703d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db7042: lea    rdi,[rsp+0xc0]
    0x2db704a: call   1eeb740 <Localization::String::String()@plt>
    0x2db704f: lea    rsi,[rip+0x1e1886]        # 2f988dc <typeinfo name for GameCore::Unit::Operations::SpyZombify+0xec>
    0x2db7056: lea    rdi,[rsp+0x40]
    0x2db705b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db7060: lea    rdi,[rsp+0xc0]
    0x2db7068: lea    rsi,[rsp+0x40]
    0x2db706d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db7072: lea    rdi,[rsp+0x40]
    0x2db7077: call   1e2f960 <Localization::String::~String()@plt>
    0x2db707c: mov    rdi,r14
    0x2db707f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db7084: mov    ebp,eax
    0x2db7086: lea    rdi,[rsp+0x38]
    0x2db708b: mov    esi,0xeeb7c6d5
    0x2db7090: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2db7095: lea    rdi,[rsp+0x40]
    0x2db709a: mov    rsi,r14
    0x2db709d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2db70a2: mov    rdx,QWORD PTR [rsp+0x38]
    0x2db70a7: lea    rdi,[rsp+0x30]
    0x2db70ac: lea    rcx,[rsp+0x40]
    0x2db70b1: lea    r8,[rsp+0xc0]
    0x2db70b9: lea    r9,[rsp+0x140]
    0x2db70c1: mov    esi,ebp
    0x2db70c3: call   1f1d6a0 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, Localization::String&, Localization::String&)@plt>
    0x2db70c8: lea    rsi,[rip+0x1e183b]        # 2f9890a <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x11a>
    0x2db70cf: lea    rdi,[rsp+0x40]
    0x2db70d4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db70d9: lea    rdi,[rsp+0x140]
    0x2db70e1: lea    rsi,[rsp+0x40]
    0x2db70e6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db70eb: lea    rdi,[rsp+0x40]
    0x2db70f0: call   1e2f960 <Localization::String::~String()@plt>
    0x2db70f5: mov    rax,QWORD PTR [r13+0x0]
    0x2db70f9: mov    rdi,r13
    0x2db70fc: call   QWORD PTR [rax+0x30]
    0x2db70ff: lea    rdi,[rsp+0x140]
    0x2db7107: mov    rsi,rax
    0x2db710a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db710f: lea    rsi,[rip+0x1e1828]        # 2f9893e <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x14e>
    0x2db7116: lea    rdi,[rsp+0x40]
    0x2db711b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db7120: lea    rdi,[rsp+0xc0]
    0x2db7128: lea    rsi,[rsp+0x40]
    0x2db712d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db7132: lea    rdi,[rsp+0x40]
    0x2db7137: call   1e2f960 <Localization::String::~String()@plt>
    0x2db713c: mov    rdi,r13
    0x2db713f: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db7144: mov    ebp,eax
    0x2db7146: lea    rdi,[rsp+0x28]
    0x2db714b: mov    esi,0xff110dd1
    0x2db7150: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2db7155: mov    rdi,r14
    0x2db7158: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2db715d: mov    rdx,QWORD PTR [rsp+0x28]
    0x2db7162: lea    rdi,[rsp+0x40]
    0x2db7167: lea    r8,[rsp+0xc0]
    0x2db716f: lea    r9,[rsp+0x140]
    0x2db7177: mov    esi,ebp
    0x2db7179: mov    rcx,rax
    0x2db717c: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2db7181: lea    rdi,[rsp+0xc0]
    0x2db7189: call   1e2f960 <Localization::String::~String()@plt>
    0x2db718e: lea    rdi,[rsp+0x140]
    0x2db7196: call   1e2f960 <Localization::String::~String()@plt>
    0x2db719b: mov    rbp,r13
    0x2db719e: mov    r13d,r12d
    0x2db71a1: mov    rdi,r14
    0x2db71a4: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x2db71a9: mov    rdi,rax
    0x2db71ac: call   1ed0500 <GameCore::Unit::Espionage::IsEscapingSpy() const@plt>
    0x2db71b1: test   al,al
    0x2db71b3: jne    2db71ca
    0x2db71b5: mov    rdi,r14
    0x2db71b8: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db71bd: mov    esi,0xffffffff
    0x2db71c2: mov    rdi,rax
    0x2db71c5: call   1ef2940 <GameCore::Unit::Espionage::SetOperation(GameCore::UnitOperationTypes)@plt>
    0x2db71ca: mov    rdi,r14
    0x2db71cd: call   1f59cc0 <GameCore::Unit::Instance::EditEspionage()@plt>
    0x2db71d2: xor    esi,esi
    0x2db71d4: mov    rdi,rax
    0x2db71d7: call   1eb13b0 <GameCore::Unit::Espionage::SetOperationEndTurn(int)@plt>
    0x2db71dc: mov    rdi,r14
    0x2db71df: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db71e4: mov    edi,eax
    0x2db71e6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db71eb: mov    rdi,rax
    0x2db71ee: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x2db71f3: mov    rbx,rax
    0x2db71f6: mov    rax,QWORD PTR [r14]
    0x2db71f9: mov    rdi,r14
    0x2db71fc: call   QWORD PTR [rax+0x30]
    0x2db71ff: mov    rdi,rbx
    0x2db7202: mov    rsi,rax
    0x2db7205: call   1ebad20 <GameCore::Player::NameManager::GetIndexFromCitizenName(char const*) const@plt>
    0x2db720a: mov    r15d,eax
    0x2db720d: mov    rdi,r14
    0x2db7210: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2db7215: mov    rdi,rax
    0x2db7218: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2db721d: mov    ebx,eax
    0x2db721f: mov    rdi,r14
    0x2db7222: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2db7227: mov    rdi,rax
    0x2db722a: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x2db722f: movzx  r12d,al
    0x2db7233: add    r12d,ebx
    0x2db7236: mov    rdi,r14
    0x2db7239: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db723e: mov    edi,eax
    0x2db7240: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2db7245: mov    rdi,rax
    0x2db7248: call   1e1fa90 <GameCore::Player::Instance::EditEspionage()@plt>
    0x2db724d: mov    r14,rax
    0x2db7250: mov    rbx,rbp
    0x2db7253: mov    rdi,rbx
    0x2db7256: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db725b: mov    ebp,eax
    0x2db725d: mov    rdi,rbx
    0x2db7260: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2db7265: sub    rsp,0x8
    0x2db7269: mov    rdi,r14
    0x2db726c: mov    esi,r15d
    0x2db726f: mov    edx,r13d
    0x2db7272: mov    ecx,ebp
    0x2db7274: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2db7279: mov    r9d,eax
    0x2db727c: push   0xffffffffffffffff
    0x2db727e: push   r12
    0x2db7280: push   QWORD PTR [rsp+0x20]
    0x2db7284: call   1f0d640 <GameCore::Player::Espionage::AddSpyMission(int, GameCore::UnitOperationTypes, GameCore::PlayerTypes, int, unsigned int, GameCore::Rules::EspionageResultTypes, int, int)@plt>
    0x2db7289: add    rsp,0x20
    0x2db728d: add    rsp,0x1c8
    0x2db7294: pop    rbx
    0x2db7295: pop    r12
    0x2db7297: pop    r13
    0x2db7299: pop    r14
    0x2db729b: pop    r15
    0x2db729d: pop    rbp
    0x2db729e: ret
    0x2db729f: mov    rbx,rax
    0x2db72a2: jmp    2db72b0
    0x2db72a4: jmp    2db7309
    0x2db72a6: mov    rbx,rax
    0x2db72a9: jmp    2db72b0
    0x2db72ab: jmp    2db7309
    0x2db72ad: mov    rbx,rax
    0x2db72b0: lea    rdi,[rsp+0x40]
    0x2db72b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db72ba: jmp    2db730c
    0x2db72bc: jmp    2db7309
    0x2db72be: mov    rbx,rax
    0x2db72c1: jmp    2db7319
    0x2db72c3: mov    rbx,rax
    0x2db72c6: jmp    2db730c
    0x2db72c8: mov    rbx,rax
    0x2db72cb: jmp    2db7319
    0x2db72cd: mov    rbx,rax
    0x2db72d0: jmp    2db72de
    0x2db72d2: jmp    2db731b
    0x2db72d4: mov    rbx,rax
    0x2db72d7: jmp    2db72de
    0x2db72d9: jmp    2db731b
    0x2db72db: mov    rbx,rax
    0x2db72de: lea    rdi,[rsp+0x40]
    0x2db72e3: call   1e2f960 <Localization::String::~String()@plt>
    0x2db72e8: jmp    2db731e
    0x2db72ea: jmp    2db731b
    0x2db72ec: mov    rbx,rax
    0x2db72ef: jmp    2db732b
    0x2db72f1: mov    rbx,rax
    0x2db72f4: jmp    2db731e
    0x2db72f6: mov    rbx,rax
    0x2db72f9: jmp    2db732b
    0x2db72fb: jmp    2db7309
    0x2db72fd: jmp    2db731b
    0x2db72ff: mov    rbx,rax
    0x2db7302: jmp    2db7319
    0x2db7304: mov    rbx,rax
    0x2db7307: jmp    2db732b
    0x2db7309: mov    rbx,rax
    0x2db730c: lea    rdi,[rsp+0xc0]
    0x2db7314: call   1e2f960 <Localization::String::~String()@plt>
    0x2db7319: jmp    2db732b
    0x2db731b: mov    rbx,rax
    0x2db731e: lea    rdi,[rsp+0xc0]
    0x2db7326: call   1e2f960 <Localization::String::~String()@plt>
    0x2db732b: lea    rdi,[rsp+0x140]
    0x2db7333: call   1e2f960 <Localization::String::~String()@plt>
    0x2db7338: mov    rdi,rbx
    0x2db733b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db6aa0";
}
// XP2 pending 0x2db7340
void GameCore::Unit::Operations::SpyZombify::SpawnSomeZombies(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2db7340: push   rbp
    0x2db7341: push   r15
    0x2db7343: push   r14
    0x2db7345: push   r13
    0x2db7347: push   r12
    0x2db7349: push   rbx
    0x2db734a: sub    rsp,0x88
    0x2db7351: mov    rbp,rdi
    0x2db7354: test   rsi,rsi
    0x2db7357: je     2db75db
    0x2db735d: mov    rdi,rsi
    0x2db7360: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2db7365: mov    rcx,QWORD PTR [rax]
    0x2db7368: mov    rdi,rax
    0x2db736b: call   QWORD PTR [rcx+0x38]
    0x2db736e: lea    rbx,[rsp+0x30]
    0x2db7373: mov    rdi,rbx
    0x2db7376: mov    rsi,rax
    0x2db7379: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db737e: mov    rdi,rbx
    0x2db7381: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db7386: mov    rbx,rax
    0x2db7389: test   rbx,rbx
    0x2db738c: je     2db75db
    0x2db7392: mov    rax,QWORD PTR [rbp+0x0]
    0x2db7396: mov    rdi,rbp
    0x2db7399: call   QWORD PTR [rax+0x10]
    0x2db739c: mov    ebp,eax
    0x2db739e: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2db73a3: mov    rdi,rax
    0x2db73a6: mov    esi,ebp
    0x2db73a8: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2db73ad: test   rax,rax
    0x2db73b0: je     2db75db
    0x2db73b6: mov    esi,0x1e75d8ad
    0x2db73bb: mov    rdi,rax
    0x2db73be: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2db73c3: mov    rdi,rax
    0x2db73c6: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2db73cb: mov    r15d,eax
    0x2db73ce: test   r15d,r15d
    0x2db73d1: jle    2db75db
    0x2db73d7: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2db73dc: lea    rsi,[rip+0x13a3d5]        # 2ef17b8 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x598>
    0x2db73e3: mov    rdi,rax
    0x2db73e6: call   1efecf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(char const*) const@plt>
    0x2db73eb: mov    rbp,rax
    0x2db73ee: test   rbp,rbp
    0x2db73f1: je     2db75db
    0x2db73f7: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2db73fc: mov    rdi,rax
    0x2db73ff: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x2db7404: mov    rdi,rax
    0x2db7407: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2db740c: test   eax,eax
    0x2db740e: je     2db75db
    0x2db7414: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2db7419: mov    rdi,rax
    0x2db741c: call   1f6f490 <GameCore::Player::Manager::GetAliveBarbarians() const@plt>
    0x2db7421: xor    esi,esi
    0x2db7423: mov    rdi,rax
    0x2db7426: call   1f220a0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x2db742b: mov    rax,QWORD PTR [rax]
    0x2db742e: mov    QWORD PTR [rsp+0x18],rax
    0x2db7433: test   rax,rax
    0x2db7436: je     2db75db
    0x2db743c: mov    QWORD PTR [rsp+0x8],rbp
    0x2db7441: lea    rdi,[rsp+0x30]
    0x2db7446: call   1f047f0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::vector()@plt>
    0x2db744b: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x2db7450: mov    r12d,eax
    0x2db7453: test   r12d,r12d
    0x2db7456: jle    2db74a9
    0x2db7458: xor    ebp,ebp
    0x2db745a: mov    r14,rsp
    0x2db745d: nop    DWORD PTR [rax]
    0x2db7460: mov    rdi,rbx
    0x2db7463: mov    esi,ebp
    0x2db7465: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x2db746a: mov    r13,rax
    0x2db746d: test   r13,r13
    0x2db7470: je     2db74a1
    0x2db7472: mov    rdi,rbx
    0x2db7475: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x2db747a: mov    rdi,rax
    0x2db747d: mov    rsi,r13
    0x2db7480: call   1f85ff0 <GameCore::City::Citizens::IsPlotWorked(GameCore::Map::Plot::Instance const*) const@plt>
    0x2db7485: test   al,al
    0x2db7487: je     2db74a1
    0x2db7489: mov    rdi,r14
    0x2db748c: mov    rsi,r13
    0x2db748f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2db7494: lea    rdi,[rsp+0x30]
    0x2db7499: mov    rsi,r14
    0x2db749c: call   1e49ba0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::push_back(GameCore::PlotCoord&&)@plt>
    0x2db74a1: add    ebp,0x1
    0x2db74a4: cmp    ebp,r12d
    0x2db74a7: jl     2db7460
    0x2db74a9: lea    rbp,[rsp+0x30]
    0x2db74ae: mov    rdi,rbp
    0x2db74b1: call   1e97ca0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::begin()@plt>
    0x2db74b6: mov    rbx,rax
    0x2db74b9: mov    rdi,rbp
    0x2db74bc: call   1f47420 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::end()@plt>
    0x2db74c1: mov    r12,rax
    0x2db74c4: cmp    rbx,r12
    0x2db74c7: je     2db75d1
    0x2db74cd: lea    r13,[rip+0x1e149e]        # 2f98972 <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x182>
    0x2db74d4: mov    rdi,rsp
    0x2db74d7: mov    rsi,rbx
    0x2db74da: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2db74df: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2db74e4: mov    esi,0x64
    0x2db74e9: mov    rdi,rax
    0x2db74ec: mov    rdx,r13
    0x2db74ef: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2db74f4: movzx  eax,ax
    0x2db74f7: cmp    r15d,eax
    0x2db74fa: jle    2db75c4
    0x2db7500: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2db7505: mov    rbp,rax
    0x2db7508: mov    rax,QWORD PTR [rbp+0x0]
    0x2db750c: mov    rax,QWORD PTR [rax+0x58]
    0x2db7510: mov    QWORD PTR [rsp+0x10],rax
    0x2db7515: mov    rdi,QWORD PTR [rsp+0x8]
    0x2db751a: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2db751f: mov    r14d,eax
    0x2db7522: lea    rax,[rsp+0x28]
    0x2db7527: mov    rdi,rax
    0x2db752a: mov    rsi,rsp
    0x2db752d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2db7532: mov    rdi,rbp
    0x2db7535: mov    rsi,QWORD PTR [rsp+0x18]
    0x2db753a: mov    edx,r14d
    0x2db753d: lea    rcx,[rsp+0x28]
    0x2db7542: call   QWORD PTR [rsp+0x10]
    0x2db7546: mov    r14,rax
    0x2db7549: test   r14,r14
    0x2db754c: lea    rax,[rsp+0x50]
    0x2db7551: je     2db75c4
    0x2db7553: mov    rbp,rax
    0x2db7556: lea    r13,[rsp+0x20]
    0x2db755b: mov    rdi,r13
    0x2db755e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2db7563: mov    rdi,r14
    0x2db7566: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2db756b: mov    QWORD PTR [rsp+0x70],0x0
    0x2db7574: mov    edx,0x10
    0x2db7579: mov    r8d,0x7fffffff
    0x2db757f: mov    rdi,rax
    0x2db7582: mov    rsi,rsp
    0x2db7585: mov    rcx,r13
    0x2db7588: mov    r9,rbp
    0x2db758b: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x2db7590: mov    r13d,eax
    0x2db7593: mov    rdi,rbp
    0x2db7596: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2db759b: cmp    r13d,0x2
    0x2db759f: jne    2db75bd
    0x2db75a1: mov    rdi,r14
    0x2db75a4: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x2db75a9: mov    edx,0x1
    0x2db75ae: xor    ecx,ecx
    0x2db75b0: mov    rdi,rax
    0x2db75b3: lea    rsi,[rsp+0x20]
    0x2db75b8: call   1f06230 <GameCore::Unit::Placement::Set(GameCore::Formation::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x2db75bd: lea    r13,[rip+0x1e13ae]        # 2f98972 <typeinfo name for GameCore::Unit::Operations::SpyZombify+0x182>
    0x2db75c4: add    rbx,0x8
    0x2db75c8: cmp    r12,rbx
    0x2db75cb: jne    2db74d4
    0x2db75d1: lea    rdi,[rsp+0x30]
    0x2db75d6: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2db75db: add    rsp,0x88
    0x2db75e2: pop    rbx
    0x2db75e3: pop    r12
    0x2db75e5: pop    r13
    0x2db75e7: pop    r14
    0x2db75e9: pop    r15
    0x2db75eb: pop    rbp
    0x2db75ec: ret
    0x2db75ed: jmp    2db7606
    0x2db75ef: jmp    2db7606
    0x2db75f1: mov    rbx,rax
    0x2db75f4: lea    rdi,[rsp+0x50]
    0x2db75f9: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2db75fe: jmp    2db7609
    0x2db7600: jmp    2db7606
    0x2db7602: jmp    2db7606
    0x2db7604: jmp    2db7606
    0x2db7606: mov    rbx,rax
    0x2db7609: lea    rdi,[rsp+0x30]
    0x2db760e: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2db7613: mov    rdi,rbx
    0x2db7616: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db7340";
}
#endif // XP2 scaffold
