#include "xp2/GameCore/WorldBuilder/Player/Manager.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6cbf0
GameCore::WorldBuilder::Player::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d6cbf0: push   rax
    0x2d6cbf1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6cbf6: mov    rdi,rax
    0x2d6cbf9: call   1e16610 <GameCore::WorldBuilder::Manager::GetPlayerManager()@plt>
    0x2d6cbfe: pop    rcx
    0x2d6cbff: ret
    */
    xp2::unimplemented(0x2d6cbf0);
}

// XP2 pending 0x2d6cc00
bool Manager::DoInitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6cc00: push   rbp
    0x2d6cc01: push   r14
    0x2d6cc03: push   rbx
    0x2d6cc04: sub    rsp,0x20
    0x2d6cc08: mov    ebx,esi
    0x2d6cc0a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6cc0f: mov    rdi,rax
    0x2d6cc12: mov    esi,ebx
    0x2d6cc14: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6cc19: test   al,al
    0x2d6cc1b: je     2d6cd50
    0x2d6cc21: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6cc26: mov    rdi,rax
    0x2d6cc29: mov    esi,ebx
    0x2d6cc2b: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6cc30: mov    r14,rax
    0x2d6cc33: mov    rdi,r14
    0x2d6cc36: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6cc3b: xor    ebp,ebp
    0x2d6cc3d: cmp    eax,0x3
    0x2d6cc40: ja     2d6cd52
    0x2d6cc46: cmp    eax,0x2
    0x2d6cc49: je     2d6cd52
    0x2d6cc4f: mov    rdi,r14
    0x2d6cc52: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc57: cmp    eax,0xffffffff
    0x2d6cc5a: je     2d6cc81
    0x2d6cc5c: mov    rdi,r14
    0x2d6cc5f: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc64: test   eax,eax
    0x2d6cc66: je     2d6cc81
    0x2d6cc68: mov    rdi,r14
    0x2d6cc6b: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc70: cmp    eax,0xffffffff
    0x2d6cc73: je     2d6cc81
    0x2d6cc75: mov    rdi,r14
    0x2d6cc78: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc7d: test   eax,eax
    0x2d6cc7f: jne    2d6ccbf
    0x2d6cc81: mov    rdi,r14
    0x2d6cc84: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6cc89: test   eax,eax
    0x2d6cc8b: jne    2d6cca8
    0x2d6cc8d: mov    rdi,r14
    0x2d6cc90: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6cc95: test   eax,eax
    0x2d6cc97: jne    2d6cca8
    0x2d6cc99: lea    rsi,[rip+0x1d081b]        # 2f3d4bb <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x23fb>
    0x2d6cca0: mov    rdi,r14
    0x2d6cca3: call   1ef6750 <GameCore::Configuration::Player::Instance::SetLeaderTypeName(char const*)@plt>
    0x2d6cca8: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6ccad: mov    rdi,rax
    0x2d6ccb0: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6ccb5: mov    edi,ebx
    0x2d6ccb7: mov    rsi,rax
    0x2d6ccba: call   1e2d970 <GameCore::Game::Initializer::ResolveRandomLeader(GameCore::PlayerTypes, GameCore::Configuration::Game::Instance&)@plt>
    0x2d6ccbf: lea    rdi,[rsp+0x8]
    0x2d6ccc4: mov    esi,0x2fa6252b
    0x2d6ccc9: mov    edx,0x237ddda8
    0x2d6ccce: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6ccd3: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6ccd8: mov    rdi,rax
    0x2d6ccdb: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6cce0: mov    rdi,rax
    0x2d6cce3: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6cce8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6cced: mov    esi,ebx
    0x2d6ccef: mov    rdx,rax
    0x2d6ccf2: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ccf7: mov    rdi,r14
    0x2d6ccfa: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6ccff: mov    bpl,0x1
    0x2d6cd02: cmp    eax,0xffffffff
    0x2d6cd05: je     2d6cd52
    0x2d6cd07: lea    r14,[rsp+0x10]
    0x2d6cd0c: mov    rdi,r14
    0x2d6cd0f: call   1f05a40 <GameCore::Player::InitializationParameters::InitializationParameters()@plt>
    0x2d6cd14: mov    BYTE PTR [rsp+0x18],0x1
    0x2d6cd19: mov    DWORD PTR [rsp+0x10],ebx
    0x2d6cd1d: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2d6cd22: mov    rdi,rax
    0x2d6cd25: mov    rsi,r14
    0x2d6cd28: call   1eaedc0 <GameCore::Player::Manager::InitializePlayer(GameCore::Player::InitializationParameters const&)@plt>
    0x2d6cd2d: call   1e6e630 <GameCore::Player::Manager::Edit()@plt>
    0x2d6cd32: mov    rdi,rax
    0x2d6cd35: mov    esi,ebx
    0x2d6cd37: call   1f0a7f0 <GameCore::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2d6cd3c: mov    rdi,rax
    0x2d6cd3f: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2d6cd44: xor    esi,esi
    0x2d6cd46: mov    rdi,rax
    0x2d6cd49: call   1ebf9c0 <GameCore::Player::Eras::SetEra(GameCore::EraTypes)@plt>
    0x2d6cd4e: jmp    2d6cd52
    0x2d6cd50: xor    ebp,ebp
    0x2d6cd52: mov    eax,ebp
    0x2d6cd54: add    rsp,0x20
    0x2d6cd58: pop    rbx
    0x2d6cd59: pop    r14
    0x2d6cd5b: pop    rbp
    0x2d6cd5c: ret
    */
    xp2::unimplemented(0x2d6cc00);
}

// XP2 pending 0x2d6cd60
void Manager::OnPlayerAdded() {
    /* XP2 assembly
    0x2d6cd60: push   rax
    0x2d6cd61: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6cd66: mov    rcx,QWORD PTR [rax]
    0x2d6cd69: mov    r8,QWORD PTR [rcx+0x90]
    0x2d6cd70: lea    rdx,[rip+0x21f81f]        # 2f8c596 <rapidjson::internal::Pow10(int)::e+0xa86>
    0x2d6cd77: mov    esi,0x2
    0x2d6cd7c: xor    ecx,ecx
    0x2d6cd7e: mov    rdi,rax
    0x2d6cd81: pop    rax
    0x2d6cd82: jmp    r8
    */
    xp2::unimplemented(0x2d6cd60);
}

// XP2 pending 0x2d6ce30
void Manager::OnPlayerRemoved(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ce30: push   r14
    0x2d6ce32: push   rbx
    0x2d6ce33: push   rax
    0x2d6ce34: mov    ebx,edi
    0x2d6ce36: mov    r14,rsp
    0x2d6ce39: mov    rdi,r14
    0x2d6ce3c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6ce41: mov    rdi,r14
    0x2d6ce44: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6ce49: mov    rcx,QWORD PTR [rax]
    0x2d6ce4c: mov    rdi,rax
    0x2d6ce4f: mov    esi,ebx
    0x2d6ce51: call   QWORD PTR [rcx+0x20]
    0x2d6ce54: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6ce59: mov    rbx,rax
    0x2d6ce5c: mov    rax,QWORD PTR [rbx]
    0x2d6ce5f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6ce66: mov    rdi,rsp
    0x2d6ce69: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6ce6e: lea    rdx,[rip+0x21f73a]        # 2f8c5af <rapidjson::internal::Pow10(int)::e+0xa9f>
    0x2d6ce75: mov    esi,0x2
    0x2d6ce7a: mov    rdi,rbx
    0x2d6ce7d: mov    rcx,rax
    0x2d6ce80: call   r14
    0x2d6ce83: mov    rdi,rsp
    0x2d6ce86: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6ce8b: add    rsp,0x8
    0x2d6ce8f: pop    rbx
    0x2d6ce90: pop    r14
    0x2d6ce92: ret
    0x2d6ce93: mov    rbx,rax
    0x2d6ce96: mov    rdi,rsp
    0x2d6ce99: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6ce9e: mov    rdi,rbx
    0x2d6cea1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6ce30);
}

// XP2 pending 0x2d6d150
void Manager::OnPlayerEdited(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6d150: push   r14
    0x2d6d152: push   rbx
    0x2d6d153: push   rax
    0x2d6d154: mov    ebx,edi
    0x2d6d156: mov    r14,rsp
    0x2d6d159: mov    rdi,r14
    0x2d6d15c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d161: mov    rdi,r14
    0x2d6d164: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d169: mov    rcx,QWORD PTR [rax]
    0x2d6d16c: mov    rdi,rax
    0x2d6d16f: mov    esi,ebx
    0x2d6d171: call   QWORD PTR [rcx+0x20]
    0x2d6d174: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d179: mov    rbx,rax
    0x2d6d17c: mov    rax,QWORD PTR [rbx]
    0x2d6d17f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6d186: mov    rdi,rsp
    0x2d6d189: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d18e: lea    rdx,[rip+0x21f435]        # 2f8c5ca <rapidjson::internal::Pow10(int)::e+0xaba>
    0x2d6d195: mov    esi,0x2
    0x2d6d19a: mov    rdi,rbx
    0x2d6d19d: mov    rcx,rax
    0x2d6d1a0: call   r14
    0x2d6d1a3: mov    rdi,rsp
    0x2d6d1a6: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d1ab: add    rsp,0x8
    0x2d6d1af: pop    rbx
    0x2d6d1b0: pop    r14
    0x2d6d1b2: ret
    0x2d6d1b3: mov    rbx,rax
    0x2d6d1b6: mov    rdi,rsp
    0x2d6d1b9: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d1be: mov    rdi,rbx
    0x2d6d1c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d150);
}

// XP2 pending 0x2d6d470
void Manager::OnPlayerTechEdited(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress) {
    /* XP2 assembly
    0x2d6d470: push   rbp
    0x2d6d471: push   r15
    0x2d6d473: push   r14
    0x2d6d475: push   rbx
    0x2d6d476: push   rax
    0x2d6d477: mov    r14d,edx
    0x2d6d47a: mov    r15d,esi
    0x2d6d47d: mov    ebx,edi
    0x2d6d47f: mov    rbp,rsp
    0x2d6d482: mov    rdi,rbp
    0x2d6d485: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d48a: mov    rdi,rbp
    0x2d6d48d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d492: mov    rcx,QWORD PTR [rax]
    0x2d6d495: mov    rdi,rax
    0x2d6d498: mov    esi,ebx
    0x2d6d49a: call   QWORD PTR [rcx+0x20]
    0x2d6d49d: mov    rdi,rsp
    0x2d6d4a0: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d4a5: mov    rcx,QWORD PTR [rax]
    0x2d6d4a8: mov    rdi,rax
    0x2d6d4ab: mov    esi,r15d
    0x2d6d4ae: call   QWORD PTR [rcx+0x20]
    0x2d6d4b1: mov    rdi,rsp
    0x2d6d4b4: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d4b9: mov    rcx,QWORD PTR [rax]
    0x2d6d4bc: mov    rdi,rax
    0x2d6d4bf: mov    esi,r14d
    0x2d6d4c2: call   QWORD PTR [rcx+0x20]
    0x2d6d4c5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d4ca: mov    rbx,rax
    0x2d6d4cd: mov    rax,QWORD PTR [rbx]
    0x2d6d4d0: mov    rbp,QWORD PTR [rax+0x90]
    0x2d6d4d7: mov    rdi,rsp
    0x2d6d4da: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d4df: lea    rdx,[rip+0x21f0fe]        # 2f8c5e4 <rapidjson::internal::Pow10(int)::e+0xad4>
    0x2d6d4e6: mov    esi,0x2
    0x2d6d4eb: mov    rdi,rbx
    0x2d6d4ee: mov    rcx,rax
    0x2d6d4f1: call   rbp
    0x2d6d4f3: mov    rdi,rsp
    0x2d6d4f6: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d4fb: add    rsp,0x8
    0x2d6d4ff: pop    rbx
    0x2d6d500: pop    r14
    0x2d6d502: pop    r15
    0x2d6d504: pop    rbp
    0x2d6d505: ret
    0x2d6d506: mov    rbx,rax
    0x2d6d509: mov    rdi,rsp
    0x2d6d50c: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d511: mov    rdi,rbx
    0x2d6d514: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d470);
}

// XP2 pending 0x2d6d680
void Manager::OnPlayerCivicEdited(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress) {
    /* XP2 assembly
    0x2d6d680: push   rbp
    0x2d6d681: push   r15
    0x2d6d683: push   r14
    0x2d6d685: push   rbx
    0x2d6d686: push   rax
    0x2d6d687: mov    r14d,edx
    0x2d6d68a: mov    r15d,esi
    0x2d6d68d: mov    ebx,edi
    0x2d6d68f: mov    rbp,rsp
    0x2d6d692: mov    rdi,rbp
    0x2d6d695: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6d69a: mov    rdi,rbp
    0x2d6d69d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6a2: mov    rcx,QWORD PTR [rax]
    0x2d6d6a5: mov    rdi,rax
    0x2d6d6a8: mov    esi,ebx
    0x2d6d6aa: call   QWORD PTR [rcx+0x20]
    0x2d6d6ad: mov    rdi,rsp
    0x2d6d6b0: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6b5: mov    rcx,QWORD PTR [rax]
    0x2d6d6b8: mov    rdi,rax
    0x2d6d6bb: mov    esi,r15d
    0x2d6d6be: call   QWORD PTR [rcx+0x20]
    0x2d6d6c1: mov    rdi,rsp
    0x2d6d6c4: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6d6c9: mov    rcx,QWORD PTR [rax]
    0x2d6d6cc: mov    rdi,rax
    0x2d6d6cf: mov    esi,r14d
    0x2d6d6d2: call   QWORD PTR [rcx+0x20]
    0x2d6d6d5: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6d6da: mov    rbx,rax
    0x2d6d6dd: mov    rax,QWORD PTR [rbx]
    0x2d6d6e0: mov    rbp,QWORD PTR [rax+0x90]
    0x2d6d6e7: mov    rdi,rsp
    0x2d6d6ea: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6d6ef: lea    rdx,[rip+0x21ef0c]        # 2f8c602 <rapidjson::internal::Pow10(int)::e+0xaf2>
    0x2d6d6f6: mov    esi,0x2
    0x2d6d6fb: mov    rdi,rbx
    0x2d6d6fe: mov    rcx,rax
    0x2d6d701: call   rbp
    0x2d6d703: mov    rdi,rsp
    0x2d6d706: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d70b: add    rsp,0x8
    0x2d6d70f: pop    rbx
    0x2d6d710: pop    r14
    0x2d6d712: pop    r15
    0x2d6d714: pop    rbp
    0x2d6d715: ret
    0x2d6d716: mov    rbx,rax
    0x2d6d719: mov    rdi,rsp
    0x2d6d71c: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6d721: mov    rdi,rbx
    0x2d6d724: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d680);
}

// XP2 pending 0x2d6dc00
void Manager::OnStartPosChanged(int iPlot) {
    /* XP2 assembly
    0x2d6dc00: push   r14
    0x2d6dc02: push   rbx
    0x2d6dc03: push   rax
    0x2d6dc04: mov    ebx,edi
    0x2d6dc06: mov    r14,rsp
    0x2d6dc09: mov    rdi,r14
    0x2d6dc0c: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d6dc11: mov    rdi,r14
    0x2d6dc14: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d6dc19: mov    rcx,QWORD PTR [rax]
    0x2d6dc1c: mov    rdi,rax
    0x2d6dc1f: mov    esi,ebx
    0x2d6dc21: call   QWORD PTR [rcx+0x20]
    0x2d6dc24: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d6dc29: mov    rbx,rax
    0x2d6dc2c: mov    rax,QWORD PTR [rbx]
    0x2d6dc2f: mov    r14,QWORD PTR [rax+0x90]
    0x2d6dc36: mov    rdi,rsp
    0x2d6dc39: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d6dc3e: lea    rdx,[rip+0x21e9dc]        # 2f8c621 <rapidjson::internal::Pow10(int)::e+0xb11>
    0x2d6dc45: mov    esi,0x2
    0x2d6dc4a: mov    rdi,rbx
    0x2d6dc4d: mov    rcx,rax
    0x2d6dc50: call   r14
    0x2d6dc53: mov    rdi,rsp
    0x2d6dc56: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6dc5b: add    rsp,0x8
    0x2d6dc5f: pop    rbx
    0x2d6dc60: pop    r14
    0x2d6dc62: ret
    0x2d6dc63: mov    rbx,rax
    0x2d6dc66: mov    rdi,rsp
    0x2d6dc69: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d6dc6e: mov    rdi,rbx
    0x2d6dc71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6dc00);
}

// XP2 pending 0x2d6dcb0
Manager::Manager() {
    /* XP2 assembly
    0x2d6dcb0: ret
    */
    xp2::unimplemented(0x2d6dcb0);
}

// XP2 pending 0x2d6dcc0
Manager::~Manager() {
    /* XP2 assembly
    0x2d6dcc0: ret
    */
    xp2::unimplemented(0x2d6dcc0);
}

// XP2 pending 0x2d6dcd0
void Manager::Initialize() {
    /* XP2 assembly
    0x2d6dcd0: ret
    */
    xp2::unimplemented(0x2d6dcd0);
}

// XP2 pending 0x2d6dce0
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2d6dce0: ret
    */
    xp2::unimplemented(0x2d6dce0);
}

// XP2 pending 0x2d6dcf0
bool Manager::InitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6dcf0: push   rbp
    0x2d6dcf1: push   r14
    0x2d6dcf3: push   rbx
    0x2d6dcf4: mov    ebx,esi
    0x2d6dcf6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6dcfb: mov    rbp,rax
    0x2d6dcfe: mov    rdi,rbp
    0x2d6dd01: mov    esi,ebx
    0x2d6dd03: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6dd08: test   al,al
    0x2d6dd0a: je     2d6dd8a
    0x2d6dd0c: mov    rdi,rbp
    0x2d6dd0f: mov    esi,ebx
    0x2d6dd11: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6dd16: test   al,al
    0x2d6dd18: jne    2d6dd8a
    0x2d6dd1a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6dd1f: mov    ebp,eax
    0x2d6dd21: lea    rdx,[rip+0x21e81b]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dd28: mov    edi,0x40
    0x2d6dd2d: mov    ecx,0x37d
    0x2d6dd32: mov    r8d,0x33
    0x2d6dd38: xor    r9d,r9d
    0x2d6dd3b: mov    esi,ebp
    0x2d6dd3d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6dd42: mov    r14,rax
    0x2d6dd45: mov    rdi,r14
    0x2d6dd48: mov    esi,ebx
    0x2d6dd4a: call   1ea8bd0 <GameCore::WorldBuilder::Player::CommandInitialize::CommandInitialize(GameCore::PlayerTypes)@plt>
    0x2d6dd4f: mov    esi,ebx
    0x2d6dd51: call   1ed0c70 <GameCore::WorldBuilder::Player::Manager::DoInitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6dd56: test   al,al
    0x2d6dd58: je     2d6dd7c
    0x2d6dd5a: call   1f6cf40 <GameCore::WorldBuilder::Player::Manager::OnPlayerAdded()@plt>
    0x2d6dd5f: mov    rax,QWORD PTR [r14]
    0x2d6dd62: mov    rdi,r14
    0x2d6dd65: call   QWORD PTR [rax+0x48]
    0x2d6dd68: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6dd6d: mov    rdi,rax
    0x2d6dd70: mov    rsi,r14
    0x2d6dd73: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6dd78: mov    al,0x1
    0x2d6dd7a: jmp    2d6dd8c
    0x2d6dd7c: test   r14,r14
    0x2d6dd7f: je     2d6dd8a
    0x2d6dd81: mov    rax,QWORD PTR [r14]
    0x2d6dd84: mov    rdi,r14
    0x2d6dd87: call   QWORD PTR [rax+0x8]
    0x2d6dd8a: xor    eax,eax
    0x2d6dd8c: pop    rbx
    0x2d6dd8d: pop    r14
    0x2d6dd8f: pop    rbp
    0x2d6dd90: ret
    0x2d6dd91: mov    rbx,rax
    0x2d6dd94: lea    rdx,[rip+0x21e7a8]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dd9b: mov    ecx,0x37d
    0x2d6dda0: mov    r8d,0x33
    0x2d6dda6: xor    r9d,r9d
    0x2d6dda9: mov    rdi,r14
    0x2d6ddac: mov    esi,ebp
    0x2d6ddae: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6ddb3: mov    rdi,rbx
    0x2d6ddb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6dcf0);
}

// XP2 pending 0x2d6ddc0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ddc0: push   rbp
    0x2d6ddc1: push   r14
    0x2d6ddc3: push   rbx
    0x2d6ddc4: sub    rsp,0x10
    0x2d6ddc8: mov    ebx,esi
    0x2d6ddca: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6ddcf: mov    rdi,rax
    0x2d6ddd2: mov    esi,ebx
    0x2d6ddd4: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6ddd9: test   al,al
    0x2d6dddb: je     2d6deec
    0x2d6dde1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6dde6: mov    rdi,rax
    0x2d6dde9: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d6ddee: mov    rdi,rax
    0x2d6ddf1: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d6ddf6: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6ddfb: mov    rdi,rax
    0x2d6ddfe: call   1efdc20 <GameCore::WorldBuilder::Manager::GetUnitManager()@plt>
    0x2d6de03: mov    rdi,rax
    0x2d6de06: mov    esi,ebx
    0x2d6de08: call   1f78e20 <GameCore::WorldBuilder::Unit::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d6de0d: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6de12: mov    rdi,rax
    0x2d6de15: call   1f94490 <GameCore::WorldBuilder::Manager::GetCityManager()@plt>
    0x2d6de1a: mov    rdi,rax
    0x2d6de1d: mov    esi,ebx
    0x2d6de1f: call   1fac1d0 <GameCore::WorldBuilder::City::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d6de24: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6de29: mov    ebp,eax
    0x2d6de2b: lea    rdx,[rip+0x21e711]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6de32: mov    edi,0x40
    0x2d6de37: mov    ecx,0x39c
    0x2d6de3c: mov    r8d,0x33
    0x2d6de42: xor    r9d,r9d
    0x2d6de45: mov    esi,ebp
    0x2d6de47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6de4c: mov    r14,rax
    0x2d6de4f: mov    rdi,r14
    0x2d6de52: mov    esi,ebx
    0x2d6de54: call   1f534a0 <GameCore::WorldBuilder::Player::CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes)@plt>
    0x2d6de59: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6de5e: mov    rdi,rax
    0x2d6de61: mov    esi,ebx
    0x2d6de63: call   1fa7ea0 <GameCore::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6de68: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6de6d: mov    rdi,rax
    0x2d6de70: mov    esi,ebx
    0x2d6de72: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6de77: mov    rdi,rax
    0x2d6de7a: call   1fb7b00 <GameCore::Configuration::Player::Instance::UnInitialize()@plt>
    0x2d6de7f: mov    rax,QWORD PTR [r14]
    0x2d6de82: mov    rdi,r14
    0x2d6de85: call   QWORD PTR [rax+0x48]
    0x2d6de88: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6de8d: mov    rdi,rax
    0x2d6de90: mov    rsi,r14
    0x2d6de93: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6de98: mov    edi,ebx
    0x2d6de9a: call   1f44e90 <GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(GameCore::PlayerTypes)@plt>
    0x2d6de9f: lea    rdi,[rsp+0x8]
    0x2d6dea4: mov    esi,0x2fa6252b
    0x2d6dea9: mov    edx,0x45cc4a59
    0x2d6deae: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2d6deb3: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2d6deb8: mov    rdi,rax
    0x2d6debb: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2d6dec0: mov    rdi,rax
    0x2d6dec3: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2d6dec8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6decd: mov    esi,ebx
    0x2d6decf: mov    rdx,rax
    0x2d6ded2: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2d6ded7: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d6dedc: mov    rdi,rax
    0x2d6dedf: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d6dee4: mov    rdi,rax
    0x2d6dee7: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d6deec: add    rsp,0x10
    0x2d6def0: pop    rbx
    0x2d6def1: pop    r14
    0x2d6def3: pop    rbp
    0x2d6def4: ret
    0x2d6def5: mov    rbx,rax
    0x2d6def8: lea    rdx,[rip+0x21e644]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6deff: mov    ecx,0x39c
    0x2d6df04: mov    r8d,0x33
    0x2d6df0a: xor    r9d,r9d
    0x2d6df0d: mov    rdi,r14
    0x2d6df10: mov    esi,ebp
    0x2d6df12: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6df17: mov    rdi,rbx
    0x2d6df1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6ddc0);
}

// XP2 pending 0x2d6df20
bool Manager::IsPlayerInitialized(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d6df20: push   rbx
    0x2d6df21: mov    ebx,esi
    0x2d6df23: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6df28: mov    rdi,rax
    0x2d6df2b: mov    esi,ebx
    0x2d6df2d: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6df32: test   al,al
    0x2d6df34: je     2d6df77
    0x2d6df36: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d6df3b: mov    rdi,rax
    0x2d6df3e: mov    esi,ebx
    0x2d6df40: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6df45: mov    rbx,rax
    0x2d6df48: mov    rdi,rbx
    0x2d6df4b: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d6df50: add    eax,0x1
    0x2d6df53: cmp    eax,0x2
    0x2d6df56: jb     2d6df77
    0x2d6df58: mov    rdi,rbx
    0x2d6df5b: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2d6df60: cmp    eax,0x253718b0
    0x2d6df65: jne    2d6df7b
    0x2d6df67: mov    rdi,rbx
    0x2d6df6a: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2d6df6f: add    eax,0x1
    0x2d6df72: cmp    eax,0x2
    0x2d6df75: jae    2d6df7b
    0x2d6df77: xor    eax,eax
    0x2d6df79: pop    rbx
    0x2d6df7a: ret
    0x2d6df7b: mov    al,0x1
    0x2d6df7d: jmp    2d6df79
    */
    xp2::unimplemented(0x2d6df20);
}

// XP2 pending 0x2d6df80
bool Manager::SetPlayerLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCivilization, GameCore::CivilizationLevelTypes eCivLevel) {
    /* XP2 assembly
    0x2d6df80: push   rbp
    0x2d6df81: push   r15
    0x2d6df83: push   r14
    0x2d6df85: push   r13
    0x2d6df87: push   r12
    0x2d6df89: push   rbx
    0x2d6df8a: push   rax
    0x2d6df8b: mov    r14d,r8d
    0x2d6df8e: mov    r13d,ecx
    0x2d6df91: mov    ebx,edx
    0x2d6df93: mov    r15d,esi
    0x2d6df96: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d6df9b: mov    rdi,rax
    0x2d6df9e: mov    esi,r15d
    0x2d6dfa1: call   1fab580 <GameCore::Player::Manager::IsValidRange(GameCore::PlayerTypes) const@plt>
    0x2d6dfa6: mov    ecx,eax
    0x2d6dfa8: xor    eax,eax
    0x2d6dfaa: test   cl,cl
    0x2d6dfac: je     2d6e01e
    0x2d6dfae: cmp    ebx,0x45e1d15f
    0x2d6dfb4: cmove  ebx,eax
    0x2d6dfb7: cmp    r13d,0x45e1d15f
    0x2d6dfbe: cmove  r13d,eax
    0x2d6dfc2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6dfc7: mov    r12d,eax
    0x2d6dfca: lea    rdx,[rip+0x21e572]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6dfd1: mov    edi,0x18
    0x2d6dfd6: mov    ecx,0x3d3
    0x2d6dfdb: mov    r8d,0x33
    0x2d6dfe1: xor    r9d,r9d
    0x2d6dfe4: mov    esi,r12d
    0x2d6dfe7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6dfec: mov    rbp,rax
    0x2d6dfef: mov    rdi,rbp
    0x2d6dff2: mov    esi,r15d
    0x2d6dff5: mov    edx,ebx
    0x2d6dff7: mov    ecx,r13d
    0x2d6dffa: mov    r8d,r14d
    0x2d6dffd: call   1e532b0 <GameCore::WorldBuilder::Player::CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes, GameCore::LeaderTypes, GameCore::CivilizationTypes, GameCore::CivilizationLevelTypes)@plt>
    0x2d6e002: mov    rax,QWORD PTR [rbp+0x0]
    0x2d6e006: mov    rdi,rbp
    0x2d6e009: call   QWORD PTR [rax+0x38]
    0x2d6e00c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e011: mov    rdi,rax
    0x2d6e014: mov    rsi,rbp
    0x2d6e017: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e01c: mov    al,0x1
    0x2d6e01e: add    rsp,0x8
    0x2d6e022: pop    rbx
    0x2d6e023: pop    r12
    0x2d6e025: pop    r13
    0x2d6e027: pop    r14
    0x2d6e029: pop    r15
    0x2d6e02b: pop    rbp
    0x2d6e02c: ret
    0x2d6e02d: mov    rbx,rax
    0x2d6e030: lea    rdx,[rip+0x21e50c]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e037: mov    ecx,0x3d3
    0x2d6e03c: mov    r8d,0x33
    0x2d6e042: xor    r9d,r9d
    0x2d6e045: mov    rdi,rbp
    0x2d6e048: mov    esi,r12d
    0x2d6e04b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e050: mov    rdi,rbx
    0x2d6e053: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6df80);
}

// XP2 pending 0x2d6e060
bool Manager::SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus) {
    /* XP2 assembly
    0x2d6e060: push   rbp
    0x2d6e061: push   rbx
    0x2d6e062: push   rax
    0x2d6e063: mov    ebx,edx
    0x2d6e065: mov    ebp,esi
    0x2d6e067: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6e06c: mov    rdi,rax
    0x2d6e06f: mov    esi,ebp
    0x2d6e071: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2d6e076: mov    rdi,rax
    0x2d6e079: mov    esi,ebx
    0x2d6e07b: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2d6e080: mov    al,0x1
    0x2d6e082: add    rsp,0x8
    0x2d6e086: pop    rbx
    0x2d6e087: pop    rbp
    0x2d6e088: ret
    */
    xp2::unimplemented(0x2d6e060);
}

// XP2 pending 0x2d6e090
bool Manager::SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e090: push   rbp
    0x2d6e091: push   r15
    0x2d6e093: push   r14
    0x2d6e095: push   rbx
    0x2d6e096: push   rax
    0x2d6e097: mov    r14,rdx
    0x2d6e09a: mov    ebp,esi
    0x2d6e09c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e0a1: mov    rbx,rax
    0x2d6e0a4: mov    r15,rsp
    0x2d6e0a7: mov    rdi,r15
    0x2d6e0aa: mov    esi,ebp
    0x2d6e0ac: call   1e335f0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::PlayerTypes)@plt>
    0x2d6e0b1: mov    rdi,rbx
    0x2d6e0b4: mov    rsi,r14
    0x2d6e0b7: mov    rdx,r15
    0x2d6e0ba: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e0bf: add    rsp,0x8
    0x2d6e0c3: pop    rbx
    0x2d6e0c4: pop    r14
    0x2d6e0c6: pop    r15
    0x2d6e0c8: pop    rbp
    0x2d6e0c9: ret
    */
    xp2::unimplemented(0x2d6e090);
}

// XP2 pending 0x2d6e0d0
bool Manager::SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e0d0: push   rbp
    0x2d6e0d1: push   r15
    0x2d6e0d3: push   r14
    0x2d6e0d5: push   rbx
    0x2d6e0d6: push   rax
    0x2d6e0d7: mov    r14,rdx
    0x2d6e0da: mov    ebp,esi
    0x2d6e0dc: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e0e1: mov    rbx,rax
    0x2d6e0e4: mov    r15,rsp
    0x2d6e0e7: mov    rdi,r15
    0x2d6e0ea: mov    esi,ebp
    0x2d6e0ec: call   1e5cce0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::LeaderTypes)@plt>
    0x2d6e0f1: mov    rdi,rbx
    0x2d6e0f4: mov    rsi,r14
    0x2d6e0f7: mov    rdx,r15
    0x2d6e0fa: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e0ff: add    rsp,0x8
    0x2d6e103: pop    rbx
    0x2d6e104: pop    r14
    0x2d6e106: pop    r15
    0x2d6e108: pop    rbp
    0x2d6e109: ret
    */
    xp2::unimplemented(0x2d6e0d0);
}

// XP2 pending 0x2d6e110
bool Manager::SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e110: push   rbp
    0x2d6e111: push   r15
    0x2d6e113: push   r14
    0x2d6e115: push   rbx
    0x2d6e116: push   rax
    0x2d6e117: mov    r14,rdx
    0x2d6e11a: mov    ebp,esi
    0x2d6e11c: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e121: mov    rbx,rax
    0x2d6e124: mov    r15,rsp
    0x2d6e127: mov    rdi,r15
    0x2d6e12a: mov    esi,ebp
    0x2d6e12c: call   1e47ef0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::CivilizationTypes)@plt>
    0x2d6e131: mov    rdi,rbx
    0x2d6e134: mov    rsi,r14
    0x2d6e137: mov    rdx,r15
    0x2d6e13a: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e13f: add    rsp,0x8
    0x2d6e143: pop    rbx
    0x2d6e144: pop    r14
    0x2d6e146: pop    r15
    0x2d6e148: pop    rbp
    0x2d6e149: ret
    */
    xp2::unimplemented(0x2d6e110);
}

// XP2 pending 0x2d6e150
bool Manager::SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e150: push   r14
    0x2d6e152: push   rbx
    0x2d6e153: push   rax
    0x2d6e154: mov    r14,rsi
    0x2d6e157: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e15c: mov    rbx,rax
    0x2d6e15f: call   1f73100 <GameCore::Map::StartPosInfo::RandomMajor()@plt>
    0x2d6e164: mov    QWORD PTR [rsp],rax
    0x2d6e168: mov    rdx,rsp
    0x2d6e16b: mov    rdi,rbx
    0x2d6e16e: mov    rsi,r14
    0x2d6e171: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e176: add    rsp,0x8
    0x2d6e17a: pop    rbx
    0x2d6e17b: pop    r14
    0x2d6e17d: ret
    */
    xp2::unimplemented(0x2d6e150);
}

// XP2 pending 0x2d6e180
bool Manager::SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e180: push   r14
    0x2d6e182: push   rbx
    0x2d6e183: push   rax
    0x2d6e184: mov    r14,rsi
    0x2d6e187: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e18c: mov    rbx,rax
    0x2d6e18f: call   1f9ff20 <GameCore::Map::StartPosInfo::RandomMinor()@plt>
    0x2d6e194: mov    QWORD PTR [rsp],rax
    0x2d6e198: mov    rdx,rsp
    0x2d6e19b: mov    rdi,rbx
    0x2d6e19e: mov    rsi,r14
    0x2d6e1a1: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e1a6: add    rsp,0x8
    0x2d6e1aa: pop    rbx
    0x2d6e1ab: pop    r14
    0x2d6e1ad: ret
    */
    xp2::unimplemented(0x2d6e180);
}

// XP2 pending 0x2d6e1b0
bool Manager::ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6e1b0: push   rbx
    0x2d6e1b1: sub    rsp,0x10
    0x2d6e1b5: mov    ebx,esi
    0x2d6e1b7: call   1e37370 <GameCore::Configuration::Game::EditInstance()@plt>
    0x2d6e1bc: mov    rdi,rax
    0x2d6e1bf: mov    esi,ebx
    0x2d6e1c1: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6e1c6: lea    rbx,[rsp+0x8]
    0x2d6e1cb: mov    rdi,rbx
    0x2d6e1ce: mov    rsi,rax
    0x2d6e1d1: call   1f2fae0 <GameCore::Configuration::Player::Instance::GetStartingPosition() const@plt>
    0x2d6e1d6: mov    rdi,rbx
    0x2d6e1d9: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d6e1de: test   al,al
    0x2d6e1e0: je     2d6e205
    0x2d6e1e2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e1e7: mov    rbx,rax
    0x2d6e1ea: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d6e1ef: mov    QWORD PTR [rsp],rax
    0x2d6e1f3: lea    rsi,[rsp+0x8]
    0x2d6e1f8: mov    rdx,rsp
    0x2d6e1fb: mov    rdi,rbx
    0x2d6e1fe: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e203: jmp    2d6e207
    0x2d6e205: xor    eax,eax
    0x2d6e207: add    rsp,0x10
    0x2d6e20b: pop    rbx
    0x2d6e20c: ret
    */
    xp2::unimplemented(0x2d6e1b0);
}

// XP2 pending 0x2d6e210
bool Manager::ClearStartingPosition(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d6e210: push   r14
    0x2d6e212: push   rbx
    0x2d6e213: push   rax
    0x2d6e214: mov    r14,rsi
    0x2d6e217: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e21c: mov    rbx,rax
    0x2d6e21f: call   1fac340 <GameCore::Map::StartPosInfo::None()@plt>
    0x2d6e224: mov    QWORD PTR [rsp],rax
    0x2d6e228: mov    rdx,rsp
    0x2d6e22b: mov    rdi,rbx
    0x2d6e22e: mov    rsi,r14
    0x2d6e231: call   1f1dcb0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(GameCore::PlotCoord const&, GameCore::Map::StartPosInfo&&)@plt>
    0x2d6e236: add    rsp,0x8
    0x2d6e23a: pop    rbx
    0x2d6e23b: pop    r14
    0x2d6e23d: ret
    */
    xp2::unimplemented(0x2d6e210);
}

// XP2 pending 0x2d6e240
bool Manager::SetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eEra) {
    /* XP2 assembly
    0x2d6e240: push   rbp
    0x2d6e241: push   r15
    0x2d6e243: push   r14
    0x2d6e245: push   rbx
    0x2d6e246: push   rax
    0x2d6e247: mov    ebp,edx
    0x2d6e249: mov    r15d,esi
    0x2d6e24c: xor    eax,eax
    0x2d6e24e: cmp    ebp,0x45e1d15f
    0x2d6e254: cmove  ebp,eax
    0x2d6e257: cmp    ebp,0x23e4013a
    0x2d6e25d: mov    eax,0xffffffff
    0x2d6e262: cmove  ebp,eax
    0x2d6e265: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e26a: mov    r14d,eax
    0x2d6e26d: lea    rdx,[rip+0x21e2cf]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e274: mov    edi,0x18
    0x2d6e279: mov    ecx,0x420
    0x2d6e27e: mov    r8d,0x33
    0x2d6e284: xor    r9d,r9d
    0x2d6e287: mov    esi,r14d
    0x2d6e28a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e28f: mov    rbx,rax
    0x2d6e292: mov    rdi,rbx
    0x2d6e295: mov    esi,r15d
    0x2d6e298: mov    edx,ebp
    0x2d6e29a: call   1f4c370 <GameCore::WorldBuilder::Player::CommandSetEra::CommandSetEra(GameCore::PlayerTypes, GameCore::EraTypes)@plt>
    0x2d6e29f: mov    rdi,rbx
    0x2d6e2a2: call   1e7ec80 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayer() const@plt>
    0x2d6e2a7: test   al,al
    0x2d6e2a9: je     2d6e2c8
    0x2d6e2ab: mov    rax,QWORD PTR [rbx]
    0x2d6e2ae: mov    rdi,rbx
    0x2d6e2b1: call   QWORD PTR [rax+0x38]
    0x2d6e2b4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e2b9: mov    rdi,rax
    0x2d6e2bc: mov    rsi,rbx
    0x2d6e2bf: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e2c4: mov    al,0x1
    0x2d6e2c6: jmp    2d6e2d8
    0x2d6e2c8: test   rbx,rbx
    0x2d6e2cb: je     2d6e2d6
    0x2d6e2cd: mov    rax,QWORD PTR [rbx]
    0x2d6e2d0: mov    rdi,rbx
    0x2d6e2d3: call   QWORD PTR [rax+0x8]
    0x2d6e2d6: xor    eax,eax
    0x2d6e2d8: add    rsp,0x8
    0x2d6e2dc: pop    rbx
    0x2d6e2dd: pop    r14
    0x2d6e2df: pop    r15
    0x2d6e2e1: pop    rbp
    0x2d6e2e2: ret
    0x2d6e2e3: mov    rbp,rax
    0x2d6e2e6: lea    rdx,[rip+0x21e256]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e2ed: mov    ecx,0x420
    0x2d6e2f2: mov    r8d,0x33
    0x2d6e2f8: xor    r9d,r9d
    0x2d6e2fb: mov    rdi,rbx
    0x2d6e2fe: mov    esi,r14d
    0x2d6e301: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e306: mov    rdi,rbp
    0x2d6e309: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e240);
}

// XP2 pending 0x2d6e310
bool Manager::SetHasTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress) {
    /* XP2 assembly
    0x2d6e310: push   rbp
    0x2d6e311: push   r15
    0x2d6e313: push   r14
    0x2d6e315: push   r12
    0x2d6e317: push   rbx
    0x2d6e318: mov    r15d,ecx
    0x2d6e31b: mov    r12d,esi
    0x2d6e31e: mov    edi,edx
    0x2d6e320: call   1f8f060 <GameCore::Types::GetIndex(GameCore::TechTypes)@plt>
    0x2d6e325: mov    ebp,eax
    0x2d6e327: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e32c: mov    r14d,eax
    0x2d6e32f: lea    rdx,[rip+0x21e20d]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e336: mov    edi,0x18
    0x2d6e33b: mov    ecx,0x433
    0x2d6e340: mov    r8d,0x33
    0x2d6e346: xor    r9d,r9d
    0x2d6e349: mov    esi,r14d
    0x2d6e34c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e351: mov    rbx,rax
    0x2d6e354: mov    rdi,rbx
    0x2d6e357: mov    esi,r12d
    0x2d6e35a: mov    edx,ebp
    0x2d6e35c: mov    ecx,r15d
    0x2d6e35f: call   1f1adc0 <GameCore::WorldBuilder::Player::CommandSetTech::CommandSetTech(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d6e364: mov    rax,QWORD PTR [rbx]
    0x2d6e367: mov    rdi,rbx
    0x2d6e36a: call   QWORD PTR [rax+0x40]
    0x2d6e36d: test   al,al
    0x2d6e36f: je     2d6e38e
    0x2d6e371: mov    rax,QWORD PTR [rbx]
    0x2d6e374: mov    rdi,rbx
    0x2d6e377: call   QWORD PTR [rax+0x38]
    0x2d6e37a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e37f: mov    rdi,rax
    0x2d6e382: mov    rsi,rbx
    0x2d6e385: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e38a: mov    al,0x1
    0x2d6e38c: jmp    2d6e399
    0x2d6e38e: mov    rax,QWORD PTR [rbx]
    0x2d6e391: mov    rdi,rbx
    0x2d6e394: call   QWORD PTR [rax+0x8]
    0x2d6e397: xor    eax,eax
    0x2d6e399: pop    rbx
    0x2d6e39a: pop    r12
    0x2d6e39c: pop    r14
    0x2d6e39e: pop    r15
    0x2d6e3a0: pop    rbp
    0x2d6e3a1: ret
    0x2d6e3a2: mov    rbp,rax
    0x2d6e3a5: lea    rdx,[rip+0x21e197]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e3ac: mov    ecx,0x433
    0x2d6e3b1: mov    r8d,0x33
    0x2d6e3b7: xor    r9d,r9d
    0x2d6e3ba: mov    rdi,rbx
    0x2d6e3bd: mov    esi,r14d
    0x2d6e3c0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e3c5: mov    rdi,rbp
    0x2d6e3c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e310);
}

// XP2 pending 0x2d6e3d0
bool Manager::SetHasCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress) {
    /* XP2 assembly
    0x2d6e3d0: push   rbp
    0x2d6e3d1: push   r15
    0x2d6e3d3: push   r14
    0x2d6e3d5: push   r12
    0x2d6e3d7: push   rbx
    0x2d6e3d8: mov    r15d,ecx
    0x2d6e3db: mov    r12d,esi
    0x2d6e3de: mov    edi,edx
    0x2d6e3e0: call   1ee13e0 <GameCore::Types::GetIndex(GameCore::CivicTypes)@plt>
    0x2d6e3e5: mov    ebp,eax
    0x2d6e3e7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e3ec: mov    r14d,eax
    0x2d6e3ef: lea    rdx,[rip+0x21e14d]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e3f6: mov    edi,0x18
    0x2d6e3fb: mov    ecx,0x446
    0x2d6e400: mov    r8d,0x33
    0x2d6e406: xor    r9d,r9d
    0x2d6e409: mov    esi,r14d
    0x2d6e40c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e411: mov    rbx,rax
    0x2d6e414: mov    rdi,rbx
    0x2d6e417: mov    esi,r12d
    0x2d6e41a: mov    edx,ebp
    0x2d6e41c: mov    ecx,r15d
    0x2d6e41f: call   1e81fd0 <GameCore::WorldBuilder::Player::CommandSetCivic::CommandSetCivic(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d6e424: mov    rax,QWORD PTR [rbx]
    0x2d6e427: mov    rdi,rbx
    0x2d6e42a: call   QWORD PTR [rax+0x40]
    0x2d6e42d: test   al,al
    0x2d6e42f: je     2d6e44e
    0x2d6e431: mov    rax,QWORD PTR [rbx]
    0x2d6e434: mov    rdi,rbx
    0x2d6e437: call   QWORD PTR [rax+0x38]
    0x2d6e43a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e43f: mov    rdi,rax
    0x2d6e442: mov    rsi,rbx
    0x2d6e445: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e44a: mov    al,0x1
    0x2d6e44c: jmp    2d6e459
    0x2d6e44e: mov    rax,QWORD PTR [rbx]
    0x2d6e451: mov    rdi,rbx
    0x2d6e454: call   QWORD PTR [rax+0x8]
    0x2d6e457: xor    eax,eax
    0x2d6e459: pop    rbx
    0x2d6e45a: pop    r12
    0x2d6e45c: pop    r14
    0x2d6e45e: pop    r15
    0x2d6e460: pop    rbp
    0x2d6e461: ret
    0x2d6e462: mov    rbp,rax
    0x2d6e465: lea    rdx,[rip+0x21e0d7]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e46c: mov    ecx,0x446
    0x2d6e471: mov    r8d,0x33
    0x2d6e477: xor    r9d,r9d
    0x2d6e47a: mov    rdi,rbx
    0x2d6e47d: mov    esi,r14d
    0x2d6e480: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e485: mov    rdi,rbp
    0x2d6e488: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e3d0);
}

// XP2 pending 0x2d6e490
bool Manager::SetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6e490: push   rbp
    0x2d6e491: push   r15
    0x2d6e493: push   r14
    0x2d6e495: push   rbx
    0x2d6e496: push   rax
    0x2d6e497: mov    rbp,rdx
    0x2d6e49a: mov    r15d,esi
    0x2d6e49d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e4a2: mov    r14d,eax
    0x2d6e4a5: lea    rdx,[rip+0x21e097]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e4ac: mov    edi,0x18
    0x2d6e4b1: mov    ecx,0x457
    0x2d6e4b6: mov    r8d,0x33
    0x2d6e4bc: xor    r9d,r9d
    0x2d6e4bf: mov    esi,r14d
    0x2d6e4c2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e4c7: mov    rbx,rax
    0x2d6e4ca: mov    rdi,rsp
    0x2d6e4cd: mov    rsi,rbp
    0x2d6e4d0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6e4d5: mov    rdx,rsp
    0x2d6e4d8: mov    rdi,rbx
    0x2d6e4db: mov    esi,r15d
    0x2d6e4de: call   1e1c640 <GameCore::WorldBuilder::Player::CommandSetGold::CommandSetGold(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d6e4e3: mov    rax,QWORD PTR [rbx]
    0x2d6e4e6: mov    rdi,rbx
    0x2d6e4e9: call   QWORD PTR [rax+0x40]
    0x2d6e4ec: test   al,al
    0x2d6e4ee: je     2d6e50d
    0x2d6e4f0: mov    rax,QWORD PTR [rbx]
    0x2d6e4f3: mov    rdi,rbx
    0x2d6e4f6: call   QWORD PTR [rax+0x38]
    0x2d6e4f9: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e4fe: mov    rdi,rax
    0x2d6e501: mov    rsi,rbx
    0x2d6e504: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e509: mov    al,0x1
    0x2d6e50b: jmp    2d6e518
    0x2d6e50d: mov    rax,QWORD PTR [rbx]
    0x2d6e510: mov    rdi,rbx
    0x2d6e513: call   QWORD PTR [rax+0x8]
    0x2d6e516: xor    eax,eax
    0x2d6e518: add    rsp,0x8
    0x2d6e51c: pop    rbx
    0x2d6e51d: pop    r14
    0x2d6e51f: pop    r15
    0x2d6e521: pop    rbp
    0x2d6e522: ret
    0x2d6e523: mov    rbp,rax
    0x2d6e526: lea    rdx,[rip+0x21e016]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e52d: mov    ecx,0x457
    0x2d6e532: mov    r8d,0x33
    0x2d6e538: xor    r9d,r9d
    0x2d6e53b: mov    rdi,rbx
    0x2d6e53e: mov    esi,r14d
    0x2d6e541: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e546: mov    rdi,rbp
    0x2d6e549: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e490);
}

// XP2 pending 0x2d6e550
bool Manager::SetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6e550: push   rbp
    0x2d6e551: push   r15
    0x2d6e553: push   r14
    0x2d6e555: push   rbx
    0x2d6e556: push   rax
    0x2d6e557: mov    rbp,rdx
    0x2d6e55a: mov    r15d,esi
    0x2d6e55d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d6e562: mov    r14d,eax
    0x2d6e565: lea    rdx,[rip+0x21dfd7]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e56c: mov    edi,0x18
    0x2d6e571: mov    ecx,0x468
    0x2d6e576: mov    r8d,0x33
    0x2d6e57c: xor    r9d,r9d
    0x2d6e57f: mov    esi,r14d
    0x2d6e582: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d6e587: mov    rbx,rax
    0x2d6e58a: mov    rdi,rsp
    0x2d6e58d: mov    rsi,rbp
    0x2d6e590: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6e595: mov    rdx,rsp
    0x2d6e598: mov    rdi,rbx
    0x2d6e59b: mov    esi,r15d
    0x2d6e59e: call   1ec73e0 <GameCore::WorldBuilder::Player::CommandSetFaith::CommandSetFaith(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d6e5a3: mov    rax,QWORD PTR [rbx]
    0x2d6e5a6: mov    rdi,rbx
    0x2d6e5a9: call   QWORD PTR [rax+0x40]
    0x2d6e5ac: test   al,al
    0x2d6e5ae: je     2d6e5cd
    0x2d6e5b0: mov    rax,QWORD PTR [rbx]
    0x2d6e5b3: mov    rdi,rbx
    0x2d6e5b6: call   QWORD PTR [rax+0x38]
    0x2d6e5b9: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6e5be: mov    rdi,rax
    0x2d6e5c1: mov    rsi,rbx
    0x2d6e5c4: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d6e5c9: mov    al,0x1
    0x2d6e5cb: jmp    2d6e5d8
    0x2d6e5cd: mov    rax,QWORD PTR [rbx]
    0x2d6e5d0: mov    rdi,rbx
    0x2d6e5d3: call   QWORD PTR [rax+0x8]
    0x2d6e5d6: xor    eax,eax
    0x2d6e5d8: add    rsp,0x8
    0x2d6e5dc: pop    rbx
    0x2d6e5dd: pop    r14
    0x2d6e5df: pop    r15
    0x2d6e5e1: pop    rbp
    0x2d6e5e2: ret
    0x2d6e5e3: mov    rbp,rax
    0x2d6e5e6: lea    rdx,[rip+0x21df56]        # 2f8c543 <rapidjson::internal::Pow10(int)::e+0xa33>
    0x2d6e5ed: mov    ecx,0x468
    0x2d6e5f2: mov    r8d,0x33
    0x2d6e5f8: xor    r9d,r9d
    0x2d6e5fb: mov    rdi,rbx
    0x2d6e5fe: mov    esi,r14d
    0x2d6e601: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d6e606: mov    rdi,rbp
    0x2d6e609: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6e550);
}

// XP2 pending 0x2d6e610
GameCore::PlayerTypes Manager::AddPlayer(bool bAI) {
    /* XP2 assembly
    0x2d6e610: push   rbp
    0x2d6e611: push   r15
    0x2d6e613: push   r14
    0x2d6e615: push   rbx
    0x2d6e616: push   rax
    0x2d6e617: mov    r14d,esi
    0x2d6e61a: xor    ebp,ebp
    0x2d6e61c: mov    ebx,0xffffffff
    0x2d6e621: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d6e626: mov    r15,rax
    0x2d6e629: nop    DWORD PTR [rax+0x0]
    0x2d6e630: mov    rdi,r15
    0x2d6e633: mov    esi,ebp
    0x2d6e635: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2d6e63a: mov    rdi,rax
    0x2d6e63d: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d6e642: or     eax,0x2
    0x2d6e645: cmp    eax,0x2
    0x2d6e648: cmove  ebx,ebp
    0x2d6e64b: add    ebp,0x1
    0x2d6e64e: cmp    ebp,0x3f
    0x2d6e651: ja     2d6e658
    0x2d6e653: cmp    eax,0x2
    0x2d6e656: jne    2d6e630
    0x2d6e658: cmp    ebx,0xffffffff
    0x2d6e65b: je     2d6e679
    0x2d6e65d: xor    r14b,0x1
    0x2d6e661: movzx  eax,r14b
    0x2d6e665: lea    edx,[rax+rax*1]
    0x2d6e668: add    edx,0x1
    0x2d6e66b: mov    esi,ebx
    0x2d6e66d: call   1f2e040 <GameCore::WorldBuilder::Player::Manager::SetPlayerSlotStatus(GameCore::PlayerTypes, GameCore::SlotStatus)@plt>
    0x2d6e672: mov    esi,ebx
    0x2d6e674: call   1ed7ed0 <GameCore::WorldBuilder::Player::Manager::InitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d6e679: mov    eax,ebx
    0x2d6e67b: add    rsp,0x8
    0x2d6e67f: pop    rbx
    0x2d6e680: pop    r14
    0x2d6e682: pop    r15
    0x2d6e684: pop    rbp
    0x2d6e685: ret
    */
    xp2::unimplemented(0x2d6e610);
}

} // namespace xp2::GameCore::WorldBuilder::Player
