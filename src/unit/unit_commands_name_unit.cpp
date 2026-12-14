
#if 0 // XP2 scaffold
// GameCore::Unit::Commands::NameUnit
// XP2 pending 0x2d8cf70
GameCore::Unit::Commands::NameUnit::~NameUnit() {
    /* XP2 assembly
    0x2d8cf70: push   rbx
    0x2d8cf71: mov    rbx,rdi
    0x2d8cf74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8cf79: mov    rdi,rbx
    0x2d8cf7c: pop    rbx
    0x2d8cf7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8cf70";
}
// XP2 pending 0x2d8c9b0
void GameCore::Unit::Commands::NameUnit::Register() {
    /* XP2 assembly
    0x2d8c9b0: push   r14
    0x2d8c9b2: push   rbx
    0x2d8c9b3: sub    rsp,0x68
    0x2d8c9b7: xorps  xmm0,xmm0
    0x2d8c9ba: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8c9bf: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d8c9c4: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d8c9c9: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8c9ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d8c9d3: movaps XMMWORD PTR [rsp],xmm0
    0x2d8c9d7: mov    QWORD PTR [rsp+0x60],0x0
    0x2d8c9e0: mov    rdi,rsp
    0x2d8c9e3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d8c9e8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8c9ed: mov    rbx,rax
    0x2d8c9f0: mov    rax,QWORD PTR [rbx]
    0x2d8c9f3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8c9fa: call   1e4c0a0 <GameCore::Unit::Commands::NameUnit::Create()@plt>
    0x2d8c9ff: mov    rdi,rbx
    0x2d8ca02: mov    rsi,rax
    0x2d8ca05: call   r14
    0x2d8ca08: mov    rdi,rsp
    0x2d8ca0b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8ca10: add    rsp,0x68
    0x2d8ca14: pop    rbx
    0x2d8ca15: pop    r14
    0x2d8ca17: ret
    0x2d8ca18: mov    rbx,rax
    0x2d8ca1b: mov    rdi,rsp
    0x2d8ca1e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8ca23: mov    rdi,rbx
    0x2d8ca26: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8c9b0";
}
// XP2 pending 0x2d8ca30
GameCore::Unit::Commands::NameUnit * GameCore::Unit::Commands::NameUnit::Create() {
    /* XP2 assembly
    0x2d8ca30: push   rbx
    0x2d8ca31: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8ca36: lea    rdx,[rip+0x206b65]        # 2f935a2 <typeinfo name for GameCore::Unit::Commands::Manager+0x22>
    0x2d8ca3d: mov    edi,0x10
    0x2d8ca42: mov    ecx,0x18
    0x2d8ca47: mov    r8d,0x33
    0x2d8ca4d: xor    r9d,r9d
    0x2d8ca50: mov    esi,eax
    0x2d8ca52: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8ca57: mov    rbx,rax
    0x2d8ca5a: mov    rdi,rbx
    0x2d8ca5d: call   1e7fc90 <GameCore::Unit::Commands::NameUnit::NameUnit()@plt>
    0x2d8ca62: mov    rax,rbx
    0x2d8ca65: pop    rbx
    0x2d8ca66: ret
    */
    throw "TODO: reconstruct 0x2d8ca30";
}
// XP2 pending 0x2d8cb50
GameCore::Unit::Commands::NameUnit::NameUnit() {
    /* XP2 assembly
    0x2d8cb50: push   rbx
    0x2d8cb51: mov    rbx,rdi
    0x2d8cb54: call   1f4b4a0 <GameCore::Unit::Commands::BaseHandler::BaseHandler()@plt>
    0x2d8cb59: mov    rax,QWORD PTR [rip+0xd7e650]        # 3b0b1b0 <vtable for GameCore::Unit::Commands::NameUnit+0xe360>
    0x2d8cb60: add    rax,0x10
    0x2d8cb64: mov    QWORD PTR [rbx],rax
    0x2d8cb67: mov    DWORD PTR [rbx+0xc],0xad2ecad4
    0x2d8cb6e: pop    rbx
    0x2d8cb6f: ret
    */
    throw "TODO: reconstruct 0x2d8cb50";
}
// XP2 pending 0x2d8cb70
bool GameCore::Unit::Commands::NameUnit::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2d8cb70: push   r15
    0x2d8cb72: push   r14
    0x2d8cb74: push   rbx
    0x2d8cb75: mov    r14,rsi
    0x2d8cb78: mov    rbx,rdi
    0x2d8cb7b: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d8cb80: mov    r15,rax
    0x2d8cb83: mov    rax,QWORD PTR [rbx]
    0x2d8cb86: mov    rdi,rbx
    0x2d8cb89: call   QWORD PTR [rax+0x10]
    0x2d8cb8c: mov    rdi,r15
    0x2d8cb8f: mov    esi,eax
    0x2d8cb91: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d8cb96: test   rax,rax
    0x2d8cb99: je     2d8cc2b
    0x2d8cb9f: mov    rdi,r14
    0x2d8cba2: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2d8cba7: test   al,al
    0x2d8cba9: jne    2d8cbd3
    0x2d8cbab: mov    rdi,r14
    0x2d8cbae: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2d8cbb3: mov    rdi,rax
    0x2d8cbb6: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x2d8cbbb: test   rax,rax
    0x2d8cbbe: je     2d8cbd3
    0x2d8cbc0: lea    rsi,[rip+0x206a3b]        # 2f93602 <typeinfo name for GameCore::Unit::Commands::Manager+0x82>
    0x2d8cbc7: mov    rdi,rax
    0x2d8cbca: call   1fb52f0 <strcmp@plt>
    0x2d8cbcf: test   eax,eax
    0x2d8cbd1: jne    2d8cc2b
    0x2d8cbd3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2d8cbd8: mov    rbx,rax
    0x2d8cbdb: mov    rdi,r14
    0x2d8cbde: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2d8cbe3: mov    rdi,rbx
    0x2d8cbe6: mov    esi,eax
    0x2d8cbe8: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2d8cbed: test   rax,rax
    0x2d8cbf0: je     2d8cc02
    0x2d8cbf2: mov    rdi,rax
    0x2d8cbf5: call   1e23df0 <GameCore::Definition::Unit::IsImmediatelyName() const@plt>
    0x2d8cbfa: mov    ecx,eax
    0x2d8cbfc: mov    al,0x1
    0x2d8cbfe: test   cl,cl
    0x2d8cc00: jne    2d8cc4b
    0x2d8cc02: mov    rdi,r14
    0x2d8cc05: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2d8cc0a: mov    rbx,rax
    0x2d8cc0d: mov    rdi,rbx
    0x2d8cc10: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2d8cc15: mov    rcx,QWORD PTR [rip+0xd807b4]        # 3b0d3d0 <String::Base<(String::Encoding)1>::EmptyString>
    0x2d8cc1c: mov    rsi,QWORD PTR [rcx]
    0x2d8cc1f: mov    rdi,rax
    0x2d8cc22: call   1e2d960 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator!=(char const*) const@plt>
    0x2d8cc27: test   al,al
    0x2d8cc29: je     2d8cc2f
    0x2d8cc2b: xor    eax,eax
    0x2d8cc2d: jmp    2d8cc4b
    0x2d8cc2f: mov    rdi,rbx
    0x2d8cc32: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2d8cc37: mov    ebx,eax
    0x2d8cc39: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2d8cc3e: mov    rdi,rax
    0x2d8cc41: call   1ee75d0 <GameCore::Game::GlobalParameters::UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME() const@plt>
    0x2d8cc46: cmp    ebx,eax
    0x2d8cc48: setg   al
    0x2d8cc4b: pop    rbx
    0x2d8cc4c: pop    r14
    0x2d8cc4e: pop    r15
    0x2d8cc50: ret
    */
    throw "TODO: reconstruct 0x2d8cb70";
}
// XP2 pending 0x2d8cc60
void GameCore::Unit::Commands::NameUnit::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand) {
    /* XP2 assembly
    0x2d8cc60: push   r15
    0x2d8cc62: push   r14
    0x2d8cc64: push   r12
    0x2d8cc66: push   rbx
    0x2d8cc67: sub    rsp,0x18
    0x2d8cc6b: mov    r14,rdx
    0x2d8cc6e: mov    rbx,rsi
    0x2d8cc71: mov    r15,rdi
    0x2d8cc74: mov    rsi,QWORD PTR [r14+0x8]
    0x2d8cc78: add    rsi,0x10
    0x2d8cc7c: lea    rdi,[rsp+0x10]
    0x2d8cc81: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d8cc86: test   rbx,rbx
    0x2d8cc89: je     2d8ccd8
    0x2d8cc8b: mov    rdi,rbx
    0x2d8cc8e: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x2d8cc93: mov    r12,rax
    0x2d8cc96: lea    rdi,[rsp+0x8]
    0x2d8cc9b: lea    rsi,[rsp+0x10]
    0x2d8cca0: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d8cca5: lea    rsi,[rsp+0x8]
    0x2d8ccaa: mov    rdi,r12
    0x2d8ccad: call   1e67a60 <GameCore::Unit::Experience::SetVeteranName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>)@plt>
    0x2d8ccb2: lea    rdi,[rsp+0x8]
    0x2d8ccb7: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d8ccbc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d8ccc1: mov    rdi,rax
    0x2d8ccc4: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2d8ccc9: lea    rdi,[rax+0x1608]
    0x2d8ccd0: mov    rsi,rbx
    0x2d8ccd3: call   1e19890 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance*)@plt>
    0x2d8ccd8: mov    rdi,r15
    0x2d8ccdb: mov    rsi,rbx
    0x2d8ccde: mov    rdx,r14
    0x2d8cce1: call   1f34c60 <GameCore::Unit::Commands::BaseHandler::Start(GameCore::Unit::Instance*, GameCore::Unit::Commands::Command const&)@plt>
    0x2d8cce6: lea    rdi,[rsp+0x10]
    0x2d8cceb: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d8ccf0: add    rsp,0x18
    0x2d8ccf4: pop    rbx
    0x2d8ccf5: pop    r12
    0x2d8ccf7: pop    r14
    0x2d8ccf9: pop    r15
    0x2d8ccfb: ret
    0x2d8ccfc: jmp    2d8cd0d
    0x2d8ccfe: mov    rbx,rax
    0x2d8cd01: lea    rdi,[rsp+0x8]
    0x2d8cd06: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d8cd0b: jmp    2d8cd10
    0x2d8cd0d: mov    rbx,rax
    0x2d8cd10: lea    rdi,[rsp+0x10]
    0x2d8cd15: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d8cd1a: mov    rdi,rbx
    0x2d8cd1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8cc60";
}
// XP2 pending 0x2d8cdb0
GameCore::SharedParameters::InstanceRef GameCore::Unit::Commands::NameUnit::MakeParameters() const {
    /* XP2 assembly
    0x2d8cdb0: push   rbp
    0x2d8cdb1: push   r14
    0x2d8cdb3: push   rbx
    0x2d8cdb4: mov    rbx,rdi
    0x2d8cdb7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8cdbc: mov    r14d,eax
    0x2d8cdbf: lea    rdx,[rip+0x2067dc]        # 2f935a2 <typeinfo name for GameCore::Unit::Commands::Manager+0x22>
    0x2d8cdc6: mov    edi,0x18
    0x2d8cdcb: mov    ecx,0x9c
    0x2d8cdd0: mov    r8d,0x33
    0x2d8cdd6: xor    r9d,r9d
    0x2d8cdd9: mov    esi,r14d
    0x2d8cddc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8cde1: mov    rbp,rax
    0x2d8cde4: xorps  xmm0,xmm0
    0x2d8cde7: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d8cdeb: mov    QWORD PTR [rbp+0x10],0x0
    0x2d8cdf3: mov    rdi,rbp
    0x2d8cdf6: call   1f46b70 <GameCore::Unit::Commands::NameUnit::ClassParameters::ClassParameters()@plt>
    0x2d8cdfb: xor    edx,edx
    0x2d8cdfd: mov    rdi,rbx
    0x2d8ce00: mov    rsi,rbp
    0x2d8ce03: call   1e2fd50 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::Unit::Commands::NameUnit::ClassParameters>(GameCore::Unit::Commands::NameUnit::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::Unit::Commands::NameUnit::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2d8ce08: mov    rax,rbx
    0x2d8ce0b: pop    rbx
    0x2d8ce0c: pop    r14
    0x2d8ce0e: pop    rbp
    0x2d8ce0f: ret
    0x2d8ce10: mov    rbx,rax
    0x2d8ce13: lea    rdx,[rip+0x206788]        # 2f935a2 <typeinfo name for GameCore::Unit::Commands::Manager+0x22>
    0x2d8ce1a: mov    ecx,0x9c
    0x2d8ce1f: mov    r8d,0x33
    0x2d8ce25: xor    r9d,r9d
    0x2d8ce28: mov    rdi,rbp
    0x2d8ce2b: mov    esi,r14d
    0x2d8ce2e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d8ce33: mov    rdi,rbx
    0x2d8ce36: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8cdb0";
}
// XP2 pending 0x2d8cb30
GameCore::UnitCommandTypes GameCore::Unit::Commands::NameUnit::GetCommandType() {
    /* XP2 assembly
    0x2d8cb30: push   rax
    0x2d8cb31: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cb36: mov    rcx,QWORD PTR [rax]
    0x2d8cb39: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d8cb40: mov    esi,0xad2ecad4
    0x2d8cb45: mov    rdi,rax
    0x2d8cb48: pop    rax
    0x2d8cb49: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d8cb30";
}
// XP2 pending 0x2d8cd30
bool GameCore::Unit::Commands::NameUnit::MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d8cd30: push   rbx
    0x2d8cd31: mov    rbx,rsi
    0x2d8cd34: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd39: mov    rcx,QWORD PTR [rax]
    0x2d8cd3c: mov    esi,0xad2ecad4
    0x2d8cd41: mov    rdi,rax
    0x2d8cd44: call   QWORD PTR [rcx+0x90]
    0x2d8cd4a: mov    DWORD PTR [rbx],eax
    0x2d8cd4c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd51: mov    rcx,QWORD PTR [rax]
    0x2d8cd54: mov    rdi,rax
    0x2d8cd57: mov    rsi,rbx
    0x2d8cd5a: call   QWORD PTR [rcx+0xa0]
    0x2d8cd60: mov    al,0x1
    0x2d8cd62: pop    rbx
    0x2d8cd63: ret
    */
    throw "TODO: reconstruct 0x2d8cd30";
}
// XP2 pending 0x2d8cd70
bool GameCore::Unit::Commands::NameUnit::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d8cd70: push   rbx
    0x2d8cd71: mov    rbx,rdx
    0x2d8cd74: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd79: mov    rcx,QWORD PTR [rax]
    0x2d8cd7c: mov    esi,0xad2ecad4
    0x2d8cd81: mov    rdi,rax
    0x2d8cd84: call   QWORD PTR [rcx+0x90]
    0x2d8cd8a: mov    DWORD PTR [rbx],eax
    0x2d8cd8c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd91: mov    rcx,QWORD PTR [rax]
    0x2d8cd94: mov    rdi,rax
    0x2d8cd97: mov    rsi,rbx
    0x2d8cd9a: call   QWORD PTR [rcx+0xa0]
    0x2d8cda0: mov    al,0x1
    0x2d8cda2: pop    rbx
    0x2d8cda3: ret
    */
    throw "TODO: reconstruct 0x2d8cd70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::NameUnit::ClassParameters
// XP2 pending 0x2d8ce70
GameCore::Unit::Commands::NameUnit::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x2d8ce70: push   r14
    0x2d8ce72: push   rbx
    0x2d8ce73: push   rax
    0x2d8ce74: mov    rbx,rdi
    0x2d8ce77: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d8ce7c: mov    rax,QWORD PTR [rip+0xd8804d]        # 3b14ed0 <vtable for GameCore::Unit::Commands::NameUnit::ClassParameters+0x18020>
    0x2d8ce83: add    rax,0x10
    0x2d8ce87: mov    QWORD PTR [rbx],rax
    0x2d8ce8a: lea    rdi,[rbx+0x10]
    0x2d8ce8e: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d8ce93: add    rsp,0x8
    0x2d8ce97: pop    rbx
    0x2d8ce98: pop    r14
    0x2d8ce9a: ret
    0x2d8ce9b: mov    r14,rax
    0x2d8ce9e: mov    rdi,rbx
    0x2d8cea1: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d8cea6: mov    rdi,r14
    0x2d8cea9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d8ce70";
}
// XP2 pending 0x2d8cf20
GameCore::Unit::Commands::NameUnit::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d8cf20: push   rbx
    0x2d8cf21: mov    rbx,rdi
    0x2d8cf24: mov    rax,QWORD PTR [rip+0xd87fa5]        # 3b14ed0 <vtable for GameCore::Unit::Commands::NameUnit::ClassParameters+0x18020>
    0x2d8cf2b: add    rax,0x10
    0x2d8cf2f: mov    QWORD PTR [rbx],rax
    0x2d8cf32: lea    rdi,[rbx+0x10]
    0x2d8cf36: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d8cf3b: mov    rdi,rbx
    0x2d8cf3e: pop    rbx
    0x2d8cf3f: jmp    1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d8cf20";
}
// XP2 pending 0x2d8cf50
GameCore::Unit::Commands::NameUnit::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d8cf50: push   rbx
    0x2d8cf51: mov    rbx,rdi
    0x2d8cf54: call   1edc120 <GameCore::Unit::Commands::NameUnit::ClassParameters::~ClassParameters()@plt>
    0x2d8cf59: mov    rdi,rbx
    0x2d8cf5c: pop    rbx
    0x2d8cf5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8cf50";
}
// XP2 pending 0x2d8cab0
bool GameCore::Unit::Commands::NameUnit::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d8cab0: push   r14
    0x2d8cab2: push   rbx
    0x2d8cab3: push   rax
    0x2d8cab4: mov    rbx,rsi
    0x2d8cab7: mov    r14,rdi
    0x2d8caba: lea    rsi,[rsp+0x4]
    0x2d8cabf: mov    rdi,rbx
    0x2d8cac2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d8cac7: lea    rsi,[r14+0x8]
    0x2d8cacb: mov    rdi,rbx
    0x2d8cace: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d8cad3: lea    rsi,[r14+0x10]
    0x2d8cad7: mov    rdi,rbx
    0x2d8cada: call   1f79eb0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&)@plt>
    0x2d8cadf: mov    al,0x1
    0x2d8cae1: add    rsp,0x8
    0x2d8cae5: pop    rbx
    0x2d8cae6: pop    r14
    0x2d8cae8: ret
    */
    throw "TODO: reconstruct 0x2d8cab0";
}
// XP2 pending 0x2d8ca70
bool GameCore::Unit::Commands::NameUnit::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d8ca70: push   r14
    0x2d8ca72: push   rbx
    0x2d8ca73: push   rax
    0x2d8ca74: mov    rbx,rsi
    0x2d8ca77: mov    r14,rdi
    0x2d8ca7a: lea    rsi,[rip+0x206b9f]        # 2f93620 <GameCore::Unit::Commands::CurrentVersion>
    0x2d8ca81: mov    rdi,rbx
    0x2d8ca84: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d8ca89: lea    rsi,[r14+0x8]
    0x2d8ca8d: mov    rdi,rbx
    0x2d8ca90: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d8ca95: lea    rsi,[r14+0x10]
    0x2d8ca99: mov    rdi,rbx
    0x2d8ca9c: call   1ed3100 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d8caa1: mov    al,0x1
    0x2d8caa3: add    rsp,0x8
    0x2d8caa7: pop    rbx
    0x2d8caa8: pop    r14
    0x2d8caaa: ret
    */
    throw "TODO: reconstruct 0x2d8ca70";
}
// XP2 pending 0x2d8caf0
bool GameCore::Unit::Commands::NameUnit::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x2d8caf0: push   rbx
    0x2d8caf1: mov    rax,rsi
    0x2d8caf4: mov    rbx,rdi
    0x2d8caf7: mov    rcx,QWORD PTR [rax]
    0x2d8cafa: mov    esi,0xd98081f5
    0x2d8caff: mov    rdi,rax
    0x2d8cb02: call   QWORD PTR [rcx+0x60]
    0x2d8cb05: test   rax,rax
    0x2d8cb08: je     2d8cb21
    0x2d8cb0a: mov    rdi,rax
    0x2d8cb0d: call   1e75de0 <char const* Data::TypedVariant::GetAs<char const>() const@plt>
    0x2d8cb12: add    rbx,0x10
    0x2d8cb16: mov    rdi,rbx
    0x2d8cb19: mov    rsi,rax
    0x2d8cb1c: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2d8cb21: mov    al,0x1
    0x2d8cb23: pop    rbx
    0x2d8cb24: ret
    */
    throw "TODO: reconstruct 0x2d8caf0";
}
#endif // XP2 scaffold
