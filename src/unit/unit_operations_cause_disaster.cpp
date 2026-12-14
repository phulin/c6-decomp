
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP3::CauseDisaster
// XP2 pending 0x2d99a40
GameCore::Unit::Operations::XP3::CauseDisaster::~CauseDisaster() {
    /* XP2 assembly
    0x2d99a40: push   rbx
    0x2d99a41: mov    rbx,rdi
    0x2d99a44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d99a49: mov    rdi,rbx
    0x2d99a4c: pop    rbx
    0x2d99a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d99a40";
}
// XP2 pending 0x2d99400
void GameCore::Unit::Operations::XP3::CauseDisaster::Register() {
    /* XP2 assembly
    0x2d99400: push   r14
    0x2d99402: push   rbx
    0x2d99403: push   rax
    0x2d99404: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d99409: mov    rbx,rax
    0x2d9940c: mov    rax,QWORD PTR [rbx]
    0x2d9940f: mov    r14,QWORD PTR [rax+0xb8]
    0x2d99416: call   1ed0d20 <GameCore::Unit::Operations::XP3::CauseDisaster::Create()@plt>
    0x2d9941b: mov    rdi,rbx
    0x2d9941e: mov    rsi,rax
    0x2d99421: mov    rax,r14
    0x2d99424: add    rsp,0x8
    0x2d99428: pop    rbx
    0x2d99429: pop    r14
    0x2d9942b: jmp    rax
    */
    throw "TODO: reconstruct 0x2d99400";
}
// XP2 pending 0x2d99430
GameCore::Unit::Operations::XP3::CauseDisaster * GameCore::Unit::Operations::XP3::CauseDisaster::Create() {
    /* XP2 assembly
    0x2d99430: push   rbx
    0x2d99431: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d99436: lea    rdx,[rip+0x1fc0a7]        # 2f954e4 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildRoute::ClassParameters>+0x54>
    0x2d9943d: mov    edi,0x10
    0x2d99442: mov    ecx,0x27
    0x2d99447: mov    r8d,0x33
    0x2d9944d: xor    r9d,r9d
    0x2d99450: mov    esi,eax
    0x2d99452: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d99457: mov    rbx,rax
    0x2d9945a: mov    rdi,rbx
    0x2d9945d: call   1e7fd20 <GameCore::Unit::Operations::XP3::CauseDisaster::CauseDisaster()@plt>
    0x2d99462: mov    rax,rbx
    0x2d99465: pop    rbx
    0x2d99466: ret
    */
    throw "TODO: reconstruct 0x2d99430";
}
// XP2 pending 0x2d999b0
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationHash() {
    /* XP2 assembly
    0x2d999b0: mov    eax,0xa92585ad
    0x2d999b5: ret
    */
    throw "TODO: reconstruct 0x2d999b0";
}
// XP2 pending 0x2d99470
GameCore::UnitOperationTypes GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationType() {
    /* XP2 assembly
    0x2d99470: push   r14
    0x2d99472: push   rbx
    0x2d99473: push   rax
    0x2d99474: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d99479: mov    rbx,rax
    0x2d9947c: mov    rax,QWORD PTR [rbx]
    0x2d9947f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d99486: call   1f4d350 <GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationHash()@plt>
    0x2d9948b: mov    rdi,rbx
    0x2d9948e: mov    esi,eax
    0x2d99490: mov    rax,r14
    0x2d99493: add    rsp,0x8
    0x2d99497: pop    rbx
    0x2d99498: pop    r14
    0x2d9949a: jmp    rax
    */
    throw "TODO: reconstruct 0x2d99470";
}
// XP2 pending 0x2d994a0
GameCore::Unit::Operations::XP3::CauseDisaster::CauseDisaster() {
    /* XP2 assembly
    0x2d994a0: push   rbx
    0x2d994a1: mov    rbx,rdi
    0x2d994a4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2d994a9: mov    rax,QWORD PTR [rip+0xd6f8b0]        # 3b08d60 <vtable for GameCore::Unit::Operations::XP3::CauseDisaster+0xa900>
    0x2d994b0: add    rax,0x10
    0x2d994b4: mov    QWORD PTR [rbx],rax
    0x2d994b7: call   1f4d350 <GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationHash()@plt>
    0x2d994bc: mov    DWORD PTR [rbx+0xc],eax
    0x2d994bf: pop    rbx
    0x2d994c0: ret
    */
    throw "TODO: reconstruct 0x2d994a0";
}
// XP2 pending 0x2d994d0
bool GameCore::Unit::Operations::XP3::CauseDisaster::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2d994d0: push   rbp
    0x2d994d1: push   r15
    0x2d994d3: push   r14
    0x2d994d5: push   r13
    0x2d994d7: push   r12
    0x2d994d9: push   rbx
    0x2d994da: sub    rsp,0x88
    0x2d994e1: mov    r14,r9
    0x2d994e4: mov    r12d,r8d
    0x2d994e7: mov    r15,rcx
    0x2d994ea: mov    rbx,rsi
    0x2d994ed: test   rbx,rbx
    0x2d994f0: je     2d9967d
    0x2d994f6: mov    rdi,rbx
    0x2d994f9: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x2d994fe: test   eax,eax
    0x2d99500: jle    2d9967d
    0x2d99506: mov    rdi,rbx
    0x2d99509: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2d9950e: test   al,al
    0x2d99510: je     2d9967d
    0x2d99516: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d9951b: mov    rbp,rax
    0x2d9951e: mov    rdi,rbx
    0x2d99521: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d99526: mov    rdi,rbp
    0x2d99529: mov    esi,eax
    0x2d9952b: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d99530: mov    rbp,rax
    0x2d99533: test   rbp,rbp
    0x2d99536: je     2d9967d
    0x2d9953c: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x2d99541: mov    r13,rax
    0x2d99544: mov    rdi,rbp
    0x2d99547: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2d9954c: mov    rdi,r13
    0x2d9954f: mov    esi,eax
    0x2d99551: call   1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    0x2d99556: test   rax,rax
    0x2d99559: je     2d9967d
    0x2d9955f: mov    rdi,rax
    0x2d99562: call   1f81d40 <GameCore::Definition::Unit_XP2::IsCanCauseDisasters() const@plt>
    0x2d99567: mov    ebp,eax
    0x2d99569: test   bpl,bpl
    0x2d9956c: je     2d9967f
    0x2d99572: test   r12b,r12b
    0x2d99575: jne    2d9967f
    0x2d9957b: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2d99580: mov    rbp,rax
    0x2d99583: mov    rdi,rbx
    0x2d99586: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9958b: mov    rdi,rbp
    0x2d9958e: mov    esi,eax
    0x2d99590: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x2d99595: mov    rbp,rax
    0x2d99598: test   r14,r14
    0x2d9959b: je     2d9961b
    0x2d9959d: mov    rdi,rbp
    0x2d995a0: call   1fb0e60 <GameCore::Player::Instance::IsValid() const@plt>
    0x2d995a5: test   al,al
    0x2d995a7: je     2d9961b
    0x2d995a9: mov    rdi,rbp
    0x2d995ac: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2d995b1: mov    r12,rax
    0x2d995b4: mov    rdi,r15
    0x2d995b7: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d995bc: mov    rdi,r12
    0x2d995bf: mov    esi,eax
    0x2d995c1: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2d995c6: test   al,al
    0x2d995c8: jne    2d9961b
    0x2d995ca: mov    rdi,rbp
    0x2d995cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2d995d2: mov    ebp,eax
    0x2d995d4: mov    rdi,r15
    0x2d995d7: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d995dc: cmp    ebp,eax
    0x2d995de: je     2d9961b
    0x2d995e0: mov    rdi,r15
    0x2d995e3: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d995e8: cmp    eax,0xffffffff
    0x2d995eb: je     2d9961b
    0x2d995ed: lea    rsi,[rip+0x1fbf58]        # 2f9554c <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildRoute::ClassParameters>+0xbc>
    0x2d995f4: lea    rbp,[rsp+0x8]
    0x2d995f9: mov    rdi,rbp
    0x2d995fc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d99601: mov    esi,0x87150719
    0x2d99606: mov    rdi,r14
    0x2d99609: mov    rdx,rbp
    0x2d9960c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d99611: lea    rdi,[rsp+0x8]
    0x2d99616: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9961b: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2d99620: mov    rbp,rax
    0x2d99623: mov    rdi,rbx
    0x2d99626: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d9962b: mov    ebx,eax
    0x2d9962d: mov    rdi,r15
    0x2d99630: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d99635: mov    rdi,rbp
    0x2d99638: mov    esi,ebx
    0x2d9963a: mov    edx,eax
    0x2d9963c: call   1ef5890 <GameCore::Game::RandomEvents::IsPossibleToTriggerEventForTile(GameCore::PlayerTypes, int) const@plt>
    0x2d99641: mov    ebp,eax
    0x2d99643: test   bpl,bpl
    0x2d99646: jne    2d9967f
    0x2d99648: test   r14,r14
    0x2d9964b: je     2d9967f
    0x2d9964d: lea    rsi,[rip+0x1fbf26]        # 2f9557a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildRoute::ClassParameters>+0xea>
    0x2d99654: lea    rbx,[rsp+0x8]
    0x2d99659: mov    rdi,rbx
    0x2d9965c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d99661: mov    esi,0x87150719
    0x2d99666: mov    rdi,r14
    0x2d99669: mov    rdx,rbx
    0x2d9966c: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2d99671: lea    rdi,[rsp+0x8]
    0x2d99676: call   1e2f960 <Localization::String::~String()@plt>
    0x2d9967b: jmp    2d9967f
    0x2d9967d: xor    ebp,ebp
    0x2d9967f: mov    eax,ebp
    0x2d99681: add    rsp,0x88
    0x2d99688: pop    rbx
    0x2d99689: pop    r12
    0x2d9968b: pop    r13
    0x2d9968d: pop    r14
    0x2d9968f: pop    r15
    0x2d99691: pop    rbp
    0x2d99692: ret
    0x2d99693: jmp    2d99695
    0x2d99695: mov    rbx,rax
    0x2d99698: lea    rdi,[rsp+0x8]
    0x2d9969d: call   1e2f960 <Localization::String::~String()@plt>
    0x2d996a2: mov    rdi,rbx
    0x2d996a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d994d0";
}
// XP2 pending 0x2d996b0
void GameCore::Unit::Operations::XP3::CauseDisaster::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2d996b0: push   rbp
    0x2d996b1: push   r15
    0x2d996b3: push   r14
    0x2d996b5: push   r12
    0x2d996b7: push   rbx
    0x2d996b8: sub    rsp,0x60
    0x2d996bc: mov    r15,rsi
    0x2d996bf: mov    r14,rdi
    0x2d996c2: test   r15,r15
    0x2d996c5: je     2d998a4
    0x2d996cb: mov    rdi,r15
    0x2d996ce: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d996d3: test   rax,rax
    0x2d996d6: je     2d998a4
    0x2d996dc: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2d996e1: mov    rbx,rax
    0x2d996e4: mov    rdi,r15
    0x2d996e7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d996ec: mov    ebp,eax
    0x2d996ee: mov    rdi,r15
    0x2d996f1: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d996f6: mov    rdi,rax
    0x2d996f9: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d996fe: lea    r12,[rsp+0x40]
    0x2d99703: mov    rdi,r12
    0x2d99706: mov    rsi,rbx
    0x2d99709: mov    edx,ebp
    0x2d9970b: mov    ecx,eax
    0x2d9970d: call   1ed3fb0 <GameCore::Game::RandomEvents::GetPossibleTriggerableEventsForTile(GameCore::PlayerTypes, int) const@plt>
    0x2d99712: mov    rsi,r12
    0x2d99715: call   1f74160 <GameCore::Unit::Operations::XP3::CauseDisaster::ChooseEvent(eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>&)@plt>
    0x2d9971a: mov    rcx,QWORD PTR [rax+0x10]
    0x2d9971e: mov    QWORD PTR [rsp+0x30],rcx
    0x2d99723: movups xmm0,XMMWORD PTR [rax]
    0x2d99726: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d9972b: mov    rdi,r15
    0x2d9972e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2d99733: mov    rdi,rax
    0x2d99736: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d9973b: mov    DWORD PTR [rsp+0x34],eax
    0x2d9973f: mov    rdi,r15
    0x2d99742: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d99747: mov    edi,eax
    0x2d99749: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2d9974e: test   al,al
    0x2d99750: je     2d99781
    0x2d99752: lea    rdi,[rsp+0x18]
    0x2d99757: mov    esi,0xb6b48d9c
    0x2d9975c: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d99761: mov    rdi,r15
    0x2d99764: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2d99769: mov    ebx,eax
    0x2d9976b: mov    rdi,r15
    0x2d9976e: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2d99773: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d99778: mov    esi,ebx
    0x2d9977a: mov    edx,eax
    0x2d9977c: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2d99781: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2d99786: mov    rbx,rax
    0x2d99789: mov    rdi,r15
    0x2d9978c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d99791: mov    rdi,rbx
    0x2d99794: mov    rsi,rax
    0x2d99797: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2d9979c: mov    rax,QWORD PTR [r14]
    0x2d9979f: mov    rdi,r14
    0x2d997a2: call   QWORD PTR [rax+0x10]
    0x2d997a5: lea    rdi,[rsp+0x10]
    0x2d997aa: mov    esi,0x3d4006f2
    0x2d997af: mov    edx,eax
    0x2d997b1: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2d997b6: mov    rdi,rsp
    0x2d997b9: mov    rsi,r15
    0x2d997bc: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d997c1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d997c6: mov    rsi,rsp
    0x2d997c9: xor    edx,edx
    0x2d997cb: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d997d0: call   1ebf080 <GameCore::Game::RandomEvents::Edit()@plt>
    0x2d997d5: lea    rsi,[rsp+0x20]
    0x2d997da: mov    rdi,rax
    0x2d997dd: call   1ee7b60 <GameCore::Game::RandomEvents::ApplyEvent(GameCore::Game::PossibleEvent const&)@plt>
    0x2d997e2: mov    esi,0xffffffff
    0x2d997e7: mov    rdi,r15
    0x2d997ea: call   1e8da60 <GameCore::Unit::Instance::ChangeDisasterCharges(int)@plt>
    0x2d997ef: mov    rdi,r15
    0x2d997f2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d997f7: mov    edi,eax
    0x2d997f9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d997fe: mov    r14,rax
    0x2d99801: call   1f96e40 <GameCore::Definitions::GetUnitOperation_XP2Definitions()@plt>
    0x2d99806: mov    rbx,rax
    0x2d99809: call   1f4d350 <GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationHash()@plt>
    0x2d9980e: mov    rdi,rbx
    0x2d99811: mov    esi,eax
    0x2d99813: call   1e16e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const@plt>
    0x2d99818: mov    rbx,rax
    0x2d9981b: test   rbx,rbx
    0x2d9981e: je     2d99848
    0x2d99820: call   1e2e520 <GameCore::Game::Climate::Manager::Edit()@plt>
    0x2d99825: mov    r12,rax
    0x2d99828: mov    rdi,r15
    0x2d9982b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2d99830: mov    ebp,eax
    0x2d99832: mov    rdi,rbx
    0x2d99835: call   1e453a0 <GameCore::Definition::UnitOperation_XP2::GetCO2Production() const@plt>
    0x2d9983a: neg    eax
    0x2d9983c: mov    rdi,r12
    0x2d9983f: mov    esi,ebp
    0x2d99841: mov    edx,eax
    0x2d99843: call   1e97520 <GameCore::Game::Climate::Manager::SequesterCarbon(GameCore::PlayerTypes, int)@plt>
    0x2d99848: mov    rdi,r15
    0x2d9984b: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x2d99850: test   eax,eax
    0x2d99852: jle    2d9985e
    0x2d99854: mov    rdi,r15
    0x2d99857: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2d9985c: jmp    2d9989a
    0x2d9985e: lea    rdi,[rsp+0x8]
    0x2d99863: mov    esi,0xc1300ee7
    0x2d99868: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d9986d: mov    rdi,rsp
    0x2d99870: mov    rsi,r15
    0x2d99873: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2d99878: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d9987d: mov    rsi,rsp
    0x2d99880: xor    edx,edx
    0x2d99882: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2d99887: mov    rdi,r14
    0x2d9988a: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2d9988f: mov    rdi,rax
    0x2d99892: mov    rsi,r15
    0x2d99895: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2d9989a: lea    rdi,[rsp+0x40]
    0x2d9989f: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2d998a4: add    rsp,0x60
    0x2d998a8: pop    rbx
    0x2d998a9: pop    r12
    0x2d998ab: pop    r14
    0x2d998ad: pop    r15
    0x2d998af: pop    rbp
    0x2d998b0: ret
    0x2d998b1: jmp    2d998bb
    0x2d998b3: jmp    2d998bb
    0x2d998b5: jmp    2d998bb
    0x2d998b7: jmp    2d998bb
    0x2d998b9: jmp    2d998bb
    0x2d998bb: mov    rbx,rax
    0x2d998be: lea    rdi,[rsp+0x40]
    0x2d998c3: call   1f970f0 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::~vector()@plt>
    0x2d998c8: mov    rdi,rbx
    0x2d998cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d996b0";
}
// XP2 pending 0x2d99910
bool GameCore::Unit::Operations::XP3::CauseDisaster::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2d99910: push   r15
    0x2d99912: push   r14
    0x2d99914: push   rbx
    0x2d99915: sub    rsp,0x20
    0x2d99919: mov    r14,rsi
    0x2d9991c: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d99921: mov    rcx,QWORD PTR [rax]
    0x2d99924: mov    esi,0xa92585ad
    0x2d99929: mov    rdi,rax
    0x2d9992c: call   QWORD PTR [rcx+0x98]
    0x2d99932: mov    rbx,rax
    0x2d99935: test   rbx,rbx
    0x2d99938: je     2d99997
    0x2d9993a: mov    rdi,rbx
    0x2d9993d: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2d99942: mov    DWORD PTR [r14],eax
    0x2d99945: mov    rax,QWORD PTR [rbx]
    0x2d99948: mov    r15,rsp
    0x2d9994b: mov    rdi,r15
    0x2d9994e: mov    rsi,rbx
    0x2d99951: call   QWORD PTR [rax+0x80]
    0x2d99957: mov    rax,QWORD PTR [rsp]
    0x2d9995b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d99960: xorps  xmm0,xmm0
    0x2d99963: movaps XMMWORD PTR [rsp],xmm0
    0x2d99967: mov    rdx,QWORD PTR [r14+0x8]
    0x2d9996b: mov    QWORD PTR [rsp+0x10],rdx
    0x2d99970: mov    QWORD PTR [r14+0x8],rax
    0x2d99974: mov    rax,QWORD PTR [r14+0x10]
    0x2d99978: mov    QWORD PTR [rsp+0x18],rax
    0x2d9997d: mov    QWORD PTR [r14+0x10],rcx
    0x2d99981: lea    rdi,[rsp+0x10]
    0x2d99986: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9998b: mov    rdi,r15
    0x2d9998e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d99993: mov    al,0x1
    0x2d99995: jmp    2d99999
    0x2d99997: xor    eax,eax
    0x2d99999: add    rsp,0x20
    0x2d9999d: pop    rbx
    0x2d9999e: pop    r14
    0x2d999a0: pop    r15
    0x2d999a2: ret
    */
    throw "TODO: reconstruct 0x2d99910";
}
// XP2 pending 0x2d998d0
GameCore::Game::PossibleEvent & GameCore::Unit::Operations::XP3::CauseDisaster::ChooseEvent(GameCore::Game::PossibleEventList & kPossibleEvents) {
    /* XP2 assembly
    0x2d998d0: push   r14
    0x2d998d2: push   rbx
    0x2d998d3: push   rax
    0x2d998d4: mov    rbx,rsi
    0x2d998d7: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x2d998dc: mov    r14,rax
    0x2d998df: mov    rdi,rbx
    0x2d998e2: call   1f07f30 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::size() const@plt>
    0x2d998e7: movzx  esi,ax
    0x2d998ea: lea    rdx,[rip+0x1fbcb6]        # 2f955a7 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildRoute::ClassParameters>+0x117>
    0x2d998f1: mov    rdi,r14
    0x2d998f4: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2d998f9: movzx  esi,ax
    0x2d998fc: mov    rdi,rbx
    0x2d998ff: call   1f53f40 <eastl::vector<GameCore::Game::PossibleEvent, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d99904: add    rsp,0x8
    0x2d99908: pop    rbx
    0x2d99909: pop    r14
    0x2d9990b: ret
    */
    throw "TODO: reconstruct 0x2d998d0";
}
#endif // XP2 scaffold
