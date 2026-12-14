#include "xp2/GameCore/AI/CityPlanner.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fe2510
GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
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
    xp2::unimplemented(0x1fe2510);
}

// XP2 pending 0x1fe5030
GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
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
    xp2::unimplemented(0x1fe5030);
}

// XP2 pending 0x21127e0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & CityPlanner::EditDistrictPreferences() {
    /* XP2 assembly
    0x21127e0: lea    rax,[rdi+0x40]
    0x21127e4: ret
    */
    xp2::unimplemented(0x21127e0);
}

// XP2 pending 0x21135a0
xp2::Type<"GameCore::AI::CityPlanner::CityEvaluation"> & CityPlanner::GetSettlePreferences() {
    /* XP2 assembly
    0x21135a0: lea    rax,[rdi+0x10]
    0x21135a4: ret
    */
    xp2::unimplemented(0x21135a0);
}

// XP2 pending 0x211ea90
void CityPlanner::Initialize(GameCore::Player::Instance * player) {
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
    xp2::unimplemented(0x211ea90);
}

// XP2 pending 0x211ecc0
xp2::Type<"AutoVariableString"> CityPlanner::toString() const {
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
    xp2::unimplemented(0x211ecc0);
}

// XP2 pending 0x211ee60
CityPlanner::CityPlanner() {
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
    xp2::unimplemented(0x211ee60);
}

// XP2 pending 0x211eee0
CityPlanner::~CityPlanner() {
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
    xp2::unimplemented(0x211eee0);
}

// XP2 pending 0x211ef20
void CityPlanner::Uninitialize() {
    /* XP2 assembly
    0x211ef20: add    rdi,0x10
    0x211ef24: jmp    1f0edc0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x211ef20);
}

// XP2 pending 0x211ef30
void CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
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
    xp2::unimplemented(0x211ef30);
}

// XP2 pending 0x211f030
void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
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
    xp2::unimplemented(0x211f030);
}

// XP2 pending 0x211f060
void CityPlanner::InitializeCityPriorities(const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & yieldAdvantages, xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & yieldPreferences) const {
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
    xp2::unimplemented(0x211f060);
}

// XP2 pending 0x211f220
bool CityPlanner::EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const {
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
    xp2::unimplemented(0x211f220);
}

// XP2 pending 0x211f6e0
xp2::Type<"GameAttribute"> CityPlanner::ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const {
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
    xp2::unimplemented(0x211f6e0);
}

// XP2 pending 0x211fab0
bool CityPlanner::DesiresTradeUnit() const {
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
    xp2::unimplemented(0x211fab0);
}

// XP2 pending 0x211fdf0
void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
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
    xp2::unimplemented(0x211fdf0);
}

// XP2 pending 0x2127bc0
void CityPlanner::SetBaseExpansionScore(int baseScore) {
    /* XP2 assembly
    0x2127bc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2127bc3: cmp    eax,esi
    0x2127bc5: cmovle esi,eax
    0x2127bc8: mov    DWORD PTR [rdi+0x8],esi
    0x2127bcb: ret
    */
    xp2::unimplemented(0x2127bc0);
}

// XP2 pending 0x2127bd0
int CityPlanner::GetExpansionScore() const {
    /* XP2 assembly
    0x2127bd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2127bd3: ret
    */
    xp2::unimplemented(0x2127bd0);
}

// XP2 pending 0x2127d70
void CityPlanner::ChangeExpansionScore(int delta) {
    /* XP2 assembly
    0x2127d70: add    DWORD PTR [rdi+0x8],esi
    0x2127d73: ret
    */
    xp2::unimplemented(0x2127d70);
}

// XP2 pending 0x212e920
GameCore::AI::CityPlanner & CityPlanner::operator=(const GameCore::AI::CityPlanner &) {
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
    xp2::unimplemented(0x212e920);
}

// XP2 pending 0x21d6600
int CityPlanner::GetTurnsSinceLastCityFounding() const {
    /* XP2 assembly
    0x21d6600: mov    eax,DWORD PTR [rdi+0xc]
    0x21d6603: ret
    */
    xp2::unimplemented(0x21d6600);
}

} // namespace xp2::GameCore::AI
