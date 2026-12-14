
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Instance
// XP2 pending 0x2762b80
GameCore::Cache::Game::Instance::Instance(GameCore::Cache::Context::Instance * pkParent) {
    /* XP2 assembly
    0x2762b80: push   rbp
    0x2762b81: push   r15
    0x2762b83: push   r14
    0x2762b85: push   r13
    0x2762b87: push   r12
    0x2762b89: push   rbx
    0x2762b8a: sub    rsp,0x88
    0x2762b91: mov    rbp,rsi
    0x2762b94: mov    rbx,rdi
    0x2762b97: call   1f7e930 <GameCore::Game::IInstance::IInstance()@plt>
    0x2762b9c: mov    rax,QWORD PTR [rip+0x13a614d]        # 3b08cf0 <vtable for GameCore::Cache::Game::Instance+0x53020>
    0x2762ba3: add    rax,0x10
    0x2762ba7: mov    QWORD PTR [rbx],rax
    0x2762baa: mov    QWORD PTR [rbx+0x20],rbp
    0x2762bae: lea    r14,[rbx+0x38]
    0x2762bb2: mov    rdi,r14
    0x2762bb5: call   1f3edb0 <GameCore::Cache::Player::Manager::Manager()@plt>
    0x2762bba: lea    r13,[rbx+0x1700]
    0x2762bc1: mov    rdi,r13
    0x2762bc4: mov    QWORD PTR [rsp+0x80],r14
    0x2762bcc: call   1e00eb0 <GameCore::Cache::Trade::Manager::Manager()@plt>
    0x2762bd1: lea    r15,[rbx+0x1708]
    0x2762bd8: mov    rdi,r15
    0x2762bdb: mov    QWORD PTR [rsp+0x78],r13
    0x2762be0: call   1e8aeb0 <GameCore::Cache::Game::GreatPeople::GreatPeople()@plt>
    0x2762be5: lea    rbp,[rbx+0x1748]
    0x2762bec: mov    rdi,rbp
    0x2762bef: mov    QWORD PTR [rsp+0x70],r15
    0x2762bf4: call   1e6b240 <GameCore::Cache::Quests::Manager::Manager()@plt>
    0x2762bf9: lea    r12,[rbx+0x1750]
    0x2762c00: mov    rdi,r12
    0x2762c03: mov    QWORD PTR [rsp+0x68],rbp
    0x2762c08: call   1ee1820 <GameCore::Cache::Game::Religion::Religion()@plt>
    0x2762c0d: lea    rdi,[rbx+0x1770]
    0x2762c14: mov    QWORD PTR [rsp+0x58],rdi
    0x2762c19: mov    QWORD PTR [rsp+0x60],r12
    0x2762c1e: call   1f90c00 <GameCore::Cache::Game::History::Manager::Manager()@plt>
    0x2762c23: lea    rdi,[rbx+0x1790]
    0x2762c2a: mov    QWORD PTR [rsp+0x50],rdi
    0x2762c2f: call   1f1b010 <GameCore::Cache::Game::Eras::Eras()@plt>
    0x2762c34: mov    QWORD PTR [rbx+0xa8b0],0x0
    0x2762c3f: lea    rdi,[rbx+0xa8b8]
    0x2762c46: mov    QWORD PTR [rsp+0x48],rdi
    0x2762c4b: call   1f3daa0 <GameCore::Cache::ObjectPairing::Manager::Manager()@plt>
    0x2762c50: lea    rdi,[rbx+0xa918]
    0x2762c57: mov    QWORD PTR [rsp+0x40],rdi
    0x2762c5c: call   1ed41a0 <GameCore::Cache::Game::Gossip::Manager::Manager()@plt>
    0x2762c61: lea    rdi,[rbx+0xa980]
    0x2762c68: mov    QWORD PTR [rsp+0x38],rdi
    0x2762c6d: call   1fa52d0 <GameCore::Cache::Game::Fallout::Manager::Manager()@plt>
    0x2762c72: lea    rdi,[rbx+0xa9d0]
    0x2762c79: mov    QWORD PTR [rsp+0x30],rdi
    0x2762c7e: call   1f9c420 <GameCore::Cache::Game::NationalParks::NationalParks()@plt>
    0x2762c83: mov    QWORD PTR [rbx+0xa9f0],0x0
    0x2762c8e: lea    rdi,[rbx+0xa9f8]
    0x2762c95: mov    QWORD PTR [rsp+0x28],rdi
    0x2762c9a: call   1e3d300 <GameCore::Cache::Game::DiplomaticRelations::DiplomaticRelations()@plt>
    0x2762c9f: lea    rdi,[rbx+0xaa20]
    0x2762ca6: mov    QWORD PTR [rsp+0x20],rdi
    0x2762cab: call   1fa2690 <GameCore::Cache::Emergency::Manager::Manager()@plt>
    0x2762cb0: lea    rdi,[rbx+0xaa50]
    0x2762cb7: mov    QWORD PTR [rsp+0x18],rdi
    0x2762cbc: call   1f4e0e0 <GameCore::Cache::Game::Techs::Techs()@plt>
    0x2762cc1: lea    rdi,[rbx+0xaa70]
    0x2762cc8: mov    QWORD PTR [rsp+0x10],rdi
    0x2762ccd: call   1f26110 <GameCore::Cache::Game::Culture::Culture()@plt>
    0x2762cd2: lea    rbp,[rbx+0xaa90]
    0x2762cd9: mov    rdi,rbp
    0x2762cdc: call   1e1db50 <GameCore::Cache::Game::HeroesManager::HeroesManager()@plt>
    0x2762ce1: lea    r15,[rbx+0xaad8]
    0x2762ce8: mov    rdi,r15
    0x2762ceb: mov    QWORD PTR [rsp+0x8],rbp
    0x2762cf0: call   1e51fe0 <GameCore::Cache::Game::Economic::Manager::Manager()@plt>
    0x2762cf5: lea    r12,[rbx+0xab80]
    0x2762cfc: mov    rdi,r12
    0x2762cff: call   1f09fd0 <GameCore::Cache::Barbarian::Manager::Manager()@plt>
    0x2762d04: lea    r13,[rbx+0xab88]
    0x2762d0b: mov    rdi,r13
    0x2762d0e: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2762d13: xorps  xmm0,xmm0
    0x2762d16: movups XMMWORD PTR [rbx+0xabe0],xmm0
    0x2762d1d: mov    QWORD PTR [rbx+0xabf0],0x0
    0x2762d28: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2762d2d: mov    ebp,eax
    0x2762d2f: lea    rdx,[rip+0x7a61e5]        # 2f08f1b <typeinfo name for GameCore::Cache::GameHistoryManager::EventStream::Manager+0x3b>
    0x2762d36: mov    edi,0x18
    0x2762d3b: mov    ecx,0x55
    0x2762d40: mov    r8d,0x33
    0x2762d46: xor    r9d,r9d
    0x2762d49: mov    esi,ebp
    0x2762d4b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2762d50: mov    r14,rax
    0x2762d53: mov    rdi,r14
    0x2762d56: call   1ef1f70 <GameCore::Cache::Game::VictoryManager::VictoryManager()@plt>
    0x2762d5b: mov    QWORD PTR [rbx+0xa9f0],r14
    0x2762d62: add    rsp,0x88
    0x2762d69: pop    rbx
    0x2762d6a: pop    r12
    0x2762d6c: pop    r13
    0x2762d6e: pop    r14
    0x2762d70: pop    r15
    0x2762d72: pop    rbp
    0x2762d73: ret
    0x2762d74: mov    QWORD PTR [rsp],rax
    0x2762d78: lea    rdx,[rip+0x7a619c]        # 2f08f1b <typeinfo name for GameCore::Cache::GameHistoryManager::EventStream::Manager+0x3b>
    0x2762d7f: mov    ecx,0x55
    0x2762d84: mov    r8d,0x33
    0x2762d8a: xor    r9d,r9d
    0x2762d8d: mov    rdi,r14
    0x2762d90: mov    esi,ebp
    0x2762d92: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2762d97: jmp    2762e4b
    0x2762d9c: mov    QWORD PTR [rsp],rax
    0x2762da0: jmp    2762e5f
    0x2762da5: mov    QWORD PTR [rsp],rax
    0x2762da9: jmp    2762e67
    0x2762dae: mov    QWORD PTR [rsp],rax
    0x2762db2: jmp    2762e6f
    0x2762db7: mov    QWORD PTR [rsp],rax
    0x2762dbb: jmp    2762e79
    0x2762dc0: mov    QWORD PTR [rsp],rax
    0x2762dc4: jmp    2762e83
    0x2762dc9: mov    QWORD PTR [rsp],rax
    0x2762dcd: jmp    2762e8d
    0x2762dd2: mov    QWORD PTR [rsp],rax
    0x2762dd6: jmp    2762e97
    0x2762ddb: mov    QWORD PTR [rsp],rax
    0x2762ddf: jmp    2762ea1
    0x2762de4: mov    QWORD PTR [rsp],rax
    0x2762de8: jmp    2762eab
    0x2762ded: mov    QWORD PTR [rsp],rax
    0x2762df1: jmp    2762eb5
    0x2762df6: mov    QWORD PTR [rsp],rax
    0x2762dfa: jmp    2762ebf
    0x2762dff: mov    QWORD PTR [rsp],rax
    0x2762e03: jmp    2762ec9
    0x2762e08: mov    QWORD PTR [rsp],rax
    0x2762e0c: jmp    2762ed3
    0x2762e11: mov    QWORD PTR [rsp],rax
    0x2762e15: jmp    2762edd
    0x2762e1a: mov    QWORD PTR [rsp],rax
    0x2762e1e: jmp    2762ee7
    0x2762e23: mov    QWORD PTR [rsp],rax
    0x2762e27: jmp    2762ef1
    0x2762e2c: mov    QWORD PTR [rsp],rax
    0x2762e30: jmp    2762efb
    0x2762e35: mov    QWORD PTR [rsp],rax
    0x2762e39: jmp    2762f05
    0x2762e3e: mov    QWORD PTR [rsp],rax
    0x2762e42: jmp    2762f12
    0x2762e47: mov    QWORD PTR [rsp],rax
    0x2762e4b: lea    rdi,[rbx+0xabe0]
    0x2762e52: call   1fb34f0 <std::__1::__vector_base<GameCore::Cache::Game::Instance::ComponentEntry, std::__1::allocator<GameCore::Cache::Game::Instance::ComponentEntry> >::~__vector_base()@plt>
    0x2762e57: mov    rdi,r13
    0x2762e5a: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2762e5f: mov    rdi,r12
    0x2762e62: call   1f93d40 <GameCore::Cache::Barbarian::Manager::~Manager()@plt>
    0x2762e67: mov    rdi,r15
    0x2762e6a: call   1e21c70 <GameCore::Cache::Game::Economic::Manager::~Manager()@plt>
    0x2762e6f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2762e74: call   1e95630 <GameCore::Cache::Game::HeroesManager::~HeroesManager()@plt>
    0x2762e79: mov    rdi,QWORD PTR [rsp+0x10]
    0x2762e7e: call   1f4a100 <GameCore::Cache::Game::Culture::~Culture()@plt>
    0x2762e83: mov    rdi,QWORD PTR [rsp+0x18]
    0x2762e88: call   1f7daa0 <GameCore::Cache::Game::Techs::~Techs()@plt>
    0x2762e8d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2762e92: call   1e33060 <GameCore::Cache::Emergency::Manager::~Manager()@plt>
    0x2762e97: mov    rdi,QWORD PTR [rsp+0x28]
    0x2762e9c: call   1edb050 <GameCore::Cache::Game::DiplomaticRelations::~DiplomaticRelations()@plt>
    0x2762ea1: mov    rdi,QWORD PTR [rsp+0x30]
    0x2762ea6: call   1e630f0 <GameCore::Cache::Game::NationalParks::~NationalParks()@plt>
    0x2762eab: mov    rdi,QWORD PTR [rsp+0x38]
    0x2762eb0: call   1ea7ed0 <GameCore::Cache::Game::Fallout::Manager::~Manager()@plt>
    0x2762eb5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2762eba: call   1e8a3b0 <GameCore::Cache::Game::Gossip::Manager::~Manager()@plt>
    0x2762ebf: mov    rdi,QWORD PTR [rsp+0x48]
    0x2762ec4: call   1f60d00 <GameCore::Cache::ObjectPairing::Manager::~Manager()@plt>
    0x2762ec9: mov    rdi,QWORD PTR [rsp+0x50]
    0x2762ece: call   1ef4890 <GameCore::Cache::Game::Eras::~Eras()@plt>
    0x2762ed3: mov    rdi,QWORD PTR [rsp+0x58]
    0x2762ed8: call   1ecb630 <GameCore::Cache::Game::History::Manager::~Manager()@plt>
    0x2762edd: mov    rdi,QWORD PTR [rsp+0x60]
    0x2762ee2: call   1f9f710 <GameCore::Cache::Game::Religion::~Religion()@plt>
    0x2762ee7: mov    rdi,QWORD PTR [rsp+0x68]
    0x2762eec: call   1e2c460 <GameCore::Cache::Quests::Manager::~Manager()@plt>
    0x2762ef1: mov    rdi,QWORD PTR [rsp+0x70]
    0x2762ef6: call   1f5b3c0 <GameCore::Cache::Game::GreatPeople::~GreatPeople()@plt>
    0x2762efb: mov    rdi,QWORD PTR [rsp+0x78]
    0x2762f00: call   1e07940 <GameCore::Cache::Trade::Manager::~Manager()@plt>
    0x2762f05: mov    rdi,QWORD PTR [rsp+0x80]
    0x2762f0d: call   1ecf4e0 <GameCore::Cache::Player::Manager::~Manager()@plt>
    0x2762f12: mov    rdi,rbx
    0x2762f15: call   1f68ba0 <GameCore::Game::IInstance::~IInstance()@plt>
    0x2762f1a: mov    rdi,QWORD PTR [rsp]
    0x2762f1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2762b80";
}
// XP2 pending 0x2762f30
GameCore::Cache::Game::Instance::~Instance() {
    /* XP2 assembly
    0x2762f30: push   r14
    0x2762f32: push   rbx
    0x2762f33: push   rax
    0x2762f34: mov    rbx,rdi
    0x2762f37: mov    rax,QWORD PTR [rip+0x13a5db2]        # 3b08cf0 <vtable for GameCore::Cache::Game::Instance+0x53020>
    0x2762f3e: add    rax,0x10
    0x2762f42: mov    QWORD PTR [rbx],rax
    0x2762f45: mov    r14,QWORD PTR [rbx+0xa9f0]
    0x2762f4c: test   r14,r14
    0x2762f4f: je     2762f61
    0x2762f51: mov    rdi,r14
    0x2762f54: call   1e3cb60 <GameCore::Cache::Game::VictoryManager::~VictoryManager()@plt>
    0x2762f59: mov    rdi,r14
    0x2762f5c: call   1e79f60 <operator delete(void*)@plt>
    0x2762f61: mov    rdi,QWORD PTR [rbx+0xa8b0]
    0x2762f68: test   rdi,rdi
    0x2762f6b: je     2762f73
    0x2762f6d: mov    rax,QWORD PTR [rdi]
    0x2762f70: call   QWORD PTR [rax+0x8]
    0x2762f73: lea    rdi,[rbx+0xabe0]
    0x2762f7a: call   1fb34f0 <std::__1::__vector_base<GameCore::Cache::Game::Instance::ComponentEntry, std::__1::allocator<GameCore::Cache::Game::Instance::ComponentEntry> >::~__vector_base()@plt>
    0x2762f7f: lea    rdi,[rbx+0xab88]
    0x2762f86: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2762f8b: lea    rdi,[rbx+0xab80]
    0x2762f92: call   1f93d40 <GameCore::Cache::Barbarian::Manager::~Manager()@plt>
    0x2762f97: lea    rdi,[rbx+0xaad8]
    0x2762f9e: call   1e21c70 <GameCore::Cache::Game::Economic::Manager::~Manager()@plt>
    0x2762fa3: lea    rdi,[rbx+0xaa90]
    0x2762faa: call   1e95630 <GameCore::Cache::Game::HeroesManager::~HeroesManager()@plt>
    0x2762faf: lea    rdi,[rbx+0xaa70]
    0x2762fb6: call   1f4a100 <GameCore::Cache::Game::Culture::~Culture()@plt>
    0x2762fbb: lea    rdi,[rbx+0xaa50]
    0x2762fc2: call   1f7daa0 <GameCore::Cache::Game::Techs::~Techs()@plt>
    0x2762fc7: lea    rdi,[rbx+0xaa20]
    0x2762fce: call   1e33060 <GameCore::Cache::Emergency::Manager::~Manager()@plt>
    0x2762fd3: lea    rdi,[rbx+0xa9f8]
    0x2762fda: call   1edb050 <GameCore::Cache::Game::DiplomaticRelations::~DiplomaticRelations()@plt>
    0x2762fdf: lea    rdi,[rbx+0xa9d0]
    0x2762fe6: call   1e630f0 <GameCore::Cache::Game::NationalParks::~NationalParks()@plt>
    0x2762feb: lea    rdi,[rbx+0xa980]
    0x2762ff2: call   1ea7ed0 <GameCore::Cache::Game::Fallout::Manager::~Manager()@plt>
    0x2762ff7: lea    rdi,[rbx+0xa918]
    0x2762ffe: call   1e8a3b0 <GameCore::Cache::Game::Gossip::Manager::~Manager()@plt>
    0x2763003: lea    rdi,[rbx+0xa8b8]
    0x276300a: call   1f60d00 <GameCore::Cache::ObjectPairing::Manager::~Manager()@plt>
    0x276300f: lea    rdi,[rbx+0x1790]
    0x2763016: call   1ef4890 <GameCore::Cache::Game::Eras::~Eras()@plt>
    0x276301b: lea    rdi,[rbx+0x1770]
    0x2763022: call   1ecb630 <GameCore::Cache::Game::History::Manager::~Manager()@plt>
    0x2763027: lea    rdi,[rbx+0x1750]
    0x276302e: call   1f9f710 <GameCore::Cache::Game::Religion::~Religion()@plt>
    0x2763033: lea    rdi,[rbx+0x1748]
    0x276303a: call   1e2c460 <GameCore::Cache::Quests::Manager::~Manager()@plt>
    0x276303f: lea    rdi,[rbx+0x1708]
    0x2763046: call   1f5b3c0 <GameCore::Cache::Game::GreatPeople::~GreatPeople()@plt>
    0x276304b: lea    rdi,[rbx+0x1700]
    0x2763052: call   1e07940 <GameCore::Cache::Trade::Manager::~Manager()@plt>
    0x2763057: lea    rdi,[rbx+0x38]
    0x276305b: call   1ecf4e0 <GameCore::Cache::Player::Manager::~Manager()@plt>
    0x2763060: mov    rdi,rbx
    0x2763063: add    rsp,0x8
    0x2763067: pop    rbx
    0x2763068: pop    r14
    0x276306a: jmp    1f68ba0 <GameCore::Game::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2762f30";
}
// XP2 pending 0x2763070
GameCore::Cache::Game::Instance::~Instance() {
    /* XP2 assembly
    0x2763070: push   rbx
    0x2763071: mov    rbx,rdi
    0x2763074: call   1e91590 <GameCore::Cache::Game::Instance::~Instance()@plt>
    0x2763079: mov    rdi,rbx
    0x276307c: pop    rbx
    0x276307d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2763070";
}
// XP2 pending 0x2762b40
bool GameCore::Cache::Game::Instance::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2762b40: cmp    esi,0x49ec56a8
    0x2762b46: sete   al
    0x2762b49: ret
    */
    throw "TODO: reconstruct 0x2762b40";
}
// XP2 pending 0x2762b50
bool GameCore::Cache::Game::Instance::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2762b50: cmp    esi,0x49ec56a8
    0x2762b56: sete   al
    0x2762b59: ret
    */
    throw "TODO: reconstruct 0x2762b50";
}
// XP2 pending 0x2788830
GameCore::Cache::Game::GameID GameCore::Cache::Game::Instance::GetComponentID() const {
    /* XP2 assembly
    0x2788830: push   rbx
    0x2788831: mov    rbx,rdi
    0x2788834: mov    esi,0xffffffff
    0x2788839: xor    edx,edx
    0x278883b: mov    ecx,0x4
    0x2788840: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2788845: mov    rax,rbx
    0x2788848: pop    rbx
    0x2788849: ret
    */
    throw "TODO: reconstruct 0x2788830";
}
// XP2 pending 0x2763090
const GameCore::Cache::Context::Instance & GameCore::Cache::Game::Instance::GetParent() const {
    /* XP2 assembly
    0x2763090: mov    rax,QWORD PTR [rdi+0x20]
    0x2763094: ret
    */
    throw "TODO: reconstruct 0x2763090";
}
// XP2 pending 0x27630a0
GameCore::Cache::Context::Instance & GameCore::Cache::Game::Instance::EditParent() {
    /* XP2 assembly
    0x27630a0: mov    rax,QWORD PTR [rdi+0x20]
    0x27630a4: ret
    */
    throw "TODO: reconstruct 0x27630a0";
}
// XP2 pending 0x27630b0
void GameCore::Cache::Game::Instance::Initialize(const GameCore::Game::Instance * pkGame, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27630b0: push   rbp
    0x27630b1: push   r15
    0x27630b3: push   r14
    0x27630b5: push   r12
    0x27630b7: push   rbx
    0x27630b8: mov    ebp,edx
    0x27630ba: mov    r14,rsi
    0x27630bd: mov    rbx,rdi
    0x27630c0: call   1efb830 <GameCore::Cache::Dispatcher::Initialize()@plt>
    0x27630c5: lea    rsi,[rbx+0x28]
    0x27630c9: mov    rdi,r14
    0x27630cc: call   1e26690 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Constants1*)@plt>
    0x27630d1: lea    rsi,[rbx+0x34]
    0x27630d5: xor    edx,edx
    0x27630d7: mov    rdi,r14
    0x27630da: call   1f4b090 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Variants1*, bool)@plt>
    0x27630df: test   ebp,ebp
    0x27630e1: je     276336c
    0x27630e7: lea    r15,[rbx+0x38]
    0x27630eb: mov    rdi,r14
    0x27630ee: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x27630f3: movzx  r12d,bpl
    0x27630f7: mov    rdi,r15
    0x27630fa: mov    rsi,rax
    0x27630fd: mov    edx,r12d
    0x2763100: call   1ea27a0 <GameCore::Cache::Player::Manager::Initialize(GameCore::Player::Manager const*, bool)@plt>
    0x2763105: lea    rbp,[rbx+0x1700]
    0x276310c: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x2763111: mov    rdi,rbp
    0x2763114: mov    rsi,rax
    0x2763117: mov    edx,r12d
    0x276311a: call   1f7d260 <GameCore::Cache::Trade::Manager::Initialize(GameCore::Trade::Manager const*, bool)@plt>
    0x276311f: lea    rbp,[rbx+0x1708]
    0x2763126: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x276312b: mov    rdi,rbp
    0x276312e: mov    rsi,rax
    0x2763131: mov    edx,r12d
    0x2763134: call   1f79390 <GameCore::Cache::Game::GreatPeople::Initialize(GameCore::Game::GreatPeople const*, bool)@plt>
    0x2763139: lea    rbp,[rbx+0x1748]
    0x2763140: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x2763145: mov    rdi,rbp
    0x2763148: mov    rsi,rax
    0x276314b: mov    edx,r12d
    0x276314e: call   1ed5b40 <GameCore::Cache::Quests::Manager::Initialize(GameCore::Quests::Manager const*, bool)@plt>
    0x2763153: lea    rbp,[rbx+0x1750]
    0x276315a: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x276315f: mov    rdi,rbp
    0x2763162: mov    rsi,rax
    0x2763165: mov    edx,r12d
    0x2763168: call   1f7e640 <GameCore::Cache::Game::Religion::Initialize(GameCore::Game::Religion const*, bool)@plt>
    0x276316d: lea    rbp,[rbx+0x1770]
    0x2763174: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x2763179: mov    rdi,rbp
    0x276317c: mov    rsi,rax
    0x276317f: mov    edx,r12d
    0x2763182: call   1ebff40 <GameCore::Cache::Game::History::Manager::Initialize(GameCore::Game::History::Manager const*, bool)@plt>
    0x2763187: lea    rbp,[rbx+0x1790]
    0x276318e: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2763193: mov    rdi,rbp
    0x2763196: mov    rsi,rax
    0x2763199: mov    edx,r12d
    0x276319c: call   1ef6bb0 <GameCore::Cache::Game::Eras::Initialize(GameCore::Game::Eras const*, bool)@plt>
    0x27631a1: mov    rbp,QWORD PTR [rbx+0xa8b0]
    0x27631a8: mov    rdi,r14
    0x27631ab: call   1f1ab20 <GameCore::Game::Instance::GetMap() const@plt>
    0x27631b0: mov    rdi,rbp
    0x27631b3: mov    rsi,rax
    0x27631b6: mov    edx,r12d
    0x27631b9: call   1e10a00 <GameCore::Cache::Map::Instance::Initialize(GameCore::Map::Instance const*, bool)@plt>
    0x27631be: lea    rbp,[rbx+0xa8b8]
    0x27631c5: call   1ef61e0 <GameCore::ObjectPairing::Manager::Get()@plt>
    0x27631ca: mov    rdi,rbp
    0x27631cd: mov    rsi,rax
    0x27631d0: mov    edx,r12d
    0x27631d3: call   1f03f00 <GameCore::Cache::ObjectPairing::Manager::Initialize(GameCore::ObjectPairing::Manager const*, bool)@plt>
    0x27631d8: lea    rbp,[rbx+0xa918]
    0x27631df: call   1f4adc0 <GameCore::Game::Gossip::Manager::Get()@plt>
    0x27631e4: mov    rdi,rbp
    0x27631e7: mov    rsi,rax
    0x27631ea: call   1f4c6f0 <GameCore::Cache::Game::Gossip::Manager::Initialize(GameCore::Game::Gossip::Manager const*)@plt>
    0x27631ef: lea    rbp,[rbx+0xa980]
    0x27631f6: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x27631fb: mov    rdi,rbp
    0x27631fe: mov    rsi,rax
    0x2763201: call   1f68b70 <GameCore::Cache::Game::Fallout::Manager::Initialize(GameCore::Game::Fallout::Manager const*)@plt>
    0x2763206: lea    rbp,[rbx+0xa9d0]
    0x276320d: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2763212: mov    edx,0x1
    0x2763217: mov    rdi,rbp
    0x276321a: mov    rsi,rax
    0x276321d: call   1f4a0c0 <GameCore::Cache::Game::NationalParks::Initialize(GameCore::Game::NationalParks const*, bool)@plt>
    0x2763222: mov    rbp,QWORD PTR [rbx+0xa9f0]
    0x2763229: mov    rdi,r14
    0x276322c: call   1f82c00 <GameCore::Game::Instance::GetVictoryManager() const@plt>
    0x2763231: mov    edx,0x1
    0x2763236: mov    rdi,rbp
    0x2763239: mov    rsi,rax
    0x276323c: call   1efa470 <GameCore::Cache::Game::VictoryManager::Initialize(GameCore::Game::VictoryManager const*, bool)@plt>
    0x2763241: lea    rbp,[rbx+0xa9f8]
    0x2763248: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x276324d: mov    edx,0x1
    0x2763252: mov    rdi,rbp
    0x2763255: mov    rsi,rax
    0x2763258: call   1e40c50 <GameCore::Cache::Game::DiplomaticRelations::Initialize(GameCore::Game::DiplomaticRelations const*, bool)@plt>
    0x276325d: lea    rbp,[rbx+0xaa20]
    0x2763264: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x2763269: mov    edx,0x1
    0x276326e: mov    rdi,rbp
    0x2763271: mov    rsi,rax
    0x2763274: call   1f65bf0 <GameCore::Cache::Emergency::Manager::Initialize(GameCore::Emergency::Manager const*, bool)@plt>
    0x2763279: lea    rbp,[rbx+0xaa50]
    0x2763280: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x2763285: mov    rdi,rbp
    0x2763288: mov    rsi,rax
    0x276328b: mov    edx,r12d
    0x276328e: call   1f64c60 <GameCore::Cache::Game::Techs::Initialize(GameCore::Game::Techs const*, bool)@plt>
    0x2763293: lea    rbp,[rbx+0xaa70]
    0x276329a: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x276329f: mov    rdi,rbp
    0x27632a2: mov    rsi,rax
    0x27632a5: mov    edx,r12d
    0x27632a8: call   1e38b30 <GameCore::Cache::Game::Culture::Initialize(GameCore::Game::Culture const*, bool)@plt>
    0x27632ad: lea    rbp,[rbx+0xaa90]
    0x27632b4: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x27632b9: mov    rdi,rbp
    0x27632bc: mov    rsi,rax
    0x27632bf: call   1f2c910 <GameCore::Cache::Game::HeroesManager::Initialize(GameCore::Game::HeroesManager const*)@plt>
    0x27632c4: lea    rbp,[rbx+0xaad8]
    0x27632cb: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x27632d0: mov    edx,0x1
    0x27632d5: mov    rdi,rbp
    0x27632d8: mov    rsi,rax
    0x27632db: call   1f24450 <GameCore::Cache::Game::Economic::Manager::Initialize(GameCore::Game::Economic::Manager const*, bool)@plt>
    0x27632e0: lea    rbp,[rbx+0xab80]
    0x27632e7: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x27632ec: mov    edx,0x1
    0x27632f1: mov    rdi,rbp
    0x27632f4: mov    rsi,rax
    0x27632f7: call   1e726b0 <GameCore::Cache::Barbarian::Manager::Initialize(GameCore::Barbarian::Manager const*, bool)@plt>
    0x27632fc: lea    r15,[rbx+0xab88]
    0x2763303: mov    rdi,r14
    0x2763306: call   1efa8c0 <GameCore::Game::Instance::GetDynamicProperties() const@plt>
    0x276330b: xor    ebp,ebp
    0x276330d: xor    edx,edx
    0x276330f: xor    ecx,ecx
    0x2763311: mov    rdi,r15
    0x2763314: mov    rsi,rax
    0x2763317: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x276331c: add    rbx,0x8
    0x2763320: mov    rdi,rbx
    0x2763323: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2763328: test   eax,eax
    0x276332a: je     2763357
    0x276332c: nop    DWORD PTR [rax+0x0]
    0x2763330: mov    rdi,rbx
    0x2763333: mov    esi,ebp
    0x2763335: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x276333a: mov    rcx,QWORD PTR [rax]
    0x276333d: mov    esi,0x1
    0x2763342: mov    rdi,rax
    0x2763345: call   QWORD PTR [rcx+0x50]
    0x2763348: add    ebp,0x1
    0x276334b: mov    rdi,rbx
    0x276334e: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2763353: cmp    ebp,eax
    0x2763355: jb     2763330
    0x2763357: call   1ec78c0 <GameCore::YieldMonitor::EditInstance()@plt>
    0x276335c: mov    rdi,rax
    0x276335f: pop    rbx
    0x2763360: pop    r12
    0x2763362: pop    r14
    0x2763364: pop    r15
    0x2763366: pop    rbp
    0x2763367: jmp    1f83730 <GameCore::YieldMonitor::Instance::Initialize()@plt>
    0x276336c: pop    rbx
    0x276336d: pop    r12
    0x276336f: pop    r14
    0x2763371: pop    r15
    0x2763373: pop    rbp
    0x2763374: ret
    */
    throw "TODO: reconstruct 0x27630b0";
}
// XP2 pending 0x27633d0
void GameCore::Cache::Game::Instance::Uninitialize() {
    /* XP2 assembly
    0x27633d0: push   r14
    0x27633d2: push   rbx
    0x27633d3: push   rax
    0x27633d4: mov    r14,rdi
    0x27633d7: call   1ec78c0 <GameCore::YieldMonitor::EditInstance()@plt>
    0x27633dc: mov    rdi,rax
    0x27633df: call   1f930d0 <GameCore::YieldMonitor::Instance::Uninitialize()@plt>
    0x27633e4: lea    rdi,[r14+0x38]
    0x27633e8: call   1e29010 <GameCore::Cache::Player::Manager::Uninitialize()@plt>
    0x27633ed: lea    rdi,[r14+0x1700]
    0x27633f4: call   1f5cfc0 <GameCore::Cache::Trade::Manager::Uninitialize()@plt>
    0x27633f9: lea    rdi,[r14+0x1708]
    0x2763400: call   1f9b230 <GameCore::Cache::Game::GreatPeople::Uninitialize()@plt>
    0x2763405: lea    rdi,[r14+0x1748]
    0x276340c: call   1fb21f0 <GameCore::Cache::Quests::Manager::Uninitialize()@plt>
    0x2763411: lea    rdi,[r14+0x1750]
    0x2763418: call   1ea03b0 <GameCore::Cache::Game::Religion::Uninitialize()@plt>
    0x276341d: lea    rdi,[r14+0x1770]
    0x2763424: call   1f4c520 <GameCore::Cache::Game::History::Manager::Uninitialize()@plt>
    0x2763429: lea    rdi,[r14+0x1790]
    0x2763430: call   1e5aa90 <GameCore::Cache::Game::Eras::Uninitialize()@plt>
    0x2763435: mov    rdi,QWORD PTR [r14+0xa8b0]
    0x276343c: call   1ecf800 <GameCore::Cache::Map::Instance::Uninitialize()@plt>
    0x2763441: lea    rdi,[r14+0xa8b8]
    0x2763448: call   1e6fe20 <GameCore::Cache::ObjectPairing::Manager::Uninitialize()@plt>
    0x276344d: lea    rdi,[r14+0xa918]
    0x2763454: call   1fa5ad0 <GameCore::Cache::Game::Gossip::Manager::Uninitialize()@plt>
    0x2763459: lea    rdi,[r14+0xa980]
    0x2763460: call   1e383f0 <GameCore::Cache::Game::Fallout::Manager::Uninitialize()@plt>
    0x2763465: lea    rdi,[r14+0xa9d0]
    0x276346c: call   1e37ea0 <GameCore::Cache::Game::NationalParks::Uninitialize()@plt>
    0x2763471: mov    rdi,QWORD PTR [r14+0xa9f0]
    0x2763478: call   1fb52e0 <GameCore::Cache::Game::VictoryManager::Uninitialize()@plt>
    0x276347d: lea    rdi,[r14+0xa9f8]
    0x2763484: call   1eae880 <GameCore::Cache::Game::DiplomaticRelations::Uninitialize()@plt>
    0x2763489: lea    rdi,[r14+0xaa20]
    0x2763490: call   1ef70a0 <GameCore::Cache::Emergency::Manager::Uninitialize()@plt>
    0x2763495: lea    rdi,[r14+0xaa50]
    0x276349c: call   1ea80f0 <GameCore::Cache::Game::Techs::Uninitialize()@plt>
    0x27634a1: lea    rdi,[r14+0xaa70]
    0x27634a8: call   1ef10d0 <GameCore::Cache::Game::Culture::Uninitialize()@plt>
    0x27634ad: lea    rdi,[r14+0xaa90]
    0x27634b4: call   1e72210 <GameCore::Cache::Game::HeroesManager::Uninitialize()@plt>
    0x27634b9: lea    rdi,[r14+0xaad8]
    0x27634c0: call   1ee5700 <GameCore::Cache::Game::Economic::Manager::Uninitialize()@plt>
    0x27634c5: lea    rdi,[r14+0xab80]
    0x27634cc: call   1f266e0 <GameCore::Cache::Barbarian::Manager::Uninitialize()@plt>
    0x27634d1: lea    rdi,[r14+0xab88]
    0x27634d8: xor    ebx,ebx
    0x27634da: xor    esi,esi
    0x27634dc: call   1f25ff0 <Data::TypedVariantMap::Clear(Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*)@plt>
    0x27634e1: add    r14,0x8
    0x27634e5: mov    rdi,r14
    0x27634e8: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x27634ed: test   eax,eax
    0x27634ef: je     2763522
    0x27634f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2763500: mov    rdi,r14
    0x2763503: mov    esi,ebx
    0x2763505: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x276350a: mov    rcx,QWORD PTR [rax]
    0x276350d: mov    rdi,rax
    0x2763510: call   QWORD PTR [rcx+0x18]
    0x2763513: add    ebx,0x1
    0x2763516: mov    rdi,r14
    0x2763519: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x276351e: cmp    ebx,eax
    0x2763520: jb     2763500
    0x2763522: add    rsp,0x8
    0x2763526: pop    rbx
    0x2763527: pop    r14
    0x2763529: jmp    1faade0 <GameCore::Cache::Dispatcher::Uninitialize()@plt>
    */
    throw "TODO: reconstruct 0x27633d0";
}
// XP2 pending 0x2763530
void GameCore::Cache::Game::Instance::Update(const GameCore::Game::Instance * pkGame, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2763530: push   rbp
    0x2763531: push   r15
    0x2763533: push   r14
    0x2763535: push   r13
    0x2763537: push   r12
    0x2763539: push   rbx
    0x276353a: push   rax
    0x276353b: mov    r15d,ecx
    0x276353e: mov    r12d,edx
    0x2763541: mov    r14,rsi
    0x2763544: mov    rbx,rdi
    0x2763547: lea    rbp,[rbx+0x28]
    0x276354b: lea    rsi,[rbx+0x34]
    0x276354f: xor    edx,edx
    0x2763551: mov    rdi,r14
    0x2763554: call   1f4b090 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Variants1*, bool)@plt>
    0x2763559: mov    rdi,r14
    0x276355c: mov    rsi,rbp
    0x276355f: call   1e26690 <GameCore::Cache::Game::Instance::Fill(GameCore::Game::Instance const*, GameCore::Game::Reflection::Constants1*)@plt>
    0x2763564: test   r12d,r12d
    0x2763567: je     2763809
    0x276356d: lea    r13,[rbx+0x38]
    0x2763571: mov    rdi,r14
    0x2763574: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2763579: movzx  ebp,r12b
    0x276357d: movzx  r15d,r15b
    0x2763581: mov    rdi,r13
    0x2763584: mov    rsi,rax
    0x2763587: mov    edx,ebp
    0x2763589: mov    ecx,r15d
    0x276358c: call   1e94080 <GameCore::Cache::Player::Manager::Update(GameCore::Player::Manager const*, bool, bool)@plt>
    0x2763591: lea    r12,[rbx+0x1700]
    0x2763598: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x276359d: mov    rdi,r12
    0x27635a0: mov    rsi,rax
    0x27635a3: mov    edx,ebp
    0x27635a5: mov    ecx,r15d
    0x27635a8: call   1e48920 <GameCore::Cache::Trade::Manager::Update(GameCore::Trade::Manager const*, bool, bool)@plt>
    0x27635ad: lea    r12,[rbx+0x1708]
    0x27635b4: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x27635b9: mov    rdi,r12
    0x27635bc: mov    rsi,rax
    0x27635bf: mov    edx,ebp
    0x27635c1: mov    ecx,r15d
    0x27635c4: call   1e2cbb0 <GameCore::Cache::Game::GreatPeople::Update(GameCore::Game::GreatPeople const*, bool, bool)@plt>
    0x27635c9: lea    r12,[rbx+0x1748]
    0x27635d0: call   1f540b0 <GameCore::Quests::Manager::Get()@plt>
    0x27635d5: mov    rdi,r12
    0x27635d8: mov    rsi,rax
    0x27635db: mov    edx,ebp
    0x27635dd: mov    ecx,r15d
    0x27635e0: call   1f6fe50 <GameCore::Cache::Quests::Manager::Update(GameCore::Quests::Manager const*, bool, bool)@plt>
    0x27635e5: lea    r12,[rbx+0x1750]
    0x27635ec: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x27635f1: mov    rdi,r12
    0x27635f4: mov    rsi,rax
    0x27635f7: mov    edx,ebp
    0x27635f9: mov    ecx,r15d
    0x27635fc: call   1ef8030 <GameCore::Cache::Game::Religion::Update(GameCore::Game::Religion const*, bool, bool)@plt>
    0x2763601: lea    r12,[rbx+0x1770]
    0x2763608: call   1ef1b30 <GameCore::Game::History::Manager::Get()@plt>
    0x276360d: mov    rdi,r12
    0x2763610: mov    rsi,rax
    0x2763613: mov    edx,ebp
    0x2763615: mov    ecx,r15d
    0x2763618: call   1f92110 <GameCore::Cache::Game::History::Manager::Update(GameCore::Game::History::Manager const*, bool, bool)@plt>
    0x276361d: lea    r12,[rbx+0x1790]
    0x2763624: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2763629: mov    rdi,r12
    0x276362c: mov    rsi,rax
    0x276362f: mov    edx,ebp
    0x2763631: mov    ecx,r15d
    0x2763634: call   1e6e790 <GameCore::Cache::Game::Eras::Update(GameCore::Game::Eras const*, bool, bool)@plt>
    0x2763639: mov    r12,QWORD PTR [rbx+0xa8b0]
    0x2763640: mov    rdi,r14
    0x2763643: call   1f1ab20 <GameCore::Game::Instance::GetMap() const@plt>
    0x2763648: mov    rdi,r12
    0x276364b: mov    rsi,rax
    0x276364e: mov    edx,ebp
    0x2763650: mov    ecx,r15d
    0x2763653: call   1e72200 <GameCore::Cache::Map::Instance::Update(GameCore::Map::Instance const*, bool, bool)@plt>
    0x2763658: lea    r12,[rbx+0xa8b8]
    0x276365f: call   1ef61e0 <GameCore::ObjectPairing::Manager::Get()@plt>
    0x2763664: mov    rdi,r12
    0x2763667: mov    rsi,rax
    0x276366a: mov    edx,ebp
    0x276366c: mov    ecx,r15d
    0x276366f: call   1e0c7b0 <GameCore::Cache::ObjectPairing::Manager::Update(GameCore::ObjectPairing::Manager const*, bool, bool)@plt>
    0x2763674: lea    r12,[rbx+0xa918]
    0x276367b: call   1f4adc0 <GameCore::Game::Gossip::Manager::Get()@plt>
    0x2763680: mov    rdi,r12
    0x2763683: mov    rsi,rax
    0x2763686: mov    edx,ebp
    0x2763688: mov    ecx,r15d
    0x276368b: call   1fb7e10 <GameCore::Cache::Game::Gossip::Manager::Update(GameCore::Game::Gossip::Manager const*, bool, bool)@plt>
    0x2763690: lea    r12,[rbx+0xa980]
    0x2763697: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x276369c: mov    rdi,r12
    0x276369f: mov    rsi,rax
    0x27636a2: mov    edx,ebp
    0x27636a4: mov    ecx,r15d
    0x27636a7: call   1e3aea0 <GameCore::Cache::Game::Fallout::Manager::Update(GameCore::Game::Fallout::Manager const*, bool, bool)@plt>
    0x27636ac: lea    r12,[rbx+0xa9d0]
    0x27636b3: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x27636b8: mov    rdi,r12
    0x27636bb: mov    rsi,rax
    0x27636be: mov    edx,ebp
    0x27636c0: mov    ecx,r15d
    0x27636c3: call   1eabab0 <GameCore::Cache::Game::NationalParks::Update(GameCore::Game::NationalParks const*, bool, bool)@plt>
    0x27636c8: mov    r12,QWORD PTR [rbx+0xa9f0]
    0x27636cf: mov    rdi,r14
    0x27636d2: call   1f82c00 <GameCore::Game::Instance::GetVictoryManager() const@plt>
    0x27636d7: mov    rdi,r12
    0x27636da: mov    rsi,rax
    0x27636dd: mov    edx,ebp
    0x27636df: mov    ecx,r15d
    0x27636e2: call   1e7f160 <GameCore::Cache::Game::VictoryManager::Update(GameCore::Game::VictoryManager const*, bool, bool)@plt>
    0x27636e7: lea    r12,[rbx+0xa9f8]
    0x27636ee: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x27636f3: mov    rdi,r12
    0x27636f6: mov    rsi,rax
    0x27636f9: mov    edx,ebp
    0x27636fb: mov    ecx,r15d
    0x27636fe: call   1e61210 <GameCore::Cache::Game::DiplomaticRelations::Update(GameCore::Game::DiplomaticRelations const*, bool, bool)@plt>
    0x2763703: lea    r12,[rbx+0xaa20]
    0x276370a: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x276370f: mov    rdi,r12
    0x2763712: mov    rsi,rax
    0x2763715: mov    edx,ebp
    0x2763717: mov    ecx,r15d
    0x276371a: call   1f7d8e0 <GameCore::Cache::Emergency::Manager::Update(GameCore::Emergency::Manager const*, bool, bool)@plt>
    0x276371f: lea    r12,[rbx+0xaa50]
    0x2763726: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x276372b: mov    rdi,r12
    0x276372e: mov    rsi,rax
    0x2763731: mov    edx,ebp
    0x2763733: mov    ecx,r15d
    0x2763736: call   1f09240 <GameCore::Cache::Game::Techs::Update(GameCore::Game::Techs const*, bool, bool)@plt>
    0x276373b: lea    r12,[rbx+0xaa70]
    0x2763742: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2763747: mov    rdi,r12
    0x276374a: mov    rsi,rax
    0x276374d: mov    edx,ebp
    0x276374f: mov    ecx,r15d
    0x2763752: call   1efbce0 <GameCore::Cache::Game::Culture::Update(GameCore::Game::Culture const*, bool, bool)@plt>
    0x2763757: lea    r12,[rbx+0xaa90]
    0x276375e: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2763763: mov    rdi,r12
    0x2763766: mov    rsi,rax
    0x2763769: mov    edx,ebp
    0x276376b: mov    ecx,r15d
    0x276376e: call   1e33460 <GameCore::Cache::Game::HeroesManager::Update(GameCore::Game::HeroesManager const*, bool, bool)@plt>
    0x2763773: lea    r12,[rbx+0xaad8]
    0x276377a: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x276377f: mov    rdi,r12
    0x2763782: mov    rsi,rax
    0x2763785: mov    edx,ebp
    0x2763787: mov    ecx,r15d
    0x276378a: call   1e71790 <GameCore::Cache::Game::Economic::Manager::Update(GameCore::Game::Economic::Manager const*, bool, bool)@plt>
    0x276378f: lea    r12,[rbx+0xab80]
    0x2763796: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x276379b: mov    rdi,r12
    0x276379e: mov    rsi,rax
    0x27637a1: mov    edx,ebp
    0x27637a3: mov    ecx,r15d
    0x27637a6: call   1ed2b50 <GameCore::Cache::Barbarian::Manager::Update(GameCore::Barbarian::Manager const*, bool, bool)@plt>
    0x27637ab: lea    r15,[rbx+0xab88]
    0x27637b2: mov    rdi,r14
    0x27637b5: call   1efa8c0 <GameCore::Game::Instance::GetDynamicProperties() const@plt>
    0x27637ba: xor    ebp,ebp
    0x27637bc: xor    edx,edx
    0x27637be: xor    ecx,ecx
    0x27637c0: mov    rdi,r15
    0x27637c3: mov    rsi,rax
    0x27637c6: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x27637cb: add    rbx,0x8
    0x27637cf: mov    rdi,rbx
    0x27637d2: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x27637d7: test   eax,eax
    0x27637d9: je     2763809
    0x27637db: nop    DWORD PTR [rax+rax*1+0x0]
    0x27637e0: mov    rdi,rbx
    0x27637e3: mov    esi,ebp
    0x27637e5: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x27637ea: mov    rcx,QWORD PTR [rax]
    0x27637ed: mov    esi,0x1
    0x27637f2: xor    edx,edx
    0x27637f4: mov    rdi,rax
    0x27637f7: call   QWORD PTR [rcx+0x58]
    0x27637fa: add    ebp,0x1
    0x27637fd: mov    rdi,rbx
    0x2763800: call   1e5eea0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const@plt>
    0x2763805: cmp    ebp,eax
    0x2763807: jb     27637e0
    0x2763809: add    rsp,0x8
    0x276380d: pop    rbx
    0x276380e: pop    r12
    0x2763810: pop    r13
    0x2763812: pop    r14
    0x2763814: pop    r15
    0x2763816: pop    rbp
    0x2763817: ret
    */
    throw "TODO: reconstruct 0x2763530";
}
// XP2 pending 0x2763820
void GameCore::Cache::Game::Instance::Update(const GameCore::Cache::Game::EventStream::GameEntry & kEntry) {
    /* XP2 assembly
    0x2763820: movups xmm0,XMMWORD PTR [rsi]
    0x2763823: movups XMMWORD PTR [rdi+0x28],xmm0
    0x2763827: add    rsi,0x10
    0x276382b: add    rdi,0xab88
    0x2763832: jmp    1e494c0 <Data::TypedVariantMap::operator=(Data::TypedVariantMap const&)@plt>
    */
    throw "TODO: reconstruct 0x2763820";
}
// XP2 pending 0x2763840
void GameCore::Cache::Game::Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEntry) {
    /* XP2 assembly
    0x2763840: push   rbp
    0x2763841: push   r14
    0x2763843: push   rbx
    0x2763844: mov    r14,rsi
    0x2763847: mov    rbp,rdi
    0x276384a: call   1f12090 <GameCore::Cache::Game::Instance::EditPlayerManager()@plt>
    0x276384f: mov    rbx,rax
    0x2763852: mov    rdi,rbp
    0x2763855: call   1fb8998 <GameCore::Cache::Game::Instance::GetLocalPlayer() const@plt>
    0x276385a: mov    ebp,eax
    0x276385c: mov    rdi,rbx
    0x276385f: mov    esi,ebp
    0x2763861: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2763866: test   al,al
    0x2763868: je     2763890
    0x276386a: mov    rdi,rbx
    0x276386d: mov    esi,ebp
    0x276386f: call   1e8fe40 <GameCore::Cache::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2763874: mov    rdi,rax
    0x2763877: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x276387c: mov    edx,0x1
    0x2763881: mov    rdi,rax
    0x2763884: mov    rsi,r14
    0x2763887: pop    rbx
    0x2763888: pop    r14
    0x276388a: pop    rbp
    0x276388b: jmp    1e78030 <GameCore::Cache::Player::Units::Update(GameCore::Cache::Game::EventStream::GamePauseEntry const&, bool)@plt>
    0x2763890: pop    rbx
    0x2763891: pop    r14
    0x2763893: pop    rbp
    0x2763894: ret
    */
    throw "TODO: reconstruct 0x2763840";
}
// XP2 pending 0x27247d0
int GameCore::Cache::Game::Instance::GetCurrentGameTurn() const {
    /* XP2 assembly
    0x27247d0: mov    eax,DWORD PTR [rdi+0x34]
    0x27247d3: ret
    */
    throw "TODO: reconstruct 0x27247d0";
}
// XP2 pending 0x278ad20
int GameCore::Cache::Game::Instance::GetMaxGameTurns() const {
    /* XP2 assembly
    0x278ad20: mov    eax,DWORD PTR [rdi+0x2c]
    0x278ad23: ret
    */
    throw "TODO: reconstruct 0x278ad20";
}
// XP2 pending 0x278ad30
int GameCore::Cache::Game::Instance::GetGameEndTurn() const {
    /* XP2 assembly
    0x278ad30: mov    eax,DWORD PTR [rdi+0x30]
    0x278ad33: ret
    */
    throw "TODO: reconstruct 0x278ad30";
}
// XP2 pending 0x2722710
GameCore::PlayerTypes GameCore::Cache::Game::Instance::GetLocalPlayer() const {
    /* XP2 assembly
    0x2722710: add    rdi,0x38
    0x2722714: jmp    1f7bfd0 <GameCore::Cache::Player::Manager::GetLocalPlayer() const@plt>
    */
    throw "TODO: reconstruct 0x2722710";
}
// XP2 pending 0x2722720
GameCore::PlayerTypes GameCore::Cache::Game::Instance::GetLocalObserver() const {
    /* XP2 assembly
    0x2722720: add    rdi,0x38
    0x2722724: jmp    1f26970 <GameCore::Cache::Player::Manager::GetLocalObserver() const@plt>
    */
    throw "TODO: reconstruct 0x2722720";
}
// XP2 pending 0x2722730
bool GameCore::Cache::Game::Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722730: add    rdi,0x38
    0x2722734: jmp    1f2cee0 <GameCore::Cache::Player::Manager::ObserverCanSeePlayer(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2722730";
}
// XP2 pending 0x27226d0
const GameCore::Cache::Player::Instance & GameCore::Cache::Game::Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27226d0: add    rdi,0x38
    0x27226d4: jmp    1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27226d0";
}
// XP2 pending 0x27226e0
const GameCore::Cache::Player::Manager & GameCore::Cache::Game::Instance::GetPlayerManager() const {
    /* XP2 assembly
    0x27226e0: lea    rax,[rdi+0x38]
    0x27226e4: ret
    */
    throw "TODO: reconstruct 0x27226e0";
}
// XP2 pending 0x2788ac0
const GameCore::Cache::Trade::Manager & GameCore::Cache::Game::Instance::GetTradeManager() const {
    /* XP2 assembly
    0x2788ac0: lea    rax,[rdi+0x1700]
    0x2788ac7: ret
    */
    throw "TODO: reconstruct 0x2788ac0";
}
// XP2 pending 0x2788d40
const GameCore::Cache::Game::GreatPeople & GameCore::Cache::Game::Instance::GetGreatPeople() const {
    /* XP2 assembly
    0x2788d40: lea    rax,[rdi+0x1708]
    0x2788d47: ret
    */
    throw "TODO: reconstruct 0x2788d40";
}
// XP2 pending 0x2788fc0
const GameCore::Cache::Quests::Manager & GameCore::Cache::Game::Instance::GetQuestsManager() const {
    /* XP2 assembly
    0x2788fc0: lea    rax,[rdi+0x1748]
    0x2788fc7: ret
    */
    throw "TODO: reconstruct 0x2788fc0";
}
// XP2 pending 0x2789240
const GameCore::Cache::Game::Gossip::Manager & GameCore::Cache::Game::Instance::GetGossipManager() const {
    /* XP2 assembly
    0x2789240: lea    rax,[rdi+0xa918]
    0x2789247: ret
    */
    throw "TODO: reconstruct 0x2789240";
}
// XP2 pending 0x278a140
const GameCore::Cache::Game::Religion & GameCore::Cache::Game::Instance::GetReligion() const {
    /* XP2 assembly
    0x278a140: lea    rax,[rdi+0x1750]
    0x278a147: ret
    */
    throw "TODO: reconstruct 0x278a140";
}
// XP2 pending 0x280e560
const GameCore::Cache::Game::History::Manager & GameCore::Cache::Game::Instance::GetHistoryManager() const {
    /* XP2 assembly
    0x280e560: lea    rax,[rdi+0x1770]
    0x280e567: ret
    */
    throw "TODO: reconstruct 0x280e560";
}
// XP2 pending 0x280e7c0
const GameCore::Cache::Game::Eras & GameCore::Cache::Game::Instance::GetEras() const {
    /* XP2 assembly
    0x280e7c0: lea    rax,[rdi+0x1790]
    0x280e7c7: ret
    */
    throw "TODO: reconstruct 0x280e7c0";
}
// XP2 pending 0x27226c0
const GameCore::Cache::Map::Instance & GameCore::Cache::Game::Instance::GetMap() const {
    /* XP2 assembly
    0x27226c0: mov    rax,QWORD PTR [rdi+0xa8b0]
    0x27226c7: ret
    */
    throw "TODO: reconstruct 0x27226c0";
}
// XP2 pending 0x27894c0
const GameCore::Cache::Game::Fallout::Manager & GameCore::Cache::Game::Instance::GetFalloutManager() const {
    /* XP2 assembly
    0x27894c0: lea    rax,[rdi+0xa980]
    0x27894c7: ret
    */
    throw "TODO: reconstruct 0x27894c0";
}
// XP2 pending 0x2789ec0
const GameCore::Cache::Game::NationalParks & GameCore::Cache::Game::Instance::GetNationalParks() const {
    /* XP2 assembly
    0x2789ec0: lea    rax,[rdi+0xa9d0]
    0x2789ec7: ret
    */
    throw "TODO: reconstruct 0x2789ec0";
}
// XP2 pending 0x278a5a0
const GameCore::Cache::Game::VictoryManager & GameCore::Cache::Game::Instance::GetVictoryManager() const {
    /* XP2 assembly
    0x278a5a0: mov    rax,QWORD PTR [rdi+0xa9f0]
    0x278a5a7: ret
    */
    throw "TODO: reconstruct 0x278a5a0";
}
// XP2 pending 0x278a3c0
const GameCore::Cache::Game::DiplomaticRelations & GameCore::Cache::Game::Instance::GetGameDiplomacy() const {
    /* XP2 assembly
    0x278a3c0: lea    rax,[rdi+0xa9f8]
    0x278a3c7: ret
    */
    throw "TODO: reconstruct 0x278a3c0";
}
// XP2 pending 0x280e2e0
const GameCore::Cache::Emergency::Manager & GameCore::Cache::Game::Instance::GetEmergencyManager() {
    /* XP2 assembly
    0x280e2e0: lea    rax,[rdi+0xaa20]
    0x280e2e7: ret
    */
    throw "TODO: reconstruct 0x280e2e0";
}
// XP2 pending 0x278a930
const GameCore::Cache::Game::Techs & GameCore::Cache::Game::Instance::GetTechs() const {
    /* XP2 assembly
    0x278a930: lea    rax,[rdi+0xaa50]
    0x278a937: ret
    */
    throw "TODO: reconstruct 0x278a930";
}
// XP2 pending 0x278ab90
const GameCore::Cache::Game::Culture & GameCore::Cache::Game::Instance::GetCulture() const {
    /* XP2 assembly
    0x278ab90: lea    rax,[rdi+0xaa70]
    0x278ab97: ret
    */
    throw "TODO: reconstruct 0x278ab90";
}
// XP2 pending 0x2789740
const GameCore::Cache::Game::HeroesManager & GameCore::Cache::Game::Instance::GetHeroesManager() const {
    /* XP2 assembly
    0x2789740: lea    rax,[rdi+0xaa90]
    0x2789747: ret
    */
    throw "TODO: reconstruct 0x2789740";
}
// XP2 pending 0x27899c0
const GameCore::Cache::Game::Economic::Manager & GameCore::Cache::Game::Instance::GetEconomicManager() const {
    /* XP2 assembly
    0x27899c0: lea    rax,[rdi+0xaad8]
    0x27899c7: ret
    */
    throw "TODO: reconstruct 0x27899c0";
}
// XP2 pending 0x2789c40
const GameCore::Cache::Barbarian::Manager & GameCore::Cache::Game::Instance::GetBarbarianManager() const {
    /* XP2 assembly
    0x2789c40: lea    rax,[rdi+0xab80]
    0x2789c47: ret
    */
    throw "TODO: reconstruct 0x2789c40";
}
// XP2 pending 0x27638a0
bool GameCore::Cache::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27638a0: mov    edi,esi
    0x27638a2: jmp    1e5c0b0 <GameCore::Phase::Processor::IsAllowStrategicCommands(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27638a0";
}
// XP2 pending 0x27638b0
bool GameCore::Cache::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27638b0: mov    edi,esi
    0x27638b2: jmp    1e36f10 <GameCore::Phase::Processor::IsAllowTacticalCommands(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27638b0";
}
// XP2 pending 0x27638f0
GameCore::TurnPhaseTypes GameCore::Cache::Game::Instance::GetCurrentTurnPhase() const {
    /* XP2 assembly
    0x27638f0: jmp    1f88ee0 <GameCore::Phase::Processor::GetCurrentPhase()@plt>
    */
    throw "TODO: reconstruct 0x27638f0";
}
// XP2 pending 0x2763900
const char * GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName() const {
    /* XP2 assembly
    0x2763900: jmp    1eab600 <GameCore::Phase::Processor::GetPhaseName()@plt>
    */
    throw "TODO: reconstruct 0x2763900";
}
// XP2 pending 0x2763910
const char * GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound() const {
    /* XP2 assembly
    0x2763910: jmp    1f16150 <GameCore::Phase::Processor::GetPhaseSound()@plt>
    */
    throw "TODO: reconstruct 0x2763910";
}
// XP2 pending 0x2763930
const char * GameCore::Cache::Game::Instance::GetCurrentTurnSegmentName() const {
    /* XP2 assembly
    0x2763930: jmp    1e90250 <GameCore::Phase::Processor::GetCurrentTurnSegmentName()@plt>
    */
    throw "TODO: reconstruct 0x2763930";
}
// XP2 pending 0x2763920
GameCore::TurnSegmentTypes GameCore::Cache::Game::Instance::GetCurrentTurnSegment() const {
    /* XP2 assembly
    0x2763920: jmp    1ecbb40 <GameCore::Phase::Processor::GetCurrentTurnSegment()@plt>
    */
    throw "TODO: reconstruct 0x2763920";
}
// XP2 pending 0x27638c0
GameCore::GreatWorkTypes GameCore::Cache::Game::Instance::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    /* XP2 assembly
    0x27638c0: push   rbx
    0x27638c1: mov    ebx,esi
    0x27638c3: cmp    ebx,0xffffffff
    0x27638c6: je     27638e3
    0x27638c8: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27638cd: mov    rdi,rax
    0x27638d0: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x27638d5: mov    rdi,rax
    0x27638d8: mov    esi,ebx
    0x27638da: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27638df: mov    eax,DWORD PTR [rax]
    0x27638e1: pop    rbx
    0x27638e2: ret
    0x27638e3: mov    eax,0xffffffff
    0x27638e8: pop    rbx
    0x27638e9: ret
    */
    throw "TODO: reconstruct 0x27638c0";
}
// XP2 pending 0x2722750
GameCore::Cache::Player::Instance & GameCore::Cache::Game::Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722750: add    rdi,0x38
    0x2722754: jmp    1e8fe40 <GameCore::Cache::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2722750";
}
// XP2 pending 0x2722780
GameCore::Cache::Player::Manager & GameCore::Cache::Game::Instance::EditPlayerManager() {
    /* XP2 assembly
    0x2722780: lea    rax,[rdi+0x38]
    0x2722784: ret
    */
    throw "TODO: reconstruct 0x2722780";
}
// XP2 pending 0x2759580
GameCore::Cache::Game::GreatPeople & GameCore::Cache::Game::Instance::EditGreatPeople() {
    /* XP2 assembly
    0x2759580: lea    rax,[rdi+0x1708]
    0x2759587: ret
    */
    throw "TODO: reconstruct 0x2759580";
}
// XP2 pending 0x27689a0
GameCore::Cache::Game::Religion & GameCore::Cache::Game::Instance::EditReligion() {
    /* XP2 assembly
    0x27689a0: lea    rax,[rdi+0x1750]
    0x27689a7: ret
    */
    throw "TODO: reconstruct 0x27689a0";
}
// XP2 pending 0x27600b0
GameCore::Cache::Game::History::Manager & GameCore::Cache::Game::Instance::EditHistoryManager() {
    /* XP2 assembly
    0x27600b0: lea    rax,[rdi+0x1770]
    0x27600b7: ret
    */
    throw "TODO: reconstruct 0x27600b0";
}
// XP2 pending 0x274d820
GameCore::Cache::Game::Eras & GameCore::Cache::Game::Instance::EditEras() {
    /* XP2 assembly
    0x274d820: lea    rax,[rdi+0x1790]
    0x274d827: ret
    */
    throw "TODO: reconstruct 0x274d820";
}
// XP2 pending 0x2722740
GameCore::Cache::Map::Instance & GameCore::Cache::Game::Instance::EditMap() {
    /* XP2 assembly
    0x2722740: mov    rax,QWORD PTR [rdi+0xa8b0]
    0x2722747: ret
    */
    throw "TODO: reconstruct 0x2722740";
}
// XP2 pending 0x27c5130
GameCore::Cache::ObjectPairing::Manager & GameCore::Cache::Game::Instance::EditObjectPairingManager() {
    /* XP2 assembly
    0x27c5130: lea    rax,[rdi+0xa8b8]
    0x27c5137: ret
    */
    throw "TODO: reconstruct 0x27c5130";
}
// XP2 pending 0x2753610
GameCore::Cache::Game::Fallout::Manager & GameCore::Cache::Game::Instance::EditFalloutManager() {
    /* XP2 assembly
    0x2753610: lea    rax,[rdi+0xa980]
    0x2753617: ret
    */
    throw "TODO: reconstruct 0x2753610";
}
// XP2 pending 0x27657b0
GameCore::Cache::Game::NationalParks & GameCore::Cache::Game::Instance::EditNationalParks() {
    /* XP2 assembly
    0x27657b0: lea    rax,[rdi+0xa9d0]
    0x27657b7: ret
    */
    throw "TODO: reconstruct 0x27657b0";
}
// XP2 pending 0x276b730
GameCore::Cache::Game::VictoryManager & GameCore::Cache::Game::Instance::EditVictoryManager() {
    /* XP2 assembly
    0x276b730: mov    rax,QWORD PTR [rdi+0xa9f0]
    0x276b737: ret
    */
    throw "TODO: reconstruct 0x276b730";
}
// XP2 pending 0x27292a0
GameCore::Cache::Emergency::Manager & GameCore::Cache::Game::Instance::EditEmergencyManager() {
    /* XP2 assembly
    0x27292a0: lea    rax,[rdi+0xaa20]
    0x27292a7: ret
    */
    throw "TODO: reconstruct 0x27292a0";
}
// XP2 pending 0x275c820
GameCore::Cache::Game::HeroesManager & GameCore::Cache::Game::Instance::EditHeroesManager() {
    /* XP2 assembly
    0x275c820: lea    rax,[rdi+0xaa90]
    0x275c827: ret
    */
    throw "TODO: reconstruct 0x275c820";
}
// XP2 pending 0x2748d30
GameCore::Cache::Game::Economic::Manager & GameCore::Cache::Game::Instance::EditEconomicManager() {
    /* XP2 assembly
    0x2748d30: lea    rax,[rdi+0xaad8]
    0x2748d37: ret
    */
    throw "TODO: reconstruct 0x2748d30";
}
// XP2 pending 0x278a5b0
const Data::TypedVariantMap & GameCore::Cache::Game::Instance::GetProperties() const {
    /* XP2 assembly
    0x278a5b0: lea    rax,[rdi+0xab88]
    0x278a5b7: ret
    */
    throw "TODO: reconstruct 0x278a5b0";
}
// XP2 pending 0x2763380
void GameCore::Cache::Game::Instance::Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2763380: push   r14
    0x2763382: push   rbx
    0x2763383: push   rax
    0x2763384: mov    r14,rsi
    0x2763387: mov    rbx,rdi
    0x276338a: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x276338f: mov    DWORD PTR [r14],eax
    0x2763392: mov    rdi,rbx
    0x2763395: call   1ef4700 <GameCore::Game::Instance::GetMaxGameTurns() const@plt>
    0x276339a: mov    DWORD PTR [r14+0x4],eax
    0x276339e: mov    rdi,rbx
    0x27633a1: call   1f98630 <GameCore::Game::Instance::GetGameEndTurn() const@plt>
    0x27633a6: mov    DWORD PTR [r14+0x8],eax
    0x27633aa: add    rsp,0x8
    0x27633ae: pop    rbx
    0x27633af: pop    r14
    0x27633b1: ret
    */
    throw "TODO: reconstruct 0x2763380";
}
// XP2 pending 0x27633c0
void GameCore::Cache::Game::Instance::Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27633c0: push   rbx
    0x27633c1: mov    rbx,rsi
    0x27633c4: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x27633c9: mov    DWORD PTR [rbx],eax
    0x27633cb: pop    rbx
    0x27633cc: ret
    */
    throw "TODO: reconstruct 0x27633c0";
}
// XP2 pending 0x27639e0
uint GameCore::Cache::Game::Instance::RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x27639e0: push   rbp
    0x27639e1: push   r15
    0x27639e3: push   r14
    0x27639e5: push   r13
    0x27639e7: push   r12
    0x27639e9: push   rbx
    0x27639ea: sub    rsp,0x48
    0x27639ee: mov    r15,rdx
    0x27639f1: mov    r12,rsi
    0x27639f4: mov    r14,rdi
    0x27639f7: test   r12,r12
    0x27639fa: je     2763a9d
    0x2763a00: mov    rdi,r12
    0x2763a03: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2763a08: mov    ebp,eax
    0x2763a0a: mov    r13,QWORD PTR [r14+0xabe0]
    0x2763a11: cmp    r13,QWORD PTR [r14+0xabe8]
    0x2763a18: je     2763a4c
    0x2763a1a: xor    eax,eax
    0x2763a1c: xor    ebx,ebx
    0x2763a1e: mov    rcx,r13
    0x2763a21: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2763a30: cmp    DWORD PTR [rcx],ebp
    0x2763a32: je     2763ac4
    0x2763a38: add    rcx,0x40
    0x2763a3c: add    ebx,0x1
    0x2763a3f: add    rax,0xffffffffffffffc0
    0x2763a43: cmp    rcx,QWORD PTR [r14+0xabe8]
    0x2763a4a: jne    2763a30
    0x2763a4c: mov    rdi,rsp
    0x2763a4f: call   1ed57a0 <GameCore::Cache::Game::Instance::ComponentEntry::ComponentEntry()@plt>
    0x2763a54: mov    DWORD PTR [rsp],ebp
    0x2763a57: lea    rdi,[rsp+0x8]
    0x2763a5c: mov    rsi,r12
    0x2763a5f: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2763a64: lea    rdi,[rsp+0x10]
    0x2763a69: mov    rsi,r15
    0x2763a6c: call   1eb28d0 <std::__1::function<GameCore::Game::Component::IInstance* ()>::operator=(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2763a71: mov    rdi,QWORD PTR [r14+0xabe8]
    0x2763a78: mov    rbx,rdi
    0x2763a7b: sub    rbx,QWORD PTR [r14+0xabe0]
    0x2763a82: cmp    QWORD PTR [r14+0xabf0],rdi
    0x2763a89: jbe    2763aa4
    0x2763a8b: mov    rsi,rsp
    0x2763a8e: call   1f13d80 <GameCore::Cache::Game::Instance::ComponentEntry::ComponentEntry(GameCore::Cache::Game::Instance::ComponentEntry&&)@plt>
    0x2763a93: add    QWORD PTR [r14+0xabe8],0x40
    0x2763a9b: jmp    2763ab6
    0x2763a9d: mov    ebx,0xffffffff
    0x2763aa2: jmp    2763ae4
    0x2763aa4: add    r14,0xabe0
    0x2763aab: mov    rsi,rsp
    0x2763aae: mov    rdi,r14
    0x2763ab1: call   1e1f2a0 <void std::__1::vector<GameCore::Cache::Game::Instance::ComponentEntry, std::__1::allocator<GameCore::Cache::Game::Instance::ComponentEntry> >::__push_back_slow_path<GameCore::Cache::Game::Instance::ComponentEntry>(GameCore::Cache::Game::Instance::ComponentEntry&&)@plt>
    0x2763ab6: shr    rbx,0x6
    0x2763aba: mov    rdi,rsp
    0x2763abd: call   1f8f940 <GameCore::Cache::Game::Instance::ComponentEntry::~ComponentEntry()@plt>
    0x2763ac2: jmp    2763ae4
    0x2763ac4: mov    DWORD PTR [rcx],ebp
    0x2763ac6: sub    r13,rax
    0x2763ac9: lea    rdi,[r13+0x8]
    0x2763acd: mov    rsi,r12
    0x2763ad0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2763ad5: add    r13,0x10
    0x2763ad9: mov    rdi,r13
    0x2763adc: mov    rsi,r15
    0x2763adf: call   1eb28d0 <std::__1::function<GameCore::Game::Component::IInstance* ()>::operator=(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2763ae4: mov    eax,ebx
    0x2763ae6: add    rsp,0x48
    0x2763aea: pop    rbx
    0x2763aeb: pop    r12
    0x2763aed: pop    r13
    0x2763aef: pop    r14
    0x2763af1: pop    r15
    0x2763af3: pop    rbp
    0x2763af4: ret
    0x2763af5: mov    rbx,rax
    0x2763af8: mov    rdi,rsp
    0x2763afb: call   1f8f940 <GameCore::Cache::Game::Instance::ComponentEntry::~ComponentEntry()@plt>
    0x2763b00: mov    rdi,rbx
    0x2763b03: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27639e0";
}
// XP2 pending 0x27639c0
void GameCore::Cache::Game::Instance::RegisterComponents() {
    /* XP2 assembly
    0x27639c0: push   rax
    0x27639c1: call   1e2e470 <GameCore::Cache::Game::Instance::EditParent()@plt>
    0x27639c6: mov    rcx,QWORD PTR [rax]
    0x27639c9: mov    rcx,QWORD PTR [rcx+0xb8]
    0x27639d0: mov    esi,0xbd0269dd
    0x27639d5: mov    rdi,rax
    0x27639d8: pop    rax
    0x27639d9: jmp    rcx
    */
    throw "TODO: reconstruct 0x27639c0";
}
// XP2 pending 0x2763b10
void GameCore::Cache::Game::Instance::CreateComponents() {
    /* XP2 assembly
    0x2763b10: push   r15
    0x2763b12: push   r14
    0x2763b14: push   r13
    0x2763b16: push   r12
    0x2763b18: push   rbx
    0x2763b19: mov    r14,rdi
    0x2763b1c: mov    rbx,QWORD PTR [r14+0xabe0]
    0x2763b23: mov    r13,QWORD PTR [r14+0xabe8]
    0x2763b2a: cmp    rbx,r13
    0x2763b2d: je     2763b6c
    0x2763b2f: lea    r15,[r14+0x8]
    0x2763b33: sub    r13,rbx
    0x2763b36: add    rbx,0x8
    0x2763b3a: nop    WORD PTR [rax+rax*1+0x0]
    0x2763b40: lea    rdi,[rbx+0x8]
    0x2763b44: call   1f44170 <std::__1::function<GameCore::Game::Component::IInstance* ()>::operator()() const@plt>
    0x2763b49: mov    r12,rax
    0x2763b4c: mov    rdi,rbx
    0x2763b4f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2763b54: mov    rdi,r15
    0x2763b57: mov    rsi,r12
    0x2763b5a: mov    rdx,rax
    0x2763b5d: call   1f6a150 <CoreComponentContainer<GameCore::Game::Component::IInstance>::AddComponent(GameCore::Game::Component::IInstance*, char const*)@plt>
    0x2763b62: add    rbx,0x40
    0x2763b66: add    r13,0xffffffffffffffc0
    0x2763b6a: jne    2763b40
    0x2763b6c: mov    rax,QWORD PTR [r14]
    0x2763b6f: mov    rdi,r14
    0x2763b72: call   QWORD PTR [rax+0x30]
    0x2763b75: mov    QWORD PTR [r14+0xa8b0],rax
    0x2763b7c: mov    rcx,QWORD PTR [rax]
    0x2763b7f: mov    rdi,rax
    0x2763b82: call   QWORD PTR [rcx+0x20]
    0x2763b85: mov    rdi,QWORD PTR [r14+0xa8b0]
    0x2763b8c: mov    rax,QWORD PTR [rdi]
    0x2763b8f: pop    rbx
    0x2763b90: pop    r12
    0x2763b92: pop    r13
    0x2763b94: pop    r14
    0x2763b96: pop    r15
    0x2763b98: jmp    QWORD PTR [rax+0x28]
    */
    throw "TODO: reconstruct 0x2763b10";
}
// XP2 pending 0x2763940
GameCore::Cache::Map::Instance * GameCore::Cache::Game::Instance::CreateMap() {
    /* XP2 assembly
    0x2763940: push   rbp
    0x2763941: push   r14
    0x2763943: push   rbx
    0x2763944: mov    rbp,rdi
    0x2763947: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276394c: mov    r14d,eax
    0x276394f: lea    rdx,[rip+0x7a55c5]        # 2f08f1b <typeinfo name for GameCore::Cache::GameHistoryManager::EventStream::Manager+0x3b>
    0x2763956: mov    edi,0x1e0
    0x276395b: mov    ecx,0x146
    0x2763960: mov    r8d,0x33
    0x2763966: xor    r9d,r9d
    0x2763969: mov    esi,r14d
    0x276396c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2763971: mov    rbx,rax
    0x2763974: mov    rdi,rbx
    0x2763977: mov    rsi,rbp
    0x276397a: call   1ec7960 <GameCore::Cache::Map::Instance::Instance(GameCore::Cache::Game::Instance*)@plt>
    0x276397f: mov    rax,rbx
    0x2763982: pop    rbx
    0x2763983: pop    r14
    0x2763985: pop    rbp
    0x2763986: ret
    0x2763987: mov    rbp,rax
    0x276398a: lea    rdx,[rip+0x7a558a]        # 2f08f1b <typeinfo name for GameCore::Cache::GameHistoryManager::EventStream::Manager+0x3b>
    0x2763991: mov    ecx,0x146
    0x2763996: mov    r8d,0x33
    0x276399c: xor    r9d,r9d
    0x276399f: mov    rdi,rbx
    0x27639a2: mov    esi,r14d
    0x27639a5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x27639aa: mov    rdi,rbp
    0x27639ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2763940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Instance::ComponentEntry
// XP2 pending 0x2763cf0
GameCore::Cache::Game::Instance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2763cf0: push   rbx
    0x2763cf1: mov    rbx,rdi
    0x2763cf4: lea    rdi,[rbx+0x8]
    0x2763cf8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2763cfd: mov    QWORD PTR [rbx+0x30],0x0
    0x2763d05: pop    rbx
    0x2763d06: ret
    */
    throw "TODO: reconstruct 0x2763cf0";
}
// XP2 pending 0x2763d10
GameCore::Cache::Game::Instance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2763d10: push   rbx
    0x2763d11: mov    rbx,rdi
    0x2763d14: lea    rdi,[rbx+0x10]
    0x2763d18: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2763d1d: add    rbx,0x8
    0x2763d21: mov    rdi,rbx
    0x2763d24: pop    rbx
    0x2763d25: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2763d10";
}
// XP2 pending 0x2763fd0
GameCore::Cache::Game::Instance::ComponentEntry::ComponentEntry(GameCore::Cache::Game::Instance::ComponentEntry &&) {
    /* XP2 assembly
    0x2763fd0: push   r14
    0x2763fd2: push   rbx
    0x2763fd3: push   rax
    0x2763fd4: mov    r14,rsi
    0x2763fd7: mov    rbx,rdi
    0x2763fda: mov    eax,DWORD PTR [r14]
    0x2763fdd: mov    DWORD PTR [rbx],eax
    0x2763fdf: lea    rdi,[rbx+0x8]
    0x2763fe3: lea    rsi,[r14+0x8]
    0x2763fe7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2763fec: add    rbx,0x10
    0x2763ff0: add    r14,0x10
    0x2763ff4: mov    rdi,rbx
    0x2763ff7: mov    rsi,r14
    0x2763ffa: add    rsp,0x8
    0x2763ffe: pop    rbx
    0x2763fff: pop    r14
    0x2764001: jmp    1f88990 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()>&&)@plt>
    */
    throw "TODO: reconstruct 0x2763fd0";
}
// XP2 pending 0x27641a0
GameCore::Cache::Game::Instance::ComponentEntry::ComponentEntry(const GameCore::Cache::Game::Instance::ComponentEntry &) {
    /* XP2 assembly
    0x27641a0: push   r15
    0x27641a2: push   r14
    0x27641a4: push   rbx
    0x27641a5: mov    r15,rsi
    0x27641a8: mov    rbx,rdi
    0x27641ab: mov    eax,DWORD PTR [r15]
    0x27641ae: mov    DWORD PTR [rbx],eax
    0x27641b0: lea    r14,[rbx+0x8]
    0x27641b4: lea    rsi,[r15+0x8]
    0x27641b8: mov    rdi,r14
    0x27641bb: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27641c0: add    rbx,0x10
    0x27641c4: add    r15,0x10
    0x27641c8: mov    rdi,rbx
    0x27641cb: mov    rsi,r15
    0x27641ce: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x27641d3: pop    rbx
    0x27641d4: pop    r14
    0x27641d6: pop    r15
    0x27641d8: ret
    0x27641d9: mov    rbx,rax
    0x27641dc: mov    rdi,r14
    0x27641df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27641e4: mov    rdi,rbx
    0x27641e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27641a0";
}
#endif // XP2 scaffold
