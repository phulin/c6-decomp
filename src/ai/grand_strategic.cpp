
#if 0 // XP2 scaffold
// GameCore::AI::CityPlanner
// XP2 pending 0x212e920
GameCore::AI::CityPlanner & GameCore::AI::CityPlanner::operator=(const GameCore::AI::CityPlanner &) {
    /* XP2 assembly
    0x212e920: push   r14
    0x212e922: push   rbx
    0x212e923: push   rax
    0x212e924: mov    rbx,rsi
    0x212e927: mov    r14,rdi
    0x212e92a: movups xmm0,XMMWORD PTR [rbx]
    0x212e92d: movups XMMWORD PTR [r14],xmm0
    0x212e931: lea    rdi,[r14+0x10]
    0x212e935: lea    rsi,[rbx+0x10]
    0x212e939: call   1e861a0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e93e: lea    rdi,[r14+0x28]
    0x212e942: lea    rsi,[rbx+0x28]
    0x212e946: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e94b: lea    rdi,[r14+0x40]
    0x212e94f: lea    rsi,[rbx+0x40]
    0x212e953: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e958: lea    rdi,[r14+0x58]
    0x212e95c: add    rbx,0x58
    0x212e960: mov    rsi,rbx
    0x212e963: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e968: mov    rax,r14
    0x212e96b: add    rsp,0x8
    0x212e96f: pop    rbx
    0x212e970: pop    r14
    0x212e972: ret
    */
    throw "TODO: reconstruct 0x212e920";
}
// XP2 pending 0x211ee60
GameCore::AI::CityPlanner::CityPlanner() {
    /* XP2 assembly
    0x211ee60: push   r15
    0x211ee62: push   r14
    0x211ee64: push   r12
    0x211ee66: push   rbx
    0x211ee67: push   rax
    0x211ee68: mov    rbx,rdi
    0x211ee6b: mov    QWORD PTR [rbx],0x0
    0x211ee72: lea    r14,[rbx+0x10]
    0x211ee76: mov    rdi,r14
    0x211ee79: call   1f74b50 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211ee7e: lea    r15,[rbx+0x28]
    0x211ee82: mov    rdi,r15
    0x211ee85: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211ee8a: lea    r12,[rbx+0x40]
    0x211ee8e: mov    rdi,r12
    0x211ee91: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211ee96: add    rbx,0x58
    0x211ee9a: mov    rdi,rbx
    0x211ee9d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211eea2: add    rsp,0x8
    0x211eea6: pop    rbx
    0x211eea7: pop    r12
    0x211eea9: pop    r14
    0x211eeab: pop    r15
    0x211eead: ret
    0x211eeae: mov    rbx,rax
    0x211eeb1: mov    rdi,r12
    0x211eeb4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211eeb9: jmp    211eebe
    0x211eebb: mov    rbx,rax
    0x211eebe: mov    rdi,r15
    0x211eec1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211eec6: jmp    211eecb
    0x211eec8: mov    rbx,rax
    0x211eecb: mov    rdi,r14
    0x211eece: call   1ee54c0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211eed3: mov    rdi,rbx
    0x211eed6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211ee60";
}
// XP2 pending 0x211eee0
GameCore::AI::CityPlanner::~CityPlanner() {
    /* XP2 assembly
    0x211eee0: push   rbx
    0x211eee1: mov    rbx,rdi
    0x211eee4: call   1ee2ec0 <GameCore::AI::CityPlanner::Uninitialize()@plt>
    0x211eee9: lea    rdi,[rbx+0x58]
    0x211eeed: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211eef2: lea    rdi,[rbx+0x40]
    0x211eef6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211eefb: lea    rdi,[rbx+0x28]
    0x211eeff: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211ef04: add    rbx,0x10
    0x211ef08: mov    rdi,rbx
    0x211ef0b: pop    rbx
    0x211ef0c: jmp    1ee54c0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x211eee0";
}
// XP2 pending 0x211ea90
void GameCore::AI::CityPlanner::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x211ea90: push   rbp
    0x211ea91: push   r15
    0x211ea93: push   r14
    0x211ea95: push   r13
    0x211ea97: push   r12
    0x211ea99: push   rbx
    0x211ea9a: sub    rsp,0x18
    0x211ea9e: mov    rbp,rsi
    0x211eaa1: mov    rbx,rdi
    0x211eaa4: call   1ee2ec0 <GameCore::AI::CityPlanner::Uninitialize()@plt>
    0x211eaa9: mov    QWORD PTR [rbx],rbp
    0x211eaac: mov    DWORD PTR [rbx+0xc],0x0
    0x211eab3: mov    rdi,rbp
    0x211eab6: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x211eabb: test   al,al
    0x211eabd: je     211ec53
    0x211eac3: mov    rdi,rbp
    0x211eac6: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x211eacb: mov    ebp,eax
    0x211eacd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211ead2: mov    rdi,rax
    0x211ead5: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211eada: mov    rdi,rax
    0x211eadd: call   1e8b6d0 <GameCore::AI::GlobalAi::GetWondersHandler()@plt>
    0x211eae2: mov    r12,rax
    0x211eae5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211eaea: mov    rdi,rax
    0x211eaed: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211eaf2: mov    rdi,rax
    0x211eaf5: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x211eafa: mov    r13,rax
    0x211eafd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211eb02: mov    rdi,rax
    0x211eb05: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211eb0a: mov    rdi,rax
    0x211eb0d: call   1ec6c80 <GameCore::AI::GlobalAi::GetCitySpecializationHandler()@plt>
    0x211eb12: mov    r14,rax
    0x211eb15: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211eb1a: mov    rdi,rax
    0x211eb1d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211eb22: mov    rdi,rax
    0x211eb25: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x211eb2a: cmp    ebp,0xffffffff
    0x211eb2d: je     211ec06
    0x211eb33: mov    QWORD PTR [rsp+0x10],rax
    0x211eb38: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x211eb3d: mov    rdi,rax
    0x211eb40: mov    esi,ebp
    0x211eb42: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x211eb47: mov    rdi,rax
    0x211eb4a: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x211eb4f: mov    rbp,r12
    0x211eb52: mov    r12,rax
    0x211eb55: mov    QWORD PTR [rsp+0x8],r14
    0x211eb5a: lea    r14,[rbx+0x28]
    0x211eb5e: mov    rdi,QWORD PTR [rbx]
    0x211eb61: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x211eb66: mov    r15d,eax
    0x211eb69: mov    rdi,QWORD PTR [rbx]
    0x211eb6c: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211eb71: mov    rdi,rbp
    0x211eb74: mov    rsi,r14
    0x211eb77: mov    rdx,r12
    0x211eb7a: mov    ecx,r15d
    0x211eb7d: mov    r8d,eax
    0x211eb80: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x211eb85: lea    r14,[rbx+0x40]
    0x211eb89: mov    rdi,QWORD PTR [rbx]
    0x211eb8c: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x211eb91: mov    ebp,eax
    0x211eb93: mov    rdi,QWORD PTR [rbx]
    0x211eb96: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211eb9b: mov    rdi,r13
    0x211eb9e: mov    rsi,r14
    0x211eba1: mov    rdx,r12
    0x211eba4: mov    ecx,ebp
    0x211eba6: mov    r8d,eax
    0x211eba9: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x211ebae: lea    r14,[rbx+0x58]
    0x211ebb2: mov    rdi,QWORD PTR [rbx]
    0x211ebb5: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x211ebba: mov    ebp,eax
    0x211ebbc: mov    rdi,QWORD PTR [rbx]
    0x211ebbf: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211ebc4: mov    rdi,QWORD PTR [rsp+0x8]
    0x211ebc9: mov    rsi,r14
    0x211ebcc: mov    rdx,r12
    0x211ebcf: mov    ecx,ebp
    0x211ebd1: mov    r8d,eax
    0x211ebd4: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x211ebd9: lea    r14,[rbx+0x10]
    0x211ebdd: mov    rdi,QWORD PTR [rbx]
    0x211ebe0: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x211ebe5: mov    ebp,eax
    0x211ebe7: mov    rdi,QWORD PTR [rbx]
    0x211ebea: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211ebef: mov    rdi,QWORD PTR [rsp+0x10]
    0x211ebf4: mov    rsi,r14
    0x211ebf7: mov    rdx,r12
    0x211ebfa: mov    ecx,ebp
    0x211ebfc: mov    r8d,eax
    0x211ebff: call   1edeeb0 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::ExecuteLeaderQuery(Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x211ec04: jmp    211ec53
    0x211ec06: lea    rbp,[rbx+0x28]
    0x211ec0a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x211ec0f: mov    rdi,rax
    0x211ec12: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x211ec17: mov    DWORD PTR [rsp+0x4],0x0
    0x211ec1f: lea    rdx,[rsp+0x4]
    0x211ec24: mov    rdi,rbp
    0x211ec27: mov    esi,eax
    0x211ec29: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x211ec2e: lea    rbp,[rbx+0x40]
    0x211ec32: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x211ec37: mov    rdi,rax
    0x211ec3a: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x211ec3f: mov    DWORD PTR [rsp],0x0
    0x211ec46: mov    rdx,rsp
    0x211ec49: mov    rdi,rbp
    0x211ec4c: mov    esi,eax
    0x211ec4e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x211ec53: mov    DWORD PTR [rbx+0x8],0x0
    0x211ec5a: add    rsp,0x18
    0x211ec5e: pop    rbx
    0x211ec5f: pop    r12
    0x211ec61: pop    r13
    0x211ec63: pop    r14
    0x211ec65: pop    r15
    0x211ec67: pop    rbp
    0x211ec68: ret
    */
    throw "TODO: reconstruct 0x211ea90";
}
// XP2 pending 0x211ef30
void GameCore::AI::CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x211ef30: push   rbp
    0x211ef31: push   r15
    0x211ef33: push   r14
    0x211ef35: push   r13
    0x211ef37: push   r12
    0x211ef39: push   rbx
    0x211ef3a: push   rax
    0x211ef3b: mov    r15d,esi
    0x211ef3e: mov    rbx,rdi
    0x211ef41: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211ef46: mov    rdi,rax
    0x211ef49: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211ef4e: mov    rdi,rax
    0x211ef51: call   1e8b6d0 <GameCore::AI::GlobalAi::GetWondersHandler()@plt>
    0x211ef56: mov    rbp,rax
    0x211ef59: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211ef5e: mov    rdi,rax
    0x211ef61: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211ef66: mov    rdi,rax
    0x211ef69: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x211ef6e: mov    QWORD PTR [rsp],rax
    0x211ef72: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211ef77: mov    rdi,rax
    0x211ef7a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211ef7f: mov    rdi,rax
    0x211ef82: call   1ec6c80 <GameCore::AI::GlobalAi::GetCitySpecializationHandler()@plt>
    0x211ef87: mov    r12,rax
    0x211ef8a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x211ef8f: mov    rdi,rax
    0x211ef92: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211ef97: mov    rdi,rax
    0x211ef9a: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x211ef9f: mov    r13,rax
    0x211efa2: lea    r14,[rbx+0x28]
    0x211efa6: mov    rdi,QWORD PTR [rbx]
    0x211efa9: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211efae: mov    rdi,rbp
    0x211efb1: mov    rsi,r14
    0x211efb4: mov    edx,r15d
    0x211efb7: mov    ecx,eax
    0x211efb9: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x211efbe: lea    rbp,[rbx+0x40]
    0x211efc2: mov    rdi,QWORD PTR [rbx]
    0x211efc5: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211efca: mov    rdi,QWORD PTR [rsp]
    0x211efce: mov    rsi,rbp
    0x211efd1: mov    edx,r15d
    0x211efd4: mov    ecx,eax
    0x211efd6: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x211efdb: lea    rbp,[rbx+0x58]
    0x211efdf: mov    rdi,QWORD PTR [rbx]
    0x211efe2: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211efe7: mov    rdi,r12
    0x211efea: mov    rsi,rbp
    0x211efed: mov    edx,r15d
    0x211eff0: mov    ecx,eax
    0x211eff2: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x211eff7: mov    rdi,QWORD PTR [rbx]
    0x211effa: lea    rbx,[rbx+0x10]
    0x211effe: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x211f003: mov    rdi,r13
    0x211f006: mov    rsi,rbx
    0x211f009: mov    edx,r15d
    0x211f00c: mov    ecx,eax
    0x211f00e: add    rsp,0x8
    0x211f012: pop    rbx
    0x211f013: pop    r12
    0x211f015: pop    r13
    0x211f017: pop    r14
    0x211f019: pop    r15
    0x211f01b: pop    rbp
    0x211f01c: jmp    1ed85e0 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::ExecuteAgendaQuery(Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    throw "TODO: reconstruct 0x211ef30";
}
// XP2 pending 0x211ef20
void GameCore::AI::CityPlanner::Uninitialize() {
    /* XP2 assembly
    0x211ef20: add    rdi,0x10
    0x211ef24: jmp    1f0edc0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x211ef20";
}
// XP2 pending 0x211f030
void GameCore::AI::CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    /* XP2 assembly
    0x211f030: mov    eax,DWORD PTR [rdi+0xc]
    0x211f033: lea    ecx,[rax+0x1]
    0x211f036: mov    DWORD PTR [rdi+0xc],ecx
    0x211f039: cmp    eax,esi
    0x211f03b: jl     211f051
    0x211f03d: mov    eax,DWORD PTR [rdi+0x8]
    0x211f040: sub    eax,edx
    0x211f042: cmp    eax,edx
    0x211f044: cmovl  eax,edx
    0x211f047: mov    DWORD PTR [rdi+0x8],eax
    0x211f04a: mov    DWORD PTR [rdi+0xc],0x0
    0x211f051: ret
    */
    throw "TODO: reconstruct 0x211f030";
}
// XP2 pending 0x211f060
void GameCore::AI::CityPlanner::InitializeCityPriorities(const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldAdvantages, Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldPreferences) const {
    /* XP2 assembly
    0x211f060: push   rbp
    0x211f061: push   r15
    0x211f063: push   r14
    0x211f065: push   r13
    0x211f067: push   r12
    0x211f069: push   rbx
    0x211f06a: sub    rsp,0x28
    0x211f06e: mov    QWORD PTR [rsp],rdx
    0x211f072: mov    r15,rsi
    0x211f075: lea    rbx,[rsp+0x10]
    0x211f07a: mov    rdi,rbx
    0x211f07d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211f082: mov    rdi,r15
    0x211f085: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211f08a: mov    esi,eax
    0x211f08c: mov    rdi,rbx
    0x211f08f: call   1e5d400 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x211f094: mov    rdi,r15
    0x211f097: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211f09c: mov    rbx,rax
    0x211f09f: mov    rdi,r15
    0x211f0a2: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211f0a7: mov    r12,rax
    0x211f0aa: cmp    rbx,r12
    0x211f0ad: jne    211f0c9
    0x211f0af: jmp    211f11e
    0x211f0b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211f0c0: add    rbx,0x4
    0x211f0c4: cmp    rbx,r12
    0x211f0c7: je     211f11e
    0x211f0c9: lea    rdi,[rsp+0x10]
    0x211f0ce: call   1eb08c0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x211f0d3: mov    rbp,rax
    0x211f0d6: mov    DWORD PTR [rbp+0x0],0x0
    0x211f0dd: mov    rdi,r15
    0x211f0e0: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211f0e5: mov    r14,rax
    0x211f0e8: mov    rdi,r15
    0x211f0eb: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211f0f0: mov    r13,rax
    0x211f0f3: cmp    r14,r13
    0x211f0f6: je     211f0c0
    0x211f0f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x211f100: mov    rdi,r14
    0x211f103: mov    rsi,rbx
    0x211f106: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x211f10b: test   al,al
    0x211f10d: je     211f113
    0x211f10f: add    DWORD PTR [rbp+0x0],0x1
    0x211f113: add    r14,0x4
    0x211f117: cmp    r13,r14
    0x211f11a: jne    211f100
    0x211f11c: jmp    211f0c0
    0x211f11e: mov    rdi,r15
    0x211f121: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211f126: mov    ebx,eax
    0x211f128: lea    rdi,[rsp+0x8]
    0x211f12d: xor    esi,esi
    0x211f12f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f134: lea    rdx,[rsp+0x8]
    0x211f139: mov    rdi,QWORD PTR [rsp]
    0x211f13d: mov    esi,ebx
    0x211f13f: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x211f144: mov    rdi,r15
    0x211f147: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211f14c: test   eax,eax
    0x211f14e: je     211f1df
    0x211f154: xor    ebx,ebx
    0x211f156: lea    r12,[rsp+0x10]
    0x211f15b: nop    DWORD PTR [rax+rax*1+0x0]
    0x211f160: mov    rdi,r12
    0x211f163: mov    rsi,rbx
    0x211f166: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211f16b: cmp    DWORD PTR [rax],0x0
    0x211f16e: je     211f1b0
    0x211f170: mov    rdi,r12
    0x211f173: mov    rsi,rbx
    0x211f176: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211f17b: mov    ebp,DWORD PTR [rax]
    0x211f17d: mov    rdi,r12
    0x211f180: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211f185: add    eax,0xffffffff
    0x211f188: cmp    ebp,eax
    0x211f18a: jne    211f1cc
    0x211f18c: mov    rdi,QWORD PTR [rsp]
    0x211f190: mov    rsi,rbx
    0x211f193: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211f198: mov    rdi,rax
    0x211f19b: movss  xmm0,DWORD PTR [rip+0xcebc29]        # 2e0adcc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x2c>
    0x211f1a3: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x211f1a8: jmp    211f1cc
    0x211f1aa: nop    WORD PTR [rax+rax*1+0x0]
    0x211f1b0: mov    rdi,QWORD PTR [rsp]
    0x211f1b4: mov    rsi,rbx
    0x211f1b7: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211f1bc: mov    rdi,rax
    0x211f1bf: movss  xmm0,DWORD PTR [rip+0xcebc09]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x211f1c7: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x211f1cc: add    rbx,0x1
    0x211f1d0: mov    rdi,r15
    0x211f1d3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211f1d8: mov    eax,eax
    0x211f1da: cmp    rbx,rax
    0x211f1dd: jb     211f160
    0x211f1df: lea    rdi,[rsp+0x10]
    0x211f1e4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211f1e9: add    rsp,0x28
    0x211f1ed: pop    rbx
    0x211f1ee: pop    r12
    0x211f1f0: pop    r13
    0x211f1f2: pop    r14
    0x211f1f4: pop    r15
    0x211f1f6: pop    rbp
    0x211f1f7: ret
    0x211f1f8: jmp    211f1fe
    0x211f1fa: jmp    211f1fe
    0x211f1fc: jmp    211f1fe
    0x211f1fe: mov    rbx,rax
    0x211f201: lea    rdi,[rsp+0x10]
    0x211f206: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211f20b: mov    rdi,rbx
    0x211f20e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211f060";
}
// XP2 pending 0x211f220
bool GameCore::AI::CityPlanner::EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const {
    /* XP2 assembly
    0x211f220: push   rbp
    0x211f221: push   r15
    0x211f223: push   r14
    0x211f225: push   r13
    0x211f227: push   r12
    0x211f229: push   rbx
    0x211f22a: sub    rsp,0x158
    0x211f231: mov    rbx,rcx
    0x211f234: mov    r15,rdx
    0x211f237: mov    r14,rsi
    0x211f23a: mov    rbp,rdi
    0x211f23d: mov    rdi,rbx
    0x211f240: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x211f245: lea    rdi,[rsp+0xb0]
    0x211f24d: mov    rsi,r14
    0x211f250: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x211f255: mov    rax,QWORD PTR [rsp+0xb0]
    0x211f25d: mov    QWORD PTR [r15],rax
    0x211f260: lea    r13,[r15+0x8]
    0x211f264: xor    r12d,r12d
    0x211f267: xor    esi,esi
    0x211f269: mov    rdi,r13
    0x211f26c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x211f271: mov    rdi,QWORD PTR [rbp+0x0]
    0x211f275: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211f27a: mov    DWORD PTR [rsp+0x44],eax
    0x211f27e: mov    edi,eax
    0x211f280: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x211f285: test   r14,r14
    0x211f288: je     211f63f
    0x211f28e: mov    QWORD PTR [rsp+0x48],rbx
    0x211f293: lea    rbx,[rsp+0xb0]
    0x211f29b: mov    rdi,rbx
    0x211f29e: mov    rsi,r14
    0x211f2a1: mov    r12,rax
    0x211f2a4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x211f2a9: mov    QWORD PTR [rsp+0x78],r12
    0x211f2ae: mov    rdi,r12
    0x211f2b1: mov    rsi,rbx
    0x211f2b4: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x211f2b9: test   al,al
    0x211f2bb: je     211f63c
    0x211f2c1: lea    rbx,[rsp+0x38]
    0x211f2c6: mov    rdi,rbx
    0x211f2c9: mov    rsi,r14
    0x211f2cc: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x211f2d1: mov    edi,DWORD PTR [rsp+0x44]
    0x211f2d5: mov    rsi,rbx
    0x211f2d8: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x211f2dd: test   eax,eax
    0x211f2df: je     211f63c
    0x211f2e5: mov    rdi,r14
    0x211f2e8: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x211f2ed: mov    rbx,QWORD PTR [rsp+0x48]
    0x211f2f2: mov    DWORD PTR [rbx+0x8],eax
    0x211f2f5: mov    esi,0xffffffff
    0x211f2fa: mov    rdi,r14
    0x211f2fd: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x211f302: test   al,al
    0x211f304: je     211f30d
    0x211f306: mov    BYTE PTR [rbx+0x80],0x1
    0x211f30d: mov    QWORD PTR [rsp+0x68],r13
    0x211f312: mov    rdi,r14
    0x211f315: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x211f31a: test   al,al
    0x211f31c: je     211f325
    0x211f31e: mov    BYTE PTR [rbx+0x81],0x1
    0x211f325: mov    QWORD PTR [rsp+0x70],r15
    0x211f32a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x211f32f: mov    QWORD PTR [rsp+0x50],rax
    0x211f334: mov    QWORD PTR [rsp+0x60],rbp
    0x211f339: mov    rdi,QWORD PTR [rbp+0x0]
    0x211f33d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211f342: mov    rdi,rax
    0x211f345: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x211f34a: mov    rbx,rax
    0x211f34d: mov    rdi,rbx
    0x211f350: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x211f355: mov    QWORD PTR [rsp+0xb0],rax
    0x211f35d: mov    rdi,rbx
    0x211f360: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x211f365: mov    QWORD PTR [rsp+0x38],rax
    0x211f36a: lea    rdi,[rsp+0xb0]
    0x211f372: lea    rsi,[rsp+0x38]
    0x211f377: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211f37c: test   al,al
    0x211f37e: je     211f400
    0x211f384: mov    r12b,0x1
    0x211f387: lea    rbp,[rsp+0xb0]
    0x211f38f: lea    r13,[rsp+0x118]
    0x211f397: lea    r15,[rsp+0x38]
    0x211f39c: nop    DWORD PTR [rax+0x0]
    0x211f3a0: mov    rdi,rbp
    0x211f3a3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x211f3a8: mov    rdi,rax
    0x211f3ab: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x211f3b0: mov    rbx,rax
    0x211f3b3: mov    rdi,r13
    0x211f3b6: mov    rsi,r14
    0x211f3b9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x211f3be: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f3c3: mov    rsi,rbx
    0x211f3c6: mov    rdx,r13
    0x211f3c9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x211f3ce: test   r12b,0x1
    0x211f3d2: jne    211f3de
    0x211f3d4: mov    rcx,QWORD PTR [rsp+0x48]
    0x211f3d9: cmp    eax,DWORD PTR [rcx+0x70]
    0x211f3dc: jge    211f3e9
    0x211f3de: mov    rcx,QWORD PTR [rsp+0x48]
    0x211f3e3: mov    DWORD PTR [rcx+0x70],eax
    0x211f3e6: xor    r12d,r12d
    0x211f3e9: mov    rdi,rbp
    0x211f3ec: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x211f3f1: mov    rdi,rbp
    0x211f3f4: mov    rsi,r15
    0x211f3f7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211f3fc: test   al,al
    0x211f3fe: jne    211f3a0
    0x211f400: mov    r12,QWORD PTR [rsp+0x60]
    0x211f405: mov    rdi,QWORD PTR [r12]
    0x211f409: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x211f40e: mov    rbp,rax
    0x211f411: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x211f416: mov    rdi,rax
    0x211f419: call   1e9a190 <GameCore::Game::GlobalParameters::CITY_MIN_DISTANCE_FOR_INCURSION() const@plt>
    0x211f41e: mov    DWORD PTR [rsp+0x5c],eax
    0x211f422: mov    rdi,QWORD PTR [r12]
    0x211f426: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x211f42b: mov    rdi,rax
    0x211f42e: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x211f433: mov    rdi,rax
    0x211f436: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x211f43b: mov    rbx,rax
    0x211f43e: mov    rdi,rbx
    0x211f441: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211f446: mov    r13,rax
    0x211f449: mov    rdi,rbx
    0x211f44c: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211f451: mov    r15,rax
    0x211f454: cmp    r13,r15
    0x211f457: je     211f4cc
    0x211f459: lea    rbx,[rsp+0xb0]
    0x211f461: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211f470: mov    rdi,r13
    0x211f473: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x211f478: mov    edx,0xfadf5055
    0x211f47d: xor    ecx,ecx
    0x211f47f: xor    r8d,r8d
    0x211f482: xor    r9d,r9d
    0x211f485: mov    rdi,rbp
    0x211f488: mov    esi,eax
    0x211f48a: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x211f48f: test   al,al
    0x211f491: je     211f4c0
    0x211f493: mov    rdi,rbx
    0x211f496: mov    rsi,r14
    0x211f499: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x211f49e: mov    rdi,r13
    0x211f4a1: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x211f4a6: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f4ab: mov    rsi,rbx
    0x211f4ae: mov    rdx,rax
    0x211f4b1: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x211f4b6: cmp    eax,DWORD PTR [rsp+0x5c]
    0x211f4ba: jl     211f63c
    0x211f4c0: add    r13,0xe0
    0x211f4c7: cmp    r15,r13
    0x211f4ca: jne    211f470
    0x211f4cc: mov    rdi,QWORD PTR [r12]
    0x211f4d0: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x211f4d5: mov    rbx,rax
    0x211f4d8: mov    rdi,r14
    0x211f4db: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x211f4e0: mov    rdi,rbx
    0x211f4e3: mov    esi,eax
    0x211f4e5: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x211f4ea: mov    rbp,QWORD PTR [rsp+0x48]
    0x211f4ef: mov    DWORD PTR [rbp+0x78],eax
    0x211f4f2: mov    rdi,QWORD PTR [r12]
    0x211f4f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211f4fb: mov    ebx,eax
    0x211f4fd: lea    r15,[rsp+0x110]
    0x211f505: mov    rdi,r15
    0x211f508: mov    rsi,QWORD PTR [rsp+0x70]
    0x211f50d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x211f512: lea    r12,[rsp+0xb0]
    0x211f51a: xor    ecx,ecx
    0x211f51c: mov    rdi,r12
    0x211f51f: mov    esi,ebx
    0x211f521: mov    rdx,r15
    0x211f524: call   1f516a0 <GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(GameCore::PlayerTypes, GameCore::PlotCoord, bool)@plt>
    0x211f529: mov    rdi,r12
    0x211f52c: mov    r15,QWORD PTR [rsp+0x60]
    0x211f531: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211f536: mov    DWORD PTR [rbp+0x7c],eax
    0x211f539: mov    rax,QWORD PTR [r15]
    0x211f53c: mov    rcx,QWORD PTR [rsp+0x78]
    0x211f541: mov    QWORD PTR [rsp+0x80],rcx
    0x211f549: mov    QWORD PTR [rsp+0x88],rbp
    0x211f551: mov    rbx,QWORD PTR [rsp+0x50]
    0x211f556: mov    QWORD PTR [rsp+0x90],rbx
    0x211f55e: mov    QWORD PTR [rsp+0x98],r14
    0x211f566: mov    QWORD PTR [rsp+0xa0],rax
    0x211f56e: mov    eax,DWORD PTR [rsp+0x44]
    0x211f572: mov    DWORD PTR [rsp+0xa8],eax
    0x211f579: movups xmm0,XMMWORD PTR [rsp+0x80]
    0x211f581: movups xmm1,XMMWORD PTR [rsp+0x90]
    0x211f589: movups xmm2,XMMWORD PTR [rsp+0xa0]
    0x211f591: movups XMMWORD PTR [rsp+0x20],xmm2
    0x211f596: movups XMMWORD PTR [rsp+0x10],xmm1
    0x211f59b: movups XMMWORD PTR [rsp],xmm0
    0x211f59f: lea    r12,[rsp+0x120]
    0x211f5a7: mov    rdi,r12
    0x211f5aa: call   211f690 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::CityPlanner::EvaluateSettleLocation(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const::$_0, void>(GameCore::AI::CityPlanner::EvaluateSettleLocation(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const::$_0)>
    0x211f5af: mov    edx,0x5
    0x211f5b4: mov    rdi,rbx
    0x211f5b7: mov    rsi,r14
    0x211f5ba: mov    rcx,r12
    0x211f5bd: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x211f5c2: lea    rdi,[rsp+0x120]
    0x211f5ca: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x211f5cf: mov    BYTE PTR [rbp+0x82],0x1
    0x211f5d6: lea    rbx,[rsp+0xb0]
    0x211f5de: xor    ecx,ecx
    0x211f5e0: mov    rdi,rbx
    0x211f5e3: mov    rsi,r15
    0x211f5e6: mov    rdx,rbp
    0x211f5e9: call   1e6e380 <GameCore::AI::CityPlanner::ScorePlot(GameCore::AI::PlotEvaluation const&, GameCore::AI::SettleScoreInformation*) const@plt>
    0x211f5ee: lea    rdi,[rsp+0x38]
    0x211f5f3: mov    rsi,rbx
    0x211f5f6: call   1f54110 <GameAttribute::Value() const@plt>
    0x211f5fb: mov    rbp,QWORD PTR [rsp+0x68]
    0x211f600: lea    rsi,[rsp+0x38]
    0x211f605: mov    rdi,rbp
    0x211f608: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211f60d: lea    rdi,[rsp+0xb0]
    0x211f615: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x211f61a: lea    rbx,[rsp+0xb0]
    0x211f622: xor    esi,esi
    0x211f624: mov    rdi,rbx
    0x211f627: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f62c: mov    rdi,rbp
    0x211f62f: mov    rsi,rbx
    0x211f632: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x211f637: mov    r12d,eax
    0x211f63a: jmp    211f63f
    0x211f63c: xor    r12d,r12d
    0x211f63f: mov    eax,r12d
    0x211f642: add    rsp,0x158
    0x211f649: pop    rbx
    0x211f64a: pop    r12
    0x211f64c: pop    r13
    0x211f64e: pop    r14
    0x211f650: pop    r15
    0x211f652: pop    rbp
    0x211f653: ret
    0x211f654: mov    rbx,rax
    0x211f657: lea    rdi,[rsp+0xb0]
    0x211f65f: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x211f664: mov    rdi,rbx
    0x211f667: call   1f76d40 <_Unwind_Resume@plt>
    0x211f66c: mov    rbx,rax
    0x211f66f: lea    rdi,[rsp+0x120]
    0x211f677: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x211f67c: mov    rdi,rbx
    0x211f67f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211f220";
}
// XP2 pending 0x2127bd0
int GameCore::AI::CityPlanner::GetExpansionScore() const {
    /* XP2 assembly
    0x2127bd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2127bd3: ret
    */
    throw "TODO: reconstruct 0x2127bd0";
}
// XP2 pending 0x21d6600
int GameCore::AI::CityPlanner::GetTurnsSinceLastCityFounding() const {
    /* XP2 assembly
    0x21d6600: mov    eax,DWORD PTR [rdi+0xc]
    0x21d6603: ret
    */
    throw "TODO: reconstruct 0x21d6600";
}
// XP2 pending 0x211fab0
bool GameCore::AI::CityPlanner::DesiresTradeUnit() const {
    /* XP2 assembly
    0x211fab0: push   rbp
    0x211fab1: push   r15
    0x211fab3: push   r14
    0x211fab5: push   rbx
    0x211fab6: sub    rsp,0x18
    0x211faba: mov    r14,rdi
    0x211fabd: mov    rdi,QWORD PTR [r14]
    0x211fac0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fac5: mov    rdi,rax
    0x211fac8: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x211facd: mov    QWORD PTR [rsp+0x10],rax
    0x211fad2: mov    rdi,QWORD PTR [r14]
    0x211fad5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fada: mov    rdi,rax
    0x211fadd: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x211fae2: mov    QWORD PTR [rsp+0x8],rax
    0x211fae7: lea    rdi,[rsp+0x10]
    0x211faec: lea    rsi,[rsp+0x8]
    0x211faf1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211faf6: test   al,al
    0x211faf8: je     211fb64
    0x211fafa: lea    rbx,[rsp+0x10]
    0x211faff: lea    r15,[rsp+0x8]
    0x211fb04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211fb10: mov    rdi,rbx
    0x211fb13: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x211fb18: mov    rdi,rax
    0x211fb1b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x211fb20: mov    rdi,rax
    0x211fb23: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x211fb28: mov    rdi,rax
    0x211fb2b: call   1ec8360 <GameCore::AI::Trade::City::HasAvailableTradeRoute() const@plt>
    0x211fb30: test   al,al
    0x211fb32: jne    211fbc6
    0x211fb38: mov    rdi,rbx
    0x211fb3b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x211fb40: mov    rdi,QWORD PTR [r14]
    0x211fb43: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fb48: mov    rdi,rax
    0x211fb4b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x211fb50: mov    QWORD PTR [rsp+0x8],rax
    0x211fb55: mov    rdi,rbx
    0x211fb58: mov    rsi,r15
    0x211fb5b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211fb60: test   al,al
    0x211fb62: jne    211fb10
    0x211fb64: mov    rdi,QWORD PTR [r14]
    0x211fb67: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x211fb6c: mov    rdi,rax
    0x211fb6f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x211fb74: mov    rdi,rax
    0x211fb77: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x211fb7c: mov    r15,rax
    0x211fb7f: mov    rdi,r15
    0x211fb82: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211fb87: mov    rbx,rax
    0x211fb8a: mov    rdi,r15
    0x211fb8d: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211fb92: mov    r15,rax
    0x211fb95: cmp    rbx,r15
    0x211fb98: je     211fbc2
    0x211fb9a: nop    WORD PTR [rax+rax*1+0x0]
    0x211fba0: mov    rdi,rbx
    0x211fba3: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x211fba8: mov    ebp,eax
    0x211fbaa: mov    rdi,QWORD PTR [r14]
    0x211fbad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211fbb2: cmp    ebp,eax
    0x211fbb4: jne    211fbca
    0x211fbb6: add    rbx,0xe0
    0x211fbbd: cmp    r15,rbx
    0x211fbc0: jne    211fba0
    0x211fbc2: xor    eax,eax
    0x211fbc4: jmp    211fbcc
    0x211fbc6: mov    al,0x1
    0x211fbc8: jmp    211fbcc
    0x211fbca: mov    al,0x1
    0x211fbcc: add    rsp,0x18
    0x211fbd0: pop    rbx
    0x211fbd1: pop    r14
    0x211fbd3: pop    r15
    0x211fbd5: pop    rbp
    0x211fbd6: ret
    */
    throw "TODO: reconstruct 0x211fab0";
}
// XP2 pending 0x1fe2510
GameCore::AI::BuildingPreference GameCore::AI::CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    /* XP2 assembly
    0x1fe2510: push   r14
    0x1fe2512: push   rbx
    0x1fe2513: push   rax
    0x1fe2514: mov    rbx,rdi
    0x1fe2517: add    rbx,0x40
    0x1fe251b: movsxd r14,esi
    0x1fe251e: mov    rdi,rbx
    0x1fe2521: mov    rsi,r14
    0x1fe2524: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe2529: mov    rcx,rax
    0x1fe252c: mov    eax,0x1
    0x1fe2531: cmp    DWORD PTR [rcx],0x0
    0x1fe2534: jg     1fe2546
    0x1fe2536: mov    rdi,rbx
    0x1fe2539: mov    rsi,r14
    0x1fe253c: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe2541: mov    eax,DWORD PTR [rax]
    0x1fe2543: sar    eax,0x1f
    0x1fe2546: add    rsp,0x8
    0x1fe254a: pop    rbx
    0x1fe254b: pop    r14
    0x1fe254d: ret
    */
    throw "TODO: reconstruct 0x1fe2510";
}
// XP2 pending 0x1fe5030
GameCore::AI::BuildingPreference GameCore::AI::CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    /* XP2 assembly
    0x1fe5030: push   r14
    0x1fe5032: push   rbx
    0x1fe5033: push   rax
    0x1fe5034: mov    rbx,rdi
    0x1fe5037: add    rbx,0x28
    0x1fe503b: movsxd r14,esi
    0x1fe503e: mov    rdi,rbx
    0x1fe5041: mov    rsi,r14
    0x1fe5044: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5049: mov    rcx,rax
    0x1fe504c: mov    eax,0x1
    0x1fe5051: cmp    DWORD PTR [rcx],0x0
    0x1fe5054: jg     1fe5066
    0x1fe5056: mov    rdi,rbx
    0x1fe5059: mov    rsi,r14
    0x1fe505c: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe5061: mov    eax,DWORD PTR [rax]
    0x1fe5063: sar    eax,0x1f
    0x1fe5066: add    rsp,0x8
    0x1fe506a: pop    rbx
    0x1fe506b: pop    r14
    0x1fe506d: ret
    */
    throw "TODO: reconstruct 0x1fe5030";
}
// XP2 pending 0x21127e0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityPlanner::EditDistrictPreferences() {
    /* XP2 assembly
    0x21127e0: lea    rax,[rdi+0x40]
    0x21127e4: ret
    */
    throw "TODO: reconstruct 0x21127e0";
}
// XP2 pending 0x21135a0
GameCore::AI::CityPlanner::CityEvaluation & GameCore::AI::CityPlanner::GetSettlePreferences() {
    /* XP2 assembly
    0x21135a0: lea    rax,[rdi+0x10]
    0x21135a4: ret
    */
    throw "TODO: reconstruct 0x21135a0";
}
// XP2 pending 0x211f6e0
GameAttribute GameCore::AI::CityPlanner::ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const {
    /* XP2 assembly
    0x211f6e0: push   rbp
    0x211f6e1: push   r15
    0x211f6e3: push   r14
    0x211f6e5: push   r13
    0x211f6e7: push   r12
    0x211f6e9: push   rbx
    0x211f6ea: sub    rsp,0x88
    0x211f6f1: mov    r12,rcx
    0x211f6f4: mov    r15,rdx
    0x211f6f7: mov    QWORD PTR [rsp+0x28],rsi
    0x211f6fc: mov    r14,rdi
    0x211f6ff: lea    rbx,[rsp+0x80]
    0x211f707: xor    esi,esi
    0x211f709: mov    rdi,rbx
    0x211f70c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f711: lea    rbp,[rsp+0x78]
    0x211f716: xor    esi,esi
    0x211f718: mov    rdi,rbp
    0x211f71b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f720: xor    esi,esi
    0x211f722: mov    rdi,r14
    0x211f725: mov    rdx,rbx
    0x211f728: mov    rcx,rbp
    0x211f72b: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x211f730: mov    rdi,r14
    0x211f733: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f738: mov    rbx,rax
    0x211f73b: lea    rdi,[rsp+0x18]
    0x211f740: xor    esi,esi
    0x211f742: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f747: lea    rsi,[rsp+0x18]
    0x211f74c: mov    rdi,rbx
    0x211f74f: call   1f06990 <TrackedValue::SetMinValue(FixedPointT<8u> const&)@plt>
    0x211f754: call   1e4e520 <GameCore::Definitions::GetPlotEvalConditionDefinitions()@plt>
    0x211f759: mov    QWORD PTR [rsp+0x70],rax
    0x211f75e: cmp    BYTE PTR [r15+0x82],0x0
    0x211f766: je     211fa1c
    0x211f76c: mov    QWORD PTR [rsp+0x20],r12
    0x211f771: mov    QWORD PTR [rsp+0x60],r15
    0x211f776: mov    QWORD PTR [rsp+0x8],r14
    0x211f77b: mov    rax,QWORD PTR [rsp+0x28]
    0x211f780: lea    rbx,[rax+0x10]
    0x211f784: mov    rdi,rbx
    0x211f787: call   1e25080 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211f78c: mov    rbp,rax
    0x211f78f: mov    rdi,rbx
    0x211f792: call   1e32490 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211f797: mov    QWORD PTR [rsp+0x68],rax
    0x211f79c: cmp    rbp,rax
    0x211f79f: je     211f9de
    0x211f7a5: mov    rcx,QWORD PTR [rsp+0x20]
    0x211f7aa: lea    rax,[rcx+0x8]
    0x211f7ae: mov    QWORD PTR [rsp+0x58],rax
    0x211f7b3: lea    rax,[rcx+0x20]
    0x211f7b7: mov    QWORD PTR [rsp+0x50],rax
    0x211f7bc: lea    rax,[rcx+0x38]
    0x211f7c0: mov    QWORD PTR [rsp+0x48],rax
    0x211f7c5: mov    r13,QWORD PTR [rip+0x19eaf14]        # 3b0a6e0 <GameCore::AI::SiteEvaluators::evalFunctions-0xf6470>
    0x211f7cc: xor    r14d,r14d
    0x211f7cf: lea    r12,[rsp+0x18]
    0x211f7d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211f7e0: cmp    DWORD PTR [rbp+0x4],0x0
    0x211f7e4: jne    211f7f0
    0x211f7e6: cmp    DWORD PTR [rbp+0x8],0x0
    0x211f7ea: je     211f991
    0x211f7f0: mov    rdi,QWORD PTR [rsp+0x70]
    0x211f7f5: mov    esi,r14d
    0x211f7f8: call   1ef23d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::At(unsigned int) const@plt>
    0x211f7fd: mov    r15,rax
    0x211f800: mov    rax,QWORD PTR [rsp+0x28]
    0x211f805: mov    r8,QWORD PTR [rax]
    0x211f808: lea    rdi,[rsp+0x10]
    0x211f80d: mov    rsi,r13
    0x211f810: mov    rdx,rbp
    0x211f813: mov    rcx,QWORD PTR [rsp+0x60]
    0x211f818: call   1f528a0 <std::__1::function<FixedPointT<8u> (GameCore::AI::CitySiteEvaluation const&, GameCore::AI::PlotEvaluation const&, GameCore::Player::Instance const&)>::operator()(GameCore::AI::CitySiteEvaluation const&, GameCore::AI::PlotEvaluation const&, GameCore::Player::Instance const&) const@plt>
    0x211f81d: mov    esi,0xffffd8f1
    0x211f822: mov    rbx,r12
    0x211f825: mov    rdi,rbx
    0x211f828: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f82d: lea    rdi,[rsp+0x10]
    0x211f832: mov    rsi,rbx
    0x211f835: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x211f83a: test   al,al
    0x211f83c: je     211f860
    0x211f83e: mov    rax,QWORD PTR [rsp+0x28]
    0x211f843: mov    rdi,QWORD PTR [rax]
    0x211f846: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x211f84b: test   al,al
    0x211f84d: jne    211f991
    0x211f853: jmp    211f9aa
    0x211f858: nop    DWORD PTR [rax+rax*1+0x0]
    0x211f860: cmp    QWORD PTR [rsp+0x20],0x0
    0x211f866: je     211f95c
    0x211f86c: mov    rdi,r15
    0x211f86f: call   1e963f0 <GameCore::Definition::PlotEvalCondition::GetPoorValue() const@plt>
    0x211f874: mov    rdi,rbx
    0x211f877: mov    esi,eax
    0x211f879: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f87e: lea    rdi,[rsp+0x10]
    0x211f883: mov    rsi,rbx
    0x211f886: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x211f88b: test   al,al
    0x211f88d: je     211f8e1
    0x211f88f: mov    rdi,r15
    0x211f892: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f897: test   rax,rax
    0x211f89a: je     211f8e1
    0x211f89c: mov    BYTE PTR [rsp+0x18],0x0
    0x211f8a1: mov    rdi,QWORD PTR [rsp+0x58]
    0x211f8a6: mov    rsi,rbx
    0x211f8a9: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x211f8ae: lea    rsi,[rbp+0x70]
    0x211f8b2: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f8b7: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211f8bc: mov    rdi,r15
    0x211f8bf: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f8c4: mov    rbx,r12
    0x211f8c7: mov    rdi,rbx
    0x211f8ca: mov    rsi,rax
    0x211f8cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211f8d2: mov    rdi,QWORD PTR [rsp+0x48]
    0x211f8d7: mov    rsi,rbx
    0x211f8da: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x211f8df: jmp    211f954
    0x211f8e1: mov    rdi,r15
    0x211f8e4: call   1f6b110 <GameCore::Definition::PlotEvalCondition::GetGoodValue() const@plt>
    0x211f8e9: mov    rdi,rbx
    0x211f8ec: mov    esi,eax
    0x211f8ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f8f3: lea    rdi,[rsp+0x10]
    0x211f8f8: mov    rsi,rbx
    0x211f8fb: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x211f900: test   al,al
    0x211f902: je     211f95c
    0x211f904: mov    rdi,r15
    0x211f907: call   1e93ad0 <GameCore::Definition::PlotEvalCondition::GetGoodTooltipString() const@plt>
    0x211f90c: test   rax,rax
    0x211f90f: je     211f95c
    0x211f911: mov    BYTE PTR [rsp+0x18],0x1
    0x211f916: mov    rdi,QWORD PTR [rsp+0x58]
    0x211f91b: mov    rsi,rbx
    0x211f91e: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x211f923: lea    rsi,[rbp+0x70]
    0x211f927: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f92c: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211f931: mov    rdi,r15
    0x211f934: call   1e93ad0 <GameCore::Definition::PlotEvalCondition::GetGoodTooltipString() const@plt>
    0x211f939: mov    rbx,r12
    0x211f93c: mov    rdi,rbx
    0x211f93f: mov    rsi,rax
    0x211f942: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211f947: mov    rdi,QWORD PTR [rsp+0x48]
    0x211f94c: mov    rsi,rbx
    0x211f94f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x211f954: mov    rdi,rbx
    0x211f957: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x211f95c: mov    rdi,QWORD PTR [rsp+0x8]
    0x211f961: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f966: mov    rbx,rax
    0x211f969: lea    rdi,[rsp+0x38]
    0x211f96e: lea    rsi,[rsp+0x10]
    0x211f973: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211f978: lea    rdi,[rbp+0x70]
    0x211f97c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x211f981: mov    rdi,rbx
    0x211f984: lea    rsi,[rsp+0x38]
    0x211f989: mov    rdx,rax
    0x211f98c: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211f991: add    r13,0x30
    0x211f995: add    r14d,0x1
    0x211f999: add    rbp,0x78
    0x211f99d: cmp    QWORD PTR [rsp+0x68],rbp
    0x211f9a2: jne    211f7e0
    0x211f9a8: jmp    211f9de
    0x211f9aa: mov    rdi,QWORD PTR [rsp+0x8]
    0x211f9af: call   1e65ab0 <GameAttribute::Modifier()@plt>
    0x211f9b4: mov    rbp,rax
    0x211f9b7: lea    rdi,[rsp+0x40]
    0x211f9bc: mov    esi,0xffffff9c
    0x211f9c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f9c6: mov    rdi,r15
    0x211f9c9: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f9ce: lea    rsi,[rsp+0x40]
    0x211f9d3: mov    rdi,rbp
    0x211f9d6: mov    rdx,rax
    0x211f9d9: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211f9de: mov    r14,QWORD PTR [rsp+0x8]
    0x211f9e3: mov    rdi,r14
    0x211f9e6: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f9eb: mov    rbx,rax
    0x211f9ee: xor    esi,esi
    0x211f9f0: mov    r15,QWORD PTR [rsp+0x60]
    0x211f9f5: sub    esi,DWORD PTR [r15+0x78]
    0x211f9f9: lea    rdi,[rsp+0x30]
    0x211f9fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211fa03: mov    r12,QWORD PTR [rsp+0x20]
    0x211fa08: lea    rdx,[rip+0xd084d6]        # 2e27ee5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xa5>
    0x211fa0f: lea    rsi,[rsp+0x30]
    0x211fa14: mov    rdi,rbx
    0x211fa17: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211fa1c: test   r12,r12
    0x211fa1f: je     211fa53
    0x211fa21: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x211fa26: mov    rdi,rax
    0x211fa29: mov    rsi,r15
    0x211fa2c: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x211fa31: mov    DWORD PTR [r12],eax
    0x211fa35: lea    rdi,[rsp+0x18]
    0x211fa3a: mov    rsi,r14
    0x211fa3d: call   1f54110 <GameAttribute::Value() const@plt>
    0x211fa42: add    r12,0x4
    0x211fa46: lea    rsi,[rsp+0x18]
    0x211fa4b: mov    rdi,r12
    0x211fa4e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211fa53: mov    rax,r14
    0x211fa56: add    rsp,0x88
    0x211fa5d: pop    rbx
    0x211fa5e: pop    r12
    0x211fa60: pop    r13
    0x211fa62: pop    r14
    0x211fa64: pop    r15
    0x211fa66: pop    rbp
    0x211fa67: ret
    0x211fa68: jmp    211fa96
    0x211fa6a: jmp    211fa70
    0x211fa6c: jmp    211fa70
    0x211fa6e: jmp    211fa70
    0x211fa70: mov    rbx,rax
    0x211fa73: jmp    211fa9e
    0x211fa75: jmp    211fa79
    0x211fa77: jmp    211fa96
    0x211fa79: mov    rbx,rax
    0x211fa7c: lea    rdi,[rsp+0x18]
    0x211fa81: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x211fa86: jmp    211fa99
    0x211fa88: jmp    211fa96
    0x211fa8a: jmp    211fa96
    0x211fa8c: jmp    211fa96
    0x211fa8e: jmp    211fa96
    0x211fa90: jmp    211fa96
    0x211fa92: jmp    211fa96
    0x211fa94: jmp    211fa96
    0x211fa96: mov    rbx,rax
    0x211fa99: mov    r14,QWORD PTR [rsp+0x8]
    0x211fa9e: mov    rdi,r14
    0x211faa1: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x211faa6: mov    rdi,rbx
    0x211faa9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211f6e0";
}
// XP2 pending 0x211fdf0
void GameCore::AI::CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    /* XP2 assembly
    0x211fdf0: push   rbp
    0x211fdf1: push   r14
    0x211fdf3: push   rbx
    0x211fdf4: mov    ebx,edx
    0x211fdf6: mov    r14d,esi
    0x211fdf9: mov    rbp,rdi
    0x211fdfc: mov    rdi,QWORD PTR [rbp+0x0]
    0x211fe00: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fe05: mov    rdi,rax
    0x211fe08: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x211fe0d: imul   eax,ebx
    0x211fe10: add    eax,r14d
    0x211fe13: mov    DWORD PTR [rbp+0x8],eax
    0x211fe16: mov    DWORD PTR [rbp+0xc],0x0
    0x211fe1d: pop    rbx
    0x211fe1e: pop    r14
    0x211fe20: pop    rbp
    0x211fe21: ret
    */
    throw "TODO: reconstruct 0x211fdf0";
}
// XP2 pending 0x2127bc0
void GameCore::AI::CityPlanner::SetBaseExpansionScore(int baseScore) {
    /* XP2 assembly
    0x2127bc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2127bc3: cmp    eax,esi
    0x2127bc5: cmovle esi,eax
    0x2127bc8: mov    DWORD PTR [rdi+0x8],esi
    0x2127bcb: ret
    */
    throw "TODO: reconstruct 0x2127bc0";
}
// XP2 pending 0x2127d70
void GameCore::AI::CityPlanner::ChangeExpansionScore(int delta) {
    /* XP2 assembly
    0x2127d70: add    DWORD PTR [rdi+0x8],esi
    0x2127d73: ret
    */
    throw "TODO: reconstruct 0x2127d70";
}
// XP2 pending 0x211ecc0
AutoVariableString GameCore::AI::CityPlanner::toString() const {
    /* XP2 assembly
    0x211ecc0: push   r14
    0x211ecc2: push   rbx
    0x211ecc3: push   rax
    0x211ecc4: mov    r14,rsi
    0x211ecc7: mov    rbx,rdi
    0x211ecca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211eccf: mov    esi,0x40
    0x211ecd4: mov    rdi,rbx
    0x211ecd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211ecdc: mov    edx,DWORD PTR [r14+0x8]
    0x211ece0: mov    ecx,DWORD PTR [r14+0xc]
    0x211ece4: lea    rsi,[rip+0xd0921f]        # 2e27f0a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xca>
    0x211eceb: xor    eax,eax
    0x211eced: mov    rdi,rbx
    0x211ecf0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x211ecf5: lea    rsi,[r14+0x28]
    0x211ecf9: mov    rdi,rbx
    0x211ecfc: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed01: lea    rsi,[rip+0xcdeeea]        # 2dfdbf2 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xc2>
    0x211ed08: mov    rdi,rbx
    0x211ed0b: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x211ed10: lea    rsi,[r14+0x40]
    0x211ed14: mov    rdi,rbx
    0x211ed17: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed1c: lea    rsi,[rip+0xd0921b]        # 2e27f3e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xfe>
    0x211ed23: mov    rdi,rbx
    0x211ed26: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x211ed2b: add    r14,0x10
    0x211ed2f: mov    rdi,rbx
    0x211ed32: mov    rsi,r14
    0x211ed35: call   1f631c0 <AutoVariableString& operator<< <GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed3a: mov    rax,rbx
    0x211ed3d: add    rsp,0x8
    0x211ed41: pop    rbx
    0x211ed42: pop    r14
    0x211ed44: ret
    0x211ed45: mov    r14,rax
    0x211ed48: mov    rdi,rbx
    0x211ed4b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ed50: mov    rdi,r14
    0x211ed53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211ecc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CitySettleSiteEvaluation
// XP2 pending 0x212bfa0
GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation(GameCore::AI::CitySettleSiteEvaluation &&) {
    /* XP2 assembly
    0x212bfa0: push   r14
    0x212bfa2: push   rbx
    0x212bfa3: push   rax
    0x212bfa4: mov    r14,rsi
    0x212bfa7: mov    rbx,rdi
    0x212bfaa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x212bfaf: add    rbx,0x8
    0x212bfb3: add    r14,0x8
    0x212bfb7: mov    rdi,rbx
    0x212bfba: mov    rsi,r14
    0x212bfbd: add    rsp,0x8
    0x212bfc1: pop    rbx
    0x212bfc2: pop    r14
    0x212bfc4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x212bfa0";
}
// XP2 pending 0x212d0b0
GameCore::AI::CitySettleSiteEvaluation & GameCore::AI::CitySettleSiteEvaluation::operator=(const GameCore::AI::CitySettleSiteEvaluation &) {
    /* XP2 assembly
    0x212d0b0: push   rbx
    0x212d0b1: mov    rbx,rdi
    0x212d0b4: mov    rax,QWORD PTR [rsi]
    0x212d0b7: mov    QWORD PTR [rbx],rax
    0x212d0ba: lea    rdi,[rbx+0x8]
    0x212d0be: add    rsi,0x8
    0x212d0c2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212d0c7: mov    rax,rbx
    0x212d0ca: pop    rbx
    0x212d0cb: ret
    */
    throw "TODO: reconstruct 0x212d0b0";
}
// XP2 pending 0x212d800
GameCore::AI::CitySettleSiteEvaluation & GameCore::AI::CitySettleSiteEvaluation::operator=(GameCore::AI::CitySettleSiteEvaluation &&) {
    /* XP2 assembly
    0x212d800: push   rbx
    0x212d801: mov    rbx,rdi
    0x212d804: mov    rax,QWORD PTR [rsi]
    0x212d807: mov    QWORD PTR [rbx],rax
    0x212d80a: lea    rdi,[rbx+0x8]
    0x212d80e: add    rsi,0x8
    0x212d812: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212d817: mov    rax,rbx
    0x212d81a: pop    rbx
    0x212d81b: ret
    */
    throw "TODO: reconstruct 0x212d800";
}
// XP2 pending 0x2134520
GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation(const GameCore::AI::CitySettleSiteEvaluation &) {
    /* XP2 assembly
    0x2134520: push   r14
    0x2134522: push   rbx
    0x2134523: push   rax
    0x2134524: mov    r14,rsi
    0x2134527: mov    rbx,rdi
    0x213452a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213452f: add    rbx,0x8
    0x2134533: add    r14,0x8
    0x2134537: mov    rdi,rbx
    0x213453a: mov    rsi,r14
    0x213453d: add    rsp,0x8
    0x2134541: pop    rbx
    0x2134542: pop    r14
    0x2134544: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2134520";
}
// XP2 pending 0x21281e0
GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation() {
    /* XP2 assembly
    0x21281e0: push   rbx
    0x21281e1: mov    rbx,rdi
    0x21281e4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21281e9: add    rbx,0x8
    0x21281ed: mov    esi,0xffffffff
    0x21281f2: mov    rdi,rbx
    0x21281f5: pop    rbx
    0x21281f6: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x21281e0";
}
// XP2 pending 0x211edb0
AutoVariableString GameCore::AI::CitySettleSiteEvaluation::toString() const {
    /* XP2 assembly
    0x211edb0: push   rbp
    0x211edb1: push   r15
    0x211edb3: push   r14
    0x211edb5: push   rbx
    0x211edb6: push   rax
    0x211edb7: mov    rbx,rsi
    0x211edba: mov    r14,rdi
    0x211edbd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211edc2: mov    esi,0x18
    0x211edc7: mov    rdi,r14
    0x211edca: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211edcf: mov    r15d,DWORD PTR [rbx]
    0x211edd2: mov    ebp,DWORD PTR [rbx+0x4]
    0x211edd5: add    rbx,0x8
    0x211edd9: mov    rdi,rbx
    0x211eddc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211ede1: mov    ebx,eax
    0x211ede3: lea    rsi,[rip+0xd090e6]        # 2e27ed0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x90>
    0x211edea: xor    eax,eax
    0x211edec: mov    rdi,r14
    0x211edef: mov    edx,r15d
    0x211edf2: mov    ecx,ebp
    0x211edf4: mov    r8d,ebx
    0x211edf7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x211edfc: mov    rax,r14
    0x211edff: add    rsp,0x8
    0x211ee03: pop    rbx
    0x211ee04: pop    r14
    0x211ee06: pop    r15
    0x211ee08: pop    rbp
    0x211ee09: ret
    0x211ee0a: mov    rbx,rax
    0x211ee0d: mov    rdi,r14
    0x211ee10: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ee15: mov    rdi,rbx
    0x211ee18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211edb0";
}
// XP2 pending 0x212d7f0
bool GameCore::AI::CitySettleSiteEvaluation::operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const {
    /* XP2 assembly
    0x212d7f0: add    rdi,0x8
    0x212d7f4: add    rsi,0x8
    0x212d7f8: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    throw "TODO: reconstruct 0x212d7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrandStrategic
// XP2 pending 0x211fe30
GameCore::AI::GrandStrategic::GrandStrategic() {
    /* XP2 assembly
    0x211fe30: push   rbp
    0x211fe31: push   r15
    0x211fe33: push   r14
    0x211fe35: push   r13
    0x211fe37: push   r12
    0x211fe39: push   rbx
    0x211fe3a: sub    rsp,0xf8
    0x211fe41: mov    rbx,rdi
    0x211fe44: lea    rsi,[rip+0xd08100]        # 2e27f4b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x10b>
    0x211fe4b: lea    rdi,[rsp+0x8]
    0x211fe50: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211fe55: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x211fe5a: lea    rdx,[rsp+0x8]
    0x211fe5f: mov    rdi,rbx
    0x211fe62: mov    rsi,rbx
    0x211fe65: mov    rcx,rax
    0x211fe68: call   1eb44b0 <FAutoArchiveClassContainer<GameCore::AI::GrandStrategic>::FAutoArchiveClassContainer(GameCore::AI::GrandStrategic&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x211fe6d: lea    rdi,[rsp+0x8]
    0x211fe72: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211fe77: mov    QWORD PTR [rbx+0x98],0x0
    0x211fe82: lea    rsi,[rip+0xcdca33]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x211fe89: lea    rdi,[rsp+0x8]
    0x211fe8e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211fe93: lea    r13,[rbx+0xa0]
    0x211fe9a: mov    DWORD PTR [rsp+0x4],0x4
    0x211fea2: lea    rsi,[rsp+0x8]
    0x211fea7: lea    rcx,[rsp+0x4]
    0x211feac: xor    r8d,r8d
    0x211feaf: mov    rdi,r13
    0x211feb2: mov    rdx,rbx
    0x211feb5: call   1efe6e0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x211feba: lea    rdi,[rsp+0x8]
    0x211febf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211fec4: lea    r14,[rbx+0xb8]
    0x211fecb: mov    rdi,r14
    0x211fece: mov    QWORD PTR [rsp+0xf0],r13
    0x211fed6: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x211fedb: lea    rbp,[rbx+0xc8]
    0x211fee2: mov    rdi,rbp
    0x211fee5: mov    QWORD PTR [rsp+0xe8],r14
    0x211feed: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x211fef2: lea    r12,[rbx+0xd8]
    0x211fef9: mov    rdi,r12
    0x211fefc: mov    QWORD PTR [rsp+0xe0],rbp
    0x211ff04: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x211ff09: lea    rsi,[rip+0xd0804e]        # 2e27f5e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x11e>
    0x211ff10: lea    rdi,[rsp+0x8]
    0x211ff15: mov    QWORD PTR [rsp+0xd8],r12
    0x211ff1d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211ff22: lea    r15,[rbx+0xe8]
    0x211ff29: lea    rsi,[rsp+0x8]
    0x211ff2e: mov    rdi,r15
    0x211ff31: mov    rdx,rbx
    0x211ff34: call   1f005f0 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x211ff39: lea    rdi,[rsp+0x8]
    0x211ff3e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ff43: lea    rsi,[rip+0xd08023]        # 2e27f6d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x12d>
    0x211ff4a: lea    rdi,[rsp+0x8]
    0x211ff4f: mov    QWORD PTR [rsp+0xd0],r15
    0x211ff57: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211ff5c: lea    rdi,[rbx+0x110]
    0x211ff63: lea    rsi,[rsp+0x8]
    0x211ff68: mov    QWORD PTR [rsp+0xc8],rdi
    0x211ff70: mov    rdx,rbx
    0x211ff73: call   1f948f0 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x211ff78: lea    rdi,[rsp+0x8]
    0x211ff7d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ff82: lea    rdi,[rbx+0x190]
    0x211ff89: mov    QWORD PTR [rsp+0xc0],rdi
    0x211ff91: call   1eb45c0 <GameCore::AI::UnitProduction::UnitProduction()@plt>
    0x211ff96: lea    rsi,[rip+0xd07fde]        # 2e27f7b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x13b>
    0x211ff9d: lea    rdi,[rsp+0x8]
    0x211ffa2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211ffa7: lea    rdi,[rbx+0x1c0]
    0x211ffae: lea    rsi,[rsp+0x8]
    0x211ffb3: mov    QWORD PTR [rsp+0xb8],rdi
    0x211ffbb: mov    rdx,rbx
    0x211ffbe: call   1f0fa00 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x211ffc3: lea    rdi,[rsp+0x8]
    0x211ffc8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ffcd: lea    rsi,[rip+0xd07fb8]        # 2e27f8c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x14c>
    0x211ffd4: lea    rdi,[rsp+0x8]
    0x211ffd9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x211ffde: lea    rdi,[rbx+0x1e8]
    0x211ffe5: lea    rsi,[rsp+0x8]
    0x211ffea: mov    QWORD PTR [rsp+0xb0],rdi
    0x211fff2: mov    rdx,rbx
    0x211fff5: call   1f0fa00 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x211fffa: lea    rdi,[rsp+0x8]
    0x211ffff: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120004: lea    rsi,[rip+0xd07f94]        # 2e27f9f <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x15f>
    0x212000b: lea    rdi,[rsp+0x8]
    0x2120010: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2120015: lea    rdi,[rbx+0x210]
    0x212001c: lea    rsi,[rsp+0x8]
    0x2120021: mov    QWORD PTR [rsp+0xa8],rdi
    0x2120029: mov    rdx,rbx
    0x212002c: call   1f0fa00 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2120031: lea    rdi,[rsp+0x8]
    0x2120036: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212003b: lea    rsi,[rip+0xd07f6f]        # 2e27fb1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x171>
    0x2120042: lea    rdi,[rsp+0x8]
    0x2120047: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x212004c: lea    rdi,[rbx+0x238]
    0x2120053: mov    BYTE PTR [rsp+0x4],0x0
    0x2120058: lea    rsi,[rsp+0x8]
    0x212005d: lea    rcx,[rsp+0x4]
    0x2120062: xor    r8d,r8d
    0x2120065: mov    QWORD PTR [rsp+0xa0],rdi
    0x212006d: mov    rdx,rbx
    0x2120070: call   1e8e070 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2120075: lea    rdi,[rsp+0x8]
    0x212007a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212007f: lea    rsi,[rip+0xd07f3d]        # 2e27fc3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x183>
    0x2120086: lea    rdi,[rsp+0x8]
    0x212008b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2120090: lea    rdi,[rbx+0x250]
    0x2120097: mov    BYTE PTR [rsp+0x4],0x0
    0x212009c: lea    rsi,[rsp+0x8]
    0x21200a1: lea    rcx,[rsp+0x4]
    0x21200a6: xor    r8d,r8d
    0x21200a9: mov    QWORD PTR [rsp+0x98],rdi
    0x21200b1: mov    rdx,rbx
    0x21200b4: call   1e8e070 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x21200b9: lea    rdi,[rsp+0x8]
    0x21200be: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21200c3: lea    rsi,[rip+0xd07f06]        # 2e27fd0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x190>
    0x21200ca: lea    rdi,[rsp+0x8]
    0x21200cf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21200d4: lea    rdi,[rbx+0x268]
    0x21200db: mov    BYTE PTR [rsp+0x4],0x0
    0x21200e0: lea    rsi,[rsp+0x8]
    0x21200e5: lea    rcx,[rsp+0x4]
    0x21200ea: xor    r8d,r8d
    0x21200ed: mov    QWORD PTR [rsp+0x90],rdi
    0x21200f5: mov    rdx,rbx
    0x21200f8: call   1e8e070 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x21200fd: lea    rdi,[rsp+0x8]
    0x2120102: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120107: lea    rsi,[rip+0xd07ed3]        # 2e27fe1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1a1>
    0x212010e: lea    rdi,[rsp+0x8]
    0x2120113: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2120118: lea    rdi,[rbx+0x280]
    0x212011f: lea    rsi,[rsp+0x8]
    0x2120124: mov    QWORD PTR [rsp+0x88],rdi
    0x212012c: mov    rdx,rbx
    0x212012f: call   1e01be0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2120134: lea    rdi,[rsp+0x8]
    0x2120139: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212013e: lea    rsi,[rip+0xd07ead]        # 2e27ff2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1b2>
    0x2120145: lea    rdi,[rsp+0x8]
    0x212014a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x212014f: lea    rdi,[rbx+0x388]
    0x2120156: lea    rsi,[rsp+0x8]
    0x212015b: mov    QWORD PTR [rsp+0x80],rdi
    0x2120163: mov    rdx,rbx
    0x2120166: call   1fa4610 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x212016b: lea    rdi,[rsp+0x8]
    0x2120170: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120175: lea    rdi,[rbx+0x3b8]
    0x212017c: mov    QWORD PTR [rsp+0x78],rdi
    0x2120181: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2120186: lea    rdi,[rbx+0x3d0]
    0x212018d: mov    QWORD PTR [rsp+0x70],rdi
    0x2120192: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2120197: lea    rdi,[rbx+0x3e8]
    0x212019e: mov    QWORD PTR [rsp+0x68],rdi
    0x21201a3: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21201a8: lea    rdi,[rbx+0x400]
    0x21201af: mov    QWORD PTR [rsp+0x60],rdi
    0x21201b4: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21201b9: lea    rdi,[rbx+0x418]
    0x21201c0: mov    QWORD PTR [rsp+0x58],rdi
    0x21201c5: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21201ca: lea    rdi,[rbx+0x430]
    0x21201d1: mov    QWORD PTR [rsp+0x50],rdi
    0x21201d6: call   1f81090 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::IndexList()@plt>
    0x21201db: lea    rdi,[rbx+0x450]
    0x21201e2: mov    QWORD PTR [rsp+0x48],rdi
    0x21201e7: call   1f81090 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::IndexList()@plt>
    0x21201ec: lea    rdi,[rbx+0x470]
    0x21201f3: mov    QWORD PTR [rsp+0x40],rdi
    0x21201f8: call   1f4cf00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x21201fd: lea    rdi,[rbx+0x490]
    0x2120204: mov    QWORD PTR [rsp+0x38],rdi
    0x2120209: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x212020e: lea    rdi,[rbx+0x4a8]
    0x2120215: mov    QWORD PTR [rsp+0x30],rdi
    0x212021a: call   1e41440 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x212021f: lea    rbp,[rbx+0x4c0]
    0x2120226: mov    rdi,rbp
    0x2120229: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x212022e: mov    QWORD PTR [rsp+0x28],rbp
    0x2120233: lea    r15,[rbx+0x4d0]
    0x212023a: mov    rdi,r15
    0x212023d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2120242: lea    r12,[rbx+0x4e0]
    0x2120249: mov    rdi,r12
    0x212024c: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2120251: lea    r13,[rbx+0x4f0]
    0x2120258: mov    rdi,r13
    0x212025b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2120260: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2120265: mov    rbp,rax
    0x2120268: mov    rax,QWORD PTR [rbp+0x0]
    0x212026c: mov    r14,QWORD PTR [rax+0x40]
    0x2120270: lea    rdi,[rip+0xd07d93]        # 2e2800a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1ca>
    0x2120277: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x212027c: lea    rdx,[rip+0xd07fd9]        # 2e2825c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x41c>
    0x2120283: lea    r8,[rip+0xd07da2]        # 2e2802c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1ec>
    0x212028a: xor    ecx,ecx
    0x212028c: mov    rdi,rbp
    0x212028f: mov    esi,eax
    0x2120291: call   r14
    0x2120294: add    rsp,0xf8
    0x212029b: pop    rbx
    0x212029c: pop    r12
    0x212029e: pop    r13
    0x21202a0: pop    r14
    0x21202a2: pop    r15
    0x21202a4: pop    rbp
    0x21202a5: ret
    0x21202a6: mov    rbp,rax
    0x21202a9: jmp    212045f
    0x21202ae: mov    rbp,rax
    0x21202b1: jmp    2120467
    0x21202b6: mov    rbp,rax
    0x21202b9: jmp    212046f
    0x21202be: mov    rbp,rax
    0x21202c1: jmp    2120479
    0x21202c6: mov    rbp,rax
    0x21202c9: jmp    2120483
    0x21202ce: mov    rbp,rax
    0x21202d1: jmp    212048d
    0x21202d6: mov    rbp,rax
    0x21202d9: jmp    2120497
    0x21202de: mov    rbp,rax
    0x21202e1: jmp    21204a1
    0x21202e6: mov    rbp,rax
    0x21202e9: jmp    21204ab
    0x21202ee: mov    rbp,rax
    0x21202f1: jmp    21204b5
    0x21202f6: mov    rbp,rax
    0x21202f9: jmp    21204bf
    0x21202fe: mov    rbp,rax
    0x2120301: jmp    21204c9
    0x2120306: mov    rbp,rax
    0x2120309: jmp    21204d3
    0x212030e: mov    rbp,rax
    0x2120311: jmp    21204dd
    0x2120316: mov    rbp,rax
    0x2120319: lea    rdi,[rsp+0x8]
    0x212031e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120323: jmp    21204ea
    0x2120328: mov    rbp,rax
    0x212032b: jmp    21204ea
    0x2120330: mov    rbp,rax
    0x2120333: lea    rdi,[rsp+0x8]
    0x2120338: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212033d: jmp    21204f7
    0x2120342: mov    rbp,rax
    0x2120345: jmp    21204f7
    0x212034a: mov    rbp,rax
    0x212034d: lea    rdi,[rsp+0x8]
    0x2120352: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120357: jmp    2120504
    0x212035c: mov    rbp,rax
    0x212035f: jmp    2120504
    0x2120364: mov    rbp,rax
    0x2120367: lea    rdi,[rsp+0x8]
    0x212036c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120371: jmp    2120511
    0x2120376: mov    rbp,rax
    0x2120379: jmp    2120511
    0x212037e: mov    rbp,rax
    0x2120381: lea    rdi,[rsp+0x8]
    0x2120386: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212038b: jmp    212051e
    0x2120390: mov    rbp,rax
    0x2120393: jmp    212051e
    0x2120398: mov    rbp,rax
    0x212039b: lea    rdi,[rsp+0x8]
    0x21203a0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21203a5: jmp    212052b
    0x21203aa: mov    rbp,rax
    0x21203ad: jmp    212052b
    0x21203b2: mov    rbp,rax
    0x21203b5: lea    rdi,[rsp+0x8]
    0x21203ba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21203bf: jmp    2120538
    0x21203c4: mov    rbp,rax
    0x21203c7: jmp    2120538
    0x21203cc: mov    rbp,rax
    0x21203cf: lea    rdi,[rsp+0x8]
    0x21203d4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21203d9: jmp    2120545
    0x21203de: mov    rbp,rax
    0x21203e1: jmp    2120545
    0x21203e6: mov    rbp,rax
    0x21203e9: jmp    2120552
    0x21203ee: mov    rbp,rax
    0x21203f1: lea    rdi,[rsp+0x8]
    0x21203f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21203fb: jmp    212055f
    0x2120400: mov    rbp,rax
    0x2120403: jmp    212055f
    0x2120408: mov    rbp,rax
    0x212040b: lea    rdi,[rsp+0x8]
    0x2120410: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120415: jmp    212056c
    0x212041a: mov    rbp,rax
    0x212041d: jmp    212056c
    0x2120422: mov    rbp,rax
    0x2120425: jmp    2120579
    0x212042a: mov    rbp,rax
    0x212042d: jmp    2120586
    0x2120432: mov    rbp,rax
    0x2120435: jmp    2120593
    0x212043a: mov    rbp,rax
    0x212043d: lea    rdi,[rsp+0x8]
    0x2120442: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2120447: jmp    21205a0
    0x212044c: mov    rbp,rax
    0x212044f: jmp    21205a0
    0x2120454: mov    rbp,rax
    0x2120457: mov    rdi,r13
    0x212045a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212045f: mov    rdi,r12
    0x2120462: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120467: mov    rdi,r15
    0x212046a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212046f: mov    rdi,QWORD PTR [rsp+0x28]
    0x2120474: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120479: mov    rdi,QWORD PTR [rsp+0x30]
    0x212047e: call   1eb1520 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2120483: mov    rdi,QWORD PTR [rsp+0x38]
    0x2120488: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212048d: mov    rdi,QWORD PTR [rsp+0x40]
    0x2120492: call   1fa1050 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2120497: mov    rdi,QWORD PTR [rsp+0x48]
    0x212049c: call   1f4fae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::~IndexList()@plt>
    0x21204a1: mov    rdi,QWORD PTR [rsp+0x50]
    0x21204a6: call   1f4fae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::~IndexList()@plt>
    0x21204ab: mov    rdi,QWORD PTR [rsp+0x58]
    0x21204b0: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21204b5: mov    rdi,QWORD PTR [rsp+0x60]
    0x21204ba: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21204bf: mov    rdi,QWORD PTR [rsp+0x68]
    0x21204c4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21204c9: mov    rdi,QWORD PTR [rsp+0x70]
    0x21204ce: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21204d3: mov    rdi,QWORD PTR [rsp+0x78]
    0x21204d8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21204dd: mov    rdi,QWORD PTR [rsp+0x80]
    0x21204e5: call   1f76fb0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21204ea: mov    rdi,QWORD PTR [rsp+0x88]
    0x21204f2: call   1e871b0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21204f7: mov    rdi,QWORD PTR [rsp+0x90]
    0x21204ff: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120504: mov    rdi,QWORD PTR [rsp+0x98]
    0x212050c: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120511: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2120519: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x212051e: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2120526: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x212052b: mov    rdi,QWORD PTR [rsp+0xb0]
    0x2120533: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120538: mov    rdi,QWORD PTR [rsp+0xb8]
    0x2120540: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120545: mov    rdi,QWORD PTR [rsp+0xc0]
    0x212054d: call   1ee16f0 <GameCore::AI::UnitProduction::~UnitProduction()@plt>
    0x2120552: mov    rdi,QWORD PTR [rsp+0xc8]
    0x212055a: call   1e70350 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x212055f: mov    rdi,QWORD PTR [rsp+0xd0]
    0x2120567: call   1f0c490 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x212056c: mov    rdi,QWORD PTR [rsp+0xd8]
    0x2120574: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120579: mov    rdi,QWORD PTR [rsp+0xe0]
    0x2120581: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120586: mov    rdi,QWORD PTR [rsp+0xe8]
    0x212058e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120593: mov    rdi,QWORD PTR [rsp+0xf0]
    0x212059b: call   1e49590 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21205a0: mov    rdi,rbx
    0x21205a3: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x21205a8: mov    rdi,rbp
    0x21205ab: call   1f76d40 <_Unwind_Resume@plt>
    0x21205b0: mov    rbp,rax
    0x21205b3: lea    rdi,[rsp+0x8]
    0x21205b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21205bd: mov    rdi,rbp
    0x21205c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211fe30";
}
// XP2 pending 0x21205d0
GameCore::AI::GrandStrategic::~GrandStrategic() {
    /* XP2 assembly
    0x21205d0: push   rbx
    0x21205d1: mov    rbx,rdi
    0x21205d4: lea    rdi,[rbx+0x4f0]
    0x21205db: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21205e0: lea    rdi,[rbx+0x4e0]
    0x21205e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21205ec: lea    rdi,[rbx+0x4d0]
    0x21205f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21205f8: lea    rdi,[rbx+0x4c0]
    0x21205ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120604: lea    rdi,[rbx+0x4a8]
    0x212060b: call   1eb1520 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2120610: lea    rdi,[rbx+0x490]
    0x2120617: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212061c: lea    rdi,[rbx+0x470]
    0x2120623: call   1fa1050 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2120628: lea    rdi,[rbx+0x450]
    0x212062f: call   1f4fae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::~IndexList()@plt>
    0x2120634: lea    rdi,[rbx+0x430]
    0x212063b: call   1f4fae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::~IndexList()@plt>
    0x2120640: lea    rdi,[rbx+0x418]
    0x2120647: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212064c: lea    rdi,[rbx+0x400]
    0x2120653: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2120658: lea    rdi,[rbx+0x3e8]
    0x212065f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2120664: lea    rdi,[rbx+0x3d0]
    0x212066b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2120670: lea    rdi,[rbx+0x3b8]
    0x2120677: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212067c: lea    rdi,[rbx+0x388]
    0x2120683: call   1f76fb0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120688: lea    rdi,[rbx+0x280]
    0x212068f: call   1e871b0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120694: lea    rdi,[rbx+0x268]
    0x212069b: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206a0: lea    rdi,[rbx+0x250]
    0x21206a7: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206ac: lea    rdi,[rbx+0x238]
    0x21206b3: call   1f2c840 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206b8: lea    rdi,[rbx+0x210]
    0x21206bf: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206c4: lea    rdi,[rbx+0x1e8]
    0x21206cb: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206d0: lea    rdi,[rbx+0x1c0]
    0x21206d7: call   1f76310 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206dc: lea    rdi,[rbx+0x190]
    0x21206e3: call   1ee16f0 <GameCore::AI::UnitProduction::~UnitProduction()@plt>
    0x21206e8: lea    rdi,[rbx+0x110]
    0x21206ef: call   1e70350 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x21206f4: lea    rdi,[rbx+0xe8]
    0x21206fb: call   1f0c490 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120700: lea    rdi,[rbx+0xd8]
    0x2120707: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212070c: lea    rdi,[rbx+0xc8]
    0x2120713: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120718: lea    rdi,[rbx+0xb8]
    0x212071f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120724: lea    rdi,[rbx+0xa0]
    0x212072b: call   1e49590 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::GrandStrategic>::~FAutoVariable()@plt>
    0x2120730: mov    rdi,rbx
    0x2120733: pop    rbx
    0x2120734: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x21205d0";
}
// XP2 pending 0x2120740
void GameCore::AI::GrandStrategic::Initialize(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x2120740: push   rbp
    0x2120741: push   r15
    0x2120743: push   r14
    0x2120745: push   rbx
    0x2120746: sub    rsp,0x28
    0x212074a: mov    r14,rsi
    0x212074d: mov    r15,rdi
    0x2120750: mov    QWORD PTR [r15+0x98],r14
    0x2120757: call   1e50f90 <GameCore::AI::GrandStrategic::InitArchive()@plt>
    0x212075c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2120761: test   rax,rax
    0x2120764: je     212078c
    0x2120766: lea    rdi,[r15+0x190]
    0x212076d: mov    rsi,r14
    0x2120770: call   1f90ee0 <GameCore::AI::UnitProduction::Initialize(GameCore::Player::Instance*)@plt>
    0x2120775: lea    rdi,[r15+0x280]
    0x212077c: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2120781: mov    rdi,rax
    0x2120784: mov    rsi,r14
    0x2120787: call   1e6eaa0 <GameCore::AI::VictoryStrategy::Initialize(GameCore::Player::Instance*)@plt>
    0x212078c: lea    rbx,[r15+0x110]
    0x2120793: mov    rdi,rbx
    0x2120796: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212079b: mov    rdi,rax
    0x212079e: mov    rsi,r14
    0x21207a1: call   1e081d0 <GameCore::AI::CityPlanner::Initialize(GameCore::Player::Instance*)@plt>
    0x21207a6: mov    rdi,rbx
    0x21207a9: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21207ae: mov    r14,rax
    0x21207b1: lea    rbx,[r15+0x3e8]
    0x21207b8: mov    rax,QWORD PTR [rip+0x19fae21]        # 3b1b5e0 <GameCore::AI::SETTLEMENT_MIN_VALUE_NEEDED-0xe51f8>
    0x21207bf: movsxd rsi,DWORD PTR [rax]
    0x21207c2: mov    rdi,rbx
    0x21207c5: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21207ca: mov    ebp,DWORD PTR [rax]
    0x21207cc: mov    rax,QWORD PTR [rip+0x19ebdcd]        # 3b0c5a0 <GameCore::AI::SETTLEMENT_ADDITIONAL_VALUE_PER_CITY-0xf423c>
    0x21207d3: movsxd rsi,DWORD PTR [rax]
    0x21207d6: mov    rdi,rbx
    0x21207d9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21207de: mov    edx,DWORD PTR [rax]
    0x21207e0: mov    rdi,r14
    0x21207e3: mov    esi,ebp
    0x21207e5: call   1e5ecd0 <GameCore::AI::CityPlanner::ResetExpansionScore(int, int)@plt>
    0x21207ea: lea    rbx,[r15+0x450]
    0x21207f1: lea    rbp,[rsp+0x20]
    0x21207f6: xor    esi,esi
    0x21207f8: mov    rdi,rbp
    0x21207fb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2120800: mov    rdi,rbx
    0x2120803: mov    rsi,rbp
    0x2120806: call   1ef0920 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::Initialize(FixedPointT<8u> const&)@plt>
    0x212080b: lea    rdi,[r15+0x388]
    0x2120812: call   1f04b00 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2120817: mov    rbx,rax
    0x212081a: lea    rbp,[rsp+0x18]
    0x212081f: xor    esi,esi
    0x2120821: mov    rdi,rbp
    0x2120824: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2120829: mov    rdi,rbx
    0x212082c: mov    rsi,rbp
    0x212082f: call   1e94f90 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Initialize(FixedPointT<8u> const&)@plt>
    0x2120834: lea    rbx,[r15+0x470]
    0x212083b: lea    rbp,[rsp+0x10]
    0x2120840: xor    esi,esi
    0x2120842: mov    rdi,rbp
    0x2120845: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x212084a: mov    rdi,rbx
    0x212084d: mov    rsi,rbp
    0x2120850: call   1e94f90 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Initialize(FixedPointT<8u> const&)@plt>
    0x2120855: mov    BYTE PTR [rsp+0xf],0x0
    0x212085a: lea    rdi,[r15+0x238]
    0x2120861: lea    rsi,[rsp+0xf]
    0x2120866: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x212086b: mov    BYTE PTR [rsp+0xe],0x0
    0x2120870: lea    rdi,[r15+0x250]
    0x2120877: lea    rsi,[rsp+0xe]
    0x212087c: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x2120881: mov    BYTE PTR [rsp+0xd],0x0
    0x2120886: lea    rdi,[r15+0x268]
    0x212088d: lea    rsi,[rsp+0xd]
    0x2120892: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x2120897: mov    rdi,r15
    0x212089a: call   1e88080 <GameCore::AI::GrandStrategic::InitializeSignals()@plt>
    0x212089f: add    rsp,0x28
    0x21208a3: pop    rbx
    0x21208a4: pop    r14
    0x21208a6: pop    r15
    0x21208a8: pop    rbp
    0x21208a9: ret
    */
    throw "TODO: reconstruct 0x2120740";
}
// XP2 pending 0x2121260
void GameCore::AI::GrandStrategic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2121260: push   rbp
    0x2121261: push   r15
    0x2121263: push   r14
    0x2121265: push   r13
    0x2121267: push   r12
    0x2121269: push   rbx
    0x212126a: sub    rsp,0x38
    0x212126e: mov    r15d,esi
    0x2121271: mov    rbx,rdi
    0x2121274: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2121279: mov    rdi,rax
    0x212127c: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2121281: mov    rdi,rax
    0x2121284: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x2121289: mov    r13,rax
    0x212128c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2121291: mov    rdi,rax
    0x2121294: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2121299: mov    rdi,rax
    0x212129c: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x21212a1: mov    QWORD PTR [rsp+0x18],rax
    0x21212a6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21212ab: mov    rdi,rax
    0x21212ae: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21212b3: mov    rdi,rax
    0x21212b6: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x21212bb: mov    QWORD PTR [rsp+0x10],rax
    0x21212c0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21212c5: mov    rdi,rax
    0x21212c8: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21212cd: mov    rdi,rax
    0x21212d0: call   1f6f770 <GameCore::AI::GlobalAi::GetUnitPriorityHandler()@plt>
    0x21212d5: mov    r12,rax
    0x21212d8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21212dd: mov    rdi,rax
    0x21212e0: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21212e5: mov    rdi,rax
    0x21212e8: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21212ed: mov    QWORD PTR [rsp+0x8],rax
    0x21212f2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21212f7: mov    rdi,rax
    0x21212fa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21212ff: mov    rdi,rax
    0x2121302: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x2121307: mov    QWORD PTR [rsp+0x20],rax
    0x212130c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2121311: mov    rdi,rax
    0x2121314: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2121319: mov    rdi,rax
    0x212131c: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x2121321: mov    QWORD PTR [rsp+0x30],rax
    0x2121326: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212132b: mov    rdi,rax
    0x212132e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2121333: mov    rdi,rax
    0x2121336: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x212133b: mov    QWORD PTR [rsp+0x28],rax
    0x2121340: lea    r14,[rbx+0x3b8]
    0x2121347: mov    rdi,QWORD PTR [rbx+0x98]
    0x212134e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2121353: mov    rdi,r13
    0x2121356: mov    rsi,r14
    0x2121359: mov    edx,r15d
    0x212135c: mov    ecx,eax
    0x212135e: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2121363: lea    rbp,[rbx+0x418]
    0x212136a: mov    rdi,QWORD PTR [rbx+0x98]
    0x2121371: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2121376: mov    rdi,QWORD PTR [rsp+0x18]
    0x212137b: mov    rsi,rbp
    0x212137e: mov    edx,r15d
    0x2121381: mov    ecx,eax
    0x2121383: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2121388: lea    rbp,[rbx+0x3e8]
    0x212138f: mov    rdi,QWORD PTR [rbx+0x98]
    0x2121396: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x212139b: mov    rdi,QWORD PTR [rsp+0x10]
    0x21213a0: mov    rsi,rbp
    0x21213a3: mov    edx,r15d
    0x21213a6: mov    ecx,eax
    0x21213a8: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x21213ad: lea    rbp,[rbx+0x400]
    0x21213b4: mov    rdi,QWORD PTR [rbx+0x98]
    0x21213bb: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21213c0: mov    rdi,r12
    0x21213c3: mov    rsi,rbp
    0x21213c6: mov    edx,r15d
    0x21213c9: mov    ecx,eax
    0x21213cb: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x21213d0: lea    rbp,[rbx+0x490]
    0x21213d7: mov    rdi,QWORD PTR [rbx+0x98]
    0x21213de: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21213e3: mov    rdi,QWORD PTR [rsp+0x8]
    0x21213e8: mov    rsi,rbp
    0x21213eb: mov    edx,r15d
    0x21213ee: mov    ecx,eax
    0x21213f0: call   1e259e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteAgendaQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x21213f5: lea    rdi,[rbx+0x470]
    0x21213fc: call   1ea0160 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::edit()@plt>
    0x2121401: mov    rbp,rax
    0x2121404: mov    rdi,QWORD PTR [rbx+0x98]
    0x212140b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2121410: mov    rdi,QWORD PTR [rsp+0x20]
    0x2121415: mov    rsi,rbp
    0x2121418: mov    edx,r15d
    0x212141b: mov    ecx,eax
    0x212141d: call   1e259e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteAgendaQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2121422: lea    rdi,[rbx+0x430]
    0x2121429: call   1ee8fa0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::edit()@plt>
    0x212142e: mov    rbp,rax
    0x2121431: mov    rdi,QWORD PTR [rbx+0x98]
    0x2121438: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x212143d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2121442: mov    rsi,rbp
    0x2121445: mov    edx,r15d
    0x2121448: mov    ecx,eax
    0x212144a: call   1e259e0 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteAgendaQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x212144f: lea    rbp,[rbx+0x3d0]
    0x2121456: mov    rdi,QWORD PTR [rbx+0x98]
    0x212145d: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2121462: mov    rdi,QWORD PTR [rsp+0x28]
    0x2121467: mov    rsi,rbp
    0x212146a: mov    edx,r15d
    0x212146d: mov    ecx,eax
    0x212146f: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2121474: lea    rdi,[rbx+0x280]
    0x212147b: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2121480: mov    rdi,rax
    0x2121483: mov    esi,r15d
    0x2121486: call   1f00000 <GameCore::AI::VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    0x212148b: add    rbx,0x110
    0x2121492: mov    rdi,rbx
    0x2121495: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212149a: mov    rdi,rax
    0x212149d: mov    esi,r15d
    0x21214a0: add    rsp,0x38
    0x21214a4: pop    rbx
    0x21214a5: pop    r12
    0x21214a7: pop    r13
    0x21214a9: pop    r14
    0x21214ab: pop    r15
    0x21214ad: pop    rbp
    0x21214ae: jmp    1e62120 <GameCore::AI::CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    */
    throw "TODO: reconstruct 0x2121260";
}
// XP2 pending 0x21214c0
void GameCore::AI::GrandStrategic::InitializePostLoad() {
    /* XP2 assembly
    0x21214c0: push   r14
    0x21214c2: push   rbx
    0x21214c3: sub    rsp,0x18
    0x21214c7: mov    rbx,rdi
    0x21214ca: lea    rdi,[rbx+0x280]
    0x21214d1: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21214d6: mov    rdi,rax
    0x21214d9: call   1e02380 <GameCore::AI::VictoryStrategy::InitializePostLoad()@plt>
    0x21214de: mov    rdi,QWORD PTR [rbx+0x98]
    0x21214e5: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x21214ea: mov    rbx,rax
    0x21214ed: mov    rdi,rbx
    0x21214f0: call   1f11760 <GameCore::Player::Cities::begin()@plt>
    0x21214f5: mov    QWORD PTR [rsp+0x10],rax
    0x21214fa: mov    rdi,rbx
    0x21214fd: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x2121502: mov    QWORD PTR [rsp+0x8],rax
    0x2121507: lea    rdi,[rsp+0x10]
    0x212150c: lea    rsi,[rsp+0x8]
    0x2121511: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2121516: test   al,al
    0x2121518: je     212155f
    0x212151a: lea    rbx,[rsp+0x10]
    0x212151f: lea    r14,[rsp+0x8]
    0x2121524: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2121530: mov    rdi,rbx
    0x2121533: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2121538: mov    rdi,rax
    0x212153b: call   1e79070 <GameCore::City::Instance::EditCityBuildAI()@plt>
    0x2121540: mov    rdi,rax
    0x2121543: call   1eb25d0 <GameCore::AI::CityBuild::InitializePostLoad()@plt>
    0x2121548: mov    rdi,rbx
    0x212154b: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2121550: mov    rdi,rbx
    0x2121553: mov    rsi,r14
    0x2121556: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x212155b: test   al,al
    0x212155d: jne    2121530
    0x212155f: add    rsp,0x18
    0x2121563: pop    rbx
    0x2121564: pop    r14
    0x2121566: ret
    */
    throw "TODO: reconstruct 0x21214c0";
}
// XP2 pending 0x2121570
void GameCore::AI::GrandStrategic::Uninitialize() {
    /* XP2 assembly
    0x2121570: push   rbx
    0x2121571: mov    rbx,rdi
    0x2121574: mov    esi,0xffffffff
    0x2121579: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x212157e: lea    rdi,[rbx+0x110]
    0x2121585: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212158a: mov    rdi,rax
    0x212158d: call   1ee2ec0 <GameCore::AI::CityPlanner::Uninitialize()@plt>
    0x2121592: mov    rdi,QWORD PTR [rbx+0x98]
    0x2121599: test   rdi,rdi
    0x212159c: je     2121677
    0x21215a2: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21215a7: lea    rdi,[rax+0x1f8]
    0x21215ae: lea    rsi,[rbx+0xb8]
    0x21215b5: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21215ba: mov    rdi,QWORD PTR [rbx+0x98]
    0x21215c1: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21215c6: lea    rdi,[rax+0x1e0]
    0x21215cd: lea    rsi,[rbx+0xc8]
    0x21215d4: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21215d9: mov    rdi,QWORD PTR [rbx+0x98]
    0x21215e0: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21215e5: lea    rdi,[rax+0x258]
    0x21215ec: lea    rsi,[rbx+0xd8]
    0x21215f3: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21215f8: mov    rdi,QWORD PTR [rbx+0x98]
    0x21215ff: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2121604: lea    rdi,[rax+0x180]
    0x212160b: lea    rsi,[rbx+0x4f0]
    0x2121612: call   1e95c40 <GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8u> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8u> > >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2121617: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212161c: mov    rdi,rax
    0x212161f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2121624: lea    rdi,[rax+0x438]
    0x212162b: lea    rsi,[rbx+0x4c0]
    0x2121632: call   1e4d1f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2121637: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212163c: mov    rdi,rax
    0x212163f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2121644: lea    rdi,[rax+0x390]
    0x212164b: lea    rsi,[rbx+0x4e0]
    0x2121652: call   1f7ff70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2121657: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212165c: mov    rdi,rax
    0x212165f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2121664: lea    rdi,[rax+0x6c0]
    0x212166b: lea    rsi,[rbx+0x4d0]
    0x2121672: call   1f074c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2121677: mov    QWORD PTR [rbx+0x98],0x0
    0x2121682: lea    rdi,[rbx+0xe8]
    0x2121689: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212168e: mov    rdi,rax
    0x2121691: call   1f9ec30 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2121696: lea    rdi,[rbx+0x190]
    0x212169d: call   1f7ee40 <GameCore::AI::UnitProduction::Uninitialize()@plt>
    0x21216a2: lea    rdi,[rbx+0x280]
    0x21216a9: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21216ae: mov    rdi,rax
    0x21216b1: call   1f57630 <GameCore::AI::VictoryStrategy::Uninitialize()@plt>
    0x21216b6: lea    rdi,[rbx+0x4a8]
    0x21216bd: call   1ed5b00 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21216c2: lea    rdi,[rbx+0x1c0]
    0x21216c9: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21216ce: mov    rdi,rax
    0x21216d1: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21216d6: lea    rdi,[rbx+0x1e8]
    0x21216dd: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21216e2: mov    rdi,rax
    0x21216e5: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21216ea: add    rbx,0x210
    0x21216f1: mov    rdi,rbx
    0x21216f4: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21216f9: mov    rdi,rax
    0x21216fc: pop    rbx
    0x21216fd: jmp    1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2121570";
}
// XP2 pending 0x21232f0
void GameCore::AI::GrandStrategic::OnFoundCity(const GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21232f0: push   rbp
    0x21232f1: push   r15
    0x21232f3: push   r14
    0x21232f5: push   r13
    0x21232f7: push   r12
    0x21232f9: push   rbx
    0x21232fa: push   rax
    0x21232fb: mov    r15,rsi
    0x21232fe: mov    r14,rdi
    0x2123301: lea    rdi,[r14+0x110]
    0x2123308: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212330d: mov    r12,rax
    0x2123310: lea    rbp,[r14+0x3e8]
    0x2123317: mov    rax,QWORD PTR [rip+0x19f82c2]        # 3b1b5e0 <GameCore::AI::SETTLEMENT_MIN_VALUE_NEEDED-0xe51f8>
    0x212331e: movsxd rsi,DWORD PTR [rax]
    0x2123321: mov    rdi,rbp
    0x2123324: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123329: mov    ebx,DWORD PTR [rax]
    0x212332b: mov    rax,QWORD PTR [rip+0x19e926e]        # 3b0c5a0 <GameCore::AI::SETTLEMENT_ADDITIONAL_VALUE_PER_CITY-0xf423c>
    0x2123332: movsxd rsi,DWORD PTR [rax]
    0x2123335: mov    rdi,rbp
    0x2123338: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212333d: mov    edx,DWORD PTR [rax]
    0x212333f: mov    rdi,r12
    0x2123342: mov    esi,ebx
    0x2123344: call   1e5ecd0 <GameCore::AI::CityPlanner::ResetExpansionScore(int, int)@plt>
    0x2123349: mov    rdi,r15
    0x212334c: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2123351: mov    rbx,rax
    0x2123354: mov    rdi,rbx
    0x2123357: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x212335c: mov    rdi,rbx
    0x212335f: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2123364: mov    r12,rax
    0x2123367: test   r12,r12
    0x212336a: je     21233e0
    0x212336c: mov    rdi,r12
    0x212336f: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2123374: mov    rdi,r14
    0x2123377: mov    esi,eax
    0x2123379: call   1f3c080 <GameCore::AI::GrandStrategic::AddPrimaryRegion(unsigned int)@plt>
    0x212337e: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x2123383: mov    r13d,eax
    0x2123386: test   r13d,r13d
    0x2123389: jle    21233ed
    0x212338b: xor    ebx,ebx
    0x212338d: nop    DWORD PTR [rax]
    0x2123390: mov    rdi,r15
    0x2123393: mov    esi,ebx
    0x2123395: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x212339a: mov    rbp,rax
    0x212339d: test   rbp,rbp
    0x21233a0: je     21233d6
    0x21233a2: mov    rdi,rbp
    0x21233a5: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21233aa: cmp    rax,r12
    0x21233ad: je     21233d6
    0x21233af: mov    rdi,rbp
    0x21233b2: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21233b7: test   rax,rax
    0x21233ba: je     21233d6
    0x21233bc: mov    rdi,rbp
    0x21233bf: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21233c4: mov    rdi,rax
    0x21233c7: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x21233cc: mov    rdi,r14
    0x21233cf: mov    esi,eax
    0x21233d1: call   1f3c080 <GameCore::AI::GrandStrategic::AddPrimaryRegion(unsigned int)@plt>
    0x21233d6: add    ebx,0x1
    0x21233d9: cmp    r13d,ebx
    0x21233dc: jne    2123390
    0x21233de: jmp    21233ed
    0x21233e0: mov    esi,0xffffffff
    0x21233e5: mov    rdi,r14
    0x21233e8: call   1f3c080 <GameCore::AI::GrandStrategic::AddPrimaryRegion(unsigned int)@plt>
    0x21233ed: add    rsp,0x8
    0x21233f1: pop    rbx
    0x21233f2: pop    r12
    0x21233f4: pop    r13
    0x21233f6: pop    r14
    0x21233f8: pop    r15
    0x21233fa: pop    rbp
    0x21233fb: ret
    */
    throw "TODO: reconstruct 0x21232f0";
}
// XP2 pending 0x1fe4760
GameCore::AI::UnitProduction & GameCore::AI::GrandStrategic::GetUnitProduction() {
    /* XP2 assembly
    0x1fe4760: lea    rax,[rdi+0x190]
    0x1fe4767: ret
    */
    throw "TODO: reconstruct 0x1fe4760";
}
// XP2 pending 0x20def80
const GameCore::AI::UnitProduction & GameCore::AI::GrandStrategic::GetUnitProduction() const {
    /* XP2 assembly
    0x20def80: lea    rax,[rdi+0x190]
    0x20def87: ret
    */
    throw "TODO: reconstruct 0x20def80";
}
// XP2 pending 0x21235f0
bool GameCore::AI::GrandStrategic::IsDoneOffTurn() const {
    /* XP2 assembly
    0x21235f0: push   rbp
    0x21235f1: push   r15
    0x21235f3: push   r14
    0x21235f5: push   rbx
    0x21235f6: push   rax
    0x21235f7: mov    r14,rdi
    0x21235fa: lea    r15,[r14+0xf8]
    0x2123601: mov    rdi,r15
    0x2123604: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2123609: mov    rbx,rax
    0x212360c: mov    rdi,r15
    0x212360f: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2123614: mov    r15,rax
    0x2123617: cmp    rbx,r15
    0x212361a: je     212363c
    0x212361c: mov    bpl,0x1
    0x212361f: nop
    0x2123620: mov    rdi,rbx
    0x2123623: call   1f86220 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::IsReady() const@plt>
    0x2123628: and    bpl,al
    0x212362b: add    rbx,0x160
    0x2123632: cmp    r15,rbx
    0x2123635: jne    2123620
    0x2123637: test   bpl,bpl
    0x212363a: je     2123655
    0x212363c: add    r14,0x190
    0x2123643: mov    rdi,r14
    0x2123646: add    rsp,0x8
    0x212364a: pop    rbx
    0x212364b: pop    r14
    0x212364d: pop    r15
    0x212364f: pop    rbp
    0x2123650: jmp    1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x2123655: xor    eax,eax
    0x2123657: add    rsp,0x8
    0x212365b: pop    rbx
    0x212365c: pop    r14
    0x212365e: pop    r15
    0x2123660: pop    rbp
    0x2123661: ret
    */
    throw "TODO: reconstruct 0x21235f0";
}
// XP2 pending 0x1fe3fc0
GameCore::AI::CityPlanner & GameCore::AI::GrandStrategic::GetCityPlanner() {
    /* XP2 assembly
    0x1fe3fc0: add    rdi,0x110
    0x1fe3fc7: jmp    1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    */
    throw "TODO: reconstruct 0x1fe3fc0";
}
// XP2 pending 0x21d65f0
const GameCore::AI::CityPlanner & GameCore::AI::GrandStrategic::GetCityPlanner() const {
    /* XP2 assembly
    0x21d65f0: lea    rax,[rdi+0x120]
    0x21d65f7: ret
    */
    throw "TODO: reconstruct 0x21d65f0";
}
// XP2 pending 0x2122b50
int GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord & location, GameCore::PlotCoord excludeLocation) const {
    /* XP2 assembly
    0x2122b50: push   r15
    0x2122b52: push   r14
    0x2122b54: push   r13
    0x2122b56: push   r12
    0x2122b58: push   rbx
    0x2122b59: sub    rsp,0x10
    0x2122b5d: mov    r15,rdx
    0x2122b60: mov    r14,rsi
    0x2122b63: mov    r12,rdi
    0x2122b66: lea    rdi,[rsp+0x8]
    0x2122b6b: xor    esi,esi
    0x2122b6d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2122b72: add    r12,0xf8
    0x2122b79: mov    rdi,r12
    0x2122b7c: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2122b81: mov    rbx,rax
    0x2122b84: mov    rdi,r12
    0x2122b87: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2122b8c: mov    r12,rax
    0x2122b8f: cmp    rbx,r12
    0x2122b92: je     2122c0c
    0x2122b94: lea    r13,[rsp+0x8]
    0x2122b99: nop    DWORD PTR [rax+0x0]
    0x2122ba0: mov    rdi,rbx
    0x2122ba3: call   1f6dbe0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::HasLocation() const@plt>
    0x2122ba8: test   al,al
    0x2122baa: je     2122c00
    0x2122bac: mov    rdi,rbx
    0x2122baf: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2122bb4: lea    rdi,[rax+0x8]
    0x2122bb8: mov    rsi,r13
    0x2122bbb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2122bc0: test   al,al
    0x2122bc2: je     2122c00
    0x2122bc4: mov    rdi,rbx
    0x2122bc7: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2122bcc: mov    rdi,r15
    0x2122bcf: mov    rsi,rax
    0x2122bd2: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2122bd7: test   al,al
    0x2122bd9: je     2122c00
    0x2122bdb: mov    rdi,rbx
    0x2122bde: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2122be3: lea    rsi,[rax+0x8]
    0x2122be7: mov    rdi,r13
    0x2122bea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2122bef: mov    rdi,rbx
    0x2122bf2: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2122bf7: mov    rax,QWORD PTR [rax]
    0x2122bfa: mov    QWORD PTR [r14],rax
    0x2122bfd: nop    DWORD PTR [rax]
    0x2122c00: add    rbx,0x160
    0x2122c07: cmp    r12,rbx
    0x2122c0a: jne    2122ba0
    0x2122c0c: lea    rdi,[rsp+0x8]
    0x2122c11: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2122c16: add    rsp,0x10
    0x2122c1a: pop    rbx
    0x2122c1b: pop    r12
    0x2122c1d: pop    r13
    0x2122c1f: pop    r14
    0x2122c21: pop    r15
    0x2122c23: ret
    */
    throw "TODO: reconstruct 0x2122b50";
}
// XP2 pending 0x2123670
int GameCore::AI::GrandStrategic::GetBestSettleLocationInArea(GameCore::PlotCoord & location, GameCore::IDType area) const {
    /* XP2 assembly
    0x2123670: push   rbp
    0x2123671: push   r15
    0x2123673: push   r14
    0x2123675: push   r13
    0x2123677: push   r12
    0x2123679: push   rbx
    0x212367a: push   rax
    0x212367b: mov    r15d,edx
    0x212367e: mov    r14,rsi
    0x2123681: mov    rbx,rdi
    0x2123684: mov    rdi,rsp
    0x2123687: xor    esi,esi
    0x2123689: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x212368e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2123693: mov    rcx,QWORD PTR [rax]
    0x2123696: mov    rdi,rax
    0x2123699: call   QWORD PTR [rcx+0x110]
    0x212369f: mov    r12,rax
    0x21236a2: add    rbx,0xf8
    0x21236a9: mov    rdi,rbx
    0x21236ac: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21236b1: mov    rbp,rax
    0x21236b4: mov    rdi,rbx
    0x21236b7: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21236bc: mov    rbx,rax
    0x21236bf: cmp    rbp,rbx
    0x21236c2: je     212374c
    0x21236c8: mov    r13,rsp
    0x21236cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21236d0: mov    rdi,rbp
    0x21236d3: call   1f6dbe0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::HasLocation() const@plt>
    0x21236d8: test   al,al
    0x21236da: je     2123740
    0x21236dc: mov    rdi,rbp
    0x21236df: call   1e6ff40 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::GetRegion() const@plt>
    0x21236e4: mov    rdi,r12
    0x21236e7: mov    esi,eax
    0x21236e9: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x21236ee: test   rax,rax
    0x21236f1: je     2123740
    0x21236f3: mov    rdi,rax
    0x21236f6: call   1ea7e10 <GameCore::Map::Region::Instance::GetArea() const@plt>
    0x21236fb: cmp    eax,r15d
    0x21236fe: jne    2123740
    0x2123700: mov    rdi,rbp
    0x2123703: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2123708: lea    rdi,[rax+0x8]
    0x212370c: mov    rsi,r13
    0x212370f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2123714: test   al,al
    0x2123716: je     2123740
    0x2123718: mov    rdi,rbp
    0x212371b: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2123720: lea    rsi,[rax+0x8]
    0x2123724: mov    rdi,r13
    0x2123727: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212372c: mov    rdi,rbp
    0x212372f: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2123734: mov    rax,QWORD PTR [rax]
    0x2123737: mov    QWORD PTR [r14],rax
    0x212373a: nop    WORD PTR [rax+rax*1+0x0]
    0x2123740: add    rbp,0x160
    0x2123747: cmp    rbx,rbp
    0x212374a: jne    21236d0
    0x212374c: mov    rdi,rsp
    0x212374f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2123754: add    rsp,0x8
    0x2123758: pop    rbx
    0x2123759: pop    r12
    0x212375b: pop    r13
    0x212375d: pop    r14
    0x212375f: pop    r15
    0x2123761: pop    rbp
    0x2123762: ret
    */
    throw "TODO: reconstruct 0x2123670";
}
// XP2 pending 0x2123770
GameCore::FixedPoint GameCore::AI::GrandStrategic::GetSettleScoreFor(const GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x2123770: push   rbp
    0x2123771: push   r15
    0x2123773: push   r14
    0x2123775: push   r13
    0x2123777: push   r12
    0x2123779: push   rbx
    0x212377a: push   rax
    0x212377b: mov    r13,rdx
    0x212377e: mov    rbx,rsi
    0x2123781: mov    r14,rdi
    0x2123784: mov    rdi,rsp
    0x2123787: mov    esi,0xffffffff
    0x212378c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2123791: add    rbx,0xf8
    0x2123798: mov    rdi,rbx
    0x212379b: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21237a0: mov    r15,rax
    0x21237a3: mov    rdi,rbx
    0x21237a6: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21237ab: mov    r12,rax
    0x21237ae: cmp    r15,r12
    0x21237b1: jne    21237cc
    0x21237b3: jmp    2123816
    0x21237b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21237c0: add    r15,0x160
    0x21237c7: cmp    r15,r12
    0x21237ca: je     2123816
    0x21237cc: mov    rdi,r15
    0x21237cf: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x21237d4: mov    rbx,rax
    0x21237d7: mov    rdi,r15
    0x21237da: call   1e9d2c0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::end() const@plt>
    0x21237df: mov    rbp,rax
    0x21237e2: cmp    rbx,rbp
    0x21237e5: je     21237c0
    0x21237e7: nop    WORD PTR [rax+rax*1+0x0]
    0x21237f0: mov    rdi,rbx
    0x21237f3: mov    rsi,r13
    0x21237f6: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21237fb: test   al,al
    0x21237fd: jne    212380a
    0x21237ff: add    rbx,0xc
    0x2123803: cmp    rbp,rbx
    0x2123806: jne    21237f0
    0x2123808: jmp    21237c0
    0x212380a: add    rbx,0x8
    0x212380e: mov    rdi,r14
    0x2123811: mov    rsi,rbx
    0x2123814: jmp    212381c
    0x2123816: mov    rsi,rsp
    0x2123819: mov    rdi,r14
    0x212381c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2123821: mov    rax,r14
    0x2123824: add    rsp,0x8
    0x2123828: pop    rbx
    0x2123829: pop    r12
    0x212382b: pop    r13
    0x212382d: pop    r14
    0x212382f: pop    r15
    0x2123831: pop    rbp
    0x2123832: ret
    */
    throw "TODO: reconstruct 0x2123770";
}
// XP2 pending 0x2123840
GameCore::FixedPoint GameCore::AI::GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    /* XP2 assembly
    0x2123840: push   rbp
    0x2123841: push   r15
    0x2123843: push   r14
    0x2123845: push   r13
    0x2123847: push   r12
    0x2123849: push   rbx
    0x212384a: sub    rsp,0x48
    0x212384e: mov    r12d,edx
    0x2123851: mov    r15,rsi
    0x2123854: mov    QWORD PTR [rsp+0x10],rdi
    0x2123859: lea    rbx,[rsp+0x8]
    0x212385e: movss  xmm0,DWORD PTR [rip+0xd04666]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x2123866: mov    rdi,rbx
    0x2123869: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x212386e: lea    rdi,[r15+0x430]
    0x2123875: mov    esi,r12d
    0x2123878: call   1e1e410 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int) const@plt>
    0x212387d: mov    rbp,rax
    0x2123880: lea    rdi,[r15+0x450]
    0x2123887: mov    esi,r12d
    0x212388a: call   1e1e410 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int) const@plt>
    0x212388f: lea    r13,[rsp+0x38]
    0x2123894: mov    rdi,r13
    0x2123897: mov    rsi,rbp
    0x212389a: mov    rdx,rax
    0x212389d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21238a2: lea    rsi,[r15+0x290]
    0x21238a9: lea    rbp,[rsp+0x30]
    0x21238ae: mov    rdi,rbp
    0x21238b1: mov    edx,r12d
    0x21238b4: call   1ea3d10 <GameCore::AI::VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x21238b9: lea    r14,[rsp+0x28]
    0x21238be: mov    rdi,r14
    0x21238c1: mov    rsi,r13
    0x21238c4: mov    rdx,rbp
    0x21238c7: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21238cc: mov    rdi,QWORD PTR [r15+0x98]
    0x21238d3: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x21238d8: lea    r13,[rsp+0x20]
    0x21238dd: mov    rdi,r13
    0x21238e0: mov    rsi,rax
    0x21238e3: mov    edx,r12d
    0x21238e6: call   1fb61b0 <GameCore::AI::Military::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x21238eb: lea    rbp,[rsp+0x40]
    0x21238f0: mov    rdi,rbp
    0x21238f3: mov    rsi,r14
    0x21238f6: mov    r14,QWORD PTR [rsp+0x10]
    0x21238fb: mov    rdx,r13
    0x21238fe: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2123903: mov    rdi,rbx
    0x2123906: mov    rsi,rbp
    0x2123909: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x212390e: test   al,al
    0x2123910: cmovne rbx,rbp
    0x2123914: mov    rdi,r14
    0x2123917: mov    rsi,rbx
    0x212391a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x212391f: mov    rax,QWORD PTR [rip+0x19f64ea]        # 3b19e10 <GameCore::PSEUDOYIELD_GPP_GENERAL-0xe68c4>
    0x2123926: cmp    DWORD PTR [rax],r12d
    0x2123929: jg     2123995
    0x212392b: mov    rax,QWORD PTR [rip+0x19ebd1e]        # 3b0f650 <GameCore::PSEUDOYIELD_GPP_MUSICIAN-0xf10a4>
    0x2123932: cmp    DWORD PTR [rax],r12d
    0x2123935: jl     2123995
    0x2123937: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x212393c: mov    rbx,rax
    0x212393f: mov    rdi,QWORD PTR [r15+0x98]
    0x2123946: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x212394b: mov    rdi,rbx
    0x212394e: mov    esi,eax
    0x2123950: call   1eaf650 <GameCore::Game::Eras::GetPlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes) const@plt>
    0x2123955: lea    rbx,[rsp+0x18]
    0x212395a: mov    rdi,rbx
    0x212395d: mov    esi,eax
    0x212395f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2123964: mov    rax,QWORD PTR [rip+0x19fcd4d]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x212396b: mov    edx,DWORD PTR [rax]
    0x212396d: mov    rcx,QWORD PTR [r15+0x98]
    0x2123974: lea    rbp,[rsp+0x8]
    0x2123979: mov    r8d,0xffffffff
    0x212397f: mov    rdi,rbp
    0x2123982: mov    rsi,rbx
    0x2123985: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x212398a: mov    rdi,r14
    0x212398d: mov    rsi,rbp
    0x2123990: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2123995: mov    rax,QWORD PTR [rip+0x19f9904]        # 3b1d2a0 <GameCore::PSEUDOYIELD_DISTRICT-0xe3490>
    0x212399c: cmp    DWORD PTR [rax],r12d
    0x212399f: jne    21239ee
    0x21239a1: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21239a6: mov    rbx,rax
    0x21239a9: mov    rdi,QWORD PTR [r15+0x98]
    0x21239b0: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21239b5: mov    rdi,rbx
    0x21239b8: mov    esi,eax
    0x21239ba: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21239bf: mov    rdi,rax
    0x21239c2: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21239c7: xorps  xmm0,xmm0
    0x21239ca: cvtsi2ss xmm0,eax
    0x21239ce: mulss  xmm0,DWORD PTR [rip+0xcd897e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21239d6: lea    rbx,[rsp+0x8]
    0x21239db: mov    rdi,rbx
    0x21239de: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21239e3: mov    rdi,r14
    0x21239e6: mov    rsi,rbx
    0x21239e9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21239ee: mov    rax,r14
    0x21239f1: add    rsp,0x48
    0x21239f5: pop    rbx
    0x21239f6: pop    r12
    0x21239f8: pop    r13
    0x21239fa: pop    r14
    0x21239fc: pop    r15
    0x21239fe: pop    rbp
    0x21239ff: ret
    */
    throw "TODO: reconstruct 0x2123840";
}
// XP2 pending 0x2123a00
GameCore::FixedPoint GameCore::AI::GrandStrategic::YieldBonus(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2123a00: push   rbp
    0x2123a01: push   r15
    0x2123a03: push   r14
    0x2123a05: push   r13
    0x2123a07: push   r12
    0x2123a09: push   rbx
    0x2123a0a: sub    rsp,0x38
    0x2123a0e: mov    rbx,rsi
    0x2123a11: mov    r14,rdi
    0x2123a14: lea    rdi,[rbx+0x490]
    0x2123a1b: movsxd r15,edx
    0x2123a1e: mov    rsi,r15
    0x2123a21: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2123a26: mov    r12,rax
    0x2123a29: lea    rsi,[rbx+0x290]
    0x2123a30: lea    r13,[rsp+0x30]
    0x2123a35: mov    rdi,r13
    0x2123a38: mov    edx,r15d
    0x2123a3b: call   1f4caa0 <GameCore::AI::VictoryStrategy::YieldBonus(GameCore::YieldTypes) const@plt>
    0x2123a40: lea    rbp,[rsp+0x28]
    0x2123a45: mov    rdi,rbp
    0x2123a48: mov    rsi,r12
    0x2123a4b: mov    rdx,r13
    0x2123a4e: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2123a53: lea    rdi,[rbx+0x398]
    0x2123a5a: mov    esi,r15d
    0x2123a5d: call   1e30900 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x2123a62: lea    r12,[rsp+0x20]
    0x2123a67: mov    rdi,r12
    0x2123a6a: mov    rsi,rbp
    0x2123a6d: mov    rdx,rax
    0x2123a70: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2123a75: mov    rdi,QWORD PTR [rbx+0x98]
    0x2123a7c: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2123a81: lea    rbp,[rsp+0x18]
    0x2123a86: mov    rdi,rbp
    0x2123a89: mov    rsi,rax
    0x2123a8c: mov    edx,r15d
    0x2123a8f: call   1ed5550 <GameCore::AI::Economic::YieldBonus(GameCore::YieldTypes) const@plt>
    0x2123a94: lea    r13,[rsp+0x10]
    0x2123a99: mov    rdi,r13
    0x2123a9c: mov    rsi,r12
    0x2123a9f: mov    rdx,rbp
    0x2123aa2: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2123aa7: mov    rdi,QWORD PTR [rbx+0x98]
    0x2123aae: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x2123ab3: lea    rbx,[rsp+0x8]
    0x2123ab8: mov    rdi,rbx
    0x2123abb: mov    rsi,rax
    0x2123abe: mov    edx,r15d
    0x2123ac1: call   1eb0ef0 <GameCore::AI::Religious::YieldBonus(GameCore::YieldTypes) const@plt>
    0x2123ac6: mov    rdi,r14
    0x2123ac9: mov    rsi,r13
    0x2123acc: mov    rdx,rbx
    0x2123acf: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2123ad4: mov    rax,r14
    0x2123ad7: add    rsp,0x38
    0x2123adb: pop    rbx
    0x2123adc: pop    r12
    0x2123ade: pop    r13
    0x2123ae0: pop    r14
    0x2123ae2: pop    r15
    0x2123ae4: pop    rbp
    0x2123ae5: ret
    */
    throw "TODO: reconstruct 0x2123a00";
}
// XP2 pending 0x2123af0
GameCore::FixedPoint GameCore::AI::GrandStrategic::GetPlayerDiscount() const {
    /* XP2 assembly
    0x2123af0: push   rbx
    0x2123af1: mov    rbx,rdi
    0x2123af4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2123af9: mov    rdi,rax
    0x2123afc: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2123b01: mov    rdi,rbx
    0x2123b04: mov    rsi,rax
    0x2123b07: call   1f8f040 <GameCore::AI::GlobalAi::GetDefaultAiDiscount() const@plt>
    0x2123b0c: mov    rax,rbx
    0x2123b0f: pop    rbx
    0x2123b10: ret
    */
    throw "TODO: reconstruct 0x2123af0";
}
// XP2 pending 0x213cd50
const GameCore::IdList & GameCore::AI::GrandStrategic::GetPrimaryRegions() const {
    /* XP2 assembly
    0x213cd50: lea    rax,[rdi+0x1d0]
    0x213cd57: ret
    */
    throw "TODO: reconstruct 0x213cd50";
}
// XP2 pending 0x213cd60
const GameCore::IdList & GameCore::AI::GrandStrategic::GetSecondaryRegions() const {
    /* XP2 assembly
    0x213cd60: lea    rax,[rdi+0x1f8]
    0x213cd67: ret
    */
    throw "TODO: reconstruct 0x213cd60";
}
// XP2 pending 0x213cd70
const GameCore::IdList & GameCore::AI::GrandStrategic::GetTertiaryRegions() const {
    /* XP2 assembly
    0x213cd70: lea    rax,[rdi+0x220]
    0x213cd77: ret
    */
    throw "TODO: reconstruct 0x213cd70";
}
// XP2 pending 0x2123b20
void GameCore::AI::GrandStrategic::CreateTertiaryRegions(const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<unsigned int> > & knownRegions) {
    /* XP2 assembly
    0x2123b20: push   r15
    0x2123b22: push   r14
    0x2123b24: push   r12
    0x2123b26: push   rbx
    0x2123b27: push   rax
    0x2123b28: mov    rbx,rsi
    0x2123b2b: mov    r14,rdi
    0x2123b2e: add    r14,0x210
    0x2123b35: mov    rdi,r14
    0x2123b38: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2123b3d: mov    rdi,rax
    0x2123b40: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123b45: mov    rdi,rbx
    0x2123b48: call   1ef8620 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<unsigned int, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<unsigned int>, false> >::begin() const@plt>
    0x2123b4d: mov    r12,rax
    0x2123b50: mov    rdi,rbx
    0x2123b53: call   1effcb0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<unsigned int, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<unsigned int>, false> >::end() const@plt>
    0x2123b58: mov    r15,rax
    0x2123b5b: cmp    r15,r12
    0x2123b5e: je     2123b94
    0x2123b60: mov    rbx,r12
    0x2123b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123b70: add    rbx,0x10
    0x2123b74: mov    rdi,r14
    0x2123b77: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2123b7c: mov    rdi,rax
    0x2123b7f: mov    rsi,rbx
    0x2123b82: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x2123b87: mov    r12,QWORD PTR [r12+0x8]
    0x2123b8c: mov    rbx,r12
    0x2123b8f: cmp    r15,r12
    0x2123b92: jne    2123b70
    0x2123b94: add    rsp,0x8
    0x2123b98: pop    rbx
    0x2123b99: pop    r12
    0x2123b9b: pop    r14
    0x2123b9d: pop    r15
    0x2123b9f: ret
    */
    throw "TODO: reconstruct 0x2123b20";
}
// XP2 pending 0x200dc10
int GameCore::AI::GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x200dc10: push   rax
    0x200dc11: add    rdi,0x400
    0x200dc18: movsxd rsi,esi
    0x200dc1b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x200dc20: mov    eax,DWORD PTR [rax]
    0x200dc22: pop    rcx
    0x200dc23: ret
    */
    throw "TODO: reconstruct 0x200dc10";
}
// XP2 pending 0x21de290
bool GameCore::AI::GrandStrategic::IsOnIsland() const {
    /* XP2 assembly
    0x21de290: mov    al,BYTE PTR [rdi+0x260]
    0x21de296: ret
    */
    throw "TODO: reconstruct 0x21de290";
}
// XP2 pending 0x2121790
bool GameCore::AI::GrandStrategic::IsPursuingStrategy(int iStrategyIndex) const {
    /* XP2 assembly
    0x2121790: add    rdi,0x290
    0x2121797: jmp    1f4a710 <GameCore::AI::VictoryStrategy::IsPursuingStrategy(int) const@plt>
    */
    throw "TODO: reconstruct 0x2121790";
}
// XP2 pending 0x21217a0
void GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x21217a0: push   rbp
    0x21217a1: push   r15
    0x21217a3: push   r14
    0x21217a5: push   r13
    0x21217a7: push   r12
    0x21217a9: push   rbx
    0x21217aa: sub    rsp,0x228
    0x21217b1: mov    QWORD PTR [rsp+0x8],rdi
    0x21217b6: cmp    DWORD PTR [rdi+0xb0],esi
    0x21217bc: jne    2122a93
    0x21217c2: test   dl,dl
    0x21217c4: je     2122a93
    0x21217ca: mov    rax,QWORD PTR [rsp+0x8]
    0x21217cf: lea    rdi,[rax+0xf8]
    0x21217d6: mov    QWORD PTR [rsp+0xa0],rdi
    0x21217de: call   1e970b0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21217e3: test   eax,eax
    0x21217e5: jne    21219ea
    0x21217eb: mov    rax,QWORD PTR [rsp+0x8]
    0x21217f0: lea    r14,[rax+0xe8]
    0x21217f7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21217fc: mov    rbp,rax
    0x21217ff: mov    rax,QWORD PTR [rbp+0x0]
    0x2121803: mov    rdi,rbp
    0x2121806: call   QWORD PTR [rax+0x110]
    0x212180c: mov    rbx,rax
    0x212180f: mov    QWORD PTR [rsp+0x30],r14
    0x2121814: mov    rdi,r14
    0x2121817: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212181c: mov    r15,rax
    0x212181f: mov    rdi,rbx
    0x2121822: call   1e29bf0 <GameCore::Map::Region::Container::GetCount() const@plt>
    0x2121827: movsxd rsi,eax
    0x212182a: mov    rdi,r15
    0x212182d: call   1ebb120 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2121832: mov    rdi,rbx
    0x2121835: call   1f9b720 <GameCore::Map::Region::Container::begin() const@plt>
    0x212183a: mov    QWORD PTR [rsp+0xd8],rax
    0x2121842: mov    rdi,rbx
    0x2121845: call   1e261a0 <GameCore::Map::Region::Container::end() const@plt>
    0x212184a: mov    QWORD PTR [rsp+0x70],rax
    0x212184f: lea    rdi,[rsp+0xd8]
    0x2121857: lea    rsi,[rsp+0x70]
    0x212185c: call   1f19730 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121861: test   al,al
    0x2121863: je     212197e
    0x2121869: lea    rbx,[rsp+0xd8]
    0x2121871: lea    r14,[rsp+0x70]
    0x2121876: lea    r13,[rsp+0x1c0]
    0x212187e: xchg   ax,ax
    0x2121880: mov    rdi,rbx
    0x2121883: call   1e5d6c0 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2121888: mov    r15,rax
    0x212188b: mov    rax,QWORD PTR [rbp+0x0]
    0x212188f: mov    rdi,rbp
    0x2121892: call   QWORD PTR [rax+0xe0]
    0x2121898: mov    r12,rax
    0x212189b: mov    rdi,r15
    0x212189e: call   1ea7e10 <GameCore::Map::Region::Instance::GetArea() const@plt>
    0x21218a3: mov    rdi,r12
    0x21218a6: mov    esi,eax
    0x21218a8: call   1f1dbb0 <GameCore::Map::Area::Container::Get(int) const@plt>
    0x21218ad: test   rax,rax
    0x21218b0: je     2121963
    0x21218b6: mov    rdi,r15
    0x21218b9: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21218be: test   eax,eax
    0x21218c0: jle    2121963
    0x21218c6: mov    r14,rbx
    0x21218c9: mov    rbx,QWORD PTR [rsp+0x30]
    0x21218ce: mov    rdi,rbx
    0x21218d1: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21218d6: mov    rdi,rax
    0x21218d9: call   1e07cf0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x21218de: mov    rdi,rbx
    0x21218e1: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21218e6: mov    rdi,rax
    0x21218e9: call   1f45070 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21218ee: mov    QWORD PTR [rsp+0x28],rax
    0x21218f3: mov    r12,r13
    0x21218f6: mov    r13,QWORD PTR [rsp+0x8]
    0x21218fb: mov    rdi,QWORD PTR [r13+0x98]
    0x2121902: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2121907: mov    DWORD PTR [rsp+0x48],eax
    0x212190b: mov    rdi,r15
    0x212190e: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2121913: mov    r15d,eax
    0x2121916: lea    rbx,[rsp+0x1f0]
    0x212191e: mov    rdi,rbx
    0x2121921: mov    rsi,r13
    0x2121924: mov    r13,r12
    0x2121927: call   2122b20 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function<GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_13, void>(GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_13)>
    0x212192c: mov    rdi,r13
    0x212192f: call   2122b40 <std::__1::function<void (GameCore::AI::PlotEvaluation&)>::function<GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_14, void>(GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_14)>
    0x2121934: mov    rdi,QWORD PTR [rsp+0x28]
    0x2121939: mov    esi,DWORD PTR [rsp+0x48]
    0x212193d: mov    edx,r15d
    0x2121940: mov    rcx,rbx
    0x2121943: mov    r8,r13
    0x2121946: call   1fb67f0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Initialize(GameCore::PlayerTypes, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>, std::__1::function<void (GameCore::AI::PlotEvaluation&)>)@plt>
    0x212194b: mov    rdi,r13
    0x212194e: call   1e0a360 <std::__1::function<void (GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2121953: mov    rdi,rbx
    0x2121956: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x212195b: mov    rbx,r14
    0x212195e: lea    r14,[rsp+0x70]
    0x2121963: mov    rdi,rbx
    0x2121966: call   1f54990 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x212196b: mov    rdi,rbx
    0x212196e: mov    rsi,r14
    0x2121971: call   1f19730 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121976: test   al,al
    0x2121978: jne    2121880
    0x212197e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2121983: mov    rdi,rax
    0x2121986: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x212198b: mov    r15,rax
    0x212198e: mov    rdi,QWORD PTR [rsp+0x30]
    0x2121993: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2121998: mov    rbx,rax
    0x212199b: mov    rdi,rbx
    0x212199e: call   1e3d920 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21219a3: mov    rbp,rax
    0x21219a6: mov    rdi,rbx
    0x21219a9: call   1ef2d10 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21219ae: mov    rbx,rax
    0x21219b1: cmp    rbp,rbx
    0x21219b4: je     21219da
    0x21219b6: lea    r14,[rip+0xd067ed]        # 2e281aa <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x36a>
    0x21219bd: nop    DWORD PTR [rax]
    0x21219c0: mov    rdi,r15
    0x21219c3: mov    rsi,rbp
    0x21219c6: mov    rdx,r14
    0x21219c9: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x21219ce: add    rbp,0x160
    0x21219d5: cmp    rbx,rbp
    0x21219d8: jne    21219c0
    0x21219da: mov    rdi,r15
    0x21219dd: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x21219e2: mov    rdi,r15
    0x21219e5: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x21219ea: mov    r15,QWORD PTR [rsp+0x8]
    0x21219ef: lea    rbp,[r15+0x110]
    0x21219f6: mov    rdi,rbp
    0x21219f9: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21219fe: mov    rbx,rax
    0x2121a01: lea    r12,[r15+0x3e8]
    0x2121a08: mov    rax,QWORD PTR [rip+0x19f9bd1]        # 3b1b5e0 <GameCore::AI::SETTLEMENT_MIN_VALUE_NEEDED-0xe51f8>
    0x2121a0f: movsxd rsi,DWORD PTR [rax]
    0x2121a12: mov    rdi,r12
    0x2121a15: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2121a1a: mov    esi,DWORD PTR [rax]
    0x2121a1c: mov    rdi,rbx
    0x2121a1f: call   1e49680 <GameCore::AI::CityPlanner::SetBaseExpansionScore(int)@plt>
    0x2121a24: mov    rdi,rbp
    0x2121a27: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2121a2c: mov    rbx,rax
    0x2121a2f: mov    rax,QWORD PTR [rip+0x19eacc2]        # 3b0c6f8 <GameCore::AI::SETTLEMENT_DECAY_TURNS-0xf40e8>
    0x2121a36: movsxd rsi,DWORD PTR [rax]
    0x2121a39: mov    rdi,r12
    0x2121a3c: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2121a41: mov    ebp,DWORD PTR [rax]
    0x2121a43: mov    rax,QWORD PTR [rip+0x19ed96e]        # 3b0f3b8 <GameCore::AI::SETTLEMENT_DECAY_AMOUNT-0xf142c>
    0x2121a4a: movsxd rsi,DWORD PTR [rax]
    0x2121a4d: mov    rdi,r12
    0x2121a50: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2121a55: mov    edx,DWORD PTR [rax]
    0x2121a57: mov    rdi,rbx
    0x2121a5a: mov    esi,ebp
    0x2121a5c: call   1eec010 <GameCore::AI::CityPlanner::DoTurnActivate(int, int)@plt>
    0x2121a61: lea    rdi,[r15+0x280]
    0x2121a68: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2121a6d: mov    rdi,rax
    0x2121a70: call   1e073f0 <GameCore::AI::VictoryStrategy::DoTurnActivate()@plt>
    0x2121a75: lea    rbx,[rsp+0x70]
    0x2121a7a: mov    rdi,rbx
    0x2121a7d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2121a82: lea    rbp,[rsp+0x1b8]
    0x2121a8a: mov    rdi,rbp
    0x2121a8d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2121a92: mov    rdi,r15
    0x2121a95: mov    rsi,rbx
    0x2121a98: mov    rdx,rbp
    0x2121a9b: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x2121aa0: mov    r14d,eax
    0x2121aa3: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2121aa8: mov    rbx,rax
    0x2121aab: mov    rdi,QWORD PTR [r15+0x98]
    0x2121ab2: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2121ab7: mov    rdi,rbx
    0x2121aba: mov    esi,eax
    0x2121abc: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x2121ac1: test   rax,rax
    0x2121ac4: je     2121ae4
    0x2121ac6: mov    rdi,rax
    0x2121ac9: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2121ace: cvtsi2ss xmm0,eax
    0x2121ad2: mulss  xmm0,DWORD PTR [rip+0xcda87a]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2121ada: addss  xmm0,DWORD PTR [rip+0xcd918a]        # 2dfac6c <_fini+0xc98>
    0x2121ae2: jmp    2121aec
    0x2121ae4: movss  xmm0,DWORD PTR [rip+0xcd9180]        # 2dfac6c <_fini+0xc98>
    0x2121aec: lea    rdi,[rsp+0x50]
    0x2121af1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2121af6: mov    rax,QWORD PTR [rip+0x19fd1c3]        # 3b1ecc0 <GameCore::AI::SETTLEMENT_CITY_MINIMUM_VALUE-0xe1b28>
    0x2121afd: movsxd rsi,DWORD PTR [rax]
    0x2121b00: mov    rdi,r12
    0x2121b03: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2121b08: mov    esi,DWORD PTR [rax]
    0x2121b0a: lea    r15,[rsp+0x40]
    0x2121b0f: mov    rdi,r15
    0x2121b12: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121b17: mov    rax,QWORD PTR [rip+0x19f9fa2]        # 3b1bac0 <GameCore::AI::SETTLEMENT_CITY_VALUE_MULTIPLIER-0xe4d2c>
    0x2121b1e: movsxd rsi,DWORD PTR [rax]
    0x2121b21: mov    rdi,r12
    0x2121b24: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2121b29: mov    r12d,DWORD PTR [rax]
    0x2121b2c: lea    rdi,[rsp+0x68]
    0x2121b31: xor    esi,esi
    0x2121b33: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121b38: mov    rax,QWORD PTR [rsp+0x8]
    0x2121b3d: lea    rdi,[rax+0x120]
    0x2121b44: call   1f24e70 <GameCore::AI::CityPlanner::GetExpansionScore() const@plt>
    0x2121b49: cmp    r14d,eax
    0x2121b4c: jl     2121e0c
    0x2121b52: mov    rax,QWORD PTR [rsp+0x8]
    0x2121b57: mov    rdi,QWORD PTR [rax+0x98]
    0x2121b5e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2121b63: test   al,al
    0x2121b65: jne    2121e0c
    0x2121b6b: lea    rdi,[rsp+0xd8]
    0x2121b73: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x2121b78: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2121b7d: mov    rbp,rax
    0x2121b80: mov    rdi,rbp
    0x2121b83: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2121b88: mov    rbx,rax
    0x2121b8b: mov    rdi,rbp
    0x2121b8e: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2121b93: mov    rbp,rax
    0x2121b96: cmp    rbx,rbp
    0x2121b99: je     2121c80
    0x2121b9f: nop
    0x2121ba0: mov    rdi,QWORD PTR [rbx]
    0x2121ba3: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x2121ba8: test   al,al
    0x2121baa: jne    2121bba
    0x2121bac: add    rbx,0x8
    0x2121bb0: cmp    rbp,rbx
    0x2121bb3: jne    2121ba0
    0x2121bb5: jmp    2121c80
    0x2121bba: mov    rdi,QWORD PTR [rbx]
    0x2121bbd: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2121bc2: mov    ebp,eax
    0x2121bc4: cmp    ebp,0xffffffff
    0x2121bc7: je     2121c80
    0x2121bcd: mov    rax,QWORD PTR [rsp+0x8]
    0x2121bd2: mov    rdi,QWORD PTR [rax+0x98]
    0x2121bd9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2121bde: mov    rbx,rax
    0x2121be1: mov    rdi,rbx
    0x2121be4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2121be9: mov    QWORD PTR [rsp+0x10],rax
    0x2121bee: mov    rdi,rbx
    0x2121bf1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2121bf6: mov    QWORD PTR [rsp+0x18],rax
    0x2121bfb: lea    rdi,[rsp+0x10]
    0x2121c00: lea    rsi,[rsp+0x18]
    0x2121c05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121c0a: test   al,al
    0x2121c0c: je     2121c6a
    0x2121c0e: lea    r13,[rsp+0x10]
    0x2121c13: lea    rbx,[rsp+0x20]
    0x2121c18: mov    rdi,r13
    0x2121c1b: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2121c20: mov    rdi,rax
    0x2121c23: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2121c28: mov    rdi,rbx
    0x2121c2b: mov    rsi,rax
    0x2121c2e: mov    edx,ebp
    0x2121c30: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x2121c35: mov    rdi,r15
    0x2121c38: mov    rsi,rbx
    0x2121c3b: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2121c40: test   al,al
    0x2121c42: mov    rsi,r15
    0x2121c45: cmovne rsi,rbx
    0x2121c49: mov    rdi,r15
    0x2121c4c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2121c51: mov    rdi,r13
    0x2121c54: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2121c59: mov    rdi,r13
    0x2121c5c: lea    rsi,[rsp+0x18]
    0x2121c61: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121c66: test   al,al
    0x2121c68: jne    2121c18
    0x2121c6a: lea    rdi,[rsp+0x10]
    0x2121c6f: lea    rsi,[rsp+0x50]
    0x2121c74: lea    rdx,[rsp+0x40]
    0x2121c79: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2121c7e: jmp    2121cb6
    0x2121c80: mov    ebx,r12d
    0x2121c83: imul   ebx,r14d
    0x2121c87: lea    rdi,[rsp+0x40]
    0x2121c8c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2121c91: cmp    ebx,eax
    0x2121c93: cmovl  ebx,eax
    0x2121c96: lea    rdi,[rsp+0x18]
    0x2121c9b: mov    esi,ebx
    0x2121c9d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121ca2: lea    rdi,[rsp+0x10]
    0x2121ca7: lea    rsi,[rsp+0x50]
    0x2121cac: lea    rdx,[rsp+0x18]
    0x2121cb1: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2121cb6: lea    rdi,[rsp+0x10]
    0x2121cbb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2121cc0: mov    DWORD PTR [rsp+0xe0],eax
    0x2121cc7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2121ccc: mov    rdi,rax
    0x2121ccf: call   1efaf80 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_CITY() const@plt>
    0x2121cd4: lea    rdi,[rsp+0x90]
    0x2121cdc: mov    esi,eax
    0x2121cde: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121ce3: mov    rax,QWORD PTR [rip+0x19fe9ce]        # 3b206b8 <GameCore::PSEUDOYIELD_GOLDENAGE_POINT-0xe0014>
    0x2121cea: mov    edx,DWORD PTR [rax]
    0x2121cec: mov    rax,QWORD PTR [rsp+0x8]
    0x2121cf1: mov    rcx,QWORD PTR [rax+0x98]
    0x2121cf8: lea    rdi,[rsp+0x18]
    0x2121cfd: lea    rsi,[rsp+0x90]
    0x2121d05: mov    r8d,0xffffffff
    0x2121d0b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2121d10: lea    rdi,[rsp+0x10]
    0x2121d15: lea    rsi,[rsp+0x18]
    0x2121d1a: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2121d1f: lea    rdi,[rsp+0x10]
    0x2121d24: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2121d29: imul   eax,eax,0xffffffce
    0x2121d2c: add    DWORD PTR [rsp+0xe0],eax
    0x2121d33: mov    rax,QWORD PTR [rsp+0x8]
    0x2121d38: mov    rdi,QWORD PTR [rax+0x98]
    0x2121d3f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2121d44: lea    rdi,[rax+0x2b8]
    0x2121d4b: mov    rax,QWORD PTR [rip+0x19f88ee]        # 3b1a640 <GameCore::AI::AI_EVENT_DESIRE_SETTLE-0xe614c>
    0x2121d52: mov    esi,DWORD PTR [rax]
    0x2121d54: lea    rdx,[rsp+0xd8]
    0x2121d5c: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x2121d61: lea    rbx,[rsp+0x18]
    0x2121d66: mov    esi,0x1
    0x2121d6b: mov    rdi,rbx
    0x2121d6e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121d73: mov    rdi,r15
    0x2121d76: mov    rsi,rbx
    0x2121d79: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2121d7e: test   al,al
    0x2121d80: cmovne r15,rbx
    0x2121d84: lea    rdi,[rsp+0x10]
    0x2121d89: lea    rsi,[rsp+0x50]
    0x2121d8e: mov    rdx,r15
    0x2121d91: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2121d96: lea    rdi,[rsp+0x40]
    0x2121d9b: lea    rsi,[rsp+0x10]
    0x2121da0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2121da5: lea    rdi,[rsp+0x88]
    0x2121dad: mov    esi,r14d
    0x2121db0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121db5: lea    rbx,[rsp+0x10]
    0x2121dba: lea    rsi,[rsp+0x88]
    0x2121dc2: lea    rdx,[rsp+0x40]
    0x2121dc7: mov    rdi,rbx
    0x2121dca: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2121dcf: lea    rbp,[rsp+0x18]
    0x2121dd4: mov    esi,0x1
    0x2121dd9: mov    rdi,rbp
    0x2121ddc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121de1: mov    rdi,rbx
    0x2121de4: mov    rsi,rbp
    0x2121de7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2121dec: test   al,al
    0x2121dee: cmovne rbx,rbp
    0x2121df2: lea    rdi,[rsp+0x68]
    0x2121df7: mov    rsi,rbx
    0x2121dfa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2121dff: lea    rdi,[rsp+0xd8]
    0x2121e07: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2121e0c: lea    rbp,[rsp+0x10]
    0x2121e11: mov    rdi,rbp
    0x2121e14: mov    esi,r12d
    0x2121e17: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2121e1c: lea    rbx,[rsp+0xd8]
    0x2121e24: lea    rsi,[rsp+0x68]
    0x2121e29: mov    rdi,rbx
    0x2121e2c: mov    rdx,rbp
    0x2121e2f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2121e34: mov    rbp,QWORD PTR [rsp+0x8]
    0x2121e39: lea    rdi,[rbp+0x450]
    0x2121e40: mov    rax,QWORD PTR [rip+0x19ffe09]        # 3b21c50 <GameCore::PSEUDOYIELD_UNIT_SETTLER-0xdead0>
    0x2121e47: mov    esi,DWORD PTR [rax]
    0x2121e49: mov    QWORD PTR [rsp+0x48],rdi
    0x2121e4e: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2121e53: mov    rdi,rax
    0x2121e56: mov    rsi,rbx
    0x2121e59: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2121e5e: mov    rdi,QWORD PTR [rbp+0x98]
    0x2121e65: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2121e6a: test   al,al
    0x2121e6c: jne    2121fdb
    0x2121e72: mov    rax,QWORD PTR [rsp+0x8]
    0x2121e77: mov    rdi,QWORD PTR [rax+0x98]
    0x2121e7e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2121e83: mov    rbx,rax
    0x2121e86: mov    rdi,rbx
    0x2121e89: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2121e8e: mov    QWORD PTR [rsp+0x10],rax
    0x2121e93: mov    rdi,rbx
    0x2121e96: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2121e9b: mov    QWORD PTR [rsp+0x18],rax
    0x2121ea0: lea    rdi,[rsp+0x10]
    0x2121ea5: lea    rsi,[rsp+0x18]
    0x2121eaa: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121eaf: test   al,al
    0x2121eb1: je     2121fdb
    0x2121eb7: lea    r14,[rsp+0x170]
    0x2121ebf: lea    rbp,[rsp+0x10]
    0x2121ec4: lea    r12,[rsp+0xd8]
    0x2121ecc: lea    r15,[rsp+0x20]
    0x2121ed1: lea    r13,[rsp+0x18]
    0x2121ed6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2121ee0: mov    rdi,rbp
    0x2121ee3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2121ee8: mov    rbx,rax
    0x2121eeb: mov    rdi,rbx
    0x2121eee: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2121ef3: mov    rdi,rax
    0x2121ef6: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x2121efb: test   al,al
    0x2121efd: je     2121fc0
    0x2121f03: mov    rdi,rbx
    0x2121f06: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x2121f0b: cmp    eax,0xffffffff
    0x2121f0e: jne    2121fc0
    0x2121f14: mov    rdi,r12
    0x2121f17: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x2121f1c: mov    rdi,rbx
    0x2121f1f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2121f24: mov    DWORD PTR [rsp+0x20],eax
    0x2121f28: mov    rdi,r14
    0x2121f2b: mov    rsi,r15
    0x2121f2e: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2121f33: mov    rdi,rbx
    0x2121f36: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2121f3b: mov    rdi,rax
    0x2121f3e: call   1f49300 <GameCore::Unit::GreatPerson::HasPassiveEffect() const@plt>
    0x2121f43: test   al,al
    0x2121f45: je     2121f86
    0x2121f47: mov    rdi,rbx
    0x2121f4a: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2121f4f: mov    rdi,rax
    0x2121f52: call   1ee1c70 <GameCore::Unit::GreatPerson::GetGreatPersonEra() const@plt>
    0x2121f57: cmp    eax,0xffffffff
    0x2121f5a: je     2121f86
    0x2121f5c: mov    rdi,rbx
    0x2121f5f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2121f64: mov    rdi,rax
    0x2121f67: call   1ede7c0 <GameCore::Unit::GreatPerson::GetGreatPersonEraChronologyIndex() const@plt>
    0x2121f6c: mov    ebx,eax
    0x2121f6e: mov    rax,QWORD PTR [rsp+0x8]
    0x2121f73: mov    rdi,QWORD PTR [rax+0x98]
    0x2121f7a: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2121f7f: add    ebx,0x1
    0x2121f82: cmp    ebx,eax
    0x2121f84: jge    2121faf
    0x2121f86: mov    rax,QWORD PTR [rsp+0x8]
    0x2121f8b: mov    rdi,QWORD PTR [rax+0x98]
    0x2121f92: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2121f97: lea    rdi,[rax+0x2b8]
    0x2121f9e: mov    rax,QWORD PTR [rip+0x19fe233]        # 3b201d8 <GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON-0xe05b8>
    0x2121fa5: mov    esi,DWORD PTR [rax]
    0x2121fa7: mov    rdx,r12
    0x2121faa: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x2121faf: mov    rdi,r12
    0x2121fb2: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2121fb7: nop    WORD PTR [rax+rax*1+0x0]
    0x2121fc0: mov    rdi,rbp
    0x2121fc3: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2121fc8: mov    rdi,rbp
    0x2121fcb: mov    rsi,r13
    0x2121fce: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2121fd3: test   al,al
    0x2121fd5: jne    2121ee0
    0x2121fdb: mov    rax,QWORD PTR [rsp+0x8]
    0x2121fe0: cmp    BYTE PTR [rax+0x278],0x0
    0x2121fe7: je     2122012
    0x2121fe9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2121fee: lea    rbx,[rdi+0x268]
    0x2121ff5: call   1f40b00 <GameCore::AI::GrandStrategic::CommemorateEraChange()@plt>
    0x2121ffa: mov    BYTE PTR [rsp+0xd8],0x0
    0x2122002: lea    rsi,[rsp+0xd8]
    0x212200a: mov    rdi,rbx
    0x212200d: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x2122012: mov    rax,QWORD PTR [rsp+0x8]
    0x2122017: lea    rdi,[rax+0x388]
    0x212201e: mov    QWORD PTR [rsp+0x78],rdi
    0x2122023: call   1f04b00 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2122028: mov    rbx,rax
    0x212202b: lea    rbp,[rsp+0xd8]
    0x2122033: xor    esi,esi
    0x2122035: mov    rdi,rbp
    0x2122038: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x212203d: mov    rdi,rbx
    0x2122040: mov    rsi,rbp
    0x2122043: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x2122048: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x212204d: mov    rbx,rax
    0x2122050: mov    rdi,rbx
    0x2122053: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x2122058: mov    rbp,rax
    0x212205b: mov    rdi,rbx
    0x212205e: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x2122063: mov    r15,rax
    0x2122066: cmp    rbp,r15
    0x2122069: je     2122467
    0x212206f: mov    rax,QWORD PTR [rsp+0x8]
    0x2122074: lea    r12,[rax+0x470]
    0x212207b: mov    QWORD PTR [rsp+0x58],r15
    0x2122080: mov    QWORD PTR [rsp+0x80],r12
    0x2122088: nop    DWORD PTR [rax+rax*1+0x0]
    0x2122090: mov    rdi,QWORD PTR [rbp+0x0]
    0x2122094: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2122099: mov    r14d,eax
    0x212209c: mov    rdi,r12
    0x212209f: mov    esi,r14d
    0x21220a2: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21220a7: mov    rbx,rax
    0x21220aa: xor    esi,esi
    0x21220ac: lea    r13,[rsp+0xd8]
    0x21220b4: mov    rdi,r13
    0x21220b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21220bc: mov    rdi,rbx
    0x21220bf: mov    rsi,r13
    0x21220c2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21220c7: test   al,al
    0x21220c9: je     212245a
    0x21220cf: mov    QWORD PTR [rsp+0x30],rbp
    0x21220d4: xor    r15d,r15d
    0x21220d7: xor    esi,esi
    0x21220d9: lea    rdi,[rsp+0xd8]
    0x21220e1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21220e6: xor    esi,esi
    0x21220e8: lea    rdi,[rsp+0x10]
    0x21220ed: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21220f2: mov    rax,QWORD PTR [rsp+0x8]
    0x21220f7: mov    rdi,QWORD PTR [rax+0x98]
    0x21220fe: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2122103: mov    ecx,0x1
    0x2122108: lea    rdi,[rsp+0x18]
    0x212210d: mov    rsi,rax
    0x2122110: mov    edx,r14d
    0x2122113: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2122118: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x212211d: mov    rdi,rax
    0x2122120: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2122125: mov    rbx,rax
    0x2122128: mov    rdi,rbx
    0x212212b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2122130: mov    r12,rax
    0x2122133: mov    rdi,rbx
    0x2122136: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x212213b: mov    QWORD PTR [rsp+0x28],rax
    0x2122140: cmp    r12,rax
    0x2122143: mov    ebp,r14d
    0x2122146: je     2122212
    0x212214c: xor    r15d,r15d
    0x212214f: nop
    0x2122150: mov    r14d,ebp
    0x2122153: mov    rbp,QWORD PTR [r12]
    0x2122157: mov    rax,QWORD PTR [rsp+0x8]
    0x212215c: mov    rdi,QWORD PTR [rax+0x98]
    0x2122163: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122168: mov    ebx,eax
    0x212216a: mov    rdi,rbp
    0x212216d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122172: cmp    ebx,eax
    0x2122174: je     21221a0
    0x2122176: mov    rax,QWORD PTR [rsp+0x8]
    0x212217b: mov    rdi,QWORD PTR [rax+0x98]
    0x2122182: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2122187: mov    rbx,rax
    0x212218a: mov    rdi,rbp
    0x212218d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122192: mov    rdi,rbx
    0x2122195: mov    esi,eax
    0x2122197: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x212219c: test   al,al
    0x212219e: je     2122200
    0x21221a0: add    r15d,0x1
    0x21221a4: mov    rdi,rbp
    0x21221a7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21221ac: mov    ecx,0x1
    0x21221b1: mov    r13d,r15d
    0x21221b4: lea    r15,[rsp+0x20]
    0x21221b9: mov    rdi,r15
    0x21221bc: mov    rsi,rax
    0x21221bf: mov    ebp,r14d
    0x21221c2: mov    edx,ebp
    0x21221c4: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x21221c9: lea    rdi,[rsp+0xd8]
    0x21221d1: mov    rsi,r15
    0x21221d4: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21221d9: mov    rdi,r15
    0x21221dc: lea    rbx,[rsp+0x10]
    0x21221e1: mov    rsi,rbx
    0x21221e4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21221e9: test   al,al
    0x21221eb: mov    rsi,r15
    0x21221ee: mov    r15d,r13d
    0x21221f1: cmovne rsi,rbx
    0x21221f5: mov    rdi,rbx
    0x21221f8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21221fd: jmp    2122203
    0x21221ff: nop
    0x2122200: mov    ebp,r14d
    0x2122203: add    r12,0x8
    0x2122207: cmp    QWORD PTR [rsp+0x28],r12
    0x212220c: jne    2122150
    0x2122212: xor    esi,esi
    0x2122214: lea    r14,[rsp+0x20]
    0x2122219: mov    rdi,r14
    0x212221c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2122221: cmp    r15d,0x1
    0x2122225: jle    2122380
    0x212222b: mov    DWORD PTR [rsp+0x28],ebp
    0x212222f: lea    rbx,[rsp+0x60]
    0x2122234: mov    rdi,rbx
    0x2122237: mov    esi,r15d
    0x212223a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x212223f: lea    rdi,[rsp+0x38]
    0x2122244: lea    rsi,[rsp+0xd8]
    0x212224c: mov    rdx,rbx
    0x212224f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2122254: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2122259: mov    rdi,rax
    0x212225c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2122261: mov    rbx,rax
    0x2122264: mov    rdi,rbx
    0x2122267: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x212226c: mov    rbp,rax
    0x212226f: mov    rdi,rbx
    0x2122272: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2122277: mov    r12,rax
    0x212227a: cmp    rbp,r12
    0x212227d: je     2122346
    0x2122283: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2122290: mov    r13,QWORD PTR [rbp+0x0]
    0x2122294: mov    rax,QWORD PTR [rsp+0x8]
    0x2122299: mov    rdi,QWORD PTR [rax+0x98]
    0x21222a0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21222a5: mov    ebx,eax
    0x21222a7: mov    rdi,r13
    0x21222aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21222af: cmp    ebx,eax
    0x21222b1: je     21222dd
    0x21222b3: mov    rax,QWORD PTR [rsp+0x8]
    0x21222b8: mov    rdi,QWORD PTR [rax+0x98]
    0x21222bf: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21222c4: mov    rbx,rax
    0x21222c7: mov    rdi,r13
    0x21222ca: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21222cf: mov    rdi,rbx
    0x21222d2: mov    esi,eax
    0x21222d4: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x21222d9: test   al,al
    0x21222db: je     2122339
    0x21222dd: mov    rdi,r13
    0x21222e0: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21222e5: mov    ecx,0x1
    0x21222ea: lea    r13,[rsp+0xd0]
    0x21222f2: mov    rdi,r13
    0x21222f5: mov    rsi,rax
    0x21222f8: mov    edx,DWORD PTR [rsp+0x28]
    0x21222fc: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2122301: lea    rbx,[rsp+0x60]
    0x2122306: mov    rdi,rbx
    0x2122309: mov    rsi,r13
    0x212230c: lea    rdx,[rsp+0x38]
    0x2122311: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2122316: lea    r13,[rsp+0xc8]
    0x212231e: mov    rdi,r13
    0x2122321: mov    rsi,rbx
    0x2122324: mov    rdx,rbx
    0x2122327: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x212232c: lea    rdi,[rsp+0x20]
    0x2122331: mov    rsi,r13
    0x2122334: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2122339: add    rbp,0x8
    0x212233d: cmp    r12,rbp
    0x2122340: jne    2122290
    0x2122346: lea    r14,[rsp+0x20]
    0x212234b: mov    rdi,r14
    0x212234e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2122353: add    r15d,0xffffffff
    0x2122357: cvtsi2ss xmm1,r15d
    0x212235c: divss  xmm0,xmm1
    0x2122360: ucomiss xmm0,DWORD PTR [rip+0xcdb819]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x2122367: jb     212236f
    0x2122369: sqrtss xmm0,xmm0
    0x212236d: jmp    2122374
    0x212236f: call   1e66db0 <sqrtf@plt>
    0x2122374: mov    ebp,DWORD PTR [rsp+0x28]
    0x2122378: mov    rdi,r14
    0x212237b: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2122380: xor    esi,esi
    0x2122382: lea    rbx,[rsp+0x38]
    0x2122387: mov    rdi,rbx
    0x212238a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x212238f: mov    rdi,r14
    0x2122392: mov    rsi,rbx
    0x2122395: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x212239a: test   al,al
    0x212239c: mov    r12,QWORD PTR [rsp+0x80]
    0x21223a4: je     2122450
    0x21223aa: mov    r14d,ebp
    0x21223ad: lea    rdi,[rsp+0x18]
    0x21223b2: lea    rsi,[rsp+0x10]
    0x21223b7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21223bc: test   al,al
    0x21223be: mov    rbp,QWORD PTR [rsp+0x30]
    0x21223c3: mov    r15,QWORD PTR [rsp+0x58]
    0x21223c8: je     212245a
    0x21223ce: lea    rbx,[rsp+0xc0]
    0x21223d6: mov    rdi,rbx
    0x21223d9: lea    rsi,[rsp+0x10]
    0x21223de: lea    rdx,[rsp+0x18]
    0x21223e3: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x21223e8: mov    r13,r12
    0x21223eb: lea    r12,[rsp+0x38]
    0x21223f0: mov    rdi,r12
    0x21223f3: mov    rsi,rbx
    0x21223f6: lea    rdx,[rsp+0x20]
    0x21223fb: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2122400: mov    rdi,r13
    0x2122403: mov    r12d,r14d
    0x2122406: mov    esi,r12d
    0x2122409: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x212240e: lea    rbx,[rsp+0x60]
    0x2122413: mov    rdi,rbx
    0x2122416: mov    rsi,rax
    0x2122419: lea    rdx,[rsp+0x38]
    0x212241e: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2122423: mov    rdi,QWORD PTR [rsp+0x78]
    0x2122428: call   1f04b00 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212242d: mov    rdi,rax
    0x2122430: mov    esi,r12d
    0x2122433: mov    r12,r13
    0x2122436: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x212243b: mov    rdi,rax
    0x212243e: mov    rsi,rbx
    0x2122441: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2122446: jmp    212245a
    0x2122448: nop    DWORD PTR [rax+rax*1+0x0]
    0x2122450: mov    rbp,QWORD PTR [rsp+0x30]
    0x2122455: mov    r15,QWORD PTR [rsp+0x58]
    0x212245a: add    rbp,0x8
    0x212245e: cmp    rbp,r15
    0x2122461: jne    2122090
    0x2122467: mov    rax,QWORD PTR [rsp+0x8]
    0x212246c: cmp    BYTE PTR [rax+0x248],0x0
    0x2122473: je     2122487
    0x2122475: mov    rax,QWORD PTR [rsp+0x8]
    0x212247a: cmp    BYTE PTR [rax+0x260],0x0
    0x2122481: je     21225ed
    0x2122487: mov    rax,QWORD PTR [rsp+0x8]
    0x212248c: mov    rdi,QWORD PTR [rax+0x98]
    0x2122493: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2122498: mov    rdi,rax
    0x212249b: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21224a0: mov    rbx,rax
    0x21224a3: mov    rdi,rbx
    0x21224a6: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21224ab: mov    QWORD PTR [rsp+0xd8],rax
    0x21224b3: mov    rdi,rbx
    0x21224b6: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21224bb: mov    QWORD PTR [rsp+0x10],rax
    0x21224c0: lea    rdi,[rsp+0xd8]
    0x21224c8: lea    rsi,[rsp+0x10]
    0x21224cd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21224d2: test   al,al
    0x21224d4: je     21225ed
    0x21224da: mov    rax,QWORD PTR [rsp+0x8]
    0x21224df: lea    r13,[rax+0x238]
    0x21224e6: lea    rax,[rax+0x250]
    0x21224ed: mov    QWORD PTR [rsp+0x28],rax
    0x21224f2: lea    r14,[rsp+0xd8]
    0x21224fa: lea    rbx,[rsp+0x18]
    0x21224ff: lea    r12,[rsp+0x10]
    0x2122504: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2122510: mov    rdi,r14
    0x2122513: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2122518: mov    rdi,rax
    0x212251b: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2122520: mov    rdi,rax
    0x2122523: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x2122528: mov    rbp,rax
    0x212252b: mov    rax,QWORD PTR [rsp+0x8]
    0x2122530: mov    rdi,QWORD PTR [rax+0x98]
    0x2122537: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x212253c: mov    r15,rax
    0x212253f: mov    rdi,rbp
    0x2122542: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2122547: mov    rdi,r15
    0x212254a: mov    esi,eax
    0x212254c: call   1eb54f0 <GameCore::AI::Targets::GetAreaPercentRevealed(unsigned int) const@plt>
    0x2122551: ucomiss xmm0,DWORD PTR [rip+0xcd9dfc]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2122558: jbe    21225bc
    0x212255a: mov    BYTE PTR [rsp+0x18],0x1
    0x212255f: mov    rdi,r13
    0x2122562: mov    rsi,rbx
    0x2122565: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x212256a: mov    rdi,rbp
    0x212256d: call   1f62040 <GameCore::Map::Area::Instance::GetPlotCount() const@plt>
    0x2122572: mov    r15d,eax
    0x2122575: mov    rdi,rbp
    0x2122578: call   1ef1fd0 <GameCore::Map::Area::Instance::GetCoastalPlotCount() const@plt>
    0x212257d: mov    ebp,eax
    0x212257f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2122584: mov    rdi,rax
    0x2122587: call   1eb67d0 <GameCore::Game::GlobalParameters::AI_ISLAND_COAST_PERCENTAGE() const@plt>
    0x212258c: imul   eax,r15d
    0x2122590: cdqe
    0x2122592: imul   rax,rax,0x51eb851f
    0x2122599: mov    rcx,rax
    0x212259c: shr    rcx,0x3f
    0x21225a0: sar    rax,0x25
    0x21225a4: add    eax,ecx
    0x21225a6: cmp    ebp,eax
    0x21225a8: jl     21225d9
    0x21225aa: mov    BYTE PTR [rsp+0x18],0x1
    0x21225af: mov    rdi,QWORD PTR [rsp+0x28]
    0x21225b4: mov    rsi,rbx
    0x21225b7: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x21225bc: mov    rdi,r14
    0x21225bf: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21225c4: mov    rdi,r14
    0x21225c7: mov    rsi,r12
    0x21225ca: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21225cf: test   al,al
    0x21225d1: jne    2122510
    0x21225d7: jmp    21225ed
    0x21225d9: mov    BYTE PTR [rsp+0x18],0x0
    0x21225de: lea    rsi,[rsp+0x18]
    0x21225e3: mov    rdi,QWORD PTR [rsp+0x28]
    0x21225e8: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x21225ed: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x21225f2: mov    QWORD PTR [rsp+0x28],rax
    0x21225f7: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x21225fc: mov    rbx,rax
    0x21225ff: mov    rdi,rbx
    0x2122602: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x2122607: mov    rbp,rax
    0x212260a: mov    rdi,rbx
    0x212260d: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x2122612: mov    r14,rax
    0x2122615: cmp    rbp,r14
    0x2122618: je     2122948
    0x212261e: mov    rcx,QWORD PTR [rsp+0x8]
    0x2122623: lea    rax,[rcx+0x430]
    0x212262a: mov    QWORD PTR [rsp+0x30],rax
    0x212262f: lea    rax,[rcx+0x290]
    0x2122636: mov    QWORD PTR [rsp+0x98],rax
    0x212263e: lea    r15,[rsp+0xd8]
    0x2122646: lea    r12,[rsp+0xa8]
    0x212264e: mov    QWORD PTR [rsp+0x58],r14
    0x2122653: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2122660: mov    rdi,QWORD PTR [rbp+0x0]
    0x2122664: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x2122669: test   rax,rax
    0x212266c: je     212293b
    0x2122672: mov    rdi,QWORD PTR [rbp+0x0]
    0x2122676: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x212267b: mov    rdi,rax
    0x212267e: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x2122683: mov    ebx,eax
    0x2122685: mov    rdi,QWORD PTR [rbp+0x0]
    0x2122689: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x212268e: mov    r13d,eax
    0x2122691: mov    rdi,QWORD PTR [rsp+0x48]
    0x2122696: mov    esi,ebx
    0x2122698: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x212269d: xor    esi,esi
    0x212269f: mov    rdi,rax
    0x21226a2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21226a7: mov    rdi,QWORD PTR [rsp+0x28]
    0x21226ac: mov    esi,r13d
    0x21226af: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x21226b4: test   al,al
    0x21226b6: je     21228f0
    0x21226bc: mov    rsi,QWORD PTR [rbp+0x0]
    0x21226c0: mov    rdi,r15
    0x21226c3: call   1e9a630 <GameCore::Definition::GreatPersonClass::GetMaxPlayerInstances() const@plt>
    0x21226c8: mov    rdi,r15
    0x21226cb: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21226d0: test   al,al
    0x21226d2: je     2122726
    0x21226d4: mov    rax,QWORD PTR [rsp+0x8]
    0x21226d9: mov    rdi,QWORD PTR [rax+0x98]
    0x21226e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21226e5: mov    rdi,QWORD PTR [rsp+0x28]
    0x21226ea: mov    esi,r13d
    0x21226ed: mov    edx,eax
    0x21226ef: call   1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x21226f4: mov    r15d,eax
    0x21226f7: mov    rsi,QWORD PTR [rbp+0x0]
    0x21226fb: lea    r14,[rsp+0x10]
    0x2122700: mov    rdi,r14
    0x2122703: call   1e9a630 <GameCore::Definition::GreatPersonClass::GetMaxPlayerInstances() const@plt>
    0x2122708: mov    rdi,r14
    0x212270b: mov    r14,QWORD PTR [rsp+0x58]
    0x2122710: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2122715: cmp    r15d,DWORD PTR [rax]
    0x2122718: lea    r15,[rsp+0xd8]
    0x2122720: jge    21228f0
    0x2122726: mov    rdi,QWORD PTR [rsp+0x30]
    0x212272b: mov    esi,ebx
    0x212272d: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2122732: mov    r15,rax
    0x2122735: xor    esi,esi
    0x2122737: lea    rdi,[rsp+0xd8]
    0x212273f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2122744: mov    rdi,r15
    0x2122747: lea    r15,[rsp+0xd8]
    0x212274f: mov    rsi,r15
    0x2122752: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2122757: test   al,al
    0x2122759: mov    DWORD PTR [rsp+0x78],ebx
    0x212275d: jne    21227a0
    0x212275f: mov    edx,ebx
    0x2122761: lea    rbx,[rsp+0xb0]
    0x2122769: mov    rdi,rbx
    0x212276c: mov    rsi,QWORD PTR [rsp+0x98]
    0x2122774: call   1ea3d10 <GameCore::AI::VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x2122779: xor    esi,esi
    0x212277b: lea    r14,[rsp+0x10]
    0x2122780: mov    rdi,r14
    0x2122783: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2122788: mov    rdi,rbx
    0x212278b: mov    rsi,r14
    0x212278e: mov    r14,QWORD PTR [rsp+0x58]
    0x2122793: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2122798: test   al,al
    0x212279a: je     212293b
    0x21227a0: mov    QWORD PTR [rsp+0x80],rbp
    0x21227a8: mov    rax,QWORD PTR [rsp+0x8]
    0x21227ad: mov    rdi,QWORD PTR [rax+0x98]
    0x21227b4: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x21227b9: mov    rdi,r15
    0x21227bc: mov    rsi,rax
    0x21227bf: mov    edx,r13d
    0x21227c2: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x21227c7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21227cc: mov    rdi,rax
    0x21227cf: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21227d4: cdqe
    0x21227d6: imul   r14,rax,0x55555556
    0x21227dd: mov    rax,r14
    0x21227e0: shr    rax,0x3f
    0x21227e4: shr    r14,0x20
    0x21227e8: add    r14d,eax
    0x21227eb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21227f0: mov    rdi,rax
    0x21227f3: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21227f8: mov    ebp,r13d
    0x21227fb: mov    r13,rax
    0x21227fe: mov    rdi,r13
    0x2122801: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2122806: mov    rbx,r12
    0x2122809: mov    r12,r15
    0x212280c: mov    r15,rax
    0x212280f: mov    rdi,r13
    0x2122812: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2122817: mov    r13,rax
    0x212281a: cmp    r15,r13
    0x212281d: je     212284f
    0x212281f: nop
    0x2122820: mov    rdi,QWORD PTR [r15]
    0x2122823: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x2122828: mov    rdi,rbx
    0x212282b: mov    rsi,rax
    0x212282e: mov    edx,ebp
    0x2122830: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x2122835: mov    rdi,rbx
    0x2122838: mov    rsi,r12
    0x212283b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2122840: movzx  eax,al
    0x2122843: sub    r14d,eax
    0x2122846: add    r15,0x8
    0x212284a: cmp    r13,r15
    0x212284d: jne    2122820
    0x212284f: mov    r12,rbx
    0x2122852: test   r14d,r14d
    0x2122855: js     21228d5
    0x2122857: mov    rdi,QWORD PTR [rsp+0x30]
    0x212285c: mov    r13d,DWORD PTR [rsp+0x78]
    0x2122861: mov    esi,r13d
    0x2122864: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2122869: mov    rbx,rax
    0x212286c: lea    r15,[rsp+0x18]
    0x2122871: mov    rdi,r15
    0x2122874: mov    rsi,QWORD PTR [rsp+0x98]
    0x212287c: mov    edx,r13d
    0x212287f: call   1ea3d10 <GameCore::AI::VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes) const@plt>
    0x2122884: lea    r14,[rsp+0x10]
    0x2122889: mov    rdi,r14
    0x212288c: mov    rsi,rbx
    0x212288f: mov    rdx,r15
    0x2122892: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2122897: lea    r15,[rsp+0x20]
    0x212289c: mov    rdi,r15
    0x212289f: movss  xmm0,DWORD PTR [rip+0xce8529]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x21228a7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21228ac: mov    rdi,r14
    0x21228af: mov    rsi,r15
    0x21228b2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21228b7: test   al,al
    0x21228b9: cmovne r14,r15
    0x21228bd: mov    rdi,QWORD PTR [rsp+0x48]
    0x21228c2: mov    esi,r13d
    0x21228c5: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x21228ca: mov    rdi,rax
    0x21228cd: mov    rsi,r14
    0x21228d0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21228d5: mov    r14,QWORD PTR [rsp+0x58]
    0x21228da: lea    r15,[rsp+0xd8]
    0x21228e2: mov    rbp,QWORD PTR [rsp+0x80]
    0x21228ea: jmp    212293b
    0x21228ec: nop    DWORD PTR [rax+0x0]
    0x21228f0: mov    esi,0xffffffff
    0x21228f5: mov    r13d,ebx
    0x21228f8: lea    rbx,[rsp+0xb8]
    0x2122900: mov    rdi,rbx
    0x2122903: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2122908: mov    rdi,QWORD PTR [rsp+0x30]
    0x212290d: mov    esi,r13d
    0x2122910: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2122915: mov    rdi,r15
    0x2122918: mov    rsi,rbx
    0x212291b: mov    rdx,rax
    0x212291e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2122923: mov    rdi,QWORD PTR [rsp+0x48]
    0x2122928: mov    esi,r13d
    0x212292b: call   1e38660 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::operator[](int)@plt>
    0x2122930: mov    rdi,rax
    0x2122933: mov    rsi,r15
    0x2122936: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212293b: add    rbp,0x8
    0x212293f: cmp    rbp,r14
    0x2122942: jne    2122660
    0x2122948: lea    rdi,[rip+0xd056bb]        # 2e2800a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1ca>
    0x212294f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2122954: mov    ebx,eax
    0x2122956: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x212295b: mov    rcx,QWORD PTR [rax]
    0x212295e: mov    rdi,rax
    0x2122961: mov    esi,ebx
    0x2122963: call   QWORD PTR [rcx+0x38]
    0x2122966: test   eax,eax
    0x2122968: je     2122a93
    0x212296e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2122973: mov    rcx,QWORD PTR [rax]
    0x2122976: mov    rdi,rax
    0x2122979: mov    esi,ebx
    0x212297b: call   QWORD PTR [rcx+0x48]
    0x212297e: mov    rbx,rax
    0x2122981: test   rbx,rbx
    0x2122984: je     2122a93
    0x212298a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212298f: mov    rdi,rax
    0x2122992: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2122997: mov    DWORD PTR [rsp+0x48],eax
    0x212299b: lea    rdi,[rsp+0xd8]
    0x21229a3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21229a8: mov    r14,QWORD PTR [rsp+0xa0]
    0x21229b0: mov    rdi,r14
    0x21229b3: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21229b8: mov    rbp,rax
    0x21229bb: mov    rdi,r14
    0x21229be: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21229c3: mov    QWORD PTR [rsp+0x30],rax
    0x21229c8: cmp    rbp,rax
    0x21229cb: je     2122a86
    0x21229d1: mov    rax,QWORD PTR [rbx]
    0x21229d4: mov    r14,QWORD PTR [rax+0x10]
    0x21229d8: mov    rax,QWORD PTR [rsp+0x8]
    0x21229dd: mov    rdi,QWORD PTR [rax+0x98]
    0x21229e4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21229e9: mov    r15d,eax
    0x21229ec: mov    rdi,rbp
    0x21229ef: call   1e6ff40 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::GetRegion() const@plt>
    0x21229f4: mov    r8d,eax
    0x21229f7: xor    eax,eax
    0x21229f9: mov    rdi,rbx
    0x21229fc: lea    rsi,[rip+0xd057be]        # 2e281c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x381>
    0x2122a03: mov    edx,DWORD PTR [rsp+0x48]
    0x2122a07: mov    ecx,r15d
    0x2122a0a: call   r14
    0x2122a0d: mov    rdi,rbp
    0x2122a10: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2122a15: mov    r12,rax
    0x2122a18: mov    QWORD PTR [rsp+0x28],rbp
    0x2122a1d: mov    rdi,rbp
    0x2122a20: call   1e9d2c0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::end() const@plt>
    0x2122a25: mov    r14,rax
    0x2122a28: cmp    r12,r14
    0x2122a2b: jne    2122a39
    0x2122a2d: jmp    2122a6f
    0x2122a2f: nop
    0x2122a30: add    r12,0x4
    0x2122a34: cmp    r12,r14
    0x2122a37: je     2122a6f
    0x2122a39: mov    rax,QWORD PTR [rbx]
    0x2122a3c: mov    r15,QWORD PTR [rax+0x10]
    0x2122a40: mov    ebp,DWORD PTR [r12]
    0x2122a44: mov    r13d,DWORD PTR [r12+0x4]
    0x2122a49: add    r12,0x8
    0x2122a4d: mov    rdi,r12
    0x2122a50: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2122a55: cvtss2sd xmm0,xmm0
    0x2122a59: mov    al,0x1
    0x2122a5b: mov    rdi,rbx
    0x2122a5e: lea    rsi,[rip+0xd05774]        # 2e281d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x399>
    0x2122a65: mov    edx,ebp
    0x2122a67: mov    ecx,r13d
    0x2122a6a: call   r15
    0x2122a6d: jmp    2122a30
    0x2122a6f: mov    rbp,QWORD PTR [rsp+0x28]
    0x2122a74: add    rbp,0x160
    0x2122a7b: cmp    rbp,QWORD PTR [rsp+0x30]
    0x2122a80: jne    21229d1
    0x2122a86: lea    rdi,[rsp+0xd8]
    0x2122a8e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2122a93: add    rsp,0x228
    0x2122a9a: pop    rbx
    0x2122a9b: pop    r12
    0x2122a9d: pop    r13
    0x2122a9f: pop    r14
    0x2122aa1: pop    r15
    0x2122aa3: pop    rbp
    0x2122aa4: ret
    0x2122aa5: jmp    2122ae4
    0x2122aa7: jmp    2122ae4
    0x2122aa9: jmp    2122ae4
    0x2122aab: jmp    2122ae4
    0x2122aad: jmp    2122ae4
    0x2122aaf: jmp    2122ae4
    0x2122ab1: jmp    2122ae4
    0x2122ab3: jmp    2122ae4
    0x2122ab5: jmp    2122ae4
    0x2122ab7: jmp    2122ae4
    0x2122ab9: jmp    2122ae4
    0x2122abb: jmp    2122afc
    0x2122abd: jmp    2122ae4
    0x2122abf: mov    rbx,rax
    0x2122ac2: lea    rdi,[rsp+0x1c0]
    0x2122aca: call   1e0a360 <std::__1::function<void (GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2122acf: lea    rdi,[rsp+0x1f0]
    0x2122ad7: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2122adc: mov    rdi,rbx
    0x2122adf: call   1f76d40 <_Unwind_Resume@plt>
    0x2122ae4: mov    rbx,rax
    0x2122ae7: lea    rdi,[rsp+0xd8]
    0x2122aef: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2122af4: mov    rdi,rbx
    0x2122af7: call   1f76d40 <_Unwind_Resume@plt>
    0x2122afc: mov    rbx,rax
    0x2122aff: lea    rdi,[rsp+0xd8]
    0x2122b07: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2122b0c: mov    rdi,rbx
    0x2122b0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21217a0";
}
// XP2 pending 0x1fe2950
bool GameCore::AI::GrandStrategic::IsProjectFavored(GameCore::ProjectTypes project) const {
    /* XP2 assembly
    0x1fe2950: push   rax
    0x1fe2951: add    rdi,0x3d0
    0x1fe2958: movsxd rsi,esi
    0x1fe295b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x1fe2960: cmp    DWORD PTR [rax],0x0
    0x1fe2963: setg   al
    0x1fe2966: pop    rcx
    0x1fe2967: ret
    */
    throw "TODO: reconstruct 0x1fe2950";
}
// XP2 pending 0x210e3c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::EditFavoredProjects() {
    /* XP2 assembly
    0x210e3c0: lea    rax,[rdi+0x3d0]
    0x210e3c7: ret
    */
    throw "TODO: reconstruct 0x210e3c0";
}
// XP2 pending 0x29fbcc0
int GameCore::AI::GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    /* XP2 assembly
    0x29fbcc0: push   rax
    0x29fbcc1: add    rdi,0x3b8
    0x29fbcc8: movsxd rsi,esi
    0x29fbccb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29fbcd0: mov    eax,DWORD PTR [rax]
    0x29fbcd2: pop    rcx
    0x29fbcd3: ret
    */
    throw "TODO: reconstruct 0x29fbcc0";
}
// XP2 pending 0x210b410
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::EditFavoredAgendas() {
    /* XP2 assembly
    0x210b410: lea    rax,[rdi+0x3b8]
    0x210b417: ret
    */
    throw "TODO: reconstruct 0x210b410";
}
// XP2 pending 0x2123ba0
void GameCore::AI::GrandStrategic::GetBestSettleLocations(uint numSpots, GameCore::FixedPoint minScore, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & scores) const {
    /* XP2 assembly
    0x2123ba0: push   rbp
    0x2123ba1: push   r15
    0x2123ba3: push   r14
    0x2123ba5: push   r13
    0x2123ba7: push   r12
    0x2123ba9: push   rbx
    0x2123baa: sub    rsp,0x218
    0x2123bb1: mov    rbx,r8
    0x2123bb4: mov    r12,rdx
    0x2123bb7: mov    DWORD PTR [rsp+0xc],esi
    0x2123bbb: mov    QWORD PTR [rsp+0x10],rdi
    0x2123bc0: mov    QWORD PTR [rsp+0x28],rcx
    0x2123bc5: mov    rdi,rcx
    0x2123bc8: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123bcd: mov    QWORD PTR [rsp+0x50],rbx
    0x2123bd2: mov    rdi,rbx
    0x2123bd5: call   1e85510 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123bda: lea    rdi,[rsp+0x38]
    0x2123bdf: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2123be4: lea    rbp,[rsp+0x8]
    0x2123be9: mov    rdi,rbp
    0x2123bec: mov    rsi,r12
    0x2123bef: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2123bf4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2123bf9: mov    r15,rax
    0x2123bfc: lea    rdi,[rsp+0x68]
    0x2123c01: mov    esi,DWORD PTR [rsp+0xc]
    0x2123c05: call   1e2ded0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector(unsigned int)@plt>
    0x2123c0a: mov    rax,QWORD PTR [rsp+0x10]
    0x2123c0f: lea    rbx,[rax+0xf8]
    0x2123c16: mov    rdi,rbx
    0x2123c19: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2123c1e: mov    r14,rax
    0x2123c21: mov    rdi,rbx
    0x2123c24: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2123c29: mov    QWORD PTR [rsp+0x60],rax
    0x2123c2e: cmp    r14,rax
    0x2123c31: mov    QWORD PTR [rsp+0x30],r15
    0x2123c36: je     2123ef2
    0x2123c3c: mov    QWORD PTR [rsp+0x18],r12
    0x2123c41: mov    rdi,r14
    0x2123c44: call   1f6dbe0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::HasLocation() const@plt>
    0x2123c49: test   al,al
    0x2123c4b: je     2123ee0
    0x2123c51: lea    rdi,[rsp+0x68]
    0x2123c56: call   1ea42a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123c5b: mov    rdi,r14
    0x2123c5e: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2123c63: mov    r13,rax
    0x2123c66: mov    rdi,r14
    0x2123c69: call   1e9d2c0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::end() const@plt>
    0x2123c6e: mov    QWORD PTR [rsp+0x58],rax
    0x2123c73: cmp    r13,rax
    0x2123c76: je     2123ee0
    0x2123c7c: lea    rbx,[r13+0x8]
    0x2123c80: mov    rdi,rbx
    0x2123c83: mov    rsi,r12
    0x2123c86: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2123c8b: test   al,al
    0x2123c8d: jne    2123ee0
    0x2123c93: lea    rdi,[rsp+0x38]
    0x2123c98: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123c9d: cmp    eax,DWORD PTR [rsp+0xc]
    0x2123ca1: jb     2123cb6
    0x2123ca3: mov    rdi,rbx
    0x2123ca6: mov    rsi,rbp
    0x2123ca9: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123cae: test   al,al
    0x2123cb0: jne    2123ee0
    0x2123cb6: mov    QWORD PTR [rsp+0x20],rbx
    0x2123cbb: lea    rbp,[rsp+0x68]
    0x2123cc0: mov    rdi,rbp
    0x2123cc3: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123cc8: mov    rbx,rax
    0x2123ccb: mov    rdi,rbp
    0x2123cce: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123cd3: mov    rbp,rax
    0x2123cd6: cmp    rbx,rbp
    0x2123cd9: je     2123d00
    0x2123cdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2123ce0: mov    rdi,r15
    0x2123ce3: mov    rsi,rbx
    0x2123ce6: mov    rdx,r13
    0x2123ce9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2123cee: cmp    eax,0x3
    0x2123cf1: jl     2123ebf
    0x2123cf7: add    rbx,0x8
    0x2123cfb: cmp    rbp,rbx
    0x2123cfe: jne    2123ce0
    0x2123d00: lea    rdi,[rsp+0x68]
    0x2123d05: mov    rsi,r13
    0x2123d08: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x2123d0d: lea    rbp,[rsp+0x38]
    0x2123d12: mov    rdi,rbp
    0x2123d15: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123d1a: cmp    eax,DWORD PTR [rsp+0xc]
    0x2123d1e: jae    2123da0
    0x2123d24: mov    rdi,rbp
    0x2123d27: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123d2c: mov    r12,QWORD PTR [rsp+0x20]
    0x2123d31: mov    rsi,r12
    0x2123d34: test   eax,eax
    0x2123d36: lea    rbx,[rsp+0x8]
    0x2123d3b: je     2123d51
    0x2123d3d: mov    rdi,r12
    0x2123d40: mov    rsi,rbx
    0x2123d43: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123d48: test   al,al
    0x2123d4a: mov    rsi,rbx
    0x2123d4d: cmovne rsi,r12
    0x2123d51: mov    rdi,rbx
    0x2123d54: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123d59: mov    rax,QWORD PTR [r15]
    0x2123d5c: mov    rdi,r15
    0x2123d5f: mov    rsi,r13
    0x2123d62: call   QWORD PTR [rax+0x78]
    0x2123d65: mov    rdi,rax
    0x2123d68: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2123d6d: mov    DWORD PTR [rsp+0x90],eax
    0x2123d74: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123d79: lea    rsi,[rsp+0x90]
    0x2123d81: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x2123d86: mov    rdi,rbp
    0x2123d89: mov    rsi,QWORD PTR [rsp+0x20]
    0x2123d8e: call   1e818d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::push_back(FixedPointT<8u> const&)@plt>
    0x2123d93: mov    r12,QWORD PTR [rsp+0x18]
    0x2123d98: jmp    2123ebf
    0x2123d9d: nop    DWORD PTR [rax]
    0x2123da0: mov    rdi,rbp
    0x2123da3: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123da8: mov    r15,rax
    0x2123dab: mov    rdi,rbp
    0x2123dae: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123db3: mov    rbp,rax
    0x2123db6: cmp    r15,rbp
    0x2123db9: je     2123df3
    0x2123dbb: mov    rbx,r15
    0x2123dbe: add    rbx,0x4
    0x2123dc2: cmp    rbx,rbp
    0x2123dc5: je     2123df3
    0x2123dc7: nop    WORD PTR [rax+rax*1+0x0]
    0x2123dd0: mov    rdi,rbx
    0x2123dd3: mov    rsi,r15
    0x2123dd6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123ddb: mov    r12,rbx
    0x2123dde: test   al,al
    0x2123de0: jne    2123de5
    0x2123de2: mov    r12,r15
    0x2123de5: add    rbx,0x4
    0x2123de9: mov    r15,r12
    0x2123dec: cmp    rbp,rbx
    0x2123def: jne    2123dd0
    0x2123df1: jmp    2123df6
    0x2123df3: mov    r12,r15
    0x2123df6: lea    rdi,[rsp+0x38]
    0x2123dfb: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123e00: mov    rbx,rax
    0x2123e03: mov    rdi,QWORD PTR [rsp+0x30]
    0x2123e08: mov    rax,QWORD PTR [rdi]
    0x2123e0b: mov    rsi,r13
    0x2123e0e: call   QWORD PTR [rax+0x78]
    0x2123e11: mov    rdi,rax
    0x2123e14: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2123e19: mov    ebp,eax
    0x2123e1b: sub    r12,rbx
    0x2123e1e: shr    r12,0x2
    0x2123e22: movsxd rbx,r12d
    0x2123e25: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123e2a: mov    rsi,rbx
    0x2123e2d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123e32: mov    DWORD PTR [rax],ebp
    0x2123e34: lea    r15,[rsp+0x38]
    0x2123e39: mov    rdi,r15
    0x2123e3c: mov    rsi,rbx
    0x2123e3f: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123e44: mov    rdi,rax
    0x2123e47: mov    rsi,QWORD PTR [rsp+0x20]
    0x2123e4c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123e51: mov    rdi,r15
    0x2123e54: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123e59: mov    rbp,rax
    0x2123e5c: mov    rdi,r15
    0x2123e5f: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123e64: mov    r15,rax
    0x2123e67: cmp    rbp,r15
    0x2123e6a: je     2123ea3
    0x2123e6c: mov    rbx,rbp
    0x2123e6f: add    rbx,0x4
    0x2123e73: cmp    rbx,r15
    0x2123e76: mov    r12,QWORD PTR [rsp+0x18]
    0x2123e7b: je     2123ead
    0x2123e7d: nop    DWORD PTR [rax]
    0x2123e80: mov    rdi,rbx
    0x2123e83: mov    rsi,rbp
    0x2123e86: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123e8b: mov    rsi,rbx
    0x2123e8e: test   al,al
    0x2123e90: jne    2123e95
    0x2123e92: mov    rsi,rbp
    0x2123e95: add    rbx,0x4
    0x2123e99: mov    rbp,rsi
    0x2123e9c: cmp    r15,rbx
    0x2123e9f: jne    2123e80
    0x2123ea1: jmp    2123eb0
    0x2123ea3: mov    rsi,rbp
    0x2123ea6: mov    r12,QWORD PTR [rsp+0x18]
    0x2123eab: jmp    2123eb0
    0x2123ead: mov    rsi,rbp
    0x2123eb0: lea    rdi,[rsp+0x8]
    0x2123eb5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123eba: mov    r15,QWORD PTR [rsp+0x30]
    0x2123ebf: add    r13,0xc
    0x2123ec3: cmp    r13,QWORD PTR [rsp+0x58]
    0x2123ec8: lea    rbp,[rsp+0x8]
    0x2123ecd: jne    2123c7c
    0x2123ed3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123ee0: add    r14,0x160
    0x2123ee7: cmp    r14,QWORD PTR [rsp+0x60]
    0x2123eec: jne    2123c41
    0x2123ef2: lea    rdi,[rsp+0x90]
    0x2123efa: call   1e077f0 <GameCore::AI::PlotEvaluation::PlotEvaluation()@plt>
    0x2123eff: lea    rdi,[rsp+0x90]
    0x2123f07: call   1eeb560 <GameCore::AI::PlotEvaluation::Initialize()@plt>
    0x2123f0c: lea    rdi,[rsp+0x80]
    0x2123f14: call   1ea48d0 <GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation()@plt>
    0x2123f19: lea    rdi,[rsp+0x38]
    0x2123f1e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123f23: test   eax,eax
    0x2123f25: je     2123fe9
    0x2123f2b: add    QWORD PTR [rsp+0x10],0x120
    0x2123f34: xor    ebp,ebp
    0x2123f36: lea    r12,[rsp+0x90]
    0x2123f3e: lea    r13,[rsp+0x168]
    0x2123f46: lea    r15,[rsp+0x1b8]
    0x2123f4e: mov    r14,QWORD PTR [rsp+0x30]
    0x2123f53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123f60: mov    rax,QWORD PTR [r14]
    0x2123f63: mov    rbx,QWORD PTR [rax+0x48]
    0x2123f67: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123f6c: mov    rsi,rbp
    0x2123f6f: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123f74: mov    esi,DWORD PTR [rax]
    0x2123f76: mov    rdi,r14
    0x2123f79: call   rbx
    0x2123f7b: test   rax,rax
    0x2123f7e: je     2123fd0
    0x2123f80: mov    rdi,QWORD PTR [rsp+0x10]
    0x2123f85: mov    rsi,rax
    0x2123f88: lea    rdx,[rsp+0x80]
    0x2123f90: mov    rcx,r12
    0x2123f93: call   1e8fa10 <GameCore::AI::CityPlanner::EvaluateSettleLocation(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const@plt>
    0x2123f98: mov    rdi,r13
    0x2123f9b: call   1f342c0 <GameCore::AI::SettleScoreInformation::SettleScoreInformation()@plt>
    0x2123fa0: mov    rdi,r15
    0x2123fa3: mov    rsi,QWORD PTR [rsp+0x10]
    0x2123fa8: mov    rdx,r12
    0x2123fab: mov    rcx,r13
    0x2123fae: call   1e6e380 <GameCore::AI::CityPlanner::ScorePlot(GameCore::AI::PlotEvaluation const&, GameCore::AI::SettleScoreInformation*) const@plt>
    0x2123fb3: mov    rdi,r15
    0x2123fb6: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2123fbb: mov    rdi,QWORD PTR [rsp+0x50]
    0x2123fc0: mov    rsi,r13
    0x2123fc3: call   1f9aaa0 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::SettleScoreInformation const&)@plt>
    0x2123fc8: mov    rdi,r13
    0x2123fcb: call   1f8d8b0 <GameCore::AI::SettleScoreInformation::~SettleScoreInformation()@plt>
    0x2123fd0: add    rbp,0x1
    0x2123fd4: lea    rdi,[rsp+0x38]
    0x2123fd9: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123fde: mov    eax,eax
    0x2123fe0: cmp    rbp,rax
    0x2123fe3: jb     2123f60
    0x2123fe9: lea    rdi,[rsp+0x90]
    0x2123ff1: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x2123ff6: lea    rdi,[rsp+0x68]
    0x2123ffb: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2124000: lea    rdi,[rsp+0x38]
    0x2124005: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212400a: add    rsp,0x218
    0x2124011: pop    rbx
    0x2124012: pop    r12
    0x2124014: pop    r13
    0x2124016: pop    r14
    0x2124018: pop    r15
    0x212401a: pop    rbp
    0x212401b: ret
    0x212401c: jmp    212404b
    0x212401e: jmp    212404b
    0x2124020: jmp    212405d
    0x2124022: mov    rbx,rax
    0x2124025: jmp    212406a
    0x2124027: mov    rbx,rax
    0x212402a: jmp    212406a
    0x212402c: mov    rbx,rax
    0x212402f: jmp    212406a
    0x2124031: jmp    212405d
    0x2124033: jmp    212404b
    0x2124035: jmp    212405d
    0x2124037: jmp    212405d
    0x2124039: mov    rbx,rax
    0x212403c: lea    rdi,[rsp+0x168]
    0x2124044: call   1f8d8b0 <GameCore::AI::SettleScoreInformation::~SettleScoreInformation()@plt>
    0x2124049: jmp    212404e
    0x212404b: mov    rbx,rax
    0x212404e: lea    rdi,[rsp+0x90]
    0x2124056: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x212405b: jmp    2124060
    0x212405d: mov    rbx,rax
    0x2124060: lea    rdi,[rsp+0x68]
    0x2124065: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212406a: lea    rdi,[rsp+0x38]
    0x212406f: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2124074: mov    rdi,rbx
    0x2124077: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2123ba0";
}
// XP2 pending 0x210f2a0
Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetPseudoyieldPriorityBoosts() {
    /* XP2 assembly
    0x210f2a0: add    rdi,0x430
    0x210f2a7: jmp    1ee8fa0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::edit()@plt>
    */
    throw "TODO: reconstruct 0x210f2a0";
}
// XP2 pending 0x2110130
Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetYieldPriorityBoosts() {
    /* XP2 assembly
    0x2110130: lea    rax,[rdi+0x490]
    0x2110137: ret
    */
    throw "TODO: reconstruct 0x2110130";
}
// XP2 pending 0x2110eb0
Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetYieldSensitivities() {
    /* XP2 assembly
    0x2110eb0: add    rdi,0x470
    0x2110eb7: jmp    1ea0160 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::edit()@plt>
    */
    throw "TODO: reconstruct 0x2110eb0";
}
// XP2 pending 0x2112870
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::EditFavoredCommemorations() {
    /* XP2 assembly
    0x2112870: lea    rax,[rdi+0x418]
    0x2112877: ret
    */
    throw "TODO: reconstruct 0x2112870";
}
// XP2 pending 0x210a6c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::EditSettlementValues() {
    /* XP2 assembly
    0x210a6c0: lea    rax,[rdi+0x3e8]
    0x210a6c7: ret
    */
    throw "TODO: reconstruct 0x210a6c0";
}
// XP2 pending 0x2702e50
const Types::Vector<Types::pair<String::BasicT<String::BasicStringAlloc, ASCII>, String::BasicT<String::BasicStringAlloc, ASCII> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const {
    /* XP2 assembly
    0x2702e50: lea    rax,[rdi+0x4a8]
    0x2702e57: ret
    */
    throw "TODO: reconstruct 0x2702e50";
}
// XP2 pending 0x2120ea0
void GameCore::AI::GrandStrategic::InitializeSignals() {
    /* XP2 assembly
    0x2120ea0: push   r15
    0x2120ea2: push   r14
    0x2120ea4: push   rbx
    0x2120ea5: sub    rsp,0x160
    0x2120eac: mov    rbx,rdi
    0x2120eaf: lea    rdi,[rbx+0x190]
    0x2120eb6: call   1f76600 <GameCore::AI::UnitProduction::Reset()@plt>
    0x2120ebb: mov    rdi,QWORD PTR [rbx+0x98]
    0x2120ec2: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2120ec7: lea    r14,[rax+0x1f8]
    0x2120ece: mov    rdx,QWORD PTR [rip+0x19f068b]        # 3b11560 <GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19efdc0>
    0x2120ed5: lea    r15,[rsp+0x130]
    0x2120edd: xor    ecx,ecx
    0x2120edf: mov    rdi,r15
    0x2120ee2: mov    rsi,rbx
    0x2120ee5: call   1fab170 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2120eea: mov    rdi,rsp
    0x2120eed: mov    rsi,r14
    0x2120ef0: mov    rdx,r15
    0x2120ef3: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2120ef8: lea    rdi,[rbx+0xb8]
    0x2120eff: mov    rsi,rsp
    0x2120f02: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2120f07: mov    rdi,rsp
    0x2120f0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120f0f: lea    rdi,[rsp+0x130]
    0x2120f17: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2120f1c: mov    rdi,QWORD PTR [rbx+0x98]
    0x2120f23: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2120f28: lea    r14,[rax+0x1e0]
    0x2120f2f: mov    rdx,QWORD PTR [rip+0x19ee272]        # 3b0f1a8 <GameCore::AI::GrandStrategic::BeginTurn(GameCore::AI::Control::ControlPriority)+0x19eda98>
    0x2120f36: lea    r15,[rsp+0x100]
    0x2120f3e: xor    ecx,ecx
    0x2120f40: mov    rdi,r15
    0x2120f43: mov    rsi,rbx
    0x2120f46: call   1fb16b0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::GrandStrategic*, bool (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2120f4b: mov    rdi,rsp
    0x2120f4e: mov    rsi,r14
    0x2120f51: mov    rdx,r15
    0x2120f54: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2120f59: lea    rdi,[rbx+0xc8]
    0x2120f60: mov    rsi,rsp
    0x2120f63: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2120f68: mov    rdi,rsp
    0x2120f6b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120f70: lea    rdi,[rsp+0x100]
    0x2120f78: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2120f7d: mov    rdi,QWORD PTR [rbx+0x98]
    0x2120f84: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2120f89: lea    r14,[rax+0x258]
    0x2120f90: mov    rdx,QWORD PTR [rip+0x19ff9f9]        # 3b20990 <GameCore::AI::GrandStrategic::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19fda20>
    0x2120f97: lea    r15,[rsp+0xd0]
    0x2120f9f: xor    ecx,ecx
    0x2120fa1: mov    rdi,r15
    0x2120fa4: mov    rsi,rbx
    0x2120fa7: call   1e4b830 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::GrandStrategic*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::GrandStrategic::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2120fac: mov    rdi,rsp
    0x2120faf: mov    rsi,r14
    0x2120fb2: mov    rdx,r15
    0x2120fb5: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2120fba: lea    rdi,[rbx+0xd8]
    0x2120fc1: mov    rsi,rsp
    0x2120fc4: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2120fc9: mov    rdi,rsp
    0x2120fcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2120fd1: lea    rdi,[rsp+0xd0]
    0x2120fd9: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2120fde: mov    rdi,QWORD PTR [rbx+0x98]
    0x2120fe5: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2120fea: lea    r14,[rax+0x180]
    0x2120ff1: mov    rdx,QWORD PTR [rip+0x19f27d0]        # 3b137c8 <GameCore::AI::GrandStrategic::DesiredYieldBonus(GameCore::YieldTypes)+0x19f04e8>
    0x2120ff8: lea    r15,[rsp+0xa0]
    0x2121000: xor    ecx,ecx
    0x2121002: mov    rdi,r15
    0x2121005: mov    rsi,rbx
    0x2121008: call   1f1f230 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, FixedPointT<8u>, GameCore::YieldTypes>(GameCore::AI::GrandStrategic*, FixedPointT<8u> (GameCore::AI::GrandStrategic::*)(GameCore::YieldTypes))@plt>
    0x212100d: mov    rdi,rsp
    0x2121010: mov    rsi,r14
    0x2121013: mov    rdx,r15
    0x2121016: call   1facc30 <GameCore::Message::SignalBase::ProtoSignal<FixedPointT<8u> (GameCore::YieldTypes), GameCore::Player::Signals::CollectorSum<FixedPointT<8u> > >::Subscribe(std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>)@plt>
    0x212101b: lea    rdi,[rbx+0x4f0]
    0x2121022: mov    rsi,rsp
    0x2121025: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x212102a: mov    rdi,rsp
    0x212102d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2121032: lea    rdi,[rsp+0xa0]
    0x212103a: call   1f953d0 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::~function()@plt>
    0x212103f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2121044: mov    rdi,rax
    0x2121047: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x212104c: lea    r14,[rax+0x438]
    0x2121053: mov    rdx,QWORD PTR [rip+0x19e928e]        # 3b0a2e8 <GameCore::AI::GrandStrategic::OnCityConverted(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)+0x19e7298>
    0x212105a: lea    r15,[rsp+0x70]
    0x212105f: xor    ecx,ecx
    0x2121061: mov    rdi,r15
    0x2121064: mov    rsi,rbx
    0x2121067: call   1fa9700 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes))@plt>
    0x212106c: mov    rdi,rsp
    0x212106f: mov    rsi,r14
    0x2121072: mov    rdx,r15
    0x2121075: call   1e37e00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x212107a: lea    rdi,[rbx+0x4c0]
    0x2121081: mov    rsi,rsp
    0x2121084: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2121089: mov    rdi,rsp
    0x212108c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2121091: lea    rdi,[rsp+0x70]
    0x2121096: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x212109b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21210a0: mov    rdi,rax
    0x21210a3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21210a8: lea    r14,[rax+0x6c0]
    0x21210af: mov    rdx,QWORD PTR [rip+0x19fc23a]        # 3b1d2f0 <GameCore::AI::GrandStrategic::OnEraChanged(GameCore::EraTypes, GameCore::EraTypes)+0x19fa180>
    0x21210b6: lea    r15,[rsp+0x40]
    0x21210bb: xor    ecx,ecx
    0x21210bd: mov    rdi,r15
    0x21210c0: mov    rsi,rbx
    0x21210c3: call   1e5fcd0 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::EraTypes, GameCore::EraTypes>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::EraTypes, GameCore::EraTypes))@plt>
    0x21210c8: mov    rdi,rsp
    0x21210cb: mov    rsi,r14
    0x21210ce: mov    rdx,r15
    0x21210d1: call   1e685e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x21210d6: lea    rdi,[rbx+0x4d0]
    0x21210dd: mov    rsi,rsp
    0x21210e0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21210e5: mov    rdi,rsp
    0x21210e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21210ed: lea    rdi,[rsp+0x40]
    0x21210f2: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x21210f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21210fc: mov    rdi,rax
    0x21210ff: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2121104: lea    r14,[rax+0x390]
    0x212110b: mov    rdx,QWORD PTR [rip+0x19f7cbe]        # 3b18dd0 <GameCore::AI::GrandStrategic::OnPopulationChanged(GameCore::City::Instance const*, int)+0x19f5b60>
    0x2121112: lea    r15,[rsp+0x10]
    0x2121117: xor    ecx,ecx
    0x2121119: mov    rdi,r15
    0x212111c: mov    rsi,rbx
    0x212111f: call   1e200d0 <std::__1::function<void (GameCore::City::Instance const*, int)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))@plt>
    0x2121124: mov    rdi,rsp
    0x2121127: mov    rsi,r14
    0x212112a: mov    rdx,r15
    0x212112d: call   1e4b670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, int)>)@plt>
    0x2121132: add    rbx,0x4e0
    0x2121139: mov    rsi,rsp
    0x212113c: mov    rdi,rbx
    0x212113f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2121144: mov    rdi,rsp
    0x2121147: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212114c: lea    rdi,[rsp+0x10]
    0x2121151: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x2121156: add    rsp,0x160
    0x212115d: pop    rbx
    0x212115e: pop    r14
    0x2121160: pop    r15
    0x2121162: ret
    0x2121163: mov    rbx,rax
    0x2121166: mov    rdi,rsp
    0x2121169: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212116e: jmp    2121173
    0x2121170: mov    rbx,rax
    0x2121173: lea    rdi,[rsp+0x10]
    0x2121178: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x212117d: mov    rdi,rbx
    0x2121180: call   1f76d40 <_Unwind_Resume@plt>
    0x2121185: mov    rbx,rax
    0x2121188: mov    rdi,rsp
    0x212118b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2121190: jmp    2121195
    0x2121192: mov    rbx,rax
    0x2121195: lea    rdi,[rsp+0x40]
    0x212119a: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x212119f: mov    rdi,rbx
    0x21211a2: call   1f76d40 <_Unwind_Resume@plt>
    0x21211a7: mov    rbx,rax
    0x21211aa: mov    rdi,rsp
    0x21211ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21211b2: jmp    21211b7
    0x21211b4: mov    rbx,rax
    0x21211b7: lea    rdi,[rsp+0x70]
    0x21211bc: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x21211c1: mov    rdi,rbx
    0x21211c4: call   1f76d40 <_Unwind_Resume@plt>
    0x21211c9: mov    rbx,rax
    0x21211cc: mov    rdi,rsp
    0x21211cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21211d4: jmp    21211d9
    0x21211d6: mov    rbx,rax
    0x21211d9: lea    rdi,[rsp+0xa0]
    0x21211e1: call   1f953d0 <std::__1::function<FixedPointT<8u> (GameCore::YieldTypes)>::~function()@plt>
    0x21211e6: mov    rdi,rbx
    0x21211e9: call   1f76d40 <_Unwind_Resume@plt>
    0x21211ee: mov    rbx,rax
    0x21211f1: mov    rdi,rsp
    0x21211f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21211f9: jmp    21211fe
    0x21211fb: mov    rbx,rax
    0x21211fe: lea    rdi,[rsp+0xd0]
    0x2121206: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x212120b: mov    rdi,rbx
    0x212120e: call   1f76d40 <_Unwind_Resume@plt>
    0x2121213: mov    rbx,rax
    0x2121216: mov    rdi,rsp
    0x2121219: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x212121e: jmp    2121223
    0x2121220: mov    rbx,rax
    0x2121223: lea    rdi,[rsp+0x100]
    0x212122b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2121230: mov    rdi,rbx
    0x2121233: call   1f76d40 <_Unwind_Resume@plt>
    0x2121238: mov    rbx,rax
    0x212123b: mov    rdi,rsp
    0x212123e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2121243: jmp    2121248
    0x2121245: mov    rbx,rax
    0x2121248: lea    rdi,[rsp+0x130]
    0x2121250: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2121255: mov    rdi,rbx
    0x2121258: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2120ea0";
}
// XP2 pending 0x2121710
bool GameCore::AI::GrandStrategic::BeginTurn(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2121710: push   r14
    0x2121712: push   rbx
    0x2121713: push   rax
    0x2121714: mov    rbx,rdi
    0x2121717: lea    rdi,[rbx+0x190]
    0x212171e: call   1f76600 <GameCore::AI::UnitProduction::Reset()@plt>
    0x2121723: lea    rdi,[rbx+0x280]
    0x212172a: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212172f: mov    rdi,rax
    0x2121732: call   1f46e20 <GameCore::AI::VictoryStrategy::BeginTurn()@plt>
    0x2121737: add    rbx,0xe8
    0x212173e: mov    rdi,rbx
    0x2121741: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2121746: mov    r14,rax
    0x2121749: mov    rdi,r14
    0x212174c: call   1e3d920 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2121751: mov    rbx,rax
    0x2121754: mov    rdi,r14
    0x2121757: call   1ef2d10 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x212175c: mov    r14,rax
    0x212175f: cmp    rbx,r14
    0x2121762: je     2121784
    0x2121764: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2121770: mov    rdi,rbx
    0x2121773: call   1f4d070 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Reset()@plt>
    0x2121778: add    rbx,0x160
    0x212177f: cmp    r14,rbx
    0x2121782: jne    2121770
    0x2121784: mov    al,0x1
    0x2121786: add    rsp,0x8
    0x212178a: pop    rbx
    0x212178b: pop    r14
    0x212178d: ret
    */
    throw "TODO: reconstruct 0x2121710";
}
// XP2 pending 0x2122f70
GameCore::AI::OffTurnProcessingStatus GameCore::AI::GrandStrategic::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2122f70: push   rbp
    0x2122f71: push   r15
    0x2122f73: push   r14
    0x2122f75: push   r13
    0x2122f77: push   r12
    0x2122f79: push   rbx
    0x2122f7a: push   rax
    0x2122f7b: mov    r14,rsi
    0x2122f7e: mov    r12,rdi
    0x2122f81: lea    r15,[r12+0x190]
    0x2122f89: mov    rdi,r15
    0x2122f8c: call   1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x2122f91: test   al,al
    0x2122f93: je     2122fa6
    0x2122f95: xor    eax,eax
    0x2122f97: add    rsp,0x8
    0x2122f9b: pop    rbx
    0x2122f9c: pop    r12
    0x2122f9e: pop    r13
    0x2122fa0: pop    r14
    0x2122fa2: pop    r15
    0x2122fa4: pop    rbp
    0x2122fa5: ret
    0x2122fa6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2122fab: mov    rdi,rax
    0x2122fae: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2122fb3: mov    r13,rax
    0x2122fb6: lea    rdi,[r12+0x280]
    0x2122fbe: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2122fc3: lea    rdx,[rip+0xd05220]        # 2e281ea <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3aa>
    0x2122fca: mov    rdi,r13
    0x2122fcd: mov    rsi,rax
    0x2122fd0: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2122fd5: add    r12,0xe8
    0x2122fdc: mov    rdi,r12
    0x2122fdf: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2122fe4: mov    rbp,rax
    0x2122fe7: mov    rdi,rbp
    0x2122fea: call   1e3d920 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2122fef: mov    rbx,rax
    0x2122ff2: mov    rdi,rbp
    0x2122ff5: call   1ef2d10 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2122ffa: mov    r12,rax
    0x2122ffd: cmp    rbx,r12
    0x2123000: je     212302a
    0x2123002: lea    rbp,[rip+0xd051a1]        # 2e281aa <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x36a>
    0x2123009: nop    DWORD PTR [rax+0x0]
    0x2123010: mov    rdi,r13
    0x2123013: mov    rsi,rbx
    0x2123016: mov    rdx,rbp
    0x2123019: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x212301e: add    rbx,0x160
    0x2123025: cmp    r12,rbx
    0x2123028: jne    2123010
    0x212302a: mov    rdi,r13
    0x212302d: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x2123032: mov    rdi,r15
    0x2123035: call   1fa7970 <GameCore::AI::UnitProduction::CalculateBestUnits()@plt>
    0x212303a: mov    rdi,r14
    0x212303d: add    rsp,0x8
    0x2123041: pop    rbx
    0x2123042: pop    r12
    0x2123044: pop    r13
    0x2123046: pop    r14
    0x2123048: pop    r15
    0x212304a: pop    rbp
    0x212304b: jmp    1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    */
    throw "TODO: reconstruct 0x2122f70";
}
// XP2 pending 0x2123050
void GameCore::AI::GrandStrategic::OnCityConverted(GameCore::City::Instance * city, GameCore::ReligionTypes from, GameCore::ReligionTypes to) {
    /* XP2 assembly
    0x2123050: push   rbp
    0x2123051: push   r15
    0x2123053: push   r14
    0x2123055: push   r12
    0x2123057: push   rbx
    0x2123058: sub    rsp,0xf0
    0x212305f: mov    r15d,ecx
    0x2123062: mov    r12d,edx
    0x2123065: mov    rbx,rsi
    0x2123068: mov    r14,rdi
    0x212306b: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2123070: test   rax,rax
    0x2123073: je     2123085
    0x2123075: mov    rdi,rax
    0x2123078: call   1fa3d00 <GameCore::Configuration::Game::Instance::IsWorldBuilderEditor() const@plt>
    0x212307d: test   al,al
    0x212307f: jne    212313c
    0x2123085: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x212308a: mov    rbp,rax
    0x212308d: mov    rdi,rbx
    0x2123090: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2123095: mov    rdi,rbp
    0x2123098: mov    esi,eax
    0x212309a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x212309f: mov    rdi,rax
    0x21230a2: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21230a7: test   al,al
    0x21230a9: je     212313c
    0x21230af: mov    rdi,QWORD PTR [r14+0x98]
    0x21230b6: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x21230bb: mov    rdi,rax
    0x21230be: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x21230c3: cmp    eax,0xffffffff
    0x21230c6: je     212313c
    0x21230c8: mov    rdi,QWORD PTR [r14+0x98]
    0x21230cf: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x21230d4: mov    rdi,rax
    0x21230d7: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x21230dc: cmp    r12d,r15d
    0x21230df: je     212313c
    0x21230e1: cmp    eax,r12d
    0x21230e4: jne    212313c
    0x21230e6: lea    rdi,[rsp+0x10]
    0x21230eb: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21230f0: lea    rdi,[rsp+0x8]
    0x21230f5: mov    rsi,rbx
    0x21230f8: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21230fd: lea    rdi,[rsp+0x20]
    0x2123102: lea    rsi,[rsp+0x8]
    0x2123107: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x212310c: mov    rdi,QWORD PTR [r14+0x98]
    0x2123113: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2123118: lea    rdi,[rax+0x2b8]
    0x212311f: mov    rax,QWORD PTR [rip+0x19ec5da]        # 3b0f700 <GameCore::AI::AI_EVENT_RELIGIOUS_CITY_CONVERTED-0xf10a0>
    0x2123126: mov    esi,DWORD PTR [rax]
    0x2123128: lea    rdx,[rsp+0x10]
    0x212312d: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x2123132: lea    rdi,[rsp+0x10]
    0x2123137: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x212313c: add    rsp,0xf0
    0x2123143: pop    rbx
    0x2123144: pop    r12
    0x2123146: pop    r14
    0x2123148: pop    r15
    0x212314a: pop    rbp
    0x212314b: ret
    0x212314c: jmp    212314e
    0x212314e: mov    rbx,rax
    0x2123151: lea    rdi,[rsp+0x10]
    0x2123156: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x212315b: mov    rdi,rbx
    0x212315e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2123050";
}
// XP2 pending 0x2123170
void GameCore::AI::GrandStrategic::OnEraChanged(GameCore::EraTypes from, GameCore::EraTypes to) {
    /* XP2 assembly
    0x2123170: push   rbx
    0x2123171: sub    rsp,0x10
    0x2123175: mov    rbx,rdi
    0x2123178: mov    rdi,QWORD PTR [rbx+0x98]
    0x212317f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2123184: test   al,al
    0x2123186: jne    21231a1
    0x2123188: mov    BYTE PTR [rsp+0xf],0x1
    0x212318d: add    rbx,0x268
    0x2123194: lea    rsi,[rsp+0xf]
    0x2123199: mov    rdi,rbx
    0x212319c: call   1e45920 <FAutoVariable<bool, GameCore::AI::GrandStrategic>::operator=(bool&&)@plt>
    0x21231a1: add    rsp,0x10
    0x21231a5: pop    rbx
    0x21231a6: ret
    */
    throw "TODO: reconstruct 0x2123170";
}
// XP2 pending 0x2123270
void GameCore::AI::GrandStrategic::OnPopulationChanged(const GameCore::City::Instance * city, int change) {
    /* XP2 assembly
    0x2123270: push   rbp
    0x2123271: push   rbx
    0x2123272: push   rax
    0x2123273: mov    rbx,rdi
    0x2123276: mov    rdi,rsi
    0x2123279: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x212327e: mov    ebp,eax
    0x2123280: mov    rdi,QWORD PTR [rbx+0x98]
    0x2123287: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x212328c: cmp    ebp,eax
    0x212328e: jne    21232cc
    0x2123290: lea    rdi,[rbx+0x110]
    0x2123297: call   1fa2590 <FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>::edit()@plt>
    0x212329c: mov    rbp,rax
    0x212329f: add    rbx,0x3e8
    0x21232a6: mov    rax,QWORD PTR [rip+0x19ec10b]        # 3b0f3b8 <GameCore::AI::SETTLEMENT_DECAY_AMOUNT-0xf142c>
    0x21232ad: movsxd rsi,DWORD PTR [rax]
    0x21232b0: mov    rdi,rbx
    0x21232b3: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21232b8: mov    esi,DWORD PTR [rax]
    0x21232ba: add    esi,esi
    0x21232bc: neg    esi
    0x21232be: mov    rdi,rbp
    0x21232c1: add    rsp,0x8
    0x21232c5: pop    rbx
    0x21232c6: pop    rbp
    0x21232c7: jmp    1f3c540 <GameCore::AI::CityPlanner::ChangeExpansionScore(int)@plt>
    0x21232cc: add    rsp,0x8
    0x21232d0: pop    rbx
    0x21232d1: pop    rbp
    0x21232d2: ret
    */
    throw "TODO: reconstruct 0x2123270";
}
// XP2 pending 0x21232e0
GameCore::FixedPoint GameCore::AI::GrandStrategic::DesiredYieldBonus(GameCore::YieldTypes yield) {
    /* XP2 assembly
    0x21232e0: push   rbx
    0x21232e1: mov    rbx,rdi
    0x21232e4: xor    esi,esi
    0x21232e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21232eb: mov    rax,rbx
    0x21232ee: pop    rbx
    0x21232ef: ret
    */
    throw "TODO: reconstruct 0x21232e0";
}
// XP2 pending 0x2122c30
void GameCore::AI::GrandStrategic::CommemorateEraChange() {
    /* XP2 assembly
    0x2122c30: push   rbp
    0x2122c31: push   r15
    0x2122c33: push   r14
    0x2122c35: push   r13
    0x2122c37: push   r12
    0x2122c39: push   rbx
    0x2122c3a: sub    rsp,0x168
    0x2122c41: mov    r13,rdi
    0x2122c44: lea    rdi,[rsp+0x40]
    0x2122c49: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x2122c4e: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x2122c53: mov    rbx,rax
    0x2122c56: mov    rdi,QWORD PTR [r13+0x98]
    0x2122c5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122c62: lea    rdx,[rsp+0x40]
    0x2122c67: mov    rdi,rbx
    0x2122c6a: mov    esi,eax
    0x2122c6c: call   1e0bf60 <GameCore::Game::Eras::GetPlayerCommemorateChoices(GameCore::PlayerTypes, eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&) const@plt>
    0x2122c71: mov    rdi,QWORD PTR [r13+0x98]
    0x2122c78: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122c7d: mov    rdi,rbx
    0x2122c80: mov    esi,eax
    0x2122c82: call   1f69c80 <GameCore::Game::Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes) const@plt>
    0x2122c87: mov    DWORD PTR [rsp+0xc],eax
    0x2122c8b: mov    rdi,QWORD PTR [r13+0x98]
    0x2122c92: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122c97: mov    rdi,rbx
    0x2122c9a: mov    esi,eax
    0x2122c9c: call   1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    0x2122ca1: test   al,al
    0x2122ca3: jne    2122cbb
    0x2122ca5: mov    rdi,QWORD PTR [r13+0x98]
    0x2122cac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122cb1: mov    rdi,rbx
    0x2122cb4: mov    esi,eax
    0x2122cb6: call   1f56b60 <GameCore::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes) const@plt>
    0x2122cbb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2122cc0: mov    rdi,rax
    0x2122cc3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2122cc8: mov    rdi,rax
    0x2122ccb: call   1ed9b30 <GameCore::AI::GlobalAi::GetCommemorationModifierAnalyzers() const@plt>
    0x2122cd0: mov    QWORD PTR [rsp+0x38],rax
    0x2122cd5: lea    rdi,[rsp+0x10]
    0x2122cda: call   21231b0 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x2122cdf: lea    r14,[rsp+0x40]
    0x2122ce4: mov    rdi,r14
    0x2122ce7: call   1e1bf20 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::begin()@plt>
    0x2122cec: mov    rbx,rax
    0x2122cef: mov    rdi,r14
    0x2122cf2: call   1f35200 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::end()@plt>
    0x2122cf7: mov    QWORD PTR [rsp+0x30],rax
    0x2122cfc: cmp    rbx,rax
    0x2122cff: je     2122d8f
    0x2122d05: lea    rax,[r13+0x418]
    0x2122d0c: mov    QWORD PTR [rsp+0x28],rax
    0x2122d11: lea    r12,[rsp+0xa8]
    0x2122d19: nop    DWORD PTR [rax+0x0]
    0x2122d20: lea    rdi,[rsp+0x10]
    0x2122d25: call   21231e0 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()>
    0x2122d2a: mov    r14,rax
    0x2122d2d: mov    eax,DWORD PTR [rbx]
    0x2122d2f: mov    DWORD PTR [r14],eax
    0x2122d32: movsxd rsi,DWORD PTR [rbx]
    0x2122d35: mov    rdi,QWORD PTR [rsp+0x28]
    0x2122d3a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2122d3f: cmp    DWORD PTR [rax],0x0
    0x2122d42: setg   BYTE PTR [r14+0x8]
    0x2122d47: mov    r15d,DWORD PTR [rbx]
    0x2122d4a: mov    rbp,r13
    0x2122d4d: mov    r13,QWORD PTR [r13+0x98]
    0x2122d54: movsxd rsi,r15d
    0x2122d57: mov    rdi,QWORD PTR [rsp+0x38]
    0x2122d5c: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2122d61: mov    rdi,r12
    0x2122d64: mov    esi,r15d
    0x2122d67: mov    rdx,r13
    0x2122d6a: mov    rcx,rax
    0x2122d6d: call   1ec7ed0 <GameCore::AI::ValueManager::Value(GameCore::CommemorationTypes, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2122d72: add    r14,0x4
    0x2122d76: mov    rdi,r14
    0x2122d79: mov    rsi,r12
    0x2122d7c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2122d81: add    rbx,0x4
    0x2122d85: cmp    QWORD PTR [rsp+0x30],rbx
    0x2122d8a: mov    r13,rbp
    0x2122d8d: jne    2122d20
    0x2122d8f: lea    r14,[rsp+0x10]
    0x2122d94: mov    rdi,r14
    0x2122d97: call   2123230 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x2122d9c: mov    rbx,rax
    0x2122d9f: mov    rdi,r14
    0x2122da2: call   2123240 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x2122da7: mov    rdi,rbx
    0x2122daa: mov    rsi,rax
    0x2122dad: call   2123210 <void ASL::StdLib::Sort::sort<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare*, GameCore::AI::GrandStrategic::CommemorateEraChange()::$_15>(GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare*, GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare*, GameCore::AI::GrandStrategic::CommemorateEraChange()::$_15)>
    0x2122db2: lea    r14,[rsp+0x10]
    0x2122db7: mov    rdi,r14
    0x2122dba: call   2123230 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x2122dbf: mov    rbx,rax
    0x2122dc2: mov    rdi,r14
    0x2122dc5: call   2123240 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x2122dca: cmp    DWORD PTR [rsp+0xc],0x0
    0x2122dcf: jle    2122ec9
    0x2122dd5: cmp    rbx,rax
    0x2122dd8: je     2122ec9
    0x2122dde: add    rbx,0xc
    0x2122de2: mov    ebp,0x1
    0x2122de7: lea    r15,[rsp+0x60]
    0x2122dec: lea    r12,[rsp+0x118]
    0x2122df4: lea    r14,[rsp+0x10]
    0x2122df9: mov    rdi,r15
    0x2122dfc: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2122e01: mov    edx,DWORD PTR [rbx-0xc]
    0x2122e04: mov    esi,0x6a475e64
    0x2122e09: mov    rdi,r15
    0x2122e0c: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2122e11: mov    rdi,r12
    0x2122e14: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2122e19: mov    rdi,QWORD PTR [r13+0x98]
    0x2122e20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122e25: mov    esi,0x9e4ddfd9
    0x2122e2a: mov    edi,eax
    0x2122e2c: mov    rdx,r15
    0x2122e2f: mov    rcx,r12
    0x2122e32: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x2122e37: test   al,al
    0x2122e39: je     2122e9b
    0x2122e3b: mov    rdi,QWORD PTR [r13+0x98]
    0x2122e42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122e47: xor    edx,edx
    0x2122e49: xor    ecx,ecx
    0x2122e4b: mov    edi,eax
    0x2122e4d: mov    rsi,r12
    0x2122e50: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x2122e55: test   al,al
    0x2122e57: je     2122e9b
    0x2122e59: mov    r15,r12
    0x2122e5c: mov    r12,r14
    0x2122e5f: mov    rdi,QWORD PTR [r13+0x98]
    0x2122e66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2122e6b: lea    r14,[rsp+0xa8]
    0x2122e73: mov    rdi,r14
    0x2122e76: mov    esi,eax
    0x2122e78: mov    rdx,r15
    0x2122e7b: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x2122e80: mov    rdi,r14
    0x2122e83: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x2122e88: mov    rdi,r14
    0x2122e8b: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2122e90: mov    r14,r12
    0x2122e93: mov    r12,r15
    0x2122e96: lea    r15,[rsp+0x60]
    0x2122e9b: mov    rdi,r12
    0x2122e9e: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2122ea3: mov    rdi,r15
    0x2122ea6: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2122eab: mov    rdi,r14
    0x2122eae: call   2123240 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x2122eb3: cmp    ebp,DWORD PTR [rsp+0xc]
    0x2122eb7: jge    2122ec9
    0x2122eb9: add    ebp,0x1
    0x2122ebc: cmp    rbx,rax
    0x2122ebf: lea    rbx,[rbx+0xc]
    0x2122ec3: jne    2122df9
    0x2122ec9: lea    rdi,[rsp+0x10]
    0x2122ece: call   2123260 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x2122ed3: lea    rdi,[rsp+0x40]
    0x2122ed8: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x2122edd: add    rsp,0x168
    0x2122ee4: pop    rbx
    0x2122ee5: pop    r12
    0x2122ee7: pop    r13
    0x2122ee9: pop    r14
    0x2122eeb: pop    r15
    0x2122eed: pop    rbp
    0x2122eee: ret
    0x2122eef: jmp    2122f43
    0x2122ef1: mov    rbx,rax
    0x2122ef4: jmp    2122f50
    0x2122ef6: mov    rbx,rax
    0x2122ef9: jmp    2122f50
    0x2122efb: mov    rbx,rax
    0x2122efe: jmp    2122f50
    0x2122f00: mov    rbx,rax
    0x2122f03: jmp    2122f50
    0x2122f05: mov    rbx,rax
    0x2122f08: lea    rdi,[rsp+0xa8]
    0x2122f10: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2122f15: jmp    2122f28
    0x2122f17: jmp    2122f25
    0x2122f19: mov    rbx,rax
    0x2122f1c: jmp    2122f35
    0x2122f1e: mov    rbx,rax
    0x2122f21: jmp    2122f35
    0x2122f23: jmp    2122f43
    0x2122f25: mov    rbx,rax
    0x2122f28: lea    rdi,[rsp+0x118]
    0x2122f30: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2122f35: lea    rdi,[rsp+0x60]
    0x2122f3a: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2122f3f: jmp    2122f46
    0x2122f41: jmp    2122f43
    0x2122f43: mov    rbx,rax
    0x2122f46: lea    rdi,[rsp+0x10]
    0x2122f4b: call   2123260 <Types::Vector<GameCore::AI::GrandStrategic::CommemorateEraChange()::CommemorationCompare, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x2122f50: lea    rdi,[rsp+0x40]
    0x2122f55: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x2122f5a: mov    rdi,rbx
    0x2122f5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2122c30";
}
// XP2 pending 0x21208b0
void GameCore::AI::GrandStrategic::InitArchive() {
    /* XP2 assembly
    0x21208b0: push   rbp
    0x21208b1: push   r15
    0x21208b3: push   r14
    0x21208b5: push   r13
    0x21208b7: push   r12
    0x21208b9: push   rbx
    0x21208ba: sub    rsp,0x48
    0x21208be: mov    r12,rdi
    0x21208c1: mov    rdi,QWORD PTR [r12+0x98]
    0x21208c9: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x21208ce: test   al,al
    0x21208d0: je     2120903
    0x21208d2: mov    rdi,QWORD PTR [r12+0x98]
    0x21208da: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21208df: mov    rbx,rsp
    0x21208e2: xor    edx,edx
    0x21208e4: mov    ecx,0x35
    0x21208e9: mov    rdi,rbx
    0x21208ec: mov    esi,eax
    0x21208ee: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21208f3: mov    rdi,rbx
    0x21208f6: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21208fb: mov    rdi,r12
    0x21208fe: mov    rsi,rax
    0x2120901: jmp    212090b
    0x2120903: mov    esi,0xffffffff
    0x2120908: mov    rdi,r12
    0x212090b: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2120910: mov    rdi,QWORD PTR [r12+0x98]
    0x2120918: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x212091d: test   al,al
    0x212091f: je     2120d33
    0x2120925: mov    rdi,QWORD PTR [r12+0x98]
    0x212092d: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2120932: mov    r14d,eax
    0x2120935: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212093a: mov    rdi,rax
    0x212093d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2120942: mov    rdi,rax
    0x2120945: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x212094a: mov    QWORD PTR [rsp+0x30],rax
    0x212094f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2120954: mov    rdi,rax
    0x2120957: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x212095c: mov    rdi,rax
    0x212095f: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x2120964: mov    QWORD PTR [rsp+0x38],rax
    0x2120969: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x212096e: mov    rdi,rax
    0x2120971: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2120976: mov    rdi,rax
    0x2120979: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x212097e: mov    QWORD PTR [rsp+0x40],rax
    0x2120983: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2120988: mov    rdi,rax
    0x212098b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2120990: mov    rdi,rax
    0x2120993: call   1f6f770 <GameCore::AI::GlobalAi::GetUnitPriorityHandler()@plt>
    0x2120998: mov    r13,rax
    0x212099b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21209a0: mov    rdi,rax
    0x21209a3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21209a8: mov    rdi,rax
    0x21209ab: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21209b0: mov    r15,rax
    0x21209b3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21209b8: mov    rdi,rax
    0x21209bb: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21209c0: mov    rdi,rax
    0x21209c3: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x21209c8: mov    rbx,rax
    0x21209cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21209d0: mov    rdi,rax
    0x21209d3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21209d8: mov    rdi,rax
    0x21209db: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x21209e0: mov    rbp,rax
    0x21209e3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21209e8: mov    rdi,rax
    0x21209eb: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21209f0: mov    rdi,rax
    0x21209f3: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x21209f8: cmp    r14d,0xffffffff
    0x21209fc: je     2120c15
    0x2120a02: mov    QWORD PTR [rsp+0x28],rax
    0x2120a07: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2120a0c: mov    rdi,rax
    0x2120a0f: mov    esi,r14d
    0x2120a12: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2120a17: mov    rdi,rax
    0x2120a1a: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2120a1f: mov    QWORD PTR [rsp+0x8],r13
    0x2120a24: mov    r13,rax
    0x2120a27: mov    QWORD PTR [rsp+0x20],rbp
    0x2120a2c: mov    QWORD PTR [rsp+0x18],rbx
    0x2120a31: lea    r14,[r12+0x3b8]
    0x2120a39: mov    rdi,QWORD PTR [r12+0x98]
    0x2120a41: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120a46: mov    QWORD PTR [rsp+0x10],r15
    0x2120a4b: mov    r15d,eax
    0x2120a4e: mov    rdi,QWORD PTR [r12+0x98]
    0x2120a56: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120a5b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2120a60: mov    rsi,r14
    0x2120a63: mov    rdx,r13
    0x2120a66: mov    ecx,r15d
    0x2120a69: mov    r8d,eax
    0x2120a6c: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120a71: lea    rbp,[r12+0x418]
    0x2120a79: mov    rdi,QWORD PTR [r12+0x98]
    0x2120a81: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120a86: mov    ebx,eax
    0x2120a88: mov    rdi,QWORD PTR [r12+0x98]
    0x2120a90: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120a95: mov    rdi,QWORD PTR [rsp+0x38]
    0x2120a9a: mov    rsi,rbp
    0x2120a9d: mov    rdx,r13
    0x2120aa0: mov    ecx,ebx
    0x2120aa2: mov    r8d,eax
    0x2120aa5: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120aaa: lea    rbx,[r12+0x3e8]
    0x2120ab2: mov    rdi,QWORD PTR [r12+0x98]
    0x2120aba: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120abf: mov    ebp,eax
    0x2120ac1: mov    rdi,QWORD PTR [r12+0x98]
    0x2120ac9: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120ace: mov    rdi,QWORD PTR [rsp+0x40]
    0x2120ad3: mov    rsi,rbx
    0x2120ad6: mov    rdx,r13
    0x2120ad9: mov    ecx,ebp
    0x2120adb: mov    r8d,eax
    0x2120ade: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120ae3: lea    rbx,[r12+0x400]
    0x2120aeb: mov    rdi,QWORD PTR [r12+0x98]
    0x2120af3: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120af8: mov    ebp,eax
    0x2120afa: mov    rdi,QWORD PTR [r12+0x98]
    0x2120b02: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120b07: mov    rdi,QWORD PTR [rsp+0x8]
    0x2120b0c: mov    rsi,rbx
    0x2120b0f: mov    rdx,r13
    0x2120b12: mov    ecx,ebp
    0x2120b14: mov    r8d,eax
    0x2120b17: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120b1c: lea    rbx,[r12+0x490]
    0x2120b24: mov    rdi,QWORD PTR [r12+0x98]
    0x2120b2c: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120b31: mov    ebp,eax
    0x2120b33: mov    rdi,QWORD PTR [r12+0x98]
    0x2120b3b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120b40: mov    rdi,QWORD PTR [rsp+0x10]
    0x2120b45: mov    rsi,rbx
    0x2120b48: mov    rdx,r13
    0x2120b4b: mov    ecx,ebp
    0x2120b4d: mov    r8d,eax
    0x2120b50: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120b55: lea    rdi,[r12+0x470]
    0x2120b5d: call   1ea0160 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::edit()@plt>
    0x2120b62: mov    rbx,rax
    0x2120b65: mov    rdi,QWORD PTR [r12+0x98]
    0x2120b6d: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120b72: mov    ebp,eax
    0x2120b74: mov    rdi,QWORD PTR [r12+0x98]
    0x2120b7c: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120b81: mov    rdi,QWORD PTR [rsp+0x18]
    0x2120b86: mov    rsi,rbx
    0x2120b89: mov    rdx,r13
    0x2120b8c: mov    ecx,ebp
    0x2120b8e: mov    r8d,eax
    0x2120b91: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120b96: lea    rdi,[r12+0x430]
    0x2120b9e: call   1ee8fa0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::edit()@plt>
    0x2120ba3: mov    rbx,rax
    0x2120ba6: mov    rdi,QWORD PTR [r12+0x98]
    0x2120bae: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120bb3: mov    ebp,eax
    0x2120bb5: mov    rdi,QWORD PTR [r12+0x98]
    0x2120bbd: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120bc2: mov    rdi,QWORD PTR [rsp+0x20]
    0x2120bc7: mov    rsi,rbx
    0x2120bca: mov    rdx,r13
    0x2120bcd: mov    ecx,ebp
    0x2120bcf: mov    r8d,eax
    0x2120bd2: call   1ef7e20 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::ExecuteLeaderQuery(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120bd7: lea    rbx,[r12+0x3d0]
    0x2120bdf: mov    rdi,QWORD PTR [r12+0x98]
    0x2120be7: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120bec: mov    ebp,eax
    0x2120bee: mov    rdi,QWORD PTR [r12+0x98]
    0x2120bf6: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2120bfb: mov    rdi,QWORD PTR [rsp+0x28]
    0x2120c00: mov    rsi,rbx
    0x2120c03: mov    rdx,r13
    0x2120c06: mov    ecx,ebp
    0x2120c08: mov    r8d,eax
    0x2120c0b: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2120c10: jmp    2120d33
    0x2120c15: lea    rbx,[r12+0x3b8]
    0x2120c1d: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2120c22: mov    rdi,rax
    0x2120c25: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x2120c2a: mov    DWORD PTR [rsp],0x0
    0x2120c31: mov    rdx,rsp
    0x2120c34: mov    rdi,rbx
    0x2120c37: mov    esi,eax
    0x2120c39: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2120c3e: lea    rbx,[r12+0x418]
    0x2120c46: call   1faa020 <GameCore::Definitions::GetCommemorationTypeDefinitions()@plt>
    0x2120c4b: mov    rdi,rax
    0x2120c4e: call   1ea2800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::GetCount() const@plt>
    0x2120c53: mov    DWORD PTR [rsp],0x0
    0x2120c5a: mov    rdx,rsp
    0x2120c5d: mov    rdi,rbx
    0x2120c60: mov    esi,eax
    0x2120c62: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2120c67: lea    rbx,[r12+0x3e8]
    0x2120c6f: call   1e54af0 <GameCore::Definitions::GetSettlementPreferenceDefinitions()@plt>
    0x2120c74: mov    rdi,rax
    0x2120c77: call   1f10890 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::GetCount() const@plt>
    0x2120c7c: mov    DWORD PTR [rsp],0x0
    0x2120c83: mov    rdx,rsp
    0x2120c86: mov    rdi,rbx
    0x2120c89: mov    esi,eax
    0x2120c8b: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2120c90: lea    rbx,[r12+0x400]
    0x2120c98: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2120c9d: mov    rdi,rax
    0x2120ca0: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2120ca5: mov    DWORD PTR [rsp],0x0
    0x2120cac: mov    rdx,rsp
    0x2120caf: mov    rdi,rbx
    0x2120cb2: mov    esi,eax
    0x2120cb4: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2120cb9: lea    rbx,[r12+0x490]
    0x2120cc1: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2120cc6: mov    rdi,rax
    0x2120cc9: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2120cce: mov    ebp,eax
    0x2120cd0: mov    r14,rsp
    0x2120cd3: xor    esi,esi
    0x2120cd5: mov    rdi,r14
    0x2120cd8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2120cdd: mov    rdi,rbx
    0x2120ce0: mov    esi,ebp
    0x2120ce2: mov    rdx,r14
    0x2120ce5: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2120cea: lea    rbx,[r12+0x3d0]
    0x2120cf2: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2120cf7: mov    rdi,rax
    0x2120cfa: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2120cff: mov    DWORD PTR [rsp],0x0
    0x2120d06: mov    rdx,rsp
    0x2120d09: mov    rdi,rbx
    0x2120d0c: mov    esi,eax
    0x2120d0e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2120d13: lea    rbx,[r12+0x470]
    0x2120d1b: mov    rbp,rsp
    0x2120d1e: xor    esi,esi
    0x2120d20: mov    rdi,rbp
    0x2120d23: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2120d28: mov    rdi,rbx
    0x2120d2b: mov    rsi,rbp
    0x2120d2e: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x2120d33: mov    rbx,rsp
    0x2120d36: mov    rdi,rbx
    0x2120d39: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2120d3e: lea    rsi,[rip+0xd073a5]        # 2e280ea <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x2aa>
    0x2120d45: mov    rdi,rbx
    0x2120d48: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2120d4d: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2120d52: mov    rdi,rax
    0x2120d55: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x2120d5a: mov    rbx,rax
    0x2120d5d: mov    rax,QWORD PTR [rbx]
    0x2120d60: mov    rbp,QWORD PTR [rax+0x18]
    0x2120d64: mov    rdi,rsp
    0x2120d67: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2120d6c: mov    edx,0xffffffff
    0x2120d71: mov    rdi,rbx
    0x2120d74: mov    rsi,rax
    0x2120d77: call   rbp
    0x2120d79: mov    rbx,rax
    0x2120d7c: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2120d81: mov    rbp,rax
    0x2120d84: mov    rdi,QWORD PTR [r12+0x98]
    0x2120d8c: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2120d91: mov    rdi,rbp
    0x2120d94: mov    esi,eax
    0x2120d96: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2120d9b: test   rax,rax
    0x2120d9e: je     2120e43
    0x2120da4: mov    rdi,rax
    0x2120da7: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x2120dac: mov    rbp,rax
    0x2120daf: mov    rax,QWORD PTR [rbx]
    0x2120db2: mov    rdi,rbx
    0x2120db5: call   QWORD PTR [rax+0x38]
    0x2120db8: mov    rax,QWORD PTR [rbx]
    0x2120dbb: mov    esi,0x1
    0x2120dc0: mov    ecx,0xffffffff
    0x2120dc5: mov    rdi,rbx
    0x2120dc8: mov    rdx,rbp
    0x2120dcb: call   QWORD PTR [rax+0x90]
    0x2120dd1: add    r12,0x4a8
    0x2120dd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2120de0: mov    rax,QWORD PTR [rbx]
    0x2120de3: mov    rdi,rbx
    0x2120de6: call   QWORD PTR [rax+0x20]
    0x2120de9: test   al,al
    0x2120deb: je     2120e48
    0x2120ded: mov    rdi,r12
    0x2120df0: call   1e7d560 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2120df5: mov    rax,QWORD PTR [rbx]
    0x2120df8: xor    esi,esi
    0x2120dfa: mov    rdi,rbx
    0x2120dfd: call   QWORD PTR [rax+0xe8]
    0x2120e03: mov    rbp,rax
    0x2120e06: mov    rdi,r12
    0x2120e09: call   1eedc90 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2120e0e: mov    rdi,rax
    0x2120e11: mov    rsi,rbp
    0x2120e14: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2120e19: mov    rax,QWORD PTR [rbx]
    0x2120e1c: mov    esi,0x1
    0x2120e21: mov    rdi,rbx
    0x2120e24: call   QWORD PTR [rax+0xe8]
    0x2120e2a: mov    rbp,rax
    0x2120e2d: mov    rdi,r12
    0x2120e30: call   1eedc90 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2120e35: lea    rdi,[rax+0x8]
    0x2120e39: mov    rsi,rbp
    0x2120e3c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2120e41: jmp    2120de0
    0x2120e43: test   rbx,rbx
    0x2120e46: je     2120e50
    0x2120e48: mov    rdi,rbx
    0x2120e4b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2120e50: mov    rdi,rsp
    0x2120e53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2120e58: add    rsp,0x48
    0x2120e5c: pop    rbx
    0x2120e5d: pop    r12
    0x2120e5f: pop    r13
    0x2120e61: pop    r14
    0x2120e63: pop    r15
    0x2120e65: pop    rbp
    0x2120e66: ret
    0x2120e67: mov    rbp,rax
    0x2120e6a: jmp    2120e8a
    0x2120e6c: mov    rbp,rax
    0x2120e6f: jmp    2120e8a
    0x2120e71: jmp    2120e7a
    0x2120e73: mov    rbp,rax
    0x2120e76: jmp    2120e8a
    0x2120e78: jmp    2120e7a
    0x2120e7a: mov    rbp,rax
    0x2120e7d: test   rbx,rbx
    0x2120e80: je     2120e8a
    0x2120e82: mov    rdi,rbx
    0x2120e85: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2120e8a: mov    rdi,rsp
    0x2120e8d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2120e92: mov    rdi,rbp
    0x2120e95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21208b0";
}
// XP2 pending 0x211e2b0
void GameCore::AI::GrandStrategic::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x211e2b0: push   rbp
    0x211e2b1: push   r15
    0x211e2b3: push   r14
    0x211e2b5: push   r13
    0x211e2b7: push   r12
    0x211e2b9: push   rbx
    0x211e2ba: sub    rsp,0x158
    0x211e2c1: mov    r14,rsi
    0x211e2c4: mov    r13,rdi
    0x211e2c7: mov    rsi,rsp
    0x211e2ca: mov    rdi,r14
    0x211e2cd: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x211e2d2: lea    rsi,[rsp+0x4]
    0x211e2d7: mov    rdi,r14
    0x211e2da: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x211e2df: mov    edi,DWORD PTR [rsp+0x4]
    0x211e2e3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x211e2e8: mov    QWORD PTR [r13+0x98],rax
    0x211e2ef: lea    rsi,[r13+0x110]
    0x211e2f6: mov    rdi,r14
    0x211e2f9: call   1f29320 <Serialization::IStream& operator>><GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>(Serialization::IStream&, FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>&)@plt>
    0x211e2fe: lea    rsi,[r13+0x1c0]
    0x211e305: mov    rdi,r14
    0x211e308: call   1f1d610 <Serialization::IStream& operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::IStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&)@plt>
    0x211e30d: lea    rsi,[r13+0x1e8]
    0x211e314: mov    rdi,r14
    0x211e317: call   1f1d610 <Serialization::IStream& operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::IStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&)@plt>
    0x211e31c: lea    rsi,[r13+0x210]
    0x211e323: mov    edx,DWORD PTR [rsp]
    0x211e326: mov    DWORD PTR [rsp+0x28],0x9
    0x211e32e: lea    rcx,[rsp+0x28]
    0x211e333: mov    rdi,r14
    0x211e336: mov    r8,rsi
    0x211e339: call   1ebc540 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&>(Serialization::IStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&, int, int&&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&)@plt>
    0x211e33e: cmp    DWORD PTR [rsp],0x4
    0x211e342: ja     211e40d
    0x211e348: lea    rbx,[rsp+0x28]
    0x211e34d: mov    rdi,rbx
    0x211e350: call   1f29200 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211e355: mov    edx,DWORD PTR [rsp]
    0x211e358: mov    DWORD PTR [rsp+0x8],0x3
    0x211e360: lea    rcx,[rsp+0x8]
    0x211e365: mov    rdi,r14
    0x211e368: mov    rsi,rbx
    0x211e36b: mov    r8,rbx
    0x211e36e: call   1e29e60 <Serialization::IStream& Serialization::ReadVersioned<Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >, Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >&>(Serialization::IStream&, Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >&, int, int&&, Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x211e373: lea    rdi,[rsp+0x28]
    0x211e378: call   1ec64f0 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211e37d: cmp    DWORD PTR [rsp],0x2
    0x211e381: ja     211e40d
    0x211e387: lea    rdi,[rsp+0x28]
    0x211e38c: call   1f29200 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211e391: lea    rdi,[rsp+0x8]
    0x211e396: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211e39b: lea    rsi,[rsp+0x8]
    0x211e3a0: mov    rdi,r14
    0x211e3a3: call   1ed6340 <Serialization::IStream& Serialization::operator>><unsigned int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x211e3a8: lea    rbp,[rsp+0x8]
    0x211e3ad: mov    rdi,rbp
    0x211e3b0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x211e3b5: mov    rbx,rax
    0x211e3b8: mov    rdi,rbp
    0x211e3bb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x211e3c0: mov    r15,rax
    0x211e3c3: cmp    rbx,r15
    0x211e3c6: je     211e3f9
    0x211e3c8: lea    r12,[rsp+0x28]
    0x211e3cd: nop    DWORD PTR [rax]
    0x211e3d0: mov    ebp,DWORD PTR [rbx]
    0x211e3d2: mov    rdi,r12
    0x211e3d5: call   1e82580 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x211e3da: mov    rdi,r12
    0x211e3dd: call   1e56470 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x211e3e2: mov    esi,DWORD PTR [rsp+0x4]
    0x211e3e6: mov    rdi,rax
    0x211e3e9: mov    edx,ebp
    0x211e3eb: call   1e95e30 <GameCore::AI::SiteEvaluationJob::Initialize(GameCore::PlayerTypes, unsigned int)@plt>
    0x211e3f0: add    rbx,0x4
    0x211e3f4: cmp    r15,rbx
    0x211e3f7: jne    211e3d0
    0x211e3f9: lea    rdi,[rsp+0x8]
    0x211e3fe: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211e403: lea    rdi,[rsp+0x28]
    0x211e408: call   1ec64f0 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211e40d: lea    r15,[r13+0xe8]
    0x211e414: mov    edx,DWORD PTR [rsp]
    0x211e417: mov    DWORD PTR [rsp+0x28],0x5
    0x211e41f: lea    rcx,[rsp+0x28]
    0x211e424: mov    rdi,r14
    0x211e427: mov    rsi,r15
    0x211e42a: mov    r8,r15
    0x211e42d: call   1e10790 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>, FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&>(Serialization::IStream&, FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&, int, int&&, FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>&)@plt>
    0x211e432: lea    rsi,[r13+0x238]
    0x211e439: mov    rdi,r14
    0x211e43c: call   1e185a0 <Serialization::IStream& operator>><bool, GameCore::AI::GrandStrategic>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic>&)@plt>
    0x211e441: lea    rsi,[r13+0x250]
    0x211e448: mov    edx,DWORD PTR [rsp]
    0x211e44b: mov    DWORD PTR [rsp+0x28],0x6
    0x211e453: mov    BYTE PTR [rsp+0x8],0x0
    0x211e458: lea    rcx,[rsp+0x28]
    0x211e45d: lea    r8,[rsp+0x8]
    0x211e462: mov    rdi,r14
    0x211e465: call   1e28130 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::GrandStrategic>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic>&, int, int&&, bool&&)@plt>
    0x211e46a: lea    rsi,[r13+0x268]
    0x211e471: mov    edx,DWORD PTR [rsp]
    0x211e474: mov    DWORD PTR [rsp+0x28],0xb
    0x211e47c: mov    BYTE PTR [rsp+0x8],0x0
    0x211e481: lea    rcx,[rsp+0x28]
    0x211e486: lea    r8,[rsp+0x8]
    0x211e48b: mov    rdi,r14
    0x211e48e: call   1e28130 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<bool, GameCore::AI::GrandStrategic>, bool>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic>&, int, int&&, bool&&)@plt>
    0x211e493: lea    rdi,[r13+0x280]
    0x211e49a: call   1f983c0 <FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>::edit()@plt>
    0x211e49f: mov    rbx,rax
    0x211e4a2: mov    ebp,DWORD PTR [rsp]
    0x211e4a5: mov    DWORD PTR [rsp+0x8],0x2
    0x211e4ad: lea    r12,[rsp+0x28]
    0x211e4b2: mov    rdi,r12
    0x211e4b5: call   1e51d30 <GameCore::AI::VictoryStrategy::VictoryStrategy()@plt>
    0x211e4ba: lea    rcx,[rsp+0x8]
    0x211e4bf: mov    rdi,r14
    0x211e4c2: mov    rsi,rbx
    0x211e4c5: mov    edx,ebp
    0x211e4c7: mov    r8,r12
    0x211e4ca: call   1e8cc30 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::VictoryStrategy, GameCore::AI::VictoryStrategy>(Serialization::IStream&, GameCore::AI::VictoryStrategy&, int, int&&, GameCore::AI::VictoryStrategy&&)@plt>
    0x211e4cf: lea    rdi,[rsp+0x28]
    0x211e4d4: call   1e303b0 <GameCore::AI::VictoryStrategy::~VictoryStrategy()@plt>
    0x211e4d9: mov    edx,DWORD PTR [rsp]
    0x211e4dc: lea    rsi,[r13+0x430]
    0x211e4e3: cmp    edx,0x6
    0x211e4e6: mov    QWORD PTR [rsp+0x20],r15
    0x211e4eb: ja     211e507
    0x211e4ed: mov    DWORD PTR [rsp+0x28],0x4
    0x211e4f5: lea    rcx,[rsp+0x28]
    0x211e4fa: mov    rdi,r14
    0x211e4fd: mov    r8,rsi
    0x211e500: call   1fb2f90 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&, int, int&&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&)@plt>
    0x211e505: jmp    211e50f
    0x211e507: mov    rdi,r14
    0x211e50a: call   1faee10 <Serialization::IStream& Serialization::operator>><FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions>(Serialization::IStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&)@plt>
    0x211e50f: lea    rbx,[r13+0x450]
    0x211e516: lea    rbp,[rsp+0x28]
    0x211e51b: xor    esi,esi
    0x211e51d: mov    rdi,rbp
    0x211e520: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211e525: mov    rdi,rbx
    0x211e528: mov    rsi,rbp
    0x211e52b: call   1f3ee20 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x211e530: mov    edx,DWORD PTR [rsp]
    0x211e533: mov    DWORD PTR [rsp+0x28],0xa
    0x211e53b: lea    rcx,[rsp+0x28]
    0x211e540: mov    rdi,r14
    0x211e543: mov    rsi,rbx
    0x211e546: mov    r8,rbx
    0x211e549: call   1fb2f90 <Serialization::IStream& Serialization::ReadVersioned<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&>(Serialization::IStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&, int, int&&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>&)@plt>
    0x211e54e: lea    r12,[r13+0x190]
    0x211e555: mov    edx,DWORD PTR [rsp]
    0x211e558: mov    DWORD PTR [rsp+0x28],0x8
    0x211e560: lea    rcx,[rsp+0x28]
    0x211e565: mov    rdi,r14
    0x211e568: mov    rsi,r12
    0x211e56b: mov    r8,r12
    0x211e56e: call   1f02400 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::UnitProduction, GameCore::AI::UnitProduction&>(Serialization::IStream&, GameCore::AI::UnitProduction&, int, int&&, GameCore::AI::UnitProduction&)@plt>
    0x211e573: lea    rbx,[r13+0x388]
    0x211e57a: mov    rdi,rbx
    0x211e57d: call   1f04b00 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>::edit()@plt>
    0x211e582: mov    rbp,rax
    0x211e585: lea    r15,[rsp+0x28]
    0x211e58a: xor    esi,esi
    0x211e58c: mov    rdi,r15
    0x211e58f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211e594: mov    rdi,rbp
    0x211e597: mov    rsi,r15
    0x211e59a: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x211e59f: mov    edx,DWORD PTR [rsp]
    0x211e5a2: mov    DWORD PTR [rsp+0x28],0xc
    0x211e5aa: lea    rcx,[rsp+0x28]
    0x211e5af: mov    rdi,r14
    0x211e5b2: mov    rsi,rbx
    0x211e5b5: mov    r8,rbx
    0x211e5b8: call   1e92ea0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>&>(Serialization::IStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>&, int, int&&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>&)@plt>
    0x211e5bd: cmp    QWORD PTR [r13+0x98],0x0
    0x211e5c5: je     211e63a
    0x211e5c7: mov    rdi,r13
    0x211e5ca: call   1e88080 <GameCore::AI::GrandStrategic::InitializeSignals()@plt>
    0x211e5cf: mov    rdi,r13
    0x211e5d2: call   1e50f90 <GameCore::AI::GrandStrategic::InitArchive()@plt>
    0x211e5d7: mov    rdi,QWORD PTR [rsp+0x20]
    0x211e5dc: call   1f25670 <FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x211e5e1: mov    rbp,rax
    0x211e5e4: mov    rdi,rbp
    0x211e5e7: call   1e3d920 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x211e5ec: mov    rbx,rax
    0x211e5ef: mov    rdi,rbp
    0x211e5f2: call   1ef2d10 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x211e5f7: mov    r14,rax
    0x211e5fa: cmp    rbx,r14
    0x211e5fd: je     211e63a
    0x211e5ff: lea    r15,[rsp+0x120]
    0x211e607: nop    WORD PTR [rax+rax*1+0x0]
    0x211e610: mov    rdi,r15
    0x211e613: mov    rsi,r13
    0x211e616: call   2124080 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function<GameCore::AI::GrandStrategic::Read(Serialization::IStream&)::$_16, void>(GameCore::AI::GrandStrategic::Read(Serialization::IStream&)::$_16)>
    0x211e61b: mov    rdi,rbx
    0x211e61e: mov    rsi,r15
    0x211e621: call   1f68eb0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitializeFromLoad(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>)@plt>
    0x211e626: mov    rdi,r15
    0x211e629: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x211e62e: add    rbx,0x160
    0x211e635: cmp    r14,rbx
    0x211e638: jne    211e610
    0x211e63a: mov    rsi,QWORD PTR [r13+0x98]
    0x211e641: mov    rdi,r12
    0x211e644: call   1f90ee0 <GameCore::AI::UnitProduction::Initialize(GameCore::Player::Instance*)@plt>
    0x211e649: add    rsp,0x158
    0x211e650: pop    rbx
    0x211e651: pop    r12
    0x211e653: pop    r13
    0x211e655: pop    r14
    0x211e657: pop    r15
    0x211e659: pop    rbp
    0x211e65a: ret
    0x211e65b: jmp    211e67c
    0x211e65d: mov    rbx,rax
    0x211e660: jmp    211e689
    0x211e662: mov    rbx,rax
    0x211e665: jmp    211e689
    0x211e667: mov    rbx,rax
    0x211e66a: lea    rdi,[rsp+0x28]
    0x211e66f: call   1e303b0 <GameCore::AI::VictoryStrategy::~VictoryStrategy()@plt>
    0x211e674: mov    rdi,rbx
    0x211e677: call   1f76d40 <_Unwind_Resume@plt>
    0x211e67c: mov    rbx,rax
    0x211e67f: lea    rdi,[rsp+0x8]
    0x211e684: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211e689: lea    rdi,[rsp+0x28]
    0x211e68e: call   1ec64f0 <Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211e693: mov    rdi,rbx
    0x211e696: call   1f76d40 <_Unwind_Resume@plt>
    0x211e69b: mov    rbx,rax
    0x211e69e: lea    rdi,[rsp+0x120]
    0x211e6a6: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x211e6ab: mov    rdi,rbx
    0x211e6ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211e2b0";
}
// XP2 pending 0x211e180
void GameCore::AI::GrandStrategic::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x211e180: push   r14
    0x211e182: push   rbx
    0x211e183: push   rax
    0x211e184: mov    rbx,rsi
    0x211e187: mov    r14,rdi
    0x211e18a: mov    DWORD PTR [rsp+0x4],0xc
    0x211e192: lea    rsi,[rsp+0x4]
    0x211e197: mov    rdi,rbx
    0x211e19a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x211e19f: mov    rdi,QWORD PTR [r14+0x98]
    0x211e1a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211e1ab: mov    DWORD PTR [rsp],eax
    0x211e1ae: mov    rsi,rsp
    0x211e1b1: mov    rdi,rbx
    0x211e1b4: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x211e1b9: lea    rsi,[r14+0x110]
    0x211e1c0: mov    rdi,rbx
    0x211e1c3: call   1f7d610 <Serialization::OStream& operator<< <GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<GameCore::AI::CityPlanner, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e1c8: lea    rsi,[r14+0x1c0]
    0x211e1cf: mov    rdi,rbx
    0x211e1d2: call   1fa1cf0 <Serialization::OStream& operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e1d7: lea    rsi,[r14+0x1e8]
    0x211e1de: mov    rdi,rbx
    0x211e1e1: call   1fa1cf0 <Serialization::OStream& operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e1e6: lea    rsi,[r14+0x210]
    0x211e1ed: mov    rdi,rbx
    0x211e1f0: call   1fa1cf0 <Serialization::OStream& operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e1f5: lea    rsi,[r14+0xe8]
    0x211e1fc: mov    rdi,rbx
    0x211e1ff: call   1e75bf0 <Serialization::OStream& operator<< <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e204: lea    rsi,[r14+0x238]
    0x211e20b: mov    rdi,rbx
    0x211e20e: call   1dfea00 <Serialization::OStream& operator<< <bool, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e213: lea    rsi,[r14+0x250]
    0x211e21a: mov    rdi,rbx
    0x211e21d: call   1dfea00 <Serialization::OStream& operator<< <bool, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e222: lea    rsi,[r14+0x268]
    0x211e229: mov    rdi,rbx
    0x211e22c: call   1dfea00 <Serialization::OStream& operator<< <bool, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e231: lea    rsi,[r14+0x280]
    0x211e238: mov    rdi,rbx
    0x211e23b: call   1ef1cb0 <Serialization::OStream& operator<< <GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<GameCore::AI::VictoryStrategy, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e240: lea    rsi,[r14+0x430]
    0x211e247: mov    rdi,rbx
    0x211e24a: call   1e12280 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions>(Serialization::OStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> const&)@plt>
    0x211e24f: lea    rsi,[r14+0x450]
    0x211e256: mov    rdi,rbx
    0x211e259: call   1e12280 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions>(Serialization::OStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> const&)@plt>
    0x211e25e: lea    rsi,[r14+0x190]
    0x211e265: mov    rdi,rbx
    0x211e268: call   1e67940 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::UnitProduction const&)@plt>
    0x211e26d: lea    rsi,[r14+0x388]
    0x211e274: mov    rdi,rbx
    0x211e277: call   1ec6e40 <Serialization::OStream& operator<< <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic>(Serialization::OStream&, FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::GrandStrategic> const&)@plt>
    0x211e27c: add    rsp,0x8
    0x211e280: pop    rbx
    0x211e281: pop    r14
    0x211e283: ret
    */
    throw "TODO: reconstruct 0x211e180";
}
// XP2 pending 0x2123400
bool GameCore::AI::GrandStrategic::AddPrimaryRegion(GameCore::IDType regionId) {
    /* XP2 assembly
    0x2123400: push   rbp
    0x2123401: push   r15
    0x2123403: push   r14
    0x2123405: push   r13
    0x2123407: push   r12
    0x2123409: push   rbx
    0x212340a: push   rax
    0x212340b: mov    r12,rdi
    0x212340e: mov    DWORD PTR [rsp],esi
    0x2123411: lea    rbx,[r12+0x1d0]
    0x2123419: mov    rdi,rbx
    0x212341c: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2123421: mov    rbp,rax
    0x2123424: mov    rdi,rbx
    0x2123427: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x212342c: cmp    rbp,rax
    0x212342f: je     212344e
    0x2123431: mov    ecx,DWORD PTR [rsp]
    0x2123434: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123440: cmp    DWORD PTR [rbp+0x0],ecx
    0x2123443: je     212344e
    0x2123445: add    rbp,0x4
    0x2123449: cmp    rax,rbp
    0x212344c: jne    2123440
    0x212344e: mov    rdi,rbx
    0x2123451: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2123456: cmp    rbp,rax
    0x2123459: je     212346c
    0x212345b: mov    al,0x1
    0x212345d: add    rsp,0x8
    0x2123461: pop    rbx
    0x2123462: pop    r12
    0x2123464: pop    r13
    0x2123466: pop    r14
    0x2123468: pop    r15
    0x212346a: pop    rbp
    0x212346b: ret
    0x212346c: lea    rdi,[r12+0x1c0]
    0x2123474: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2123479: mov    r15,rsp
    0x212347c: mov    rdi,rax
    0x212347f: mov    rsi,r15
    0x2123482: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x2123487: lea    r14,[r12+0x1e8]
    0x212348f: mov    rdi,r14
    0x2123492: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x2123497: mov    rbx,rax
    0x212349a: mov    rdi,r14
    0x212349d: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21234a2: mov    rdi,rax
    0x21234a5: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21234aa: mov    rbp,rax
    0x21234ad: mov    rdi,r14
    0x21234b0: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21234b5: mov    rdi,rax
    0x21234b8: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21234bd: mov    rdi,rbp
    0x21234c0: mov    rsi,rax
    0x21234c3: mov    rdx,r15
    0x21234c6: call   1fa6f40 <unsigned int* std::__1::remove<unsigned int*, unsigned int>(unsigned int*, unsigned int*, unsigned int const&)@plt>
    0x21234cb: mov    rbp,rax
    0x21234ce: mov    rdi,r14
    0x21234d1: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21234d6: mov    rdi,rax
    0x21234d9: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21234de: mov    rdi,rbx
    0x21234e1: mov    rsi,rbp
    0x21234e4: mov    rdx,rax
    0x21234e7: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x21234ec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21234f1: mov    rcx,QWORD PTR [rax]
    0x21234f4: mov    rdi,rax
    0x21234f7: call   QWORD PTR [rcx+0x110]
    0x21234fd: mov    r15,rax
    0x2123500: mov    esi,DWORD PTR [rsp]
    0x2123503: mov    rdi,r15
    0x2123506: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x212350b: mov    rbp,rax
    0x212350e: test   rbp,rbp
    0x2123511: je     212345b
    0x2123517: mov    rdi,rbp
    0x212351a: call   1f67030 <GameCore::Map::Region::Instance::begin() const@plt>
    0x212351f: mov    rbx,rax
    0x2123522: mov    rdi,rbp
    0x2123525: call   1fa2af0 <GameCore::Map::Region::Instance::end() const@plt>
    0x212352a: mov    r13,rax
    0x212352d: cmp    rbx,r13
    0x2123530: je     212345b
    0x2123536: add    r12,0x1f8
    0x212353d: nop    DWORD PTR [rax]
    0x2123540: mov    esi,DWORD PTR [rbx]
    0x2123542: mov    rdi,r15
    0x2123545: call   1e556d0 <GameCore::Map::Region::Container::GetChokepoint(int) const@plt>
    0x212354a: mov    rbp,rax
    0x212354d: mov    rdi,rbp
    0x2123550: call   1f9f5f0 <GameCore::Map::Region::Chokepoint::GetFront() const@plt>
    0x2123555: cmp    eax,DWORD PTR [rsp]
    0x2123558: jne    2123570
    0x212355a: mov    rdi,rbp
    0x212355d: call   1fb19b0 <GameCore::Map::Region::Chokepoint::GetBack() const@plt>
    0x2123562: jmp    2123578
    0x2123564: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123570: mov    rdi,rbp
    0x2123573: call   1f9f5f0 <GameCore::Map::Region::Chokepoint::GetFront() const@plt>
    0x2123578: mov    DWORD PTR [rsp+0x4],eax
    0x212357c: mov    rdi,r12
    0x212357f: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2123584: mov    rbp,rax
    0x2123587: mov    rdi,r12
    0x212358a: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x212358f: cmp    rbp,rax
    0x2123592: je     21235ae
    0x2123594: mov    ecx,DWORD PTR [rsp+0x4]
    0x2123598: nop    DWORD PTR [rax+rax*1+0x0]
    0x21235a0: cmp    DWORD PTR [rbp+0x0],ecx
    0x21235a3: je     21235ae
    0x21235a5: add    rbp,0x4
    0x21235a9: cmp    rax,rbp
    0x21235ac: jne    21235a0
    0x21235ae: mov    rdi,r12
    0x21235b1: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21235b6: cmp    rbp,rax
    0x21235b9: jne    21235d0
    0x21235bb: mov    rdi,r14
    0x21235be: call   1f4f6d0 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::GrandStrategic>::edit()@plt>
    0x21235c3: mov    rdi,rax
    0x21235c6: lea    rsi,[rsp+0x4]
    0x21235cb: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x21235d0: add    rbx,0x4
    0x21235d4: cmp    rbx,r13
    0x21235d7: jne    2123540
    0x21235dd: jmp    212345b
    */
    throw "TODO: reconstruct 0x2123400";
}
#endif // XP2 scaffold
