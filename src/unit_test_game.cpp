
#if 0 // XP2 scaffold
// GameCore::UnitTest::Game
// XP2 pending 0x2dcaa80
void GameCore::UnitTest::Game::TestSetup(GameCore::Game::Instance * pkInstance) {
    /* XP2 assembly
    0x2dcaa80: mov    QWORD PTR [rip+0xe3d299],rdi        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcaa87: ret
    */
    throw "TODO: reconstruct 0x2dcaa80";
}
// XP2 pending 0x2dcaa90
void GameCore::UnitTest::Game::TestMessages() {
    /* XP2 assembly
    0x2dcaa90: push   rbx
    0x2dcaa91: sub    rsp,0x60
    0x2dcaa95: lea    rbx,[rsp+0x38]
    0x2dcaa9a: mov    rdi,rbx
    0x2dcaa9d: call   1f45420 <GameCore::UnitTest::TestUnitMessage::TestUnitMessage()@plt>
    0x2dcaaa2: mov    rdi,rbx
    0x2dcaaa5: call   1e34800 <GameCore::Messages::Manager::RegisterMessage(GameCore::Messages::BaseMessage const&)@plt>
    0x2dcaaaa: lea    rdi,[rsp+0x10]
    0x2dcaaaf: call   1f45420 <GameCore::UnitTest::TestUnitMessage::TestUnitMessage()@plt>
    0x2dcaab4: lea    rdi,[rsp+0x8]
    0x2dcaab9: xor    esi,esi
    0x2dcaabb: mov    edx,0x1
    0x2dcaac0: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2dcaac5: lea    rdi,[rsp+0x10]
    0x2dcaaca: lea    rsi,[rsp+0x8]
    0x2dcaacf: mov    edx,0x1
    0x2dcaad4: mov    ecx,0x2
    0x2dcaad9: call   1fa1af0 <GameCore::Messages::GenericUnitMessage::Init(GameCore::Player::ComponentID const&, int, int)@plt>
    0x2dcaade: lea    rdi,[rsp+0x10]
    0x2dcaae3: call   1fb9798 <GameCore::Messages::Manager::BroadcastMessage(GameCore::Messages::BaseMessage&)@plt>
    0x2dcaae8: lea    rdi,[rsp+0x10]
    0x2dcaaed: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcaaf2: lea    rdi,[rsp+0x38]
    0x2dcaaf7: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcaafc: add    rsp,0x60
    0x2dcab00: pop    rbx
    0x2dcab01: ret
    0x2dcab02: jmp    2dcab0e
    0x2dcab04: mov    rbx,rax
    0x2dcab07: jmp    2dcab1b
    0x2dcab09: mov    rbx,rax
    0x2dcab0c: jmp    2dcab1b
    0x2dcab0e: mov    rbx,rax
    0x2dcab11: lea    rdi,[rsp+0x10]
    0x2dcab16: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcab1b: lea    rdi,[rsp+0x38]
    0x2dcab20: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcab25: mov    rdi,rbx
    0x2dcab28: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dcaa90";
}
// XP2 pending 0x2dcab30
void GameCore::UnitTest::Game::Test(GameCore::Game::Instance * pkInstance) {
    /* XP2 assembly
    0x2dcab30: push   rax
    0x2dcab31: call   1f61ac0 <GameCore::UnitTest::Game::TestSetup(GameCore::Game::Instance*)@plt>
    0x2dcab36: call   1f7fa90 <GameCore::UnitTest::Game::TestUnits()@plt>
    0x2dcab3b: call   1f38ec0 <GameCore::UnitTest::Game::TestFormations()@plt>
    0x2dcab40: call   1f0a940 <GameCore::UnitTest::Game::TestCities()@plt>
    0x2dcab45: call   1f9aa40 <GameCore::UnitTest::Game::TestTurnProcessing()@plt>
    0x2dcab4a: pop    rax
    0x2dcab4b: jmp    1e3e4c0 <GameCore::UnitTest::Game::TestCleanUp()@plt>
    */
    throw "TODO: reconstruct 0x2dcab30";
}
// XP2 pending 0x2dcab50
void GameCore::UnitTest::Game::TestMap() {
    /* XP2 assembly
    0x2dcab50: ret
    */
    throw "TODO: reconstruct 0x2dcab50";
}
// XP2 pending 0x2dcab60
void GameCore::UnitTest::Game::TestUnits() {
    /* XP2 assembly
    0x2dcab60: push   rbp
    0x2dcab61: push   r15
    0x2dcab63: push   r14
    0x2dcab65: push   r13
    0x2dcab67: push   r12
    0x2dcab69: push   rbx
    0x2dcab6a: sub    rsp,0x48
    0x2dcab6e: mov    rdi,QWORD PTR [rip+0xe3d1ab]        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcab75: test   rdi,rdi
    0x2dcab78: je     2dcad3b
    0x2dcab7e: xor    esi,esi
    0x2dcab80: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dcab85: mov    rdi,rax
    0x2dcab88: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2dcab8d: mov    r12,rax
    0x2dcab90: lea    rbx,[rsp+0x28]
    0x2dcab95: mov    rdi,rbx
    0x2dcab98: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2dcab9d: lea    rdi,[rip+0x2f781]        # 2dfa325 <_fini+0x351>
    0x2dcaba4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2dcaba9: mov    DWORD PTR [rsp+0x2c],eax
    0x2dcabad: mov    rdi,r12
    0x2dcabb0: mov    rsi,rbx
    0x2dcabb3: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2dcabb8: mov    r15,rax
    0x2dcabbb: lea    rdi,[rip+0x1d02ac]        # 2f9ae6e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x2e>
    0x2dcabc2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2dcabc7: mov    DWORD PTR [rsp+0x2c],eax
    0x2dcabcb: mov    rdi,r12
    0x2dcabce: mov    rsi,rbx
    0x2dcabd1: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2dcabd6: mov    r14,rax
    0x2dcabd9: test   r15,r15
    0x2dcabdc: je     2dcac99
    0x2dcabe2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dcabe7: mov    rbx,rax
    0x2dcabea: test   rbx,rbx
    0x2dcabed: je     2dcac99
    0x2dcabf3: mov    rdi,rbx
    0x2dcabf6: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2dcabfb: mov    ecx,eax
    0x2dcabfd: shr    ecx,0x1f
    0x2dcac00: lea    ebp,[rcx+rax*1]
    0x2dcac03: sar    ebp,1
    0x2dcac05: mov    rdi,rbx
    0x2dcac08: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2dcac0d: mov    ecx,eax
    0x2dcac0f: shr    ecx,0x1f
    0x2dcac12: lea    edx,[rcx+rax*1]
    0x2dcac15: sar    edx,1
    0x2dcac17: mov    rdi,rsp
    0x2dcac1a: mov    esi,ebp
    0x2dcac1c: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2dcac21: mov    esi,DWORD PTR [rsp]
    0x2dcac24: mov    edx,DWORD PTR [rsp+0x4]
    0x2dcac28: mov    ecx,0x1
    0x2dcac2d: xor    r8d,r8d
    0x2dcac30: mov    rdi,r15
    0x2dcac33: call   1e36de0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, int, int, unsigned int, unsigned int)@plt>
    0x2dcac38: mov    esi,DWORD PTR [rsp]
    0x2dcac3b: mov    edx,DWORD PTR [rsp+0x4]
    0x2dcac3f: add    esi,0x1
    0x2dcac42: mov    ecx,0x1
    0x2dcac47: xor    r8d,r8d
    0x2dcac4a: mov    rdi,r15
    0x2dcac4d: call   1e36de0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, int, int, unsigned int, unsigned int)@plt>
    0x2dcac52: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2dcac57: mov    rbx,rax
    0x2dcac5a: mov    rax,QWORD PTR [rbx]
    0x2dcac5d: mov    rbp,QWORD PTR [rax+0x68]
    0x2dcac61: mov    esi,DWORD PTR [rsp]
    0x2dcac64: mov    edx,DWORD PTR [rsp+0x4]
    0x2dcac68: add    esi,0x2
    0x2dcac6b: lea    r13,[rsp+0x8]
    0x2dcac70: xor    ecx,ecx
    0x2dcac72: mov    rdi,r13
    0x2dcac75: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2dcac7a: xor    ecx,ecx
    0x2dcac7c: mov    rdi,rbx
    0x2dcac7f: mov    rsi,r15
    0x2dcac82: mov    rdx,r13
    0x2dcac85: call   rbp
    0x2dcac87: lea    rdi,[rsp+0x8]
    0x2dcac8c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2dcac91: mov    rdi,r15
    0x2dcac94: call   1ef7bc0 <GameCore::Unit::Placement::Remove(GameCore::Unit::Instance*)@plt>
    0x2dcac99: lea    rbx,[rsp+0x8]
    0x2dcac9e: mov    rdi,rbx
    0x2dcaca1: call   1e02400 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::iterator()@plt>
    0x2dcaca6: mov    rdi,r12
    0x2dcaca9: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2dcacae: mov    QWORD PTR [rsp],rax
    0x2dcacb2: mov    rsi,rsp
    0x2dcacb5: mov    rdi,rbx
    0x2dcacb8: call   1e0c620 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2dcacbd: mov    rdi,r12
    0x2dcacc0: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2dcacc5: mov    QWORD PTR [rsp],rax
    0x2dcacc9: mov    rsi,rsp
    0x2dcaccc: mov    rdi,rbx
    0x2dcaccf: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2dcacd4: test   al,al
    0x2dcacd6: je     2dcad0b
    0x2dcacd8: lea    rbx,[rsp+0x8]
    0x2dcacdd: mov    r13,rsp
    0x2dcace0: mov    rdi,rbx
    0x2dcace3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2dcace8: mov    rdi,rbx
    0x2dcaceb: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2dcacf0: mov    rdi,r12
    0x2dcacf3: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2dcacf8: mov    QWORD PTR [rsp],rax
    0x2dcacfc: mov    rdi,rbx
    0x2dcacff: mov    rsi,r13
    0x2dcad02: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2dcad07: test   al,al
    0x2dcad09: jne    2dcace0
    0x2dcad0b: test   r15,r15
    0x2dcad0e: je     2dcad23
    0x2dcad10: mov    rdi,r15
    0x2dcad13: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcad18: mov    rdi,r12
    0x2dcad1b: mov    rsi,r15
    0x2dcad1e: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2dcad23: test   r14,r14
    0x2dcad26: je     2dcad3b
    0x2dcad28: mov    rdi,r14
    0x2dcad2b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcad30: mov    rdi,r12
    0x2dcad33: mov    rsi,r14
    0x2dcad36: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2dcad3b: add    rsp,0x48
    0x2dcad3f: pop    rbx
    0x2dcad40: pop    r12
    0x2dcad42: pop    r13
    0x2dcad44: pop    r14
    0x2dcad46: pop    r15
    0x2dcad48: pop    rbp
    0x2dcad49: ret
    0x2dcad4a: mov    rbx,rax
    0x2dcad4d: lea    rdi,[rsp+0x8]
    0x2dcad52: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2dcad57: mov    rdi,rbx
    0x2dcad5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dcab60";
}
// XP2 pending 0x2dcad60
void GameCore::UnitTest::Game::TestFormations() {
    /* XP2 assembly
    0x2dcad60: push   r15
    0x2dcad62: push   r14
    0x2dcad64: push   r13
    0x2dcad66: push   r12
    0x2dcad68: push   rbx
    0x2dcad69: sub    rsp,0x20
    0x2dcad6d: mov    rdi,QWORD PTR [rip+0xe3cfac]        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcad74: test   rdi,rdi
    0x2dcad77: je     2dcae42
    0x2dcad7d: xor    esi,esi
    0x2dcad7f: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dcad84: mov    rbx,rax
    0x2dcad87: mov    rdi,rbx
    0x2dcad8a: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2dcad8f: mov    r15,rax
    0x2dcad92: mov    rdi,rbx
    0x2dcad95: call   1e40a50 <GameCore::Player::Instance::EditFormations()@plt>
    0x2dcad9a: mov    r14,rax
    0x2dcad9d: mov    r12,rsp
    0x2dcada0: mov    rdi,r12
    0x2dcada3: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2dcada8: lea    rdi,[rip+0x2f576]        # 2dfa325 <_fini+0x351>
    0x2dcadaf: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2dcadb4: mov    DWORD PTR [rsp+0x4],eax
    0x2dcadb8: mov    rdi,r15
    0x2dcadbb: mov    rsi,r12
    0x2dcadbe: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2dcadc3: mov    rbx,rax
    0x2dcadc6: mov    rdi,rbx
    0x2dcadc9: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcadce: mov    rdi,r14
    0x2dcadd1: mov    esi,eax
    0x2dcadd3: call   1f99e60 <GameCore::Player::Formations::Create(unsigned int)@plt>
    0x2dcadd8: mov    r13,rax
    0x2dcaddb: lea    rdi,[rip+0x1d0098]        # 2f9ae7a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x3a>
    0x2dcade2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2dcade7: mov    DWORD PTR [rsp+0x4],eax
    0x2dcadeb: mov    rdi,r15
    0x2dcadee: mov    rsi,r12
    0x2dcadf1: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2dcadf6: mov    rdi,rax
    0x2dcadf9: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcadfe: mov    rdi,r13
    0x2dcae01: mov    esi,eax
    0x2dcae03: call   1e0d520 <GameCore::Formation::Instance::AddUnit(unsigned int)@plt>
    0x2dcae08: mov    rdi,rbx
    0x2dcae0b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcae10: mov    rdi,r13
    0x2dcae13: mov    esi,eax
    0x2dcae15: call   1edfb10 <GameCore::Formation::Instance::RemoveUnit(unsigned int)@plt>
    0x2dcae1a: mov    rdi,rbx
    0x2dcae1d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2dcae22: mov    rdi,r14
    0x2dcae25: mov    esi,eax
    0x2dcae27: call   1f99e60 <GameCore::Player::Formations::Create(unsigned int)@plt>
    0x2dcae2c: mov    rbx,rax
    0x2dcae2f: mov    rdi,rbx
    0x2dcae32: call   1ec3150 <GameCore::Formation::Instance::GetID() const@plt>
    0x2dcae37: mov    rdi,r14
    0x2dcae3a: mov    rsi,rbx
    0x2dcae3d: call   1ef5140 <GameCore::Player::Formations::Destroy(GameCore::Formation::Instance*)@plt>
    0x2dcae42: add    rsp,0x20
    0x2dcae46: pop    rbx
    0x2dcae47: pop    r12
    0x2dcae49: pop    r13
    0x2dcae4b: pop    r14
    0x2dcae4d: pop    r15
    0x2dcae4f: ret
    */
    throw "TODO: reconstruct 0x2dcad60";
}
// XP2 pending 0x2dcae50
void GameCore::UnitTest::Game::TestCities() {
    /* XP2 assembly
    0x2dcae50: push   rbp
    0x2dcae51: push   r15
    0x2dcae53: push   r14
    0x2dcae55: push   rbx
    0x2dcae56: sub    rsp,0x38
    0x2dcae5a: mov    rdi,QWORD PTR [rip+0xe3cebf]        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcae61: test   rdi,rdi
    0x2dcae64: je     2dcaf96
    0x2dcae6a: xor    esi,esi
    0x2dcae6c: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dcae71: mov    r14,rax
    0x2dcae74: mov    rdi,r14
    0x2dcae77: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2dcae7c: mov    r15,rax
    0x2dcae7f: lea    rdi,[rsp+0x18]
    0x2dcae84: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2dcae89: mov    rdi,r15
    0x2dcae8c: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2dcae91: test   eax,eax
    0x2dcae93: sete   BYTE PTR [rsp+0x30]
    0x2dcae98: je     2dcae9e
    0x2dcae9a: xor    eax,eax
    0x2dcae9c: jmp    2dcaeb0
    0x2dcae9e: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x2dcaea3: xor    edx,edx
    0x2dcaea5: mov    rdi,rax
    0x2dcaea8: mov    rsi,r14
    0x2dcaeab: call   1e6fd90 <GameCore::Rules::Players::Instance::CanSetOriginalCapital(GameCore::Player::Instance const*, GameCore::City::Instance const*)@plt>
    0x2dcaeb0: mov    BYTE PTR [rsp+0x31],al
    0x2dcaeb4: lea    rdi,[rsp+0x8]
    0x2dcaeb9: call   1e24240 <GameCore::City::Placement::Parameters::Parameters()@plt>
    0x2dcaebe: lea    rsi,[rsp+0x18]
    0x2dcaec3: lea    rdx,[rsp+0x8]
    0x2dcaec8: xor    ecx,ecx
    0x2dcaeca: mov    rdi,r15
    0x2dcaecd: call   1e2a5a0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, GameCore::City::Placement::Parameters const&, bool)@plt>
    0x2dcaed2: mov    r14,rax
    0x2dcaed5: test   r14,r14
    0x2dcaed8: je     2dcaf2d
    0x2dcaeda: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dcaedf: mov    rbx,rax
    0x2dcaee2: test   rbx,rbx
    0x2dcaee5: je     2dcaf2d
    0x2dcaee7: mov    rdi,rbx
    0x2dcaeea: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2dcaeef: mov    ecx,eax
    0x2dcaef1: sar    ecx,0x1f
    0x2dcaef4: shr    ecx,0x1e
    0x2dcaef7: lea    ebp,[rcx+rax*1]
    0x2dcaefa: sar    ebp,0x2
    0x2dcaefd: mov    rdi,rbx
    0x2dcaf00: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2dcaf05: mov    ecx,eax
    0x2dcaf07: shr    ecx,0x1f
    0x2dcaf0a: lea    edx,[rcx+rax*1]
    0x2dcaf0d: sar    edx,1
    0x2dcaf0f: lea    rdi,[rsp+0x8]
    0x2dcaf14: mov    esi,ebp
    0x2dcaf16: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2dcaf1b: mov    esi,DWORD PTR [rsp+0x8]
    0x2dcaf1f: mov    edx,DWORD PTR [rsp+0xc]
    0x2dcaf23: xor    ecx,ecx
    0x2dcaf25: mov    rdi,r14
    0x2dcaf28: call   1eb3b30 <GameCore::City::Placement::Set(GameCore::City::Instance*, int, int, bool)@plt>
    0x2dcaf2d: lea    rdi,[rsp+0x8]
    0x2dcaf32: call   1e912d0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::iterator()@plt>
    0x2dcaf37: mov    rdi,r15
    0x2dcaf3a: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2dcaf3f: mov    QWORD PTR [rsp+0x10],rax
    0x2dcaf44: lea    rbx,[rsp+0x8]
    0x2dcaf49: lea    r14,[rsp+0x10]
    0x2dcaf4e: mov    rdi,rbx
    0x2dcaf51: mov    rsi,r14
    0x2dcaf54: call   1e02f20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2dcaf59: jmp    2dcaf70
    0x2dcaf5b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2dcaf60: mov    rdi,rbx
    0x2dcaf63: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2dcaf68: mov    rdi,rbx
    0x2dcaf6b: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2dcaf70: mov    rdi,r15
    0x2dcaf73: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2dcaf78: mov    QWORD PTR [rsp+0x10],rax
    0x2dcaf7d: mov    rdi,rbx
    0x2dcaf80: mov    rsi,r14
    0x2dcaf83: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2dcaf88: test   al,al
    0x2dcaf8a: jne    2dcaf60
    0x2dcaf8c: lea    rdi,[rsp+0x18]
    0x2dcaf91: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2dcaf96: add    rsp,0x38
    0x2dcaf9a: pop    rbx
    0x2dcaf9b: pop    r14
    0x2dcaf9d: pop    r15
    0x2dcaf9f: pop    rbp
    0x2dcafa0: ret
    0x2dcafa1: jmp    2dcafab
    0x2dcafa3: jmp    2dcafab
    0x2dcafa5: jmp    2dcafab
    0x2dcafa7: jmp    2dcafab
    0x2dcafa9: jmp    2dcafab
    0x2dcafab: mov    rbx,rax
    0x2dcafae: lea    rdi,[rsp+0x18]
    0x2dcafb3: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2dcafb8: mov    rdi,rbx
    0x2dcafbb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dcae50";
}
// XP2 pending 0x2dcb050
void GameCore::UnitTest::Game::TestCleanUp() {
    /* XP2 assembly
    0x2dcb050: mov    QWORD PTR [rip+0xe3ccc5],0x0        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcb05b: ret
    */
    throw "TODO: reconstruct 0x2dcb050";
}
// XP2 pending 0x2dcafc0
void GameCore::UnitTest::Game::TestTurnProcessing() {
    /* XP2 assembly
    0x2dcafc0: push   rbp
    0x2dcafc1: push   r14
    0x2dcafc3: push   rbx
    0x2dcafc4: mov    rdi,QWORD PTR [rip+0xe3cd55]        # 3c07d20 <GameCore::UnitTest::ms_pkGameInstance>
    0x2dcafcb: test   rdi,rdi
    0x2dcafce: je     2dcb03c
    0x2dcafd0: xor    esi,esi
    0x2dcafd2: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dcafd7: mov    rbx,rax
    0x2dcafda: mov    rdi,rbx
    0x2dcafdd: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2dcafe2: mov    r14,rax
    0x2dcafe5: mov    esi,0x3
    0x2dcafea: xor    edx,edx
    0x2dcafec: mov    rdi,r14
    0x2dcafef: call   1fb7080 <GameCore::Player::Techs::SetResearchingTech(GameCore::TechTypes, GameCore::Player::Techs::InsertMode)@plt>
    0x2dcaff4: mov    ebp,0x5
    0x2dcaff9: nop    DWORD PTR [rax+0x0]
    0x2dcb000: mov    rdi,rbx
    0x2dcb003: call   1eebb70 <GameCore::Player::Instance::EditTurnManager()@plt>
    0x2dcb008: mov    esi,0x1
    0x2dcb00d: mov    rdi,rax
    0x2dcb010: call   1e6a420 <GameCore::Player::TurnManager::DoTurnActivate(bool)@plt>
    0x2dcb015: add    ebp,0xffffffff
    0x2dcb018: jne    2dcb000
    0x2dcb01a: mov    esi,0x5
    0x2dcb01f: xor    edx,edx
    0x2dcb021: mov    rdi,r14
    0x2dcb024: call   1fb8868 <GameCore::Player::Techs::TriggerBoost(GameCore::TechTypes, GameCore::BoostSource)@plt>
    0x2dcb029: mov    esi,0x3
    0x2dcb02e: xor    edx,edx
    0x2dcb030: mov    rdi,r14
    0x2dcb033: pop    rbx
    0x2dcb034: pop    r14
    0x2dcb036: pop    rbp
    0x2dcb037: jmp    1fb8868 <GameCore::Player::Techs::TriggerBoost(GameCore::TechTypes, GameCore::BoostSource)@plt>
    0x2dcb03c: pop    rbx
    0x2dcb03d: pop    r14
    0x2dcb03f: pop    rbp
    0x2dcb040: ret
    */
    throw "TODO: reconstruct 0x2dcafc0";
}
// XP2 pending 0x2dcb060
void GameCore::UnitTest::Game::TestClassSizes() {
    /* XP2 assembly
    0x2dcb060: push   r14
    0x2dcb062: push   rbx
    0x2dcb063: push   rax
    0x2dcb064: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dcb069: mov    rcx,QWORD PTR [rax]
    0x2dcb06c: mov    esi,0x2a318542
    0x2dcb071: mov    rdi,rax
    0x2dcb074: call   QWORD PTR [rcx+0x48]
    0x2dcb077: mov    rbx,rax
    0x2dcb07a: test   rbx,rbx
    0x2dcb07d: je     2dcb362
    0x2dcb083: mov    rax,QWORD PTR [rbx]
    0x2dcb086: lea    rsi,[rip+0x1cfdfb]        # 2f9ae88 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x48>
    0x2dcb08d: mov    rdi,rbx
    0x2dcb090: call   QWORD PTR [rax+0x18]
    0x2dcb093: mov    r8,QWORD PTR [rbx]
    0x2dcb096: lea    r14,[rip+0x1cfdff]        # 2f9ae9c <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x5c>
    0x2dcb09d: lea    rdx,[rip+0x1cfecd]        # 2f9af71 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x131>
    0x2dcb0a4: mov    ecx,0xd10
    0x2dcb0a9: xor    eax,eax
    0x2dcb0ab: mov    rdi,rbx
    0x2dcb0ae: mov    rsi,r14
    0x2dcb0b1: call   QWORD PTR [r8+0x20]
    0x2dcb0b5: mov    r8,QWORD PTR [rbx]
    0x2dcb0b8: lea    rdx,[rip+0x1b7aa8]        # 2f82b67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x267>
    0x2dcb0bf: mov    ecx,0x18
    0x2dcb0c4: xor    eax,eax
    0x2dcb0c6: mov    rdi,rbx
    0x2dcb0c9: mov    rsi,r14
    0x2dcb0cc: call   QWORD PTR [r8+0x20]
    0x2dcb0d0: mov    r8,QWORD PTR [rbx]
    0x2dcb0d3: lea    rdx,[rip+0x1cfdd0]        # 2f9aeaa <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x6a>
    0x2dcb0da: mov    ecx,0x30
    0x2dcb0df: xor    eax,eax
    0x2dcb0e1: mov    rdi,rbx
    0x2dcb0e4: mov    rsi,r14
    0x2dcb0e7: call   QWORD PTR [r8+0x20]
    0x2dcb0eb: mov    r8,QWORD PTR [rbx]
    0x2dcb0ee: lea    rdx,[rip+0x1cfdc7]        # 2f9aebc <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x7c>
    0x2dcb0f5: mov    ecx,0x88
    0x2dcb0fa: xor    eax,eax
    0x2dcb0fc: mov    rdi,rbx
    0x2dcb0ff: mov    rsi,r14
    0x2dcb102: call   QWORD PTR [r8+0x20]
    0x2dcb106: mov    r8,QWORD PTR [rbx]
    0x2dcb109: lea    rdx,[rip+0x1b7a46]        # 2f82b56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x256>
    0x2dcb110: mov    ecx,0x50
    0x2dcb115: xor    eax,eax
    0x2dcb117: mov    rdi,rbx
    0x2dcb11a: mov    rsi,r14
    0x2dcb11d: call   QWORD PTR [r8+0x20]
    0x2dcb121: mov    r8,QWORD PTR [rbx]
    0x2dcb124: lea    rdx,[rip+0x1cfda1]        # 2f9aecc <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x8c>
    0x2dcb12b: mov    ecx,0x30
    0x2dcb130: xor    eax,eax
    0x2dcb132: mov    rdi,rbx
    0x2dcb135: mov    rsi,r14
    0x2dcb138: call   QWORD PTR [r8+0x20]
    0x2dcb13c: mov    r8,QWORD PTR [rbx]
    0x2dcb13f: lea    rdx,[rip+0x1b7a33]        # 2f82b79 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x279>
    0x2dcb146: mov    ecx,0x60
    0x2dcb14b: xor    eax,eax
    0x2dcb14d: mov    rdi,rbx
    0x2dcb150: mov    rsi,r14
    0x2dcb153: call   QWORD PTR [r8+0x20]
    0x2dcb157: mov    r8,QWORD PTR [rbx]
    0x2dcb15a: lea    rdx,[rip+0x1b7d97]        # 2f82ef8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5f8>
    0x2dcb161: mov    ecx,0xd0
    0x2dcb166: xor    eax,eax
    0x2dcb168: mov    rdi,rbx
    0x2dcb16b: mov    rsi,r14
    0x2dcb16e: call   QWORD PTR [r8+0x20]
    0x2dcb172: mov    r8,QWORD PTR [rbx]
    0x2dcb175: lea    rdx,[rip+0x1cfd5c]        # 2f9aed8 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x98>
    0x2dcb17c: mov    ecx,0x10
    0x2dcb181: xor    eax,eax
    0x2dcb183: mov    rdi,rbx
    0x2dcb186: mov    rsi,r14
    0x2dcb189: call   QWORD PTR [r8+0x20]
    0x2dcb18d: mov    r8,QWORD PTR [rbx]
    0x2dcb190: lea    rdx,[rip+0x1cfd57]        # 2f9aeee <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0xae>
    0x2dcb197: mov    ecx,0x10
    0x2dcb19c: xor    eax,eax
    0x2dcb19e: mov    rdi,rbx
    0x2dcb1a1: mov    rsi,r14
    0x2dcb1a4: call   QWORD PTR [r8+0x20]
    0x2dcb1a8: mov    r8,QWORD PTR [rbx]
    0x2dcb1ab: lea    rdx,[rip+0x1cfd5a]        # 2f9af0c <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0xcc>
    0x2dcb1b2: mov    ecx,0x84
    0x2dcb1b7: xor    eax,eax
    0x2dcb1b9: mov    rdi,rbx
    0x2dcb1bc: mov    rsi,r14
    0x2dcb1bf: call   QWORD PTR [r8+0x20]
    0x2dcb1c3: mov    r8,QWORD PTR [rbx]
    0x2dcb1c6: lea    rdx,[rip+0x1cfd55]        # 2f9af22 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0xe2>
    0x2dcb1cd: mov    ecx,0x1c
    0x2dcb1d2: xor    eax,eax
    0x2dcb1d4: mov    rdi,rbx
    0x2dcb1d7: mov    rsi,r14
    0x2dcb1da: call   QWORD PTR [r8+0x20]
    0x2dcb1de: mov    r8,QWORD PTR [rbx]
    0x2dcb1e1: lea    rdx,[rip+0x1cfd52]        # 2f9af3a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0xfa>
    0x2dcb1e8: mov    ecx,0x8
    0x2dcb1ed: xor    eax,eax
    0x2dcb1ef: mov    rdi,rbx
    0x2dcb1f2: mov    rsi,r14
    0x2dcb1f5: call   QWORD PTR [r8+0x20]
    0x2dcb1f9: mov    r8,QWORD PTR [rbx]
    0x2dcb1fc: lea    rdx,[rip+0x1cfd4c]        # 2f9af4f <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x10f>
    0x2dcb203: mov    ecx,0x4
    0x2dcb208: xor    eax,eax
    0x2dcb20a: mov    rdi,rbx
    0x2dcb20d: mov    rsi,r14
    0x2dcb210: call   QWORD PTR [r8+0x20]
    0x2dcb214: mov    r8,QWORD PTR [rbx]
    0x2dcb217: lea    rdx,[rip+0x1cfd4c]        # 2f9af6a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x12a>
    0x2dcb21e: mov    ecx,0x1f0
    0x2dcb223: xor    eax,eax
    0x2dcb225: mov    rdi,rbx
    0x2dcb228: mov    rsi,r14
    0x2dcb22b: call   QWORD PTR [r8+0x20]
    0x2dcb22f: mov    r8,QWORD PTR [rbx]
    0x2dcb232: lea    rdx,[rip+0x1cfd47]        # 2f9af80 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x140>
    0x2dcb239: mov    ecx,0x858
    0x2dcb23e: xor    eax,eax
    0x2dcb240: mov    rdi,rbx
    0x2dcb243: mov    rsi,r14
    0x2dcb246: call   QWORD PTR [r8+0x20]
    0x2dcb24a: mov    r8,QWORD PTR [rbx]
    0x2dcb24d: lea    rdx,[rip+0x1cfd44]        # 2f9af98 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x158>
    0x2dcb254: mov    ecx,0x50
    0x2dcb259: xor    eax,eax
    0x2dcb25b: mov    rdi,rbx
    0x2dcb25e: mov    rsi,r14
    0x2dcb261: call   QWORD PTR [r8+0x20]
    0x2dcb265: mov    r8,QWORD PTR [rbx]
    0x2dcb268: lea    rdx,[rip+0x1cfd22]        # 2f9af91 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x151>
    0x2dcb26f: mov    ecx,0x60
    0x2dcb274: xor    eax,eax
    0x2dcb276: mov    rdi,rbx
    0x2dcb279: mov    rsi,r14
    0x2dcb27c: call   QWORD PTR [r8+0x20]
    0x2dcb280: mov    r8,QWORD PTR [rbx]
    0x2dcb283: lea    rdx,[rip+0x19d936]        # 2f68bc0 <Serialization::CurrentVersion+0x4>
    0x2dcb28a: mov    ecx,0x868
    0x2dcb28f: xor    eax,eax
    0x2dcb291: mov    rdi,rbx
    0x2dcb294: mov    rsi,r14
    0x2dcb297: call   QWORD PTR [r8+0x20]
    0x2dcb29b: mov    r8,QWORD PTR [rbx]
    0x2dcb29e: lea    rdx,[rip+0x1cfd07]        # 2f9afac <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x16c>
    0x2dcb2a5: mov    ecx,0x1f0
    0x2dcb2aa: xor    eax,eax
    0x2dcb2ac: mov    rdi,rbx
    0x2dcb2af: mov    rsi,r14
    0x2dcb2b2: call   QWORD PTR [r8+0x20]
    0x2dcb2b6: mov    r8,QWORD PTR [rbx]
    0x2dcb2b9: lea    rdx,[rip+0x1cfcfa]        # 2f9afba <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x17a>
    0x2dcb2c0: mov    ecx,0xe48
    0x2dcb2c5: xor    eax,eax
    0x2dcb2c7: mov    rdi,rbx
    0x2dcb2ca: mov    rsi,r14
    0x2dcb2cd: call   QWORD PTR [r8+0x20]
    0x2dcb2d1: mov    r8,QWORD PTR [rbx]
    0x2dcb2d4: lea    rdx,[rip+0x1cfced]        # 2f9afc8 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x188>
    0x2dcb2db: mov    ecx,0x1e0
    0x2dcb2e0: xor    eax,eax
    0x2dcb2e2: mov    rdi,rbx
    0x2dcb2e5: mov    rsi,r14
    0x2dcb2e8: call   QWORD PTR [r8+0x20]
    0x2dcb2ec: mov    r8,QWORD PTR [rbx]
    0x2dcb2ef: lea    rdx,[rip+0x1cfce3]        # 2f9afd9 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x199>
    0x2dcb2f6: mov    ecx,0xc
    0x2dcb2fb: xor    eax,eax
    0x2dcb2fd: mov    rdi,rbx
    0x2dcb300: mov    rsi,r14
    0x2dcb303: call   QWORD PTR [r8+0x20]
    0x2dcb307: mov    r8,QWORD PTR [rbx]
    0x2dcb30a: lea    rdx,[rip+0x163e86]        # 2f2f197 <typeinfo name for GameCore::Context::Instance+0xd7>
    0x2dcb311: mov    ecx,0x218
    0x2dcb316: xor    eax,eax
    0x2dcb318: mov    rdi,rbx
    0x2dcb31b: mov    rsi,r14
    0x2dcb31e: call   QWORD PTR [r8+0x20]
    0x2dcb322: mov    r8,QWORD PTR [rbx]
    0x2dcb325: lea    rdx,[rip+0x1cfcbb]        # 2f9afe7 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1a7>
    0x2dcb32c: mov    ecx,0x70
    0x2dcb331: xor    eax,eax
    0x2dcb333: mov    rdi,rbx
    0x2dcb336: mov    rsi,r14
    0x2dcb339: call   QWORD PTR [r8+0x20]
    0x2dcb33d: mov    rax,QWORD PTR [rbx]
    0x2dcb340: mov    r8,QWORD PTR [rax+0x20]
    0x2dcb344: lea    rdx,[rip+0x1a3c46]        # 2f6ef91 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x101>
    0x2dcb34b: mov    ecx,0x160
    0x2dcb350: xor    eax,eax
    0x2dcb352: mov    rdi,rbx
    0x2dcb355: mov    rsi,r14
    0x2dcb358: add    rsp,0x8
    0x2dcb35c: pop    rbx
    0x2dcb35d: pop    r14
    0x2dcb35f: jmp    r8
    0x2dcb362: add    rsp,0x8
    0x2dcb366: pop    rbx
    0x2dcb367: pop    r14
    0x2dcb369: ret
    */
    throw "TODO: reconstruct 0x2dcb060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::UnitTest::TestUnitMessage
// XP2 pending 0x2dcb3d0
GameCore::UnitTest::TestUnitMessage::~TestUnitMessage() {
    /* XP2 assembly
    0x2dcb3d0: push   rbx
    0x2dcb3d1: mov    rbx,rdi
    0x2dcb3d4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2dcb3d9: mov    rdi,rbx
    0x2dcb3dc: pop    rbx
    0x2dcb3dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dcb3d0";
}
// XP2 pending 0x2dcb370
GameCore::UnitTest::TestUnitMessage::TestUnitMessage() {
    /* XP2 assembly
    0x2dcb370: push   rbx
    0x2dcb371: mov    rbx,rdi
    0x2dcb374: lea    rdx,[rip+0x1cfc79]        # 2f9aff4 <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1b4>
    0x2dcb37b: mov    esi,0x4d2
    0x2dcb380: call   1f38d80 <GameCore::Messages::GenericUnitMessage::GenericUnitMessage(unsigned int, char const*)@plt>
    0x2dcb385: mov    rax,QWORD PTR [rip+0xd5190c]        # 3b1cc98 <vtable for GameCore::UnitTest::TestUnitMessage+0x18a30>
    0x2dcb38c: add    rax,0x10
    0x2dcb390: mov    QWORD PTR [rbx],rax
    0x2dcb393: pop    rbx
    0x2dcb394: ret
    */
    throw "TODO: reconstruct 0x2dcb370";
}
// XP2 pending 0x2dcb3f0
GameCore::Messages::BaseMessage * GameCore::UnitTest::TestUnitMessage::CreateMessage() {
    /* XP2 assembly
    0x2dcb3f0: push   rbp
    0x2dcb3f1: push   r14
    0x2dcb3f3: push   rbx
    0x2dcb3f4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dcb3f9: mov    ebp,eax
    0x2dcb3fb: lea    rdx,[rip+0x1cfc0c]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb402: mov    edi,0x28
    0x2dcb407: mov    ecx,0x3a
    0x2dcb40c: mov    r8d,0x33
    0x2dcb412: xor    r9d,r9d
    0x2dcb415: mov    esi,ebp
    0x2dcb417: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dcb41c: mov    rbx,rax
    0x2dcb41f: mov    rdi,rbx
    0x2dcb422: call   1f45420 <GameCore::UnitTest::TestUnitMessage::TestUnitMessage()@plt>
    0x2dcb427: mov    rax,rbx
    0x2dcb42a: pop    rbx
    0x2dcb42b: pop    r14
    0x2dcb42d: pop    rbp
    0x2dcb42e: ret
    0x2dcb42f: mov    r14,rax
    0x2dcb432: lea    rdx,[rip+0x1cfbd5]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb439: mov    ecx,0x3a
    0x2dcb43e: mov    r8d,0x33
    0x2dcb444: xor    r9d,r9d
    0x2dcb447: mov    rdi,rbx
    0x2dcb44a: mov    esi,ebp
    0x2dcb44c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dcb451: mov    rdi,r14
    0x2dcb454: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dcb3f0";
}
// XP2 pending 0x2dcb460
void GameCore::UnitTest::TestUnitMessage::Execute() const {
    /* XP2 assembly
    0x2dcb460: push   r15
    0x2dcb462: push   r14
    0x2dcb464: push   r12
    0x2dcb466: push   rbx
    0x2dcb467: sub    rsp,0x258
    0x2dcb46e: mov    QWORD PTR [rsp+0x8],0x1
    0x2dcb477: mov    QWORD PTR [rsp+0x28],0x1
    0x2dcb480: lea    rdi,[rsp+0x8]
    0x2dcb485: lea    rsi,[rsp+0x28]
    0x2dcb48a: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2dcb48f: cmp    QWORD PTR [rsp+0x8],0x0
    0x2dcb495: je     2dcb5c8
    0x2dcb49b: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2dcb4a0: lea    rdi,[rsp+0x10]
    0x2dcb4a5: mov    rsi,rax
    0x2dcb4a8: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2dcb4ad: lea    rdi,[rip+0x1cfba6]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb4b4: xor    eax,eax
    0x2dcb4b6: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2dcb4bb: mov    r15d,eax
    0x2dcb4be: mov    ecx,DWORD PTR [rsp+0x10]
    0x2dcb4c2: mov    r8d,DWORD PTR [rsp+0x14]
    0x2dcb4c7: mov    r9d,DWORD PTR [rsp+0x18]
    0x2dcb4cc: mov    r10d,DWORD PTR [rsp+0x1c]
    0x2dcb4d1: mov    r11d,DWORD PTR [rsp+0x20]
    0x2dcb4d6: mov    ebx,DWORD PTR [rsp+0x24]
    0x2dcb4da: sub    rsp,0x8
    0x2dcb4de: lea    rdx,[rip+0x3184d]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2dcb4e5: lea    rdi,[rsp+0x38]
    0x2dcb4ea: mov    esi,0x17
    0x2dcb4ef: mov    eax,0x0
    0x2dcb4f4: push   rbx
    0x2dcb4f5: push   r11
    0x2dcb4f7: push   r10
    0x2dcb4f9: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb4fe: add    rsp,0x20
    0x2dcb502: mov    ebx,eax
    0x2dcb504: add    r15d,ebx
    0x2dcb507: cmp    r15d,0x118
    0x2dcb50e: jb     2dcb5f1
    0x2dcb514: lea    ebx,[r15+0x1]
    0x2dcb518: lea    r12,[rip+0x1cfaef]        # 2f9b00e <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x1ce>
    0x2dcb51f: mov    edx,0x3d
    0x2dcb524: mov    ecx,0x3
    0x2dcb529: xor    r8d,r8d
    0x2dcb52c: mov    rdi,rbx
    0x2dcb52f: mov    rsi,r12
    0x2dcb532: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2dcb537: mov    r14,rax
    0x2dcb53a: mov    edx,0x3d
    0x2dcb53f: mov    ecx,0x3
    0x2dcb544: xor    r8d,r8d
    0x2dcb547: mov    rdi,rbx
    0x2dcb54a: mov    rsi,r12
    0x2dcb54d: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2dcb552: mov    r12,rax
    0x2dcb555: xor    esi,esi
    0x2dcb557: mov    rdi,r14
    0x2dcb55a: mov    rdx,rbx
    0x2dcb55d: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2dcb562: xor    esi,esi
    0x2dcb564: mov    rdi,r12
    0x2dcb567: mov    rdx,rbx
    0x2dcb56a: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2dcb56f: mov    ebx,r15d
    0x2dcb572: lea    rdx,[rip+0x1cfae1]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb579: xor    eax,eax
    0x2dcb57b: mov    rdi,r14
    0x2dcb57e: mov    rsi,rbx
    0x2dcb581: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb586: lea    rsi,[rsp+0x30]
    0x2dcb58b: mov    rdi,r12
    0x2dcb58e: mov    rdx,rbx
    0x2dcb591: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb596: mov    rdi,r12
    0x2dcb599: mov    rsi,r14
    0x2dcb59c: mov    rdx,rbx
    0x2dcb59f: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb5a4: lea    rdi,[rip+0x31841]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb5ab: mov    rsi,r12
    0x2dcb5ae: mov    edx,r15d
    0x2dcb5b1: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2dcb5b6: mov    rdi,r14
    0x2dcb5b9: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2dcb5be: mov    rdi,r12
    0x2dcb5c1: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2dcb5c6: jmp    2dcb638
    0x2dcb5c8: lea    rdx,[rip+0x1cfa8b]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb5cf: lea    rbx,[rsp+0x30]
    0x2dcb5d4: mov    esi,0x117
    0x2dcb5d9: xor    eax,eax
    0x2dcb5db: mov    rdi,rbx
    0x2dcb5de: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb5e3: lea    rdi,[rip+0x31802]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb5ea: mov    rsi,rbx
    0x2dcb5ed: mov    edx,eax
    0x2dcb5ef: jmp    2dcb633
    0x2dcb5f1: lea    rdx,[rip+0x1cfa62]        # 2f9b05a <typeinfo name for GameCore::Unit::Operations::XP2::TourismBomb+0x21a>
    0x2dcb5f8: lea    r14,[rsp+0x150]
    0x2dcb600: mov    esi,0x100
    0x2dcb605: xor    eax,eax
    0x2dcb607: mov    rdi,r14
    0x2dcb60a: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2dcb60f: mov    edx,0x117
    0x2dcb614: sub    edx,ebx
    0x2dcb616: lea    rbx,[rsp+0x30]
    0x2dcb61b: mov    rdi,rbx
    0x2dcb61e: mov    rsi,r14
    0x2dcb621: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2dcb626: lea    rdi,[rip+0x317bf]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2dcb62d: mov    rsi,rbx
    0x2dcb630: mov    edx,r15d
    0x2dcb633: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2dcb638: add    rsp,0x258
    0x2dcb63f: pop    rbx
    0x2dcb640: pop    r12
    0x2dcb642: pop    r14
    0x2dcb644: pop    r15
    0x2dcb646: ret
    */
    throw "TODO: reconstruct 0x2dcb460";
}
#endif // XP2 scaffold
