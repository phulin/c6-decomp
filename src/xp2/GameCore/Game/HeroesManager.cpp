#include "xp2/GameCore/Game/HeroesManager.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2654b60
const GameCore::Game::HeroesManager & HeroesManager::Get() {
    /* XP2 assembly
    0x2654b60: push   rax
    0x2654b61: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2654b66: lea    rdi,[rax+0x8]
    0x2654b6a: mov    rax,QWORD PTR [rip+0x14c3bb7]        # 3b18728 <GameCore::Game::HeroesManager::ms_uiComponentIndex-0xe7588>
    0x2654b71: mov    esi,DWORD PTR [rax]
    0x2654b73: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2654b78: pop    rcx
    0x2654b79: ret
    */
    xp2::unimplemented(0x2654b60);
}

// XP2 pending 0x2654c20
GameCore::Game::HeroesManager * HeroesManager::CreateComponent() {
    /* XP2 assembly
    0x2654c20: push   rbp
    0x2654c21: push   r14
    0x2654c23: push   rbx
    0x2654c24: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2654c29: mov    ebp,eax
    0x2654c2b: lea    rdx,[rip+0x89c65e]        # 2ef1290 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x70>
    0x2654c32: mov    edi,0x248
    0x2654c37: mov    ecx,0x65
    0x2654c3c: mov    r8d,0x33
    0x2654c42: xor    r9d,r9d
    0x2654c45: mov    esi,ebp
    0x2654c47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2654c4c: mov    rbx,rax
    0x2654c4f: mov    rdi,rbx
    0x2654c52: call   1f23400 <GameCore::Game::HeroesManager::HeroesManager()@plt>
    0x2654c57: mov    rax,rbx
    0x2654c5a: pop    rbx
    0x2654c5b: pop    r14
    0x2654c5d: pop    rbp
    0x2654c5e: ret
    0x2654c5f: mov    r14,rax
    0x2654c62: lea    rdx,[rip+0x89c627]        # 2ef1290 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x70>
    0x2654c69: mov    ecx,0x65
    0x2654c6e: mov    r8d,0x33
    0x2654c74: xor    r9d,r9d
    0x2654c77: mov    rdi,rbx
    0x2654c7a: mov    esi,ebp
    0x2654c7c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2654c81: mov    rdi,r14
    0x2654c84: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2654c20);
}

// XP2 pending 0x2654c90
HeroesManager::HeroesManager() {
    /* XP2 assembly
    0x2654c90: push   rbp
    0x2654c91: push   r15
    0x2654c93: push   r14
    0x2654c95: push   r13
    0x2654c97: push   r12
    0x2654c99: push   rbx
    0x2654c9a: sub    rsp,0xb8
    0x2654ca1: mov    rbx,rdi
    0x2654ca4: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2654ca9: mov    rax,QWORD PTR [rip+0x14c3068]        # 3b17d18 <vtable for GameCore::Game::HeroesManager+0x6d438>
    0x2654cb0: add    rax,0x10
    0x2654cb4: mov    QWORD PTR [rbx],rax
    0x2654cb7: lea    rsi,[rip+0x89c621]        # 2ef12df <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xbf>
    0x2654cbe: lea    rdi,[rsp+0x8]
    0x2654cc3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654cc8: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2654ccd: lea    rbp,[rbx+0x18]
    0x2654cd1: lea    rdx,[rsp+0x8]
    0x2654cd6: mov    rdi,rbp
    0x2654cd9: mov    rsi,rbx
    0x2654cdc: mov    rcx,rax
    0x2654cdf: call   1f15d30 <FAutoArchiveClassContainer<GameCore::Game::HeroesManager>::FAutoArchiveClassContainer(GameCore::Game::HeroesManager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2654ce4: lea    rdi,[rsp+0x8]
    0x2654ce9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654cee: lea    rsi,[rip+0x89c5fe]        # 2ef12f3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xd3>
    0x2654cf5: lea    rdi,[rsp+0x8]
    0x2654cfa: mov    QWORD PTR [rsp+0xb0],rbp
    0x2654d02: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654d07: lea    r14,[rbx+0xb0]
    0x2654d0e: lea    rsi,[rsp+0x8]
    0x2654d13: mov    rdi,r14
    0x2654d16: mov    rdx,rbp
    0x2654d19: call   1e55df0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2654d1e: lea    rdi,[rsp+0x8]
    0x2654d23: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654d28: lea    rsi,[rip+0x89c5d9]        # 2ef1308 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe8>
    0x2654d2f: lea    rdi,[rsp+0x8]
    0x2654d34: mov    QWORD PTR [rsp+0xa8],r14
    0x2654d3c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654d41: lea    r15,[rbx+0xe0]
    0x2654d48: lea    rsi,[rsp+0x8]
    0x2654d4d: mov    rdi,r15
    0x2654d50: mov    rdx,rbp
    0x2654d53: call   1e854f0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2654d58: lea    rdi,[rsp+0x8]
    0x2654d5d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654d62: lea    r12,[rbx+0x110]
    0x2654d69: mov    rdi,r12
    0x2654d6c: mov    QWORD PTR [rsp+0xa0],r15
    0x2654d74: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654d79: lea    r13,[rbx+0x120]
    0x2654d80: mov    rdi,r13
    0x2654d83: mov    QWORD PTR [rsp+0x98],r12
    0x2654d8b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654d90: lea    rdi,[rbx+0x130]
    0x2654d97: mov    QWORD PTR [rsp+0x88],rdi
    0x2654d9f: mov    QWORD PTR [rsp+0x90],r13
    0x2654da7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dac: lea    rdi,[rbx+0x140]
    0x2654db3: mov    QWORD PTR [rsp+0x80],rdi
    0x2654dbb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dc0: lea    rdi,[rbx+0x150]
    0x2654dc7: mov    QWORD PTR [rsp+0x78],rdi
    0x2654dcc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dd1: lea    rdi,[rbx+0x160]
    0x2654dd8: mov    QWORD PTR [rsp+0x70],rdi
    0x2654ddd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654de2: lea    rdi,[rbx+0x170]
    0x2654de9: mov    QWORD PTR [rsp+0x68],rdi
    0x2654dee: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654df3: lea    rdi,[rbx+0x180]
    0x2654dfa: mov    QWORD PTR [rsp+0x60],rdi
    0x2654dff: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e04: lea    rdi,[rbx+0x190]
    0x2654e0b: mov    QWORD PTR [rsp+0x58],rdi
    0x2654e10: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e15: lea    rdi,[rbx+0x1a0]
    0x2654e1c: mov    QWORD PTR [rsp+0x50],rdi
    0x2654e21: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e26: lea    rdi,[rbx+0x1b0]
    0x2654e2d: mov    QWORD PTR [rsp+0x48],rdi
    0x2654e32: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e37: lea    rdi,[rbx+0x1c0]
    0x2654e3e: mov    QWORD PTR [rsp+0x40],rdi
    0x2654e43: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e48: lea    rdi,[rbx+0x1d0]
    0x2654e4f: mov    QWORD PTR [rsp+0x38],rdi
    0x2654e54: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e59: lea    rdi,[rbx+0x1e0]
    0x2654e60: mov    QWORD PTR [rsp+0x30],rdi
    0x2654e65: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e6a: lea    rdi,[rbx+0x1f0]
    0x2654e71: mov    QWORD PTR [rsp+0x28],rdi
    0x2654e76: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e7b: lea    r15,[rbx+0x200]
    0x2654e82: mov    rdi,r15
    0x2654e85: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e8a: lea    r12,[rbx+0x210]
    0x2654e91: mov    rdi,r12
    0x2654e94: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e99: lea    r14,[rbx+0x220]
    0x2654ea0: mov    rdi,r14
    0x2654ea3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654ea8: lea    r13,[rbx+0x230]
    0x2654eaf: mov    rdi,r13
    0x2654eb2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654eb7: mov    DWORD PTR [rbx+0x240],0xa
    0x2654ec1: lea    rdi,[rip+0x842ef5]        # 2e97dbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x268d>
    0x2654ec8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2654ecd: mov    DWORD PTR [rbx+0x244],eax
    0x2654ed3: add    rsp,0xb8
    0x2654eda: pop    rbx
    0x2654edb: pop    r12
    0x2654edd: pop    r13
    0x2654edf: pop    r14
    0x2654ee1: pop    r15
    0x2654ee3: pop    rbp
    0x2654ee4: ret
    0x2654ee5: mov    rbp,rax
    0x2654ee8: mov    rdi,r13
    0x2654eeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654ef0: jmp    2654ef5
    0x2654ef2: mov    rbp,rax
    0x2654ef5: mov    rdi,r14
    0x2654ef8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654efd: jmp    2654f02
    0x2654eff: mov    rbp,rax
    0x2654f02: mov    rdi,r12
    0x2654f05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f0a: jmp    2654f0f
    0x2654f0c: mov    rbp,rax
    0x2654f0f: mov    rdi,r15
    0x2654f12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f17: jmp    2654f1c
    0x2654f19: mov    rbp,rax
    0x2654f1c: mov    rdi,QWORD PTR [rsp+0x28]
    0x2654f21: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f26: mov    rdi,QWORD PTR [rsp+0x30]
    0x2654f2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f30: mov    rdi,QWORD PTR [rsp+0x38]
    0x2654f35: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f3a: mov    rdi,QWORD PTR [rsp+0x40]
    0x2654f3f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f44: mov    rdi,QWORD PTR [rsp+0x48]
    0x2654f49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f4e: mov    rdi,QWORD PTR [rsp+0x50]
    0x2654f53: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f58: mov    rdi,QWORD PTR [rsp+0x58]
    0x2654f5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f62: mov    rdi,QWORD PTR [rsp+0x60]
    0x2654f67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f6c: mov    rdi,QWORD PTR [rsp+0x68]
    0x2654f71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f76: mov    rdi,QWORD PTR [rsp+0x70]
    0x2654f7b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f80: mov    rdi,QWORD PTR [rsp+0x78]
    0x2654f85: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f8a: mov    rdi,QWORD PTR [rsp+0x80]
    0x2654f92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f97: mov    rdi,QWORD PTR [rsp+0x88]
    0x2654f9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fa4: mov    rdi,QWORD PTR [rsp+0x90]
    0x2654fac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fb1: mov    rdi,QWORD PTR [rsp+0x98]
    0x2654fb9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fbe: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2654fc6: call   1fa4c20 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x2654fcb: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2654fd3: call   1f462b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x2654fd8: mov    rdi,QWORD PTR [rsp+0xb0]
    0x2654fe0: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2654fe5: mov    rdi,rbx
    0x2654fe8: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2654fed: mov    rdi,rbp
    0x2654ff0: call   1f76d40 <_Unwind_Resume@plt>
    0x2654ff5: mov    rbp,rax
    0x2654ff8: jmp    2654f26
    0x2654ffd: mov    rbp,rax
    0x2655000: jmp    2654f30
    0x2655005: mov    rbp,rax
    0x2655008: jmp    2654f3a
    0x265500d: mov    rbp,rax
    0x2655010: jmp    2654f44
    0x2655015: mov    rbp,rax
    0x2655018: jmp    2654f4e
    0x265501d: mov    rbp,rax
    0x2655020: jmp    2654f58
    0x2655025: mov    rbp,rax
    0x2655028: jmp    2654f62
    0x265502d: mov    rbp,rax
    0x2655030: jmp    2654f6c
    0x2655035: mov    rbp,rax
    0x2655038: jmp    2654f76
    0x265503d: mov    rbp,rax
    0x2655040: jmp    2654f80
    0x2655045: mov    rbp,rax
    0x2655048: jmp    2654f8a
    0x265504d: mov    rbp,rax
    0x2655050: jmp    2654f97
    0x2655055: mov    rbp,rax
    0x2655058: jmp    2654fa4
    0x265505d: mov    rbp,rax
    0x2655060: jmp    2654fb1
    0x2655065: mov    rbp,rax
    0x2655068: jmp    2654fbe
    0x265506d: mov    rbp,rax
    0x2655070: lea    rdi,[rsp+0x8]
    0x2655075: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x265507a: jmp    2654fcb
    0x265507f: mov    rbp,rax
    0x2655082: jmp    2654fcb
    0x2655087: mov    rbp,rax
    0x265508a: lea    rdi,[rsp+0x8]
    0x265508f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2655094: jmp    2654fd8
    0x2655099: mov    rbp,rax
    0x265509c: jmp    2654fd8
    0x26550a1: mov    rbp,rax
    0x26550a4: jmp    2654fe5
    0x26550a9: mov    rbp,rax
    0x26550ac: lea    rdi,[rsp+0x8]
    0x26550b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26550b6: jmp    2654fe5
    */
    xp2::unimplemented(0x2654c90);
}

// XP2 pending 0x26550c0
// XP2 pending 0x26551e0
HeroesManager::~HeroesManager() {
    /* XP2 assembly
    0x26550c0: push   rbx
    0x26550c1: mov    rbx,rdi
    0x26550c4: mov    rax,QWORD PTR [rip+0x14c2c4d]        # 3b17d18 <vtable for GameCore::Game::HeroesManager+0x6d438>
    0x26550cb: add    rax,0x10
    0x26550cf: mov    QWORD PTR [rbx],rax
    0x26550d2: lea    rdi,[rbx+0x230]
    0x26550d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550de: lea    rdi,[rbx+0x220]
    0x26550e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550ea: lea    rdi,[rbx+0x210]
    0x26550f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550f6: lea    rdi,[rbx+0x200]
    0x26550fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655102: lea    rdi,[rbx+0x1f0]
    0x2655109: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265510e: lea    rdi,[rbx+0x1e0]
    0x2655115: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265511a: lea    rdi,[rbx+0x1d0]
    0x2655121: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655126: lea    rdi,[rbx+0x1c0]
    0x265512d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655132: lea    rdi,[rbx+0x1b0]
    0x2655139: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265513e: lea    rdi,[rbx+0x1a0]
    0x2655145: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265514a: lea    rdi,[rbx+0x190]
    0x2655151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655156: lea    rdi,[rbx+0x180]
    0x265515d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655162: lea    rdi,[rbx+0x170]
    0x2655169: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265516e: lea    rdi,[rbx+0x160]
    0x2655175: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265517a: lea    rdi,[rbx+0x150]
    0x2655181: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655186: lea    rdi,[rbx+0x140]
    0x265518d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655192: lea    rdi,[rbx+0x130]
    0x2655199: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265519e: lea    rdi,[rbx+0x120]
    0x26551a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26551aa: lea    rdi,[rbx+0x110]
    0x26551b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26551b6: lea    rdi,[rbx+0xe0]
    0x26551bd: call   1fa4c20 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x26551c2: lea    rdi,[rbx+0xb0]
    0x26551c9: call   1f462b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x26551ce: lea    rdi,[rbx+0x18]
    0x26551d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26551d7: mov    rdi,rbx
    0x26551da: pop    rbx
    0x26551db: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x26551e0: push   rbx
    0x26551e1: mov    rbx,rdi
    0x26551e4: call   1f6e030 <GameCore::Game::HeroesManager::~HeroesManager()@plt>
    0x26551e9: mov    rdi,rbx
    0x26551ec: pop    rbx
    0x26551ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26550c0);
}

// XP2 pending 0x2655220
void HeroesManager::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x2655220: push   r15
    0x2655222: push   r14
    0x2655224: push   rbx
    0x2655225: sub    rsp,0x10
    0x2655229: mov    rbx,rdi
    0x265522c: mov    QWORD PTR [rbx+0x8],rsi
    0x2655230: lea    r14,[rbx+0x18]
    0x2655234: lea    r15,[rsp+0x8]
    0x2655239: mov    esi,0xffffffff
    0x265523e: xor    edx,edx
    0x2655240: mov    ecx,0x5a
    0x2655245: mov    rdi,r15
    0x2655248: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x265524d: mov    rdi,r15
    0x2655250: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2655255: mov    rdi,r14
    0x2655258: mov    rsi,rax
    0x265525b: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2655260: mov    rdi,rbx
    0x2655263: call   1ea2fb0 <GameCore::Game::HeroesManager::Reset()@plt>
    0x2655268: mov    rdi,rbx
    0x265526b: call   1f9b4b0 <GameCore::Game::HeroesManager::SubscribeToSignals()@plt>
    0x2655270: call   1e4b860 <GameCore::Game::HeroesManager::InitializeLogging()@plt>
    0x2655275: add    rsp,0x10
    0x2655279: pop    rbx
    0x265527a: pop    r14
    0x265527c: pop    r15
    0x265527e: ret
    */
    xp2::unimplemented(0x2655220);
}

// XP2 pending 0x2655360
void HeroesManager::SubscribeToSignals() {
    /* XP2 assembly
    0x2655360: push   r15
    0x2655362: push   r14
    0x2655364: push   r13
    0x2655366: push   r12
    0x2655368: push   rbx
    0x2655369: sub    rsp,0x3a0
    0x2655370: mov    r13,rdi
    0x2655373: call   1e2b3b0 <GameCore::Game::HeroesManager::GetParent() const@plt>
    0x2655378: test   rax,rax
    0x265537b: je     265599c
    0x2655381: call   1e87a90 <GameCore::Game::HeroesManager::IsActive()@plt>
    0x2655386: test   al,al
    0x2655388: je     265599c
    0x265538e: mov    rdi,r13
    0x2655391: call   1fac4a0 <GameCore::Game::HeroesManager::EditParent()@plt>
    0x2655396: mov    rdi,rax
    0x2655399: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x265539e: mov    r14,rax
    0x26553a1: lea    r15,[r14+0x6f0]
    0x26553a8: mov    rdx,QWORD PTR [rip+0x14c4c59]        # 3b1a008 <GameCore::Game::HeroesManager::OnGameStarted()+0x14c3858>
    0x26553af: lea    r12,[rsp+0x370]
    0x26553b7: xor    ecx,ecx
    0x26553b9: mov    rdi,r12
    0x26553bc: mov    rsi,r13
    0x26553bf: call   1eaa320 <std::__1::function<void ()> GameCore::Message::Slot<GameCore::Game::HeroesManager, void>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)())@plt>
    0x26553c4: mov    rdi,rsp
    0x26553c7: mov    rsi,r15
    0x26553ca: mov    rdx,r12
    0x26553cd: call   1e95040 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void ()>)@plt>
    0x26553d2: lea    rdi,[r13+0x110]
    0x26553d9: mov    rsi,rsp
    0x26553dc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26553e1: mov    rdi,rsp
    0x26553e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26553e9: lea    rdi,[rsp+0x370]
    0x26553f1: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x26553f6: lea    r15,[r14+0x1440]
    0x26553fd: mov    rdx,QWORD PTR [rip+0x14c939c]        # 3b1e7a0 <GameCore::Game::HeroesManager::OnUnitInitialized(GameCore::Unit::Instance*, GameCore::City::Instance const*)+0x14c7fe0>
    0x2655404: lea    r12,[rsp+0x340]
    0x265540c: xor    ecx,ecx
    0x265540e: mov    rdi,r12
    0x2655411: mov    rsi,r13
    0x2655414: call   1ea4e30 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::City::Instance const*))@plt>
    0x2655419: mov    rdi,rsp
    0x265541c: mov    rsi,r15
    0x265541f: mov    rdx,r12
    0x2655422: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2655427: lea    rdi,[r13+0x120]
    0x265542e: mov    rsi,rsp
    0x2655431: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655436: mov    rdi,rsp
    0x2655439: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265543e: lea    rdi,[rsp+0x340]
    0x2655446: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x265544b: lea    r15,[r14+0x1470]
    0x2655452: mov    rdx,QWORD PTR [rip+0x14c264f]        # 3b17aa8 <GameCore::Game::HeroesManager::OnUnitDestroyed(GameCore::Unit::Instance*)+0x14c0ef8>
    0x2655459: lea    r12,[rsp+0x310]
    0x2655461: xor    ecx,ecx
    0x2655463: mov    rdi,r12
    0x2655466: mov    rsi,r13
    0x2655469: call   1f02440 <std::__1::function<void (GameCore::Unit::Instance*)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*))@plt>
    0x265546e: mov    rdi,rsp
    0x2655471: mov    rsi,r15
    0x2655474: mov    rdx,r12
    0x2655477: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x265547c: lea    rdi,[r13+0x130]
    0x2655483: mov    rsi,rsp
    0x2655486: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x265548b: mov    rdi,rsp
    0x265548e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655493: lea    rdi,[rsp+0x310]
    0x265549b: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x26554a0: mov    rdx,QWORD PTR [rip+0x14b8ef1]        # 3b0e398 <GameCore::Game::HeroesManager::OnUnitTriggerGoodyHut(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)+0x14b76a8>
    0x26554a7: lea    r15,[rsp+0x2e0]
    0x26554af: xor    ecx,ecx
    0x26554b1: mov    rdi,r15
    0x26554b4: mov    rsi,r13
    0x26554b7: call   1f335d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::GoodyHutTypes))@plt>
    0x26554bc: lea    rdi,[rsp+0x10]
    0x26554c1: mov    rsi,r15
    0x26554c4: call   1f30cb0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>)@plt>
    0x26554c9: lea    rsi,[r14+0x14e8]
    0x26554d0: mov    rdi,rsp
    0x26554d3: lea    rdx,[rsp+0x10]
    0x26554d8: call   1e5f2f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>)@plt>
    0x26554dd: lea    rdi,[r13+0x1d0]
    0x26554e4: mov    rsi,rsp
    0x26554e7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26554ec: mov    rdi,rsp
    0x26554ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26554f4: lea    rdi,[rsp+0x10]
    0x26554f9: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x26554fe: lea    rdi,[rsp+0x2e0]
    0x2655506: call   1e816e0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x265550b: lea    r15,[r14+0x1620]
    0x2655512: mov    rdx,QWORD PTR [rip+0x14c21a7]        # 3b176c0 <GameCore::Game::HeroesManager::OnUnitPropertyChanged(GameCore::Unit::Instance*, unsigned int)+0x14c0940>
    0x2655519: lea    r12,[rsp+0x2b0]
    0x2655521: xor    ecx,ecx
    0x2655523: mov    rdi,r12
    0x2655526: mov    rsi,r13
    0x2655529: call   1ee84b0 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, unsigned int>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, unsigned int))@plt>
    0x265552e: mov    rdi,rsp
    0x2655531: mov    rsi,r15
    0x2655534: mov    rdx,r12
    0x2655537: call   1e761f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x265553c: lea    rdi,[r13+0x140]
    0x2655543: mov    rsi,rsp
    0x2655546: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x265554b: mov    rdi,rsp
    0x265554e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655553: lea    rdi,[rsp+0x2b0]
    0x265555b: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2655560: lea    r15,[r14+0x5e8]
    0x2655567: mov    rdx,QWORD PTR [rip+0x14ba622]        # 3b0fb90 <GameCore::Game::HeroesManager::OnEncounterUnit(GameCore::PlayerTypes, GameCore::UnitTypes)+0x14b8c20>
    0x265556e: lea    r12,[rsp+0x280]
    0x2655576: xor    ecx,ecx
    0x2655578: mov    rdi,r12
    0x265557b: mov    rsi,r13
    0x265557e: call   1eca1f0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::UnitTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::UnitTypes))@plt>
    0x2655583: mov    rdi,rsp
    0x2655586: mov    rsi,r15
    0x2655589: mov    rdx,r12
    0x265558c: call   1f7cad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>)@plt>
    0x2655591: lea    rdi,[r13+0x180]
    0x2655598: mov    rsi,rsp
    0x265559b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26555a0: mov    rdi,rsp
    0x26555a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26555a8: lea    rdi,[rsp+0x280]
    0x26555b0: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x26555b5: lea    rbx,[r14+0xc90]
    0x26555bc: lea    r15,[rsp+0x250]
    0x26555c4: mov    rdi,r15
    0x26555c7: mov    rsi,r13
    0x26555ca: call   2656ff0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::function<GameCore::Game::HeroesManager::SubscribeToSignals()::$_0, void>(GameCore::Game::HeroesManager::SubscribeToSignals()::$_0)>
    0x26555cf: mov    rdi,rsp
    0x26555d2: mov    rsi,rbx
    0x26555d5: mov    rdx,r15
    0x26555d8: call   1ec0b60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>)@plt>
    0x26555dd: lea    rdi,[r13+0x1a0]
    0x26555e4: mov    rsi,rsp
    0x26555e7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26555ec: mov    rdi,rsp
    0x26555ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26555f4: lea    rdi,[rsp+0x250]
    0x26555fc: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2655601: lea    rbx,[r14+0x2d0]
    0x2655608: mov    rdx,QWORD PTR [rip+0x14bb379]        # 3b10988 <GameCore::Game::HeroesManager::OnCityConquered(GameCore::PlayerTypes, GameCore::City::Instance const*)+0x14b9978>
    0x265560f: lea    r15,[rsp+0x220]
    0x2655617: xor    ecx,ecx
    0x2655619: mov    rdi,r15
    0x265561c: mov    rsi,r13
    0x265561f: call   1fa58d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::City::Instance const*>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::City::Instance const*))@plt>
    0x2655624: mov    rdi,rsp
    0x2655627: mov    rsi,rbx
    0x265562a: mov    rdx,r15
    0x265562d: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2655632: lea    rdi,[r13+0x150]
    0x2655639: mov    rsi,rsp
    0x265563c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655641: mov    rdi,rsp
    0x2655644: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655649: lea    rdi,[rsp+0x220]
    0x2655651: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2655656: lea    rbx,[r14+0x4c8]
    0x265565d: mov    rdx,QWORD PTR [rip+0x14c9ad4]        # 3b1f138 <GameCore::Game::HeroesManager::OnCombatOcurred(GameCore::Combat::Results const&)+0x14c8038>
    0x2655664: lea    r15,[rsp+0x1f0]
    0x265566c: xor    ecx,ecx
    0x265566e: mov    rdi,r15
    0x2655671: mov    rsi,r13
    0x2655674: call   1f51cf0 <std::__1::function<void (GameCore::Combat::Results const&)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Combat::Results const&>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Combat::Results const&))@plt>
    0x2655679: mov    rdi,rsp
    0x265567c: mov    rsi,rbx
    0x265567f: mov    rdx,r15
    0x2655682: call   1ef0b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Combat::Results const&)>)@plt>
    0x2655687: lea    rdi,[r13+0x160]
    0x265568e: mov    rsi,rsp
    0x2655691: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655696: mov    rdi,rsp
    0x2655699: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265569e: lea    rdi,[rsp+0x1f0]
    0x26556a6: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x26556ab: lea    rbx,[r14+0x978]
    0x26556b2: mov    rdx,QWORD PTR [rip+0x14b4347]        # 3b09a00 <GameCore::Game::HeroesManager::OnPlayerChangedEra(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)+0x14b2730>
    0x26556b9: lea    r15,[rsp+0x1c0]
    0x26556c1: xor    ecx,ecx
    0x26556c3: mov    rdi,r15
    0x26556c6: mov    rsi,r13
    0x26556c9: call   1eb1f20 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))@plt>
    0x26556ce: mov    rdi,rsp
    0x26556d1: mov    rsi,rbx
    0x26556d4: mov    rdx,r15
    0x26556d7: call   1e767d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x26556dc: lea    rdi,[r13+0x190]
    0x26556e3: mov    rsi,rsp
    0x26556e6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26556eb: mov    rdi,rsp
    0x26556ee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26556f3: lea    rdi,[rsp+0x1c0]
    0x26556fb: call   1f7de70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2655700: lea    rbx,[r14+0x12f0]
    0x2655707: mov    rdx,QWORD PTR [rip+0x14bd93a]        # 3b13048 <GameCore::Game::HeroesManager::OnTechnologyResearched(GameCore::Player::Instance*, GameCore::TechTypes)+0x14bbd48>
    0x265570e: lea    r15,[rsp+0x190]
    0x2655716: xor    ecx,ecx
    0x2655718: mov    rdi,r15
    0x265571b: mov    rsi,r13
    0x265571e: call   1e55550 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Player::Instance*, GameCore::TechTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Player::Instance*, GameCore::TechTypes))@plt>
    0x2655723: mov    rdi,rsp
    0x2655726: mov    rsi,rbx
    0x2655729: mov    rdx,r15
    0x265572c: call   1f10490 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>)@plt>
    0x2655731: lea    rdi,[r13+0x1b0]
    0x2655738: mov    rsi,rsp
    0x265573b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655740: mov    rdi,rsp
    0x2655743: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655748: lea    rdi,[rsp+0x190]
    0x2655750: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2655755: lea    rbx,[r14+0x528]
    0x265575c: mov    rdx,QWORD PTR [rip+0x14c428d]        # 3b199f0 <GameCore::Game::HeroesManager::OnDistrictConstructed(GameCore::District::Instance*, bool)+0x14c26d0>
    0x2655763: lea    r15,[rsp+0x160]
    0x265576b: xor    ecx,ecx
    0x265576d: mov    rdi,r15
    0x2655770: mov    rsi,r13
    0x2655773: call   1f5ee70 <std::__1::function<void (GameCore::District::Instance*, bool)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::District::Instance*, bool>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::District::Instance*, bool))@plt>
    0x2655778: mov    rdi,rsp
    0x265577b: mov    rsi,rbx
    0x265577e: mov    rdx,r15
    0x2655781: call   1ecd9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::District::Instance*, bool)>)@plt>
    0x2655786: lea    rdi,[r13+0x1c0]
    0x265578d: mov    rsi,rsp
    0x2655790: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655795: mov    rdi,rsp
    0x2655798: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265579d: lea    rdi,[rsp+0x160]
    0x26557a5: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x26557aa: lea    rbx,[r14+0x18]
    0x26557ae: mov    rdx,QWORD PTR [rip+0x14c6993]        # 3b1c148 <GameCore::Game::HeroesManager::OnArtifactExtracted(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)+0x14c4dd8>
    0x26557b5: lea    r15,[rsp+0x130]
    0x26557bd: xor    ecx,ecx
    0x26557bf: mov    rdi,r15
    0x26557c2: mov    rsi,r13
    0x26557c5: call   1ea7e60 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes))@plt>
    0x26557ca: mov    rdi,rsp
    0x26557cd: mov    rsi,rbx
    0x26557d0: mov    rdx,r15
    0x26557d3: call   1ec18e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x26557d8: lea    rdi,[r13+0x1e0]
    0x26557df: mov    rsi,rsp
    0x26557e2: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26557e7: mov    rdi,rsp
    0x26557ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26557ef: lea    rdi,[rsp+0x130]
    0x26557f7: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x26557fc: lea    rbx,[r14+0x678]
    0x2655803: mov    rdx,QWORD PTR [rip+0x14b2a7e]        # 3b08288 <GameCore::Game::HeroesManager::OnFindWonder(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)+0x14b0d28>
    0x265580a: lea    r15,[rsp+0x100]
    0x2655812: xor    ecx,ecx
    0x2655814: mov    rdi,r15
    0x2655817: mov    rsi,r13
    0x265581a: call   1f71550 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord))@plt>
    0x265581f: mov    rdi,rsp
    0x2655822: mov    rsi,rbx
    0x2655825: mov    rdx,r15
    0x2655828: call   1ed14c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>)@plt>
    0x265582d: lea    rdi,[r13+0x1f0]
    0x2655834: mov    rsi,rsp
    0x2655837: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x265583c: mov    rdi,rsp
    0x265583f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655844: lea    rdi,[rsp+0x100]
    0x265584c: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2655851: lea    rbx,[r14+0x660]
    0x2655858: mov    rdx,QWORD PTR [rip+0x14c2e89]        # 3b186e8 <GameCore::Game::HeroesManager::OnFindNewContinent(GameCore::PlayerTypes, GameCore::ContinentTypes)+0x14c1138>
    0x265585f: lea    r15,[rsp+0xd0]
    0x2655867: xor    ecx,ecx
    0x2655869: mov    rdi,r15
    0x265586c: mov    rsi,r13
    0x265586f: call   1eb83c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::ContinentTypes))@plt>
    0x2655874: mov    rdi,rsp
    0x2655877: mov    rsi,rbx
    0x265587a: mov    rdx,r15
    0x265587d: call   1f90c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>)@plt>
    0x2655882: lea    rdi,[r13+0x200]
    0x2655889: mov    rsi,rsp
    0x265588c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655891: mov    rdi,rsp
    0x2655894: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655899: lea    rdi,[rsp+0xd0]
    0x26558a1: call   1ed9ba0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::~function()@plt>
    0x26558a6: lea    rbx,[r14+0x6a8]
    0x26558ad: mov    rdx,QWORD PTR [rip+0x14b8584]        # 3b0de38 <GameCore::Game::HeroesManager::OnUnitFindWonder(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)+0x14b6838>
    0x26558b4: lea    r15,[rsp+0xa0]
    0x26558bc: xor    ecx,ecx
    0x26558be: mov    rdi,r15
    0x26558c1: mov    rsi,r13
    0x26558c4: call   1f24310 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord))@plt>
    0x26558c9: mov    rdi,rsp
    0x26558cc: mov    rsi,rbx
    0x26558cf: mov    rdx,r15
    0x26558d2: call   1e83460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>)@plt>
    0x26558d7: lea    rdi,[r13+0x210]
    0x26558de: mov    rsi,rsp
    0x26558e1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x26558e6: mov    rdi,rsp
    0x26558e9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26558ee: lea    rdi,[rsp+0xa0]
    0x26558f6: call   1eb9b80 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x26558fb: lea    rbx,[r14+0x690]
    0x2655902: mov    rdx,QWORD PTR [rip+0x14b1c3f]        # 3b07548 <GameCore::Game::HeroesManager::OnUnitFindNewContinent(GameCore::Unit::Instance const*, GameCore::ContinentTypes)+0x14afe28>
    0x2655909: lea    r15,[rsp+0x70]
    0x265590e: xor    ecx,ecx
    0x2655910: mov    rdi,r15
    0x2655913: mov    rsi,r13
    0x2655916: call   1ed3f10 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::Unit::Instance const*, GameCore::ContinentTypes>(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::Unit::Instance const*, GameCore::ContinentTypes))@plt>
    0x265591b: mov    rdi,rsp
    0x265591e: mov    rsi,rbx
    0x2655921: mov    rdx,r15
    0x2655924: call   1f9adc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>)@plt>
    0x2655929: lea    rdi,[r13+0x220]
    0x2655930: mov    rsi,rsp
    0x2655933: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2655938: mov    rdi,rsp
    0x265593b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655940: lea    rdi,[rsp+0x70]
    0x2655945: call   1e6c8f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::~function()@plt>
    0x265594a: add    r14,0x618
    0x2655951: mov    rdx,QWORD PTR [rip+0x14c44e8]        # 3b19e40 <GameCore::Game::HeroesManager::OnCheckNewFaithPurchases(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)+0x14c2600>
    0x2655958: lea    rbx,[rsp+0x40]
    0x265595d: xor    ecx,ecx
    0x265595f: mov    rdi,rbx
    0x2655962: mov    rsi,r13
    0x2655965: call   1e73ff0 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)> GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))@plt>
    0x265596a: mov    rdi,rsp
    0x265596d: mov    rsi,r14
    0x2655970: mov    rdx,rbx
    0x2655973: call   1e57610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>)@plt>
    0x2655978: add    r13,0x230
    0x265597f: mov    rsi,rsp
    0x2655982: mov    rdi,r13
    0x2655985: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x265598a: mov    rdi,rsp
    0x265598d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655992: lea    rdi,[rsp+0x40]
    0x2655997: call   1f06600 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x265599c: add    rsp,0x3a0
    0x26559a3: pop    rbx
    0x26559a4: pop    r12
    0x26559a6: pop    r13
    0x26559a8: pop    r14
    0x26559aa: pop    r15
    0x26559ac: ret
    0x26559ad: mov    rbx,rax
    0x26559b0: mov    rdi,rsp
    0x26559b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26559b8: jmp    26559bd
    0x26559ba: mov    rbx,rax
    0x26559bd: lea    rdi,[rsp+0x40]
    0x26559c2: call   1f06600 <std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)>::~function()@plt>
    0x26559c7: mov    rdi,rbx
    0x26559ca: call   1f76d40 <_Unwind_Resume@plt>
    0x26559cf: mov    rbx,rax
    0x26559d2: mov    rdi,rsp
    0x26559d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26559da: jmp    26559df
    0x26559dc: mov    rbx,rax
    0x26559df: lea    rdi,[rsp+0x70]
    0x26559e4: call   1e6c8f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes)>::~function()@plt>
    0x26559e9: mov    rdi,rbx
    0x26559ec: call   1f76d40 <_Unwind_Resume@plt>
    0x26559f1: mov    rbx,rax
    0x26559f4: mov    rdi,rsp
    0x26559f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26559fc: jmp    2655a01
    0x26559fe: mov    rbx,rax
    0x2655a01: lea    rdi,[rsp+0xa0]
    0x2655a09: call   1eb9b80 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2655a0e: mov    rdi,rbx
    0x2655a11: call   1f76d40 <_Unwind_Resume@plt>
    0x2655a16: mov    rbx,rax
    0x2655a19: mov    rdi,rsp
    0x2655a1c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655a21: jmp    2655a26
    0x2655a23: mov    rbx,rax
    0x2655a26: lea    rdi,[rsp+0xd0]
    0x2655a2e: call   1ed9ba0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>::~function()@plt>
    0x2655a33: mov    rdi,rbx
    0x2655a36: call   1f76d40 <_Unwind_Resume@plt>
    0x2655a3b: mov    rbx,rax
    0x2655a3e: mov    rdi,rsp
    0x2655a41: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655a46: jmp    2655a4b
    0x2655a48: mov    rbx,rax
    0x2655a4b: lea    rdi,[rsp+0x100]
    0x2655a53: call   1f454b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>::~function()@plt>
    0x2655a58: mov    rdi,rbx
    0x2655a5b: call   1f76d40 <_Unwind_Resume@plt>
    0x2655a60: mov    rbx,rax
    0x2655a63: mov    rdi,rsp
    0x2655a66: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655a6b: jmp    2655a70
    0x2655a6d: mov    rbx,rax
    0x2655a70: lea    rdi,[rsp+0x130]
    0x2655a78: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x2655a7d: mov    rdi,rbx
    0x2655a80: call   1f76d40 <_Unwind_Resume@plt>
    0x2655a85: mov    rbx,rax
    0x2655a88: mov    rdi,rsp
    0x2655a8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655a90: jmp    2655a95
    0x2655a92: mov    rbx,rax
    0x2655a95: lea    rdi,[rsp+0x160]
    0x2655a9d: call   1f19840 <std::__1::function<void (GameCore::District::Instance*, bool)>::~function()@plt>
    0x2655aa2: mov    rdi,rbx
    0x2655aa5: call   1f76d40 <_Unwind_Resume@plt>
    0x2655aaa: mov    rbx,rax
    0x2655aad: mov    rdi,rsp
    0x2655ab0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655ab5: jmp    2655aba
    0x2655ab7: mov    rbx,rax
    0x2655aba: lea    rdi,[rsp+0x190]
    0x2655ac2: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x2655ac7: mov    rdi,rbx
    0x2655aca: call   1f76d40 <_Unwind_Resume@plt>
    0x2655acf: mov    rbx,rax
    0x2655ad2: mov    rdi,rsp
    0x2655ad5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655ada: jmp    2655adf
    0x2655adc: mov    rbx,rax
    0x2655adf: lea    rdi,[rsp+0x1c0]
    0x2655ae7: call   1f7de70 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x2655aec: mov    rdi,rbx
    0x2655aef: call   1f76d40 <_Unwind_Resume@plt>
    0x2655af4: mov    rbx,rax
    0x2655af7: mov    rdi,rsp
    0x2655afa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655aff: jmp    2655b04
    0x2655b01: mov    rbx,rax
    0x2655b04: lea    rdi,[rsp+0x1f0]
    0x2655b0c: call   1e22240 <std::__1::function<void (GameCore::Combat::Results const&)>::~function()@plt>
    0x2655b11: mov    rdi,rbx
    0x2655b14: call   1f76d40 <_Unwind_Resume@plt>
    0x2655b19: mov    rbx,rax
    0x2655b1c: mov    rdi,rsp
    0x2655b1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655b24: jmp    2655b29
    0x2655b26: mov    rbx,rax
    0x2655b29: lea    rdi,[rsp+0x220]
    0x2655b31: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2655b36: mov    rdi,rbx
    0x2655b39: call   1f76d40 <_Unwind_Resume@plt>
    0x2655b3e: mov    rbx,rax
    0x2655b41: mov    rdi,rsp
    0x2655b44: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655b49: jmp    2655b4e
    0x2655b4b: mov    rbx,rax
    0x2655b4e: lea    rdi,[rsp+0x250]
    0x2655b56: call   1e15de0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x2655b5b: mov    rdi,rbx
    0x2655b5e: call   1f76d40 <_Unwind_Resume@plt>
    0x2655b63: mov    rbx,rax
    0x2655b66: mov    rdi,rsp
    0x2655b69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655b6e: jmp    2655b73
    0x2655b70: mov    rbx,rax
    0x2655b73: lea    rdi,[rsp+0x280]
    0x2655b7b: call   1f4c240 <std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>::~function()@plt>
    0x2655b80: mov    rdi,rbx
    0x2655b83: call   1f76d40 <_Unwind_Resume@plt>
    0x2655b88: mov    rbx,rax
    0x2655b8b: mov    rdi,rsp
    0x2655b8e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655b93: jmp    2655b98
    0x2655b95: mov    rbx,rax
    0x2655b98: lea    rdi,[rsp+0x2b0]
    0x2655ba0: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2655ba5: mov    rdi,rbx
    0x2655ba8: call   1f76d40 <_Unwind_Resume@plt>
    0x2655bad: mov    rbx,rax
    0x2655bb0: mov    rdi,rsp
    0x2655bb3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655bb8: jmp    2655bbd
    0x2655bba: mov    rbx,rax
    0x2655bbd: lea    rdi,[rsp+0x10]
    0x2655bc2: call   1ec54e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x2655bc7: jmp    2655bcc
    0x2655bc9: mov    rbx,rax
    0x2655bcc: lea    rdi,[rsp+0x2e0]
    0x2655bd4: call   1e816e0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)>::~function()@plt>
    0x2655bd9: mov    rdi,rbx
    0x2655bdc: call   1f76d40 <_Unwind_Resume@plt>
    0x2655be1: mov    rbx,rax
    0x2655be4: mov    rdi,rsp
    0x2655be7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655bec: jmp    2655bf1
    0x2655bee: mov    rbx,rax
    0x2655bf1: lea    rdi,[rsp+0x310]
    0x2655bf9: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2655bfe: mov    rdi,rbx
    0x2655c01: call   1f76d40 <_Unwind_Resume@plt>
    0x2655c06: mov    rbx,rax
    0x2655c09: mov    rdi,rsp
    0x2655c0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655c11: jmp    2655c16
    0x2655c13: mov    rbx,rax
    0x2655c16: lea    rdi,[rsp+0x340]
    0x2655c1e: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2655c23: mov    rdi,rbx
    0x2655c26: call   1f76d40 <_Unwind_Resume@plt>
    0x2655c2b: mov    rbx,rax
    0x2655c2e: mov    rdi,rsp
    0x2655c31: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655c36: jmp    2655c3b
    0x2655c38: mov    rbx,rax
    0x2655c3b: lea    rdi,[rsp+0x370]
    0x2655c43: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2655c48: mov    rdi,rbx
    0x2655c4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2655360);
}

// XP2 pending 0x2655c50
void HeroesManager::InitializeLogging() {
    /* XP2 assembly
    0x2655c50: push   r15
    0x2655c52: push   r14
    0x2655c54: push   rbx
    0x2655c55: sub    rsp,0x10
    0x2655c59: lea    rsi,[rip+0x89b6e7]        # 2ef1347 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x127>
    0x2655c60: mov    r14,rsp
    0x2655c63: mov    rdi,r14
    0x2655c66: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2655c6b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655c70: mov    rbx,rax
    0x2655c73: mov    rax,QWORD PTR [rbx]
    0x2655c76: mov    r15,QWORD PTR [rax+0x40]
    0x2655c7a: mov    rdi,r14
    0x2655c7d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655c82: lea    rdx,[rip+0x89bb43]        # 2ef17cc <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x5ac>
    0x2655c89: mov    esi,0x5ed607b8
    0x2655c8e: xor    ecx,ecx
    0x2655c90: mov    rdi,rbx
    0x2655c93: mov    r8,rax
    0x2655c96: call   r15
    0x2655c99: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655c9e: mov    rcx,QWORD PTR [rax]
    0x2655ca1: mov    esi,0x5ed607b8
    0x2655ca6: mov    edx,0x1
    0x2655cab: mov    rdi,rax
    0x2655cae: call   QWORD PTR [rcx+0x28]
    0x2655cb1: lea    rsi,[rip+0x89b6eb]        # 2ef13a3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x183>
    0x2655cb8: mov    rdi,rsp
    0x2655cbb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2655cc0: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655cc5: mov    rbx,rax
    0x2655cc8: mov    rax,QWORD PTR [rbx]
    0x2655ccb: mov    r14,QWORD PTR [rax+0x40]
    0x2655ccf: mov    rdi,rsp
    0x2655cd2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655cd7: lea    rdx,[rip+0x89bb7a]        # 2ef1858 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x638>
    0x2655cde: mov    esi,0x3eb5a126
    0x2655ce3: xor    ecx,ecx
    0x2655ce5: mov    rdi,rbx
    0x2655ce8: mov    r8,rax
    0x2655ceb: call   r14
    0x2655cee: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655cf3: mov    rcx,QWORD PTR [rax]
    0x2655cf6: mov    esi,0x3eb5a126
    0x2655cfb: mov    edx,0x1
    0x2655d00: mov    rdi,rax
    0x2655d03: call   QWORD PTR [rcx+0x28]
    0x2655d06: lea    rsi,[rip+0x89b6bb]        # 2ef13c8 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x1a8>
    0x2655d0d: lea    rdi,[rsp+0x8]
    0x2655d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2655d17: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655d1c: mov    rbx,rax
    0x2655d1f: mov    rax,QWORD PTR [rbx]
    0x2655d22: mov    r14,QWORD PTR [rax+0x40]
    0x2655d26: lea    rdi,[rsp+0x8]
    0x2655d2b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655d30: lea    rdx,[rip+0x89bba5]        # 2ef18dc <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x6bc>
    0x2655d37: mov    esi,0x6f716dad
    0x2655d3c: xor    ecx,ecx
    0x2655d3e: mov    rdi,rbx
    0x2655d41: mov    r8,rax
    0x2655d44: call   r14
    0x2655d47: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655d4c: mov    rcx,QWORD PTR [rax]
    0x2655d4f: mov    esi,0x6f716dad
    0x2655d54: mov    edx,0x1
    0x2655d59: mov    rdi,rax
    0x2655d5c: call   QWORD PTR [rcx+0x28]
    0x2655d5f: lea    rdi,[rsp+0x8]
    0x2655d64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d69: mov    rdi,rsp
    0x2655d6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d71: add    rsp,0x10
    0x2655d75: pop    rbx
    0x2655d76: pop    r14
    0x2655d78: pop    r15
    0x2655d7a: ret
    0x2655d7b: jmp    2655d8c
    0x2655d7d: mov    rbx,rax
    0x2655d80: lea    rdi,[rsp+0x8]
    0x2655d85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d8a: jmp    2655d8f
    0x2655d8c: mov    rbx,rax
    0x2655d8f: mov    rdi,rsp
    0x2655d92: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d97: mov    rdi,rbx
    0x2655d9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2655c50);
}

// XP2 pending 0x2655da0
void HeroesManager::Uninitialize() {
    /* XP2 assembly
    0x2655da0: push   rbx
    0x2655da1: mov    rbx,rdi
    0x2655da4: lea    rdi,[rbx+0x18]
    0x2655da8: mov    esi,0xffffffff
    0x2655dad: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2655db2: lea    rdi,[rbx+0xb0]
    0x2655db9: call   1ee1790 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::edit()@plt>
    0x2655dbe: mov    rdi,rax
    0x2655dc1: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x2655dc6: lea    rdi,[rbx+0xe0]
    0x2655dcd: call   1eb3ad0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::edit()@plt>
    0x2655dd2: mov    rdi,rax
    0x2655dd5: call   1fa7bd0 <eastl::vector<bool, eastl::allocator>::clear()@plt>
    0x2655dda: mov    rdi,rbx
    0x2655ddd: pop    rbx
    0x2655dde: jmp    1fb0bc0 <GameCore::Game::HeroesManager::UnsubscribeFromSignals()@plt>
    */
    xp2::unimplemented(0x2655da0);
}

// XP2 pending 0x2655df0
void HeroesManager::UnsubscribeFromSignals() {
    /* XP2 assembly
    0x2655df0: push   rbx
    0x2655df1: mov    rbx,rdi
    0x2655df4: lea    rdi,[rbx+0x110]
    0x2655dfb: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e00: lea    rdi,[rbx+0x120]
    0x2655e07: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e0c: lea    rdi,[rbx+0x130]
    0x2655e13: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e18: lea    rdi,[rbx+0x1d0]
    0x2655e1f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e24: lea    rdi,[rbx+0x140]
    0x2655e2b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e30: lea    rdi,[rbx+0x180]
    0x2655e37: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e3c: lea    rdi,[rbx+0x1a0]
    0x2655e43: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e48: lea    rdi,[rbx+0x150]
    0x2655e4f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e54: lea    rdi,[rbx+0x160]
    0x2655e5b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e60: lea    rdi,[rbx+0x190]
    0x2655e67: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e6c: lea    rdi,[rbx+0x1b0]
    0x2655e73: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e78: lea    rdi,[rbx+0x1c0]
    0x2655e7f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e84: lea    rdi,[rbx+0x1e0]
    0x2655e8b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e90: lea    rdi,[rbx+0x1f0]
    0x2655e97: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655e9c: lea    rdi,[rbx+0x200]
    0x2655ea3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655ea8: lea    rdi,[rbx+0x210]
    0x2655eaf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655eb4: lea    rdi,[rbx+0x220]
    0x2655ebb: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2655ec0: add    rbx,0x230
    0x2655ec7: mov    rdi,rbx
    0x2655eca: pop    rbx
    0x2655ecb: jmp    1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    */
    xp2::unimplemented(0x2655df0);
}

// XP2 pending 0x2656090
const GameCore::Game::Instance * HeroesManager::GetParent() const {
    /* XP2 assembly
    0x2656090: mov    rax,QWORD PTR [rdi+0x8]
    0x2656094: ret
    */
    xp2::unimplemented(0x2656090);
}

// XP2 pending 0x26560a0
GameCore::Game::Instance * HeroesManager::EditParent() {
    /* XP2 assembly
    0x26560a0: mov    rax,QWORD PTR [rdi+0x8]
    0x26560a4: ret
    */
    xp2::unimplemented(0x26560a0);
}

// XP2 pending 0x2657370
void HeroesManager::OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork) {
    /* XP2 assembly
    0x2657370: push   rbp
    0x2657371: push   r15
    0x2657373: push   r14
    0x2657375: push   r13
    0x2657377: push   r12
    0x2657379: push   rbx
    0x265737a: sub    rsp,0x98
    0x2657381: mov    ebx,ecx
    0x2657383: mov    r15,rsi
    0x2657386: mov    r14,rdi
    0x2657389: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x265738e: mov    rdi,rax
    0x2657391: mov    esi,ebx
    0x2657393: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2657398: mov    r13,rax
    0x265739b: test   r13,r13
    0x265739e: je     2657517
    0x26573a4: mov    rdi,r13
    0x26573a7: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x26573ac: mov    rdi,rax
    0x26573af: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x26573b4: mov    rcx,QWORD PTR [rip+0x14aedd5]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x26573bb: cmp    eax,DWORD PTR [rcx]
    0x26573bd: jne    2657517
    0x26573c3: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x26573c8: mov    rbp,rax
    0x26573cb: mov    rdi,rbp
    0x26573ce: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x26573d3: mov    rbx,rax
    0x26573d6: mov    rdi,rbp
    0x26573d9: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x26573de: mov    rbp,rax
    0x26573e1: mov    r12d,0xffffffff
    0x26573e7: cmp    rbx,rbp
    0x26573ea: je     2657447
    0x26573ec: mov    QWORD PTR [rsp+0x10],r15
    0x26573f1: mov    r12,r14
    0x26573f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2657400: mov    r15,QWORD PTR [rbx]
    0x2657403: mov    rdi,r15
    0x2657406: call   1eada00 <GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const@plt>
    0x265740b: mov    r14d,eax
    0x265740e: mov    rdi,r13
    0x2657411: call   1e7ebe0 <GameCore::Definition::GreatWork::GetTypeHash() const@plt>
    0x2657416: cmp    r14d,eax
    0x2657419: je     2657434
    0x265741b: add    rbx,0x8
    0x265741f: cmp    rbp,rbx
    0x2657422: jne    2657400
    0x2657424: mov    r14,r12
    0x2657427: mov    r15,QWORD PTR [rsp+0x10]
    0x265742c: mov    r12d,0xffffffff
    0x2657432: jmp    2657447
    0x2657434: mov    rdi,r15
    0x2657437: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x265743c: mov    r14,r12
    0x265743f: mov    r12d,eax
    0x2657442: mov    r15,QWORD PTR [rsp+0x10]
    0x2657447: lea    rsi,[rip+0x7a5904]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x265744e: mov    rdi,rsp
    0x2657451: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2657456: cmp    r12d,0xffffffff
    0x265745a: je     2657494
    0x265745c: mov    rdi,r13
    0x265745f: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2657464: lea    rdi,[rsp+0x18]
    0x2657469: mov    rsi,rax
    0x265746c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657471: lea    rdi,[rsp+0x18]
    0x2657476: call   1e68110 <Localization::String::toUTF8()@plt>
    0x265747b: mov    rcx,rax
    0x265747e: lea    rsi,[rip+0x899ffb]        # 2ef1480 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x260>
    0x2657485: mov    rdi,rsp
    0x2657488: xor    eax,eax
    0x265748a: mov    rdx,rcx
    0x265748d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2657492: jmp    26574ca
    0x2657494: mov    rdi,r13
    0x2657497: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x265749c: lea    rdi,[rsp+0x18]
    0x26574a1: mov    rsi,rax
    0x26574a4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26574a9: lea    rdi,[rsp+0x18]
    0x26574ae: call   1e68110 <Localization::String::toUTF8()@plt>
    0x26574b3: mov    rcx,rax
    0x26574b6: lea    rsi,[rip+0x899fda]        # 2ef1497 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x277>
    0x26574bd: mov    rdi,rsp
    0x26574c0: xor    eax,eax
    0x26574c2: mov    rdx,rcx
    0x26574c5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26574ca: lea    rdi,[rsp+0x18]
    0x26574cf: call   1e2f960 <Localization::String::~String()@plt>
    0x26574d4: mov    rdi,r15
    0x26574d7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26574dc: mov    ebx,eax
    0x26574de: mov    rdi,rsp
    0x26574e1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26574e6: lea    rdi,[rsp+0x8]
    0x26574eb: mov    rsi,rax
    0x26574ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26574f3: lea    rcx,[rsp+0x8]
    0x26574f8: mov    rdi,r14
    0x26574fb: mov    esi,r12d
    0x26574fe: mov    edx,ebx
    0x2657500: call   1e5afc0 <GameCore::Game::HeroesManager::LogEvent(GameCore::HeroClassTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>) const@plt>
    0x2657505: lea    rdi,[rsp+0x8]
    0x265750a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x265750f: mov    rdi,rsp
    0x2657512: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657517: add    rsp,0x98
    0x265751e: pop    rbx
    0x265751f: pop    r12
    0x2657521: pop    r13
    0x2657523: pop    r14
    0x2657525: pop    r15
    0x2657527: pop    rbp
    0x2657528: ret
    0x2657529: jmp    265753c
    0x265752b: jmp    265754d
    0x265752d: mov    rbx,rax
    0x2657530: lea    rdi,[rsp+0x8]
    0x2657535: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x265753a: jmp    2657550
    0x265753c: mov    rbx,rax
    0x265753f: lea    rdi,[rsp+0x18]
    0x2657544: call   1e2f960 <Localization::String::~String()@plt>
    0x2657549: jmp    2657550
    0x265754b: jmp    265754d
    0x265754d: mov    rbx,rax
    0x2657550: mov    rdi,rsp
    0x2657553: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657558: mov    rdi,rbx
    0x265755b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2657370);
}

// XP2 pending 0x2657600
void HeroesManager::OnUnitFindWonder(const GameCore::Unit::Instance * pkViewingUnit, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation) {
    /* XP2 assembly
    0x2657600: push   rbp
    0x2657601: push   r15
    0x2657603: push   r14
    0x2657605: push   r12
    0x2657607: push   rbx
    0x2657608: sub    rsp,0xa0
    0x265760f: mov    rbx,rsi
    0x2657612: test   rbx,rbx
    0x2657615: je     26576f1
    0x265761b: mov    rdi,rbx
    0x265761e: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x2657623: test   al,al
    0x2657625: je     26576f1
    0x265762b: mov    rdi,rbx
    0x265762e: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2657633: mov    rcx,QWORD PTR [rax]
    0x2657636: mov    esi,0x78610348
    0x265763b: mov    rdi,rax
    0x265763e: call   QWORD PTR [rcx+0x70]
    0x2657641: mov    rdi,rax
    0x2657644: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2657649: mov    ebp,eax
    0x265764b: test   ebp,ebp
    0x265764d: jle    26576f1
    0x2657653: mov    rdi,rbx
    0x2657656: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x265765b: mov    edi,eax
    0x265765d: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2657662: mov    r14,rax
    0x2657665: mov    rax,QWORD PTR [rip+0x14b5394]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x265766c: mov    r15d,DWORD PTR [rax]
    0x265766f: lea    r12,[rsp+0x18]
    0x2657674: mov    rdi,r12
    0x2657677: mov    esi,ebp
    0x2657679: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x265767e: mov    rdi,r14
    0x2657681: mov    esi,r15d
    0x2657684: mov    rdx,r12
    0x2657687: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x265768c: lea    rsi,[rip+0x899e28]        # 2ef14bb <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x29b>
    0x2657693: lea    r14,[rsp+0x20]
    0x2657698: mov    rdi,r14
    0x265769b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26576a0: mov    rdi,r14
    0x26576a3: mov    esi,ebp
    0x26576a5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26576aa: lea    rdi,[rsp+0x10]
    0x26576af: mov    esi,0x45b517d6
    0x26576b4: xor    edx,edx
    0x26576b6: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x26576bb: lea    rdi,[rsp+0x8]
    0x26576c0: mov    rsi,rbx
    0x26576c3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26576c8: mov    rdi,rbx
    0x26576cb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26576d0: mov    rdi,QWORD PTR [rsp+0x10]
    0x26576d5: lea    rsi,[rsp+0x8]
    0x26576da: lea    rcx,[rsp+0x20]
    0x26576df: mov    rdx,rax
    0x26576e2: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x26576e7: lea    rdi,[rsp+0x20]
    0x26576ec: call   1e2f960 <Localization::String::~String()@plt>
    0x26576f1: add    rsp,0xa0
    0x26576f8: pop    rbx
    0x26576f9: pop    r12
    0x26576fb: pop    r14
    0x26576fd: pop    r15
    0x26576ff: pop    rbp
    0x2657700: ret
    0x2657701: jmp    2657703
    0x2657703: mov    rbx,rax
    0x2657706: lea    rdi,[rsp+0x20]
    0x265770b: call   1e2f960 <Localization::String::~String()@plt>
    0x2657710: mov    rdi,rbx
    0x2657713: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2657600);
}

// XP2 pending 0x2657720
void HeroesManager::OnUnitFindNewContinent(const GameCore::Unit::Instance * pkViewingUnit, GameCore::ContinentTypes eContinent) {
    /* XP2 assembly
    0x2657720: push   rbp
    0x2657721: push   r15
    0x2657723: push   r14
    0x2657725: push   r12
    0x2657727: push   rbx
    0x2657728: sub    rsp,0xa0
    0x265772f: mov    rbx,rsi
    0x2657732: test   rbx,rbx
    0x2657735: je     2657811
    0x265773b: mov    rdi,rbx
    0x265773e: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x2657743: test   al,al
    0x2657745: je     2657811
    0x265774b: mov    rdi,rbx
    0x265774e: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2657753: mov    rcx,QWORD PTR [rax]
    0x2657756: mov    esi,0x3f3a5b90
    0x265775b: mov    rdi,rax
    0x265775e: call   QWORD PTR [rcx+0x70]
    0x2657761: mov    rdi,rax
    0x2657764: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2657769: mov    ebp,eax
    0x265776b: test   ebp,ebp
    0x265776d: jle    2657811
    0x2657773: mov    rdi,rbx
    0x2657776: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x265777b: mov    edi,eax
    0x265777d: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2657782: mov    r14,rax
    0x2657785: mov    rax,QWORD PTR [rip+0x14b5274]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x265778c: mov    r15d,DWORD PTR [rax]
    0x265778f: lea    r12,[rsp+0x18]
    0x2657794: mov    rdi,r12
    0x2657797: mov    esi,ebp
    0x2657799: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x265779e: mov    rdi,r14
    0x26577a1: mov    esi,r15d
    0x26577a4: mov    rdx,r12
    0x26577a7: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x26577ac: lea    rsi,[rip+0x899d08]        # 2ef14bb <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x29b>
    0x26577b3: lea    r14,[rsp+0x20]
    0x26577b8: mov    rdi,r14
    0x26577bb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26577c0: mov    rdi,r14
    0x26577c3: mov    esi,ebp
    0x26577c5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x26577ca: lea    rdi,[rsp+0x10]
    0x26577cf: mov    esi,0x45b517d6
    0x26577d4: xor    edx,edx
    0x26577d6: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x26577db: lea    rdi,[rsp+0x8]
    0x26577e0: mov    rsi,rbx
    0x26577e3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26577e8: mov    rdi,rbx
    0x26577eb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26577f0: mov    rdi,QWORD PTR [rsp+0x10]
    0x26577f5: lea    rsi,[rsp+0x8]
    0x26577fa: lea    rcx,[rsp+0x20]
    0x26577ff: mov    rdx,rax
    0x2657802: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2657807: lea    rdi,[rsp+0x20]
    0x265780c: call   1e2f960 <Localization::String::~String()@plt>
    0x2657811: add    rsp,0xa0
    0x2657818: pop    rbx
    0x2657819: pop    r12
    0x265781b: pop    r14
    0x265781d: pop    r15
    0x265781f: pop    rbp
    0x2657820: ret
    0x2657821: jmp    2657823
    0x2657823: mov    rbx,rax
    0x2657826: lea    rdi,[rsp+0x20]
    0x265782b: call   1e2f960 <Localization::String::~String()@plt>
    0x2657830: mov    rdi,rbx
    0x2657833: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2657720);
}

// XP2 pending 0x2657840
void HeroesManager::OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal) {
    /* XP2 assembly
    0x2657840: push   rbp
    0x2657841: push   r15
    0x2657843: push   r14
    0x2657845: push   r13
    0x2657847: push   r12
    0x2657849: push   rbx
    0x265784a: sub    rsp,0x38
    0x265784e: mov    r14,rcx
    0x2657851: mov    rbp,rdx
    0x2657854: mov    ebx,esi
    0x2657856: cmp    ebx,0xffffffff
    0x2657859: je     26579eb
    0x265785f: mov    esi,ebx
    0x2657861: call   1e4e8c0 <GameCore::Game::HeroesManager::IsAllowedToUse(GameCore::PlayerTypes) const@plt>
    0x2657866: test   al,al
    0x2657868: je     26579eb
    0x265786e: mov    QWORD PTR [rsp+0x28],rbp
    0x2657873: mov    QWORD PTR [rsp+0x30],r14
    0x2657878: mov    edi,ebx
    0x265787a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x265787f: mov    rbx,rax
    0x2657882: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x2657887: mov    r12,rax
    0x265788a: mov    rdi,rbx
    0x265788d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2657892: mov    rbx,rax
    0x2657895: mov    rdi,rbx
    0x2657898: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x265789d: mov    QWORD PTR [rsp+0x20],rax
    0x26578a2: mov    rdi,rbx
    0x26578a5: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26578aa: mov    QWORD PTR [rsp+0x18],rax
    0x26578af: lea    rdi,[rsp+0x20]
    0x26578b4: lea    rsi,[rsp+0x18]
    0x26578b9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26578be: test   al,al
    0x26578c0: je     26579eb
    0x26578c6: lea    rbx,[rsp+0x20]
    0x26578cb: lea    r13,[rsp+0x18]
    0x26578d0: mov    rdi,rbx
    0x26578d3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26578d8: mov    rbp,rax
    0x26578db: mov    rdi,rbp
    0x26578de: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x26578e3: mov    rcx,QWORD PTR [rax]
    0x26578e6: mov    esi,0x64a77ab9
    0x26578eb: mov    rdi,rax
    0x26578ee: call   QWORD PTR [rcx+0x60]
    0x26578f1: test   rax,rax
    0x26578f4: je     26579d0
    0x26578fa: mov    rdi,rax
    0x26578fd: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2657902: cmp    eax,0xffffffff
    0x2657905: je     26579d0
    0x265790b: mov    rdi,r12
    0x265790e: mov    esi,eax
    0x2657910: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x2657915: mov    r14,rax
    0x2657918: test   r14,r14
    0x265791b: je     26579d0
    0x2657921: mov    rdi,r14
    0x2657924: call   1e85ea0 <GameCore::Definition::HeroClass::GetUnitReference() const@plt>
    0x2657929: test   rax,rax
    0x265792c: je     26579d0
    0x2657932: mov    rdi,rax
    0x2657935: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x265793a: mov    r15d,eax
    0x265793d: mov    rdi,rbp
    0x2657940: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2657945: mov    DWORD PTR [rsp],0x0
    0x265794c: xor    edx,edx
    0x265794e: xor    ecx,ecx
    0x2657950: xor    r8d,r8d
    0x2657953: xor    r9d,r9d
    0x2657956: mov    rdi,rax
    0x2657959: mov    esi,r15d
    0x265795c: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x2657961: test   al,al
    0x2657963: je     26579d0
    0x2657965: mov    rdi,rbp
    0x2657968: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x265796d: mov    rcx,QWORD PTR [rip+0x14b8104]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2657974: mov    esi,DWORD PTR [rcx]
    0x2657976: xor    ecx,ecx
    0x2657978: mov    rdi,rax
    0x265797b: mov    edx,r15d
    0x265797e: call   1ea3550 <GameCore::City::Gold::GetUnitPurchaseCost(GameCore::YieldTypes, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x2657983: lea    r15,[rsp+0x10]
    0x2657988: mov    rdi,r15
    0x265798b: mov    esi,eax
    0x265798d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2657992: mov    rdi,r15
    0x2657995: mov    rsi,QWORD PTR [rsp+0x30]
    0x265799a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x265799f: test   al,al
    0x26579a1: je     26579d0
    0x26579a3: lea    rdi,[rsp+0x10]
    0x26579a8: mov    rsi,QWORD PTR [rsp+0x28]
    0x26579ad: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x26579b2: test   al,al
    0x26579b4: je     26579d0
    0x26579b6: mov    rsi,rbp
    0x26579b9: mov    rdx,r14
    0x26579bc: call   1e1f630 <GameCore::Game::HeroesManager::SendCanFaithPurchaseHeroNotification(GameCore::City::Instance const&, GameCore::Definition::HeroClass const&) const@plt>
    0x26579c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26579d0: mov    rdi,rbx
    0x26579d3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26579d8: mov    rdi,rbx
    0x26579db: mov    rsi,r13
    0x26579de: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26579e3: test   al,al
    0x26579e5: jne    26578d0
    0x26579eb: add    rsp,0x38
    0x26579ef: pop    rbx
    0x26579f0: pop    r12
    0x26579f2: pop    r13
    0x26579f4: pop    r14
    0x26579f6: pop    r15
    0x26579f8: pop    rbp
    0x26579f9: ret
    */
    xp2::unimplemented(0x2657840);
}

// XP2 pending 0x2657a00
void HeroesManager::LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const {
    /* XP2 assembly
    0x2657a00: push   rbp
    0x2657a01: push   r15
    0x2657a03: push   r14
    0x2657a05: push   r13
    0x2657a07: push   r12
    0x2657a09: push   rbx
    0x2657a0a: sub    rsp,0x88
    0x2657a11: mov    r15,rcx
    0x2657a14: mov    r14d,edx
    0x2657a17: mov    ebp,esi
    0x2657a19: mov    r12,rdi
    0x2657a1c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2657a21: mov    rcx,QWORD PTR [rax]
    0x2657a24: mov    esi,0x6f716dad
    0x2657a29: mov    rdi,rax
    0x2657a2c: call   QWORD PTR [rcx+0x48]
    0x2657a2f: mov    rbx,rax
    0x2657a32: test   rbx,rbx
    0x2657a35: je     2657b17
    0x2657a3b: mov    rax,QWORD PTR [rbx]
    0x2657a3e: mov    rdi,rbx
    0x2657a41: call   QWORD PTR [rax+0x38]
    0x2657a44: test   al,al
    0x2657a46: je     2657b17
    0x2657a4c: mov    rdi,r12
    0x2657a4f: call   1e2b3b0 <GameCore::Game::HeroesManager::GetParent() const@plt>
    0x2657a54: test   rax,rax
    0x2657a57: je     2657b17
    0x2657a5d: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x2657a62: mov    rdi,rax
    0x2657a65: mov    esi,ebp
    0x2657a67: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x2657a6c: test   rax,rax
    0x2657a6f: je     2657a7e
    0x2657a71: mov    rdi,rax
    0x2657a74: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657a79: mov    rbp,rax
    0x2657a7c: jmp    2657a85
    0x2657a7e: lea    rbp,[rip+0x928d77]        # 2f807fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3c>
    0x2657a85: mov    rdi,r12
    0x2657a88: call   1e2b3b0 <GameCore::Game::HeroesManager::GetParent() const@plt>
    0x2657a8d: mov    rdi,rax
    0x2657a90: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2657a95: mov    r12d,eax
    0x2657a98: lea    rsi,[rip+0x7a52b3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2657a9f: mov    rdi,rsp
    0x2657aa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2657aa7: lea    rdi,[rsp+0x8]
    0x2657aac: mov    rsi,rbp
    0x2657aaf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657ab4: lea    rdi,[rsp+0x8]
    0x2657ab9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2657abe: mov    r13,rax
    0x2657ac1: mov    rdi,r15
    0x2657ac4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2657ac9: mov    rbp,rax
    0x2657acc: lea    rsi,[rip+0x89990f]        # 2ef13e2 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x1c2>
    0x2657ad3: mov    rdi,rsp
    0x2657ad6: xor    eax,eax
    0x2657ad8: mov    edx,r12d
    0x2657adb: mov    ecx,r14d
    0x2657ade: mov    r8,r13
    0x2657ae1: mov    r9,rbp
    0x2657ae4: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2657ae9: lea    rdi,[rsp+0x8]
    0x2657aee: call   1e2f960 <Localization::String::~String()@plt>
    0x2657af3: mov    rax,QWORD PTR [rbx]
    0x2657af6: mov    rbp,QWORD PTR [rax+0x20]
    0x2657afa: mov    rdi,rsp
    0x2657afd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2657b02: mov    rcx,rax
    0x2657b05: xor    eax,eax
    0x2657b07: mov    rdi,rbx
    0x2657b0a: mov    rsi,rcx
    0x2657b0d: call   rbp
    0x2657b0f: mov    rdi,rsp
    0x2657b12: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657b17: add    rsp,0x88
    0x2657b1e: pop    rbx
    0x2657b1f: pop    r12
    0x2657b21: pop    r13
    0x2657b23: pop    r14
    0x2657b25: pop    r15
    0x2657b27: pop    rbp
    0x2657b28: ret
    0x2657b29: jmp    2657b2b
    0x2657b2b: mov    rbx,rax
    0x2657b2e: jmp    2657b3d
    0x2657b30: mov    rbx,rax
    0x2657b33: lea    rdi,[rsp+0x8]
    0x2657b38: call   1e2f960 <Localization::String::~String()@plt>
    0x2657b3d: mov    rdi,rsp
    0x2657b40: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657b45: mov    rdi,rbx
    0x2657b48: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2657a00);
}

// XP2 pending 0x2657c60
void HeroesManager::SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2657c60: push   rbp
    0x2657c61: push   r15
    0x2657c63: push   r14
    0x2657c65: push   r13
    0x2657c67: push   r12
    0x2657c69: push   rbx
    0x2657c6a: sub    rsp,0x1a8
    0x2657c71: mov    QWORD PTR [rsp+0x8],rcx
    0x2657c76: mov    r15,rdx
    0x2657c79: mov    r12,rsi
    0x2657c7c: lea    rdi,[rsp+0x128]
    0x2657c84: call   1eeb740 <Localization::String::String()@plt>
    0x2657c89: lea    rdi,[rsp+0xa8]
    0x2657c91: call   1eeb740 <Localization::String::String()@plt>
    0x2657c96: lea    rsi,[rip+0x89983e]        # 2ef14db <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x2bb>
    0x2657c9d: lea    rdi,[rsp+0x28]
    0x2657ca2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657ca7: lea    rdi,[rsp+0x128]
    0x2657caf: lea    rsi,[rsp+0x28]
    0x2657cb4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657cb9: lea    rdi,[rsp+0x28]
    0x2657cbe: call   1e2f960 <Localization::String::~String()@plt>
    0x2657cc3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2657cc8: mov    rdi,rax
    0x2657ccb: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2657cd0: mov    rbp,rax
    0x2657cd3: mov    rdi,rbp
    0x2657cd6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2657cdb: mov    rbx,rax
    0x2657cde: mov    rdi,rbp
    0x2657ce1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2657ce6: mov    r13,rax
    0x2657ce9: cmp    rbx,r13
    0x2657cec: je     2657eed
    0x2657cf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2657d00: mov    r14,QWORD PTR [rbx]
    0x2657d03: mov    rdi,r14
    0x2657d06: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2657d0b: test   al,al
    0x2657d0d: je     2657ee0
    0x2657d13: mov    rdi,r14
    0x2657d16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d1b: mov    ebp,eax
    0x2657d1d: mov    rdi,r12
    0x2657d20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d25: cmp    ebp,eax
    0x2657d27: je     2657ee0
    0x2657d2d: mov    rdi,r15
    0x2657d30: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x2657d35: mov    ebp,eax
    0x2657d37: mov    rdi,r14
    0x2657d3a: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x2657d3f: mov    rdi,rax
    0x2657d42: mov    esi,ebp
    0x2657d44: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x2657d49: test   al,al
    0x2657d4b: je     2657ee0
    0x2657d51: mov    rdi,r14
    0x2657d54: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2657d59: mov    rbp,rax
    0x2657d5c: mov    rdi,r12
    0x2657d5f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d64: mov    rdi,rbp
    0x2657d67: mov    esi,eax
    0x2657d69: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2657d6e: test   al,al
    0x2657d70: je     2657dea
    0x2657d72: lea    rbp,[rsp+0x28]
    0x2657d77: mov    rdi,rbp
    0x2657d7a: lea    rsi,[rip+0x899786]        # 2ef1507 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x2e7>
    0x2657d81: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657d86: lea    rdi,[rsp+0xa8]
    0x2657d8e: mov    rsi,rbp
    0x2657d91: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657d96: mov    rdi,rbp
    0x2657d99: call   1e2f960 <Localization::String::~String()@plt>
    0x2657d9e: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2657da3: mov    rbp,rax
    0x2657da6: mov    rdi,r12
    0x2657da9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657dae: mov    rdi,rbp
    0x2657db1: mov    esi,eax
    0x2657db3: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2657db8: mov    rdi,rax
    0x2657dbb: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2657dc0: lea    rdi,[rsp+0xa8]
    0x2657dc8: mov    rsi,rax
    0x2657dcb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657dd0: mov    rdi,r15
    0x2657dd3: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657dd8: lea    rdi,[rsp+0xa8]
    0x2657de0: mov    rsi,rax
    0x2657de3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657de8: jmp    2657e2e
    0x2657dea: lea    rbp,[rsp+0x28]
    0x2657def: mov    rdi,rbp
    0x2657df2: lea    rsi,[rip+0x89973a]        # 2ef1533 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x313>
    0x2657df9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657dfe: lea    rdi,[rsp+0xa8]
    0x2657e06: mov    rsi,rbp
    0x2657e09: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657e0e: mov    rdi,rbp
    0x2657e11: call   1e2f960 <Localization::String::~String()@plt>
    0x2657e16: mov    rdi,r15
    0x2657e19: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657e1e: lea    rdi,[rsp+0xa8]
    0x2657e26: mov    rsi,rax
    0x2657e29: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657e2e: mov    rdi,r14
    0x2657e31: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2657e36: mov    rdi,rax
    0x2657e39: mov    rsi,QWORD PTR [rsp+0x8]
    0x2657e3e: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2657e43: test   al,al
    0x2657e45: je     2657e88
    0x2657e47: mov    rdi,r14
    0x2657e4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657e4f: mov    ebp,eax
    0x2657e51: mov    esi,0x7ac5d0d8
    0x2657e56: lea    rdi,[rsp+0x18]
    0x2657e5b: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2657e60: mov    rdx,QWORD PTR [rsp+0x18]
    0x2657e65: lea    rdi,[rsp+0x28]
    0x2657e6a: mov    esi,ebp
    0x2657e6c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2657e71: lea    r8,[rsp+0x128]
    0x2657e79: lea    r9,[rsp+0xa8]
    0x2657e81: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2657e86: jmp    2657ee0
    0x2657e88: lea    rbp,[rsp+0x28]
    0x2657e8d: mov    rdi,rbp
    0x2657e90: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2657e95: mov    rdi,r14
    0x2657e98: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657e9d: mov    r14,rbp
    0x2657ea0: mov    ebp,eax
    0x2657ea2: mov    esi,0x7ac5d0d8
    0x2657ea7: lea    rdi,[rsp+0x10]
    0x2657eac: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2657eb1: mov    rdx,QWORD PTR [rsp+0x10]
    0x2657eb6: lea    rdi,[rsp+0x20]
    0x2657ebb: mov    esi,ebp
    0x2657ebd: lea    rcx,[rsp+0x128]
    0x2657ec5: lea    r8,[rsp+0xa8]
    0x2657ecd: mov    r9,r14
    0x2657ed0: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2657ed5: mov    rdi,r14
    0x2657ed8: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2657edd: nop    DWORD PTR [rax]
    0x2657ee0: add    rbx,0x8
    0x2657ee4: cmp    r13,rbx
    0x2657ee7: jne    2657d00
    0x2657eed: lea    rdi,[rsp+0xa8]
    0x2657ef5: call   1e2f960 <Localization::String::~String()@plt>
    0x2657efa: lea    rdi,[rsp+0x128]
    0x2657f02: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f07: add    rsp,0x1a8
    0x2657f0e: pop    rbx
    0x2657f0f: pop    r12
    0x2657f11: pop    r13
    0x2657f13: pop    r14
    0x2657f15: pop    r15
    0x2657f17: pop    rbp
    0x2657f18: ret
    0x2657f19: jmp    2657f4c
    0x2657f1b: jmp    2657f28
    0x2657f1d: jmp    2657f4c
    0x2657f1f: mov    rbx,rax
    0x2657f22: jmp    2657f5c
    0x2657f24: jmp    2657f4c
    0x2657f26: jmp    2657f28
    0x2657f28: mov    rbx,rax
    0x2657f2b: lea    rdi,[rsp+0x28]
    0x2657f30: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f35: jmp    2657f4f
    0x2657f37: jmp    2657f4c
    0x2657f39: jmp    2657f4c
    0x2657f3b: mov    rbx,rax
    0x2657f3e: lea    rdi,[rsp+0x28]
    0x2657f43: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2657f48: jmp    2657f4f
    0x2657f4a: jmp    2657f4c
    0x2657f4c: mov    rbx,rax
    0x2657f4f: lea    rdi,[rsp+0xa8]
    0x2657f57: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f5c: lea    rdi,[rsp+0x128]
    0x2657f64: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f69: mov    rdi,rbx
    0x2657f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2657c60);
}

// XP2 pending 0x2658210
void HeroesManager::SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const {
    /* XP2 assembly
    0x2658210: push   rbp
    0x2658211: push   r15
    0x2658213: push   r14
    0x2658215: push   r13
    0x2658217: push   r12
    0x2658219: push   rbx
    0x265821a: sub    rsp,0x1b8
    0x2658221: mov    ebx,ecx
    0x2658223: mov    QWORD PTR [rsp+0x10],rdx
    0x2658228: mov    rbp,rsi
    0x265822b: lea    rdi,[rsp+0x138]
    0x2658233: call   1eeb740 <Localization::String::String()@plt>
    0x2658238: lea    rdi,[rsp+0xb8]
    0x2658240: call   1eeb740 <Localization::String::String()@plt>
    0x2658245: test   bl,bl
    0x2658247: je     26582ad
    0x2658249: lea    rsi,[rip+0x89936f]        # 2ef15bf <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x39f>
    0x2658250: lea    rdi,[rsp+0x30]
    0x2658255: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x265825a: lea    rdi,[rsp+0x138]
    0x2658262: lea    rsi,[rsp+0x30]
    0x2658267: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x265826c: lea    rdi,[rsp+0x30]
    0x2658271: call   1e2f960 <Localization::String::~String()@plt>
    0x2658276: lea    rsi,[rip+0x89936d]        # 2ef15ea <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x3ca>
    0x265827d: lea    rdi,[rsp+0x30]
    0x2658282: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658287: lea    rdi,[rsp+0xb8]
    0x265828f: lea    rsi,[rsp+0x30]
    0x2658294: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2658299: lea    rdi,[rsp+0x30]
    0x265829e: call   1e2f960 <Localization::String::~String()@plt>
    0x26582a3: mov    DWORD PTR [rsp+0xc],0xccbd79ee
    0x26582ab: jmp    265830f
    0x26582ad: lea    rsi,[rip+0x899361]        # 2ef1615 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x3f5>
    0x26582b4: lea    rdi,[rsp+0x30]
    0x26582b9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26582be: lea    rdi,[rsp+0x138]
    0x26582c6: lea    rsi,[rsp+0x30]
    0x26582cb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x26582d0: lea    rdi,[rsp+0x30]
    0x26582d5: call   1e2f960 <Localization::String::~String()@plt>
    0x26582da: lea    rsi,[rip+0x899360]        # 2ef1641 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x421>
    0x26582e1: lea    rdi,[rsp+0x30]
    0x26582e6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26582eb: lea    rdi,[rsp+0xb8]
    0x26582f3: lea    rsi,[rsp+0x30]
    0x26582f8: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x26582fd: lea    rdi,[rsp+0x30]
    0x2658302: call   1e2f960 <Localization::String::~String()@plt>
    0x2658307: mov    DWORD PTR [rsp+0xc],0x8f25ce4d
    0x265830f: mov    rdi,rbp
    0x2658312: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2658317: mov    rdi,rax
    0x265831a: call   1e361b0 <GameCore::Unit::Hero::GetClassDefinition() const@plt>
    0x265831f: mov    r13,rax
    0x2658322: test   r13,r13
    0x2658325: je     265849d
    0x265832b: mov    rdi,r13
    0x265832e: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2658333: lea    rdi,[rsp+0xb8]
    0x265833b: mov    rsi,rax
    0x265833e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658343: mov    QWORD PTR [rsp+0x18],rbp
    0x2658348: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x265834d: mov    rdi,rax
    0x2658350: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2658355: mov    rbp,rax
    0x2658358: mov    rdi,rbp
    0x265835b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2658360: mov    rbx,rax
    0x2658363: mov    rdi,rbp
    0x2658366: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x265836b: mov    r12,rax
    0x265836e: cmp    rbx,r12
    0x2658371: mov    rbp,QWORD PTR [rsp+0x18]
    0x2658376: je     265849d
    0x265837c: nop    DWORD PTR [rax+0x0]
    0x2658380: mov    r14,QWORD PTR [rbx]
    0x2658383: mov    rdi,r14
    0x2658386: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x265838b: test   al,al
    0x265838d: je     2658490
    0x2658393: mov    rdi,r14
    0x2658396: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x265839b: mov    r15d,eax
    0x265839e: mov    rdi,rbp
    0x26583a1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26583a6: cmp    r15d,eax
    0x26583a9: je     2658490
    0x26583af: mov    rdi,r13
    0x26583b2: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x26583b7: mov    ebp,eax
    0x26583b9: mov    rdi,r14
    0x26583bc: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x26583c1: mov    rdi,rax
    0x26583c4: mov    esi,ebp
    0x26583c6: mov    rbp,QWORD PTR [rsp+0x18]
    0x26583cb: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x26583d0: test   al,al
    0x26583d2: je     2658490
    0x26583d8: mov    rdi,r14
    0x26583db: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x26583e0: mov    rdi,rax
    0x26583e3: mov    rsi,QWORD PTR [rsp+0x10]
    0x26583e8: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x26583ed: test   al,al
    0x26583ef: je     2658433
    0x26583f1: mov    rdi,r14
    0x26583f4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26583f9: mov    r14d,eax
    0x26583fc: lea    rdi,[rsp+0x28]
    0x2658401: mov    esi,DWORD PTR [rsp+0xc]
    0x2658405: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x265840a: mov    rdx,QWORD PTR [rsp+0x28]
    0x265840f: lea    rdi,[rsp+0x30]
    0x2658414: mov    esi,r14d
    0x2658417: mov    rcx,QWORD PTR [rsp+0x10]
    0x265841c: lea    r8,[rsp+0x138]
    0x2658424: lea    r9,[rsp+0xb8]
    0x265842c: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2658431: jmp    2658490
    0x2658433: lea    r15,[rsp+0x30]
    0x2658438: mov    rdi,r15
    0x265843b: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2658440: mov    rdi,r14
    0x2658443: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658448: mov    r14d,eax
    0x265844b: lea    rdi,[rsp+0x20]
    0x2658450: mov    esi,DWORD PTR [rsp+0xc]
    0x2658454: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658459: mov    rdx,QWORD PTR [rsp+0x20]
    0x265845e: lea    rdi,[rsp+0xb0]
    0x2658466: mov    esi,r14d
    0x2658469: lea    rcx,[rsp+0x138]
    0x2658471: lea    r8,[rsp+0xb8]
    0x2658479: mov    r9,r15
    0x265847c: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2658481: mov    rdi,r15
    0x2658484: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658489: nop    DWORD PTR [rax+0x0]
    0x2658490: add    rbx,0x8
    0x2658494: cmp    r12,rbx
    0x2658497: jne    2658380
    0x265849d: lea    rdi,[rsp+0xb8]
    0x26584a5: call   1e2f960 <Localization::String::~String()@plt>
    0x26584aa: lea    rdi,[rsp+0x138]
    0x26584b2: call   1e2f960 <Localization::String::~String()@plt>
    0x26584b7: add    rsp,0x1b8
    0x26584be: pop    rbx
    0x26584bf: pop    r12
    0x26584c1: pop    r13
    0x26584c3: pop    r14
    0x26584c5: pop    r15
    0x26584c7: pop    rbp
    0x26584c8: ret
    0x26584c9: jmp    26584d5
    0x26584cb: jmp    2658502
    0x26584cd: jmp    26584d5
    0x26584cf: jmp    2658502
    0x26584d1: jmp    26584d5
    0x26584d3: jmp    2658502
    0x26584d5: mov    rbx,rax
    0x26584d8: lea    rdi,[rsp+0x30]
    0x26584dd: call   1e2f960 <Localization::String::~String()@plt>
    0x26584e2: jmp    2658505
    0x26584e4: jmp    2658502
    0x26584e6: jmp    2658502
    0x26584e8: mov    rbx,rax
    0x26584eb: jmp    2658512
    0x26584ed: jmp    2658502
    0x26584ef: jmp    2658502
    0x26584f1: mov    rbx,rax
    0x26584f4: lea    rdi,[rsp+0x30]
    0x26584f9: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26584fe: jmp    2658505
    0x2658500: jmp    2658502
    0x2658502: mov    rbx,rax
    0x2658505: lea    rdi,[rsp+0xb8]
    0x265850d: call   1e2f960 <Localization::String::~String()@plt>
    0x2658512: lea    rdi,[rsp+0x138]
    0x265851a: call   1e2f960 <Localization::String::~String()@plt>
    0x265851f: mov    rdi,rbx
    0x2658522: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2658210);
}

// XP2 pending 0x2658530
void HeroesManager::OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer) {
    /* XP2 assembly
    0x2658530: ret
    */
    xp2::unimplemented(0x2658530);
}

// XP2 pending 0x26585d0
void HeroesManager::OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pkFromPlayer, GameCore::Player::Instance * pkToPlayer, int iTokensReceived) {
    /* XP2 assembly
    0x26585d0: push   r14
    0x26585d2: push   rbx
    0x26585d3: push   rax
    0x26585d4: mov    r14,rdx
    0x26585d7: mov    rbx,rsi
    0x26585da: test   rbx,rbx
    0x26585dd: je     2658610
    0x26585df: test   r14,r14
    0x26585e2: je     2658610
    0x26585e4: test   ecx,ecx
    0x26585e6: jle    2658610
    0x26585e8: mov    rdi,rbx
    0x26585eb: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x26585f0: test   al,al
    0x26585f2: je     2658610
    0x26585f4: mov    rdi,rbx
    0x26585f7: call   1f002d0 <GameCore::Player::Instance::EditHeroes()@plt>
    0x26585fc: xor    edx,edx
    0x26585fe: mov    rdi,rax
    0x2658601: mov    rsi,r14
    0x2658604: add    rsp,0x8
    0x2658608: pop    rbx
    0x2658609: pop    r14
    0x265860b: jmp    1ed5190 <GameCore::Player::Heroes::InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance*, bool)@plt>
    0x2658610: add    rsp,0x8
    0x2658614: pop    rbx
    0x2658615: pop    r14
    0x2658617: ret
    */
    xp2::unimplemented(0x26585d0);
}

// XP2 pending 0x2658660
bool HeroesManager::CanResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit) {
    /* XP2 assembly
    0x2658660: push   rbp
    0x2658661: push   rbx
    0x2658662: push   rax
    0x2658663: mov    rbx,rsi
    0x2658666: xor    eax,eax
    0x2658668: test   rdi,rdi
    0x265866b: je     265869f
    0x265866d: test   rbx,rbx
    0x2658670: je     265869f
    0x2658672: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2658677: mov    ebp,eax
    0x2658679: mov    rdi,rbx
    0x265867c: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2658681: cmp    ebp,eax
    0x2658683: jne    265869d
    0x2658685: mov    rdi,rbx
    0x2658688: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x265868d: test   al,al
    0x265868f: jne    265869d
    0x2658691: mov    rdi,rbx
    0x2658694: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2658699: test   al,al
    0x265869b: je     26586a6
    0x265869d: xor    eax,eax
    0x265869f: add    rsp,0x8
    0x26586a3: pop    rbx
    0x26586a4: pop    rbp
    0x26586a5: ret
    0x26586a6: mov    rdi,rbx
    0x26586a9: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26586ae: mov    rcx,rax
    0x26586b1: mov    al,0x1
    0x26586b3: test   rcx,rcx
    0x26586b6: je     265869f
    0x26586b8: mov    rdi,rcx
    0x26586bb: call   1e14460 <GameCore::Definition::Unit::GetPromotionClassReference() const@plt>
    0x26586c0: test   rax,rax
    0x26586c3: je     26586e1
    0x26586c5: mov    rdi,rax
    0x26586c8: call   1f92d60 <GameCore::Definition::UnitPromotionClass::GetTypeHash() const@plt>
    0x26586cd: mov    ecx,eax
    0x26586cf: xor    eax,eax
    0x26586d1: cmp    ecx,0xf3d8b4e2
    0x26586d7: je     265869f
    0x26586d9: cmp    ecx,0xd3ca786
    0x26586df: je     265869f
    0x26586e1: mov    al,0x1
    0x26586e3: jmp    265869f
    */
    xp2::unimplemented(0x2658660);
}

// XP2 pending 0x26586f0
void HeroesManager::ResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit, const GameCore::PlotCoord & kLocation, int iPreCombatDamage) {
    /* XP2 assembly
    0x26586f0: push   rbp
    0x26586f1: push   r15
    0x26586f3: push   r14
    0x26586f5: push   r13
    0x26586f7: push   r12
    0x26586f9: push   rbx
    0x26586fa: sub    rsp,0x38
    0x26586fe: mov    r12d,ecx
    0x2658701: mov    r13,rdx
    0x2658704: mov    rbp,rsi
    0x2658707: mov    rbx,rdi
    0x265870a: test   rbx,rbx
    0x265870d: je     2658831
    0x2658713: mov    rdi,rbx
    0x2658716: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x265871b: test   rbp,rbp
    0x265871e: je     2658831
    0x2658724: test   al,al
    0x2658726: je     2658831
    0x265872c: mov    rdi,rbx
    0x265872f: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2658734: mov    rcx,QWORD PTR [rax]
    0x2658737: mov    esi,0xf989c41b
    0x265873c: mov    rdi,rax
    0x265873f: call   QWORD PTR [rcx+0x70]
    0x2658742: mov    rdi,rax
    0x2658745: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x265874a: test   al,al
    0x265874c: je     2658831
    0x2658752: mov    rdi,rbx
    0x2658755: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x265875a: mov    edi,eax
    0x265875c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2658761: mov    QWORD PTR [rsp+0x8],rax
    0x2658766: lea    rdi,[rsp+0x18]
    0x265876b: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2658770: mov    rdi,rbp
    0x2658773: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2658778: mov    r14d,eax
    0x265877b: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x2658780: mov    rbp,rax
    0x2658783: mov    rax,QWORD PTR [rbp+0x0]
    0x2658787: mov    rbx,QWORD PTR [rax+0x58]
    0x265878b: lea    r15,[rsp+0x10]
    0x2658790: mov    rdi,r15
    0x2658793: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2658798: mov    rdi,rbp
    0x265879b: mov    rsi,QWORD PTR [rsp+0x8]
    0x26587a0: mov    ebp,r14d
    0x26587a3: mov    r14,rsi
    0x26587a6: mov    edx,ebp
    0x26587a8: mov    rcx,r15
    0x26587ab: call   rbx
    0x26587ad: mov    r15,rax
    0x26587b0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26587b5: lea    rsi,[rip+0x898ffc]        # 2ef17b8 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x598>
    0x26587bc: mov    rdi,rax
    0x26587bf: call   1efecf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(char const*) const@plt>
    0x26587c4: test   rax,rax
    0x26587c7: je     26587dd
    0x26587c9: mov    rdi,rax
    0x26587cc: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26587d1: cmp    eax,ebp
    0x26587d3: sete   bl
    0x26587d6: test   r15,r15
    0x26587d9: jne    26587e4
    0x26587db: jmp    2658831
    0x26587dd: xor    ebx,ebx
    0x26587df: test   r15,r15
    0x26587e2: je     2658831
    0x26587e4: xor    edx,edx
    0x26587e6: xor    ecx,ecx
    0x26587e8: mov    rdi,r15
    0x26587eb: mov    rsi,r13
    0x26587ee: call   1e820d0 <GameCore::Unit::Placement::Set(GameCore::Unit::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x26587f3: test   r12d,r12d
    0x26587f6: setns  al
    0x26587f9: and    al,bl
    0x26587fb: cmp    al,0x1
    0x26587fd: jne    265880a
    0x26587ff: mov    rdi,r15
    0x2658802: mov    esi,r12d
    0x2658805: call   1f4c960 <GameCore::Unit::Instance::SetDamage(int)@plt>
    0x265880a: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x265880f: mov    rcx,QWORD PTR [rax]
    0x2658812: mov    rdi,rax
    0x2658815: mov    rsi,r15
    0x2658818: call   QWORD PTR [rcx+0x98]
    0x265881e: mov    rdi,r14
    0x2658821: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x2658826: mov    rdi,rax
    0x2658829: mov    rsi,r15
    0x265882c: call   1e40a80 <GameCore::Player::Stats::UnitConstructed(GameCore::Unit::Instance*)@plt>
    0x2658831: add    rsp,0x38
    0x2658835: pop    rbx
    0x2658836: pop    r12
    0x2658838: pop    r13
    0x265883a: pop    r14
    0x265883c: pop    r15
    0x265883e: pop    rbp
    0x265883f: ret
    */
    xp2::unimplemented(0x26586f0);
}

// XP2 pending 0x2658840
void HeroesManager::SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const {
    /* XP2 assembly
    0x2658840: push   rbp
    0x2658841: push   rbx
    0x2658842: sub    rsp,0x118
    0x2658849: mov    rbp,rdx
    0x265884c: mov    rbx,rsi
    0x265884f: lea    rsi,[rip+0x898e17]        # 2ef166d <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x44d>
    0x2658856: lea    rdi,[rsp+0x98]
    0x265885e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658863: lea    rsi,[rip+0x898e39]        # 2ef16a3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x483>
    0x265886a: lea    rdi,[rsp+0x18]
    0x265886f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658874: mov    rdi,rbp
    0x2658877: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x265887c: lea    rdi,[rsp+0x18]
    0x2658881: mov    rsi,rax
    0x2658884: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658889: mov    rax,QWORD PTR [rbx]
    0x265888c: mov    rdi,rbx
    0x265888f: call   QWORD PTR [rax+0x30]
    0x2658892: lea    rdi,[rsp+0x18]
    0x2658897: mov    rsi,rax
    0x265889a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x265889f: mov    rdi,rbx
    0x26588a2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x26588a7: mov    ebp,eax
    0x26588a9: lea    rdi,[rsp+0x8]
    0x26588ae: mov    esi,0xd705417a
    0x26588b3: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x26588b8: mov    rdi,rbx
    0x26588bb: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26588c0: mov    rdx,QWORD PTR [rsp+0x8]
    0x26588c5: lea    rdi,[rsp+0x10]
    0x26588ca: lea    r8,[rsp+0x98]
    0x26588d2: lea    r9,[rsp+0x18]
    0x26588d7: mov    esi,ebp
    0x26588d9: mov    rcx,rax
    0x26588dc: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x26588e1: lea    rdi,[rsp+0x18]
    0x26588e6: call   1e2f960 <Localization::String::~String()@plt>
    0x26588eb: lea    rdi,[rsp+0x98]
    0x26588f3: call   1e2f960 <Localization::String::~String()@plt>
    0x26588f8: add    rsp,0x118
    0x26588ff: pop    rbx
    0x2658900: pop    rbp
    0x2658901: ret
    0x2658902: mov    rbx,rax
    0x2658905: jmp    2658914
    0x2658907: mov    rbx,rax
    0x265890a: lea    rdi,[rsp+0x18]
    0x265890f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658914: lea    rdi,[rsp+0x98]
    0x265891c: call   1e2f960 <Localization::String::~String()@plt>
    0x2658921: mov    rdi,rbx
    0x2658924: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2658840);
}

// XP2 pending 0x2658930
void HeroesManager::SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2658930: push   rbp
    0x2658931: push   r15
    0x2658933: push   r14
    0x2658935: push   r13
    0x2658937: push   r12
    0x2658939: push   rbx
    0x265893a: sub    rsp,0x1a8
    0x2658941: mov    QWORD PTR [rsp],rcx
    0x2658945: mov    QWORD PTR [rsp+0x8],rdx
    0x265894a: mov    r12,rsi
    0x265894d: lea    rdi,[rsp+0x128]
    0x2658955: call   1eeb740 <Localization::String::String()@plt>
    0x265895a: lea    rdi,[rsp+0xa8]
    0x2658962: call   1eeb740 <Localization::String::String()@plt>
    0x2658967: lea    rsi,[rip+0x898bf7]        # 2ef1565 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x345>
    0x265896e: lea    rdi,[rsp+0x28]
    0x2658973: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658978: lea    rdi,[rsp+0x128]
    0x2658980: lea    rsi,[rsp+0x28]
    0x2658985: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x265898a: lea    rdi,[rsp+0x28]
    0x265898f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658994: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2658999: mov    rdi,rax
    0x265899c: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x26589a1: mov    rbp,rax
    0x26589a4: mov    rdi,rbp
    0x26589a7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x26589ac: mov    rbx,rax
    0x26589af: mov    rdi,rbp
    0x26589b2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x26589b7: mov    r13,rax
    0x26589ba: cmp    rbx,r13
    0x26589bd: je     2658b7d
    0x26589c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26589d0: mov    r15,QWORD PTR [rbx]
    0x26589d3: mov    rdi,r15
    0x26589d6: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26589db: test   al,al
    0x26589dd: je     2658b70
    0x26589e3: mov    rdi,r15
    0x26589e6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26589eb: mov    ebp,eax
    0x26589ed: mov    rdi,r12
    0x26589f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26589f5: cmp    ebp,eax
    0x26589f7: je     2658b70
    0x26589fd: mov    rdi,QWORD PTR [rsp+0x8]
    0x2658a02: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x2658a07: mov    ebp,eax
    0x2658a09: mov    rdi,r15
    0x2658a0c: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x2658a11: mov    rdi,rax
    0x2658a14: mov    esi,ebp
    0x2658a16: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x2658a1b: test   al,al
    0x2658a1d: je     2658b70
    0x2658a23: mov    rdi,r15
    0x2658a26: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2658a2b: mov    r14,rax
    0x2658a2e: mov    rdi,r12
    0x2658a31: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658a36: mov    rdi,r14
    0x2658a39: mov    esi,eax
    0x2658a3b: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2658a40: test   al,al
    0x2658a42: je     2658b70
    0x2658a48: lea    rbp,[rsp+0x28]
    0x2658a4d: mov    rdi,rbp
    0x2658a50: lea    rsi,[rip+0x898b3b]        # 2ef1592 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x372>
    0x2658a57: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658a5c: lea    rdi,[rsp+0xa8]
    0x2658a64: mov    rsi,rbp
    0x2658a67: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2658a6c: mov    rdi,rbp
    0x2658a6f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658a74: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2658a79: mov    r14,rax
    0x2658a7c: mov    rdi,r12
    0x2658a7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658a84: mov    rdi,r14
    0x2658a87: mov    esi,eax
    0x2658a89: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2658a8e: mov    rdi,rax
    0x2658a91: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2658a96: lea    rdi,[rsp+0xa8]
    0x2658a9e: mov    rsi,rax
    0x2658aa1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658aa6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2658aab: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2658ab0: lea    rdi,[rsp+0xa8]
    0x2658ab8: mov    rsi,rax
    0x2658abb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658ac0: mov    rdi,r15
    0x2658ac3: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2658ac8: mov    rdi,rax
    0x2658acb: mov    rsi,QWORD PTR [rsp]
    0x2658acf: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2658ad4: test   al,al
    0x2658ad6: je     2658b18
    0x2658ad8: mov    rdi,r15
    0x2658adb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658ae0: mov    ebp,eax
    0x2658ae2: mov    esi,0xbe951fe9
    0x2658ae7: lea    rdi,[rsp+0x18]
    0x2658aec: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658af1: mov    rdx,QWORD PTR [rsp+0x18]
    0x2658af6: lea    rdi,[rsp+0x28]
    0x2658afb: mov    esi,ebp
    0x2658afd: mov    rcx,QWORD PTR [rsp]
    0x2658b01: lea    r8,[rsp+0x128]
    0x2658b09: lea    r9,[rsp+0xa8]
    0x2658b11: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2658b16: jmp    2658b70
    0x2658b18: lea    rbp,[rsp+0x28]
    0x2658b1d: mov    rdi,rbp
    0x2658b20: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2658b25: mov    rdi,r15
    0x2658b28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658b2d: mov    r14,rbp
    0x2658b30: mov    ebp,eax
    0x2658b32: mov    esi,0xbe951fe9
    0x2658b37: lea    rdi,[rsp+0x10]
    0x2658b3c: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658b41: mov    rdx,QWORD PTR [rsp+0x10]
    0x2658b46: lea    rdi,[rsp+0x20]
    0x2658b4b: mov    esi,ebp
    0x2658b4d: lea    rcx,[rsp+0x128]
    0x2658b55: lea    r8,[rsp+0xa8]
    0x2658b5d: mov    r9,r14
    0x2658b60: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2658b65: mov    rdi,r14
    0x2658b68: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658b6d: nop    DWORD PTR [rax]
    0x2658b70: add    rbx,0x8
    0x2658b74: cmp    r13,rbx
    0x2658b77: jne    26589d0
    0x2658b7d: lea    rdi,[rsp+0xa8]
    0x2658b85: call   1e2f960 <Localization::String::~String()@plt>
    0x2658b8a: lea    rdi,[rsp+0x128]
    0x2658b92: call   1e2f960 <Localization::String::~String()@plt>
    0x2658b97: add    rsp,0x1a8
    0x2658b9e: pop    rbx
    0x2658b9f: pop    r12
    0x2658ba1: pop    r13
    0x2658ba3: pop    r14
    0x2658ba5: pop    r15
    0x2658ba7: pop    rbp
    0x2658ba8: ret
    0x2658ba9: jmp    2658bd8
    0x2658bab: jmp    2658bc5
    0x2658bad: jmp    2658bd8
    0x2658baf: mov    rbx,rax
    0x2658bb2: jmp    2658be8
    0x2658bb4: jmp    2658bd8
    0x2658bb6: mov    rbx,rax
    0x2658bb9: lea    rdi,[rsp+0x28]
    0x2658bbe: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658bc3: jmp    2658bdb
    0x2658bc5: mov    rbx,rax
    0x2658bc8: lea    rdi,[rsp+0x28]
    0x2658bcd: call   1e2f960 <Localization::String::~String()@plt>
    0x2658bd2: jmp    2658bdb
    0x2658bd4: jmp    2658bd8
    0x2658bd6: jmp    2658bd8
    0x2658bd8: mov    rbx,rax
    0x2658bdb: lea    rdi,[rsp+0xa8]
    0x2658be3: call   1e2f960 <Localization::String::~String()@plt>
    0x2658be8: lea    rdi,[rsp+0x128]
    0x2658bf0: call   1e2f960 <Localization::String::~String()@plt>
    0x2658bf5: mov    rdi,rbx
    0x2658bf8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2658930);
}

// XP2 pending 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x2658c00: xor    eax,eax
    0x2658c02: ret
    */
    xp2::unimplemented(0x2658c00);
}

// XP2 pending 0x2659750
bool HeroesManager::TryAddHeroArtifactToBuilding(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2659750: push   rbp
    0x2659751: push   r15
    0x2659753: push   r14
    0x2659755: push   r13
    0x2659757: push   r12
    0x2659759: push   rbx
    0x265975a: sub    rsp,0x48
    0x265975e: mov    rbp,rsi
    0x2659761: mov    rdi,rbp
    0x2659764: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2659769: mov    edi,eax
    0x265976b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2659770: mov    r14,rax
    0x2659773: mov    rdi,rbp
    0x2659776: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x265977b: mov    rdi,rax
    0x265977e: call   1eac610 <GameCore::Unit::Archaeology::GetGreatWorkIndex() const@plt>
    0x2659783: mov    r12d,eax
    0x2659786: mov    QWORD PTR [rsp+0x28],rbp
    0x265978b: mov    rdi,rbp
    0x265978e: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x2659793: mov    rdi,rax
    0x2659796: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x265979b: mov    DWORD PTR [rsp+0x24],eax
    0x265979f: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x26597a4: mov    QWORD PTR [rsp+0x38],rax
    0x26597a9: mov    DWORD PTR [rsp],0xffffffff
    0x26597b0: mov    rdi,r14
    0x26597b3: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x26597b8: mov    rbp,rax
    0x26597bb: mov    rdi,rbp
    0x26597be: call   1f11760 <GameCore::Player::Cities::begin()@plt>
    0x26597c3: mov    QWORD PTR [rsp+0x8],rax
    0x26597c8: mov    rdi,rbp
    0x26597cb: call   1e8e6c0 <GameCore::Player::Cities::end()@plt>
    0x26597d0: mov    QWORD PTR [rsp+0x30],rax
    0x26597d5: lea    rdi,[rsp+0x8]
    0x26597da: lea    rsi,[rsp+0x30]
    0x26597df: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x26597e4: test   al,al
    0x26597e6: je     2659908
    0x26597ec: xor    eax,eax
    0x26597ee: mov    QWORD PTR [rsp+0x18],rax
    0x26597f3: mov    DWORD PTR [rsp+0x14],0x7fffffff
    0x26597fb: lea    rbp,[rsp+0x8]
    0x2659800: mov    r15,rsp
    0x2659803: lea    rbx,[rsp+0x30]
    0x2659808: mov    DWORD PTR [rsp+0x4],0x0
    0x2659810: mov    DWORD PTR [rsp+0x20],r12d
    0x2659815: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2659820: mov    rdi,rbp
    0x2659823: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2659828: mov    r13,rax
    0x265982b: mov    rdi,r13
    0x265982e: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2659833: mov    rdi,rax
    0x2659836: mov    esi,r12d
    0x2659839: mov    rdx,r15
    0x265983c: call   1e336b0 <GameCore::City::Buildings::CanAddGreatWork(GameCore::GreatWorkListIndex, GameCore::BuildingTypes*) const@plt>
    0x2659841: test   al,al
    0x2659843: je     26598de
    0x2659849: mov    rdi,r13
    0x265984c: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2659851: mov    esi,DWORD PTR [rsp]
    0x2659854: mov    rcx,QWORD PTR [rip+0x14b366d]        # 3b0cec8 <GameCore::GREATWORKSLOT_HERO-0xf8600>
    0x265985b: mov    edx,DWORD PTR [rcx]
    0x265985d: mov    rdi,rax
    0x2659860: call   1f205a0 <GameCore::City::Buildings::GetFreeSlotOfType(GameCore::BuildingTypes, GameCore::GreatWorkSlotTypes) const@plt>
    0x2659865: mov    r14d,eax
    0x2659868: test   r14d,r14d
    0x265986b: js     26598d9
    0x265986d: mov    rdi,r13
    0x2659870: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2659875: cmp    eax,DWORD PTR [rsp+0x24]
    0x2659879: je     265990c
    0x265987f: mov    rdi,r13
    0x2659882: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2659887: mov    r12,rax
    0x265988a: mov    rdi,QWORD PTR [rsp+0x28]
    0x265988f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2659894: mov    rdi,QWORD PTR [rsp+0x38]
    0x2659899: mov    rsi,r12
    0x265989c: mov    rbp,QWORD PTR [rsp+0x18]
    0x26598a1: mov    rdx,rax
    0x26598a4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26598a9: test   rbp,rbp
    0x26598ac: sete   cl
    0x26598af: mov    esi,DWORD PTR [rsp+0x14]
    0x26598b3: cmp    eax,esi
    0x26598b5: setl   dl
    0x26598b8: or     dl,cl
    0x26598ba: jne    26598c6
    0x26598bc: mov    r14d,DWORD PTR [rsp+0x4]
    0x26598c1: mov    eax,esi
    0x26598c3: mov    r13,rbp
    0x26598c6: mov    DWORD PTR [rsp+0x4],r14d
    0x26598cb: mov    DWORD PTR [rsp+0x14],eax
    0x26598cf: mov    QWORD PTR [rsp+0x18],r13
    0x26598d4: mov    r12d,DWORD PTR [rsp+0x20]
    0x26598d9: lea    rbp,[rsp+0x8]
    0x26598de: mov    rdi,rbp
    0x26598e1: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x26598e6: mov    rdi,rbp
    0x26598e9: mov    rsi,rbx
    0x26598ec: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x26598f1: test   al,al
    0x26598f3: jne    2659820
    0x26598f9: mov    rbx,QWORD PTR [rsp+0x18]
    0x26598fe: test   rbx,rbx
    0x2659901: mov    r14d,DWORD PTR [rsp+0x4]
    0x2659906: jne    265990f
    0x2659908: xor    eax,eax
    0x265990a: jmp    2659969
    0x265990c: mov    rbx,r13
    0x265990f: mov    rdi,rbx
    0x2659912: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2659917: mov    edx,DWORD PTR [rsp]
    0x265991a: mov    rdi,rax
    0x265991d: mov    esi,r12d
    0x2659920: mov    ecx,r14d
    0x2659923: call   1f110f0 <GameCore::City::Buildings::AddGreatWorkToSlot(GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int)@plt>
    0x2659928: lea    rdi,[rsp+0x40]
    0x265992d: mov    esi,0x1a71e9f0
    0x2659932: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2659937: lea    r14,[rsp+0x8]
    0x265993c: mov    rdi,r14
    0x265993f: mov    rsi,QWORD PTR [rsp+0x28]
    0x2659944: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2659949: mov    rdi,rbx
    0x265994c: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2659951: mov    ecx,DWORD PTR [rsp]
    0x2659954: mov    rdi,QWORD PTR [rsp+0x40]
    0x2659959: mov    rsi,r14
    0x265995c: mov    rdx,rax
    0x265995f: mov    r8d,r12d
    0x2659962: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2659967: mov    al,0x1
    0x2659969: add    rsp,0x48
    0x265996d: pop    rbx
    0x265996e: pop    r12
    0x2659970: pop    r13
    0x2659972: pop    r14
    0x2659974: pop    r15
    0x2659976: pop    rbp
    0x2659977: ret
    */
    xp2::unimplemented(0x2659750);
}

// XP2 pending 0x2659c60
bool HeroesManager::CanStartCommand(const uint32_t uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2659c60: push   rbp
    0x2659c61: push   r15
    0x2659c63: push   r14
    0x2659c65: push   r12
    0x2659c67: push   rbx
    0x2659c68: sub    rsp,0x10
    0x2659c6c: mov    rbx,rsi
    0x2659c6f: mov    r15d,edi
    0x2659c72: test   rbx,rbx
    0x2659c75: je     2659d17
    0x2659c7b: mov    rdi,rbx
    0x2659c7e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2659c83: test   al,al
    0x2659c85: jne    2659d17
    0x2659c8b: mov    rdi,rbx
    0x2659c8e: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2659c93: test   al,al
    0x2659c95: je     2659ca6
    0x2659c97: mov    rdi,rbx
    0x2659c9a: call   1ea3730 <GameCore::Unit::CInstance::GetActivityType() const@plt>
    0x2659c9f: cmp    eax,0x6b25012e
    0x2659ca4: jne    2659d17
    0x2659ca6: mov    rdi,rbx
    0x2659ca9: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2659cae: mov    rbx,rax
    0x2659cb1: mov    rdi,rbx
    0x2659cb4: call   1e947c0 <GameCore::Unit::Hero::IsHero() const@plt>
    0x2659cb9: test   al,al
    0x2659cbb: je     2659d17
    0x2659cbd: mov    rdi,rbx
    0x2659cc0: call   1e361b0 <GameCore::Unit::Hero::GetClassDefinition() const@plt>
    0x2659cc5: mov    r14,rax
    0x2659cc8: call   1ebc670 <GameCore::Definitions::GetHeroClassUnitCommandDefinitions()@plt>
    0x2659ccd: mov    rbx,rax
    0x2659cd0: mov    rdi,rbx
    0x2659cd3: call   1e48470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::begin() const@plt>
    0x2659cd8: mov    rbp,rax
    0x2659cdb: mov    rdi,rbx
    0x2659cde: call   1f63970 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::end() const@plt>
    0x2659ce3: mov    r12,rax
    0x2659ce6: cmp    rbp,r12
    0x2659ce9: je     2659d17
    0x2659ceb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2659cf0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2659cf4: mov    rdi,rbx
    0x2659cf7: call   1f1c790 <GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const@plt>
    0x2659cfc: cmp    eax,r15d
    0x2659cff: jne    2659d0e
    0x2659d01: mov    rdi,rbx
    0x2659d04: call   1f65f30 <GameCore::Definition::HeroClassUnitCommand::GetHeroClassReference() const@plt>
    0x2659d09: cmp    rax,r14
    0x2659d0c: je     2659d26
    0x2659d0e: add    rbp,0x8
    0x2659d12: cmp    r12,rbp
    0x2659d15: jne    2659cf0
    0x2659d17: xor    eax,eax
    0x2659d19: add    rsp,0x10
    0x2659d1d: pop    rbx
    0x2659d1e: pop    r12
    0x2659d20: pop    r14
    0x2659d22: pop    r15
    0x2659d24: pop    rbp
    0x2659d25: ret
    0x2659d26: lea    rbp,[rsp+0x8]
    0x2659d2b: mov    rdi,rbp
    0x2659d2e: mov    rsi,rbx
    0x2659d31: call   1ed8cb0 <GameCore::Definition::HeroClassUnitCommand::IsPassive() const@plt>
    0x2659d36: mov    rdi,rbp
    0x2659d39: call   1e6fe30 <GameCore::Optional<bool>::IsValid() const@plt>
    0x2659d3e: mov    ecx,eax
    0x2659d40: mov    al,0x1
    0x2659d42: test   cl,cl
    0x2659d44: je     2659d19
    0x2659d46: mov    rbp,rsp
    0x2659d49: mov    rdi,rbp
    0x2659d4c: mov    rsi,rbx
    0x2659d4f: call   1ed8cb0 <GameCore::Definition::HeroClassUnitCommand::IsPassive() const@plt>
    0x2659d54: mov    rdi,rbp
    0x2659d57: call   1e752d0 <GameCore::Optional<bool>::Get()@plt>
    0x2659d5c: cmp    BYTE PTR [rax],0x0
    0x2659d5f: sete   al
    0x2659d62: jmp    2659d19
    */
    xp2::unimplemented(0x2659c60);
}

// XP2 pending 0x265a680
HeroesManager::HeroTrackingData::HeroTrackingData() {
    /* XP2 assembly
    0x265a680: movaps xmm0,XMMWORD PTR [rip+0x8969b9]        # 2ef1040 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::ResourceTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes)#1}+0xa0>
    0x265a687: movups XMMWORD PTR [rdi],xmm0
    0x265a68a: ret
    */
    xp2::unimplemented(0x265a680);
}

// XP2 pending 0x265a700
HeroesManager::HeroTrackingData::~HeroTrackingData() {
    /* XP2 assembly
    0x265a700: ret
    */
    xp2::unimplemented(0x265a700);
}

// XP2 pending 0x265a630
HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData() {
    /* XP2 assembly
    0x265a630: mov    eax,0xffffffff
    0x265a635: movd   xmm0,eax
    0x265a639: movdqu XMMWORD PTR [rdi],xmm0
    0x265a63d: ret
    */
    xp2::unimplemented(0x265a630);
}

// XP2 pending 0x265a670
HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() {
    /* XP2 assembly
    0x265a670: ret
    */
    xp2::unimplemented(0x265a670);
}

} // namespace xp2::GameCore::Game
