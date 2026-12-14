#include "c6/game_stats.hpp"
#include "c6/game_instance.hpp"

namespace c6::stats {

// Linux XP2 RVA 0x2a1b860
GameStats::GameStats() = default;

// Linux XP2 RVA 0x2a1b730
const GameStats* GameStats::Get(const components::Game& game) {
    return dynamic_cast<const GameStats*>(game.GetComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1b750
GameStats* GameStats::Edit(components::Game& game) {
    return dynamic_cast<GameStats*>(game.EditComponentByIndex(game.stats_index));
}

// Linux XP2 RVA 0x2a1c4d0
components::Game* GameStats::EditParent() { return parent; }

void GameStats::Initialize() {
    auto* owner = EditParent();
    if (owner && owner->state && owner->state->game.signals)
        Initialize(owner->state->game.GetSignals(), unit_count, building_count);
}

} // namespace c6::stats

#if 0 // XP2 scaffold
// GameCore::Game::Stats
// XP2 pending 0x2a1b770
void c6::stats::GameStats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2a1b770: push   r15
    0x2a1b772: push   r14
    0x2a1b774: push   r12
    0x2a1b776: push   rbx
    0x2a1b777: sub    rsp,0x38
    0x2a1b77b: mov    rbx,rsi
    0x2a1b77e: mov    r14,rdi
    0x2a1b781: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2a1b786: mov    r15,rax
    0x2a1b789: mov    r12,rsp
    0x2a1b78c: mov    rdi,r12
    0x2a1b78f: mov    rsi,rbx
    0x2a1b792: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2a1b797: mov    rdi,r15
    0x2a1b79a: mov    rsi,r14
    0x2a1b79d: mov    rdx,r12
    0x2a1b7a0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2a1b7a5: mov    rcx,QWORD PTR [rip+0x10f1c9c]        # 3b0d448 <GameCore::Game::Stats::ms_uiComponentIndex-0xf3028>
    0x2a1b7ac: mov    DWORD PTR [rcx],eax
    0x2a1b7ae: mov    rdi,rsp
    0x2a1b7b1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a1b7b6: mov    rdi,r14
    0x2a1b7b9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a1b7be: mov    rcx,QWORD PTR [rip+0x11060fb]        # 3b218c0 <GameCore::Game::Stats::ms_uiComponentID-0xe4420>
    0x2a1b7c5: mov    DWORD PTR [rcx],eax
    0x2a1b7c7: add    rsp,0x38
    0x2a1b7cb: pop    rbx
    0x2a1b7cc: pop    r12
    0x2a1b7ce: pop    r14
    0x2a1b7d0: pop    r15
    0x2a1b7d2: ret
    0x2a1b7d3: mov    rbx,rax
    0x2a1b7d6: mov    rdi,rsp
    0x2a1b7d9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a1b7de: mov    rdi,rbx
    0x2a1b7e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a1b770";
}
// XP2 pending 0x2a1b7f0
GameCore::Game::Stats * c6::stats::GameStats::CreateComponent() {
    /* XP2 assembly
    0x2a1b7f0: push   rbp
    0x2a1b7f1: push   r14
    0x2a1b7f3: push   rbx
    0x2a1b7f4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2a1b7f9: mov    ebp,eax
    0x2a1b7fb: lea    rdx,[rip+0x5378a5]        # 2f530a7 <typeinfo name for GameCore::Game::Stats+0x17>
    0x2a1b802: mov    edi,0x1d0
    0x2a1b807: mov    ecx,0x45
    0x2a1b80c: mov    r8d,0x33
    0x2a1b812: xor    r9d,r9d
    0x2a1b815: mov    esi,ebp
    0x2a1b817: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2a1b81c: mov    rbx,rax
    0x2a1b81f: mov    rdi,rbx
    0x2a1b822: call   1f58380 <GameCore::Game::Stats::Stats()@plt>
    0x2a1b827: mov    rax,rbx
    0x2a1b82a: pop    rbx
    0x2a1b82b: pop    r14
    0x2a1b82d: pop    rbp
    0x2a1b82e: ret
    0x2a1b82f: mov    r14,rax
    0x2a1b832: lea    rdx,[rip+0x53786e]        # 2f530a7 <typeinfo name for GameCore::Game::Stats+0x17>
    0x2a1b839: mov    ecx,0x45
    0x2a1b83e: mov    r8d,0x33
    0x2a1b844: xor    r9d,r9d
    0x2a1b847: mov    rdi,rbx
    0x2a1b84a: mov    esi,ebp
    0x2a1b84c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2a1b851: mov    rdi,r14
    0x2a1b854: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a1b7f0";
}
// XP2 pending 0x2a1bc40
c6::stats::GameStats::~GameStats() {
    /* XP2 assembly
    0x2a1bc40: push   r14
    0x2a1bc42: push   rbx
    0x2a1bc43: push   rax
    0x2a1bc44: mov    rbx,rdi
    0x2a1bc47: mov    rax,QWORD PTR [rip+0x10f93fa]        # 3b15048 <vtable for GameCore::Game::Stats+0x416c8>
    0x2a1bc4e: add    rax,0x10
    0x2a1bc52: mov    QWORD PTR [rbx],rax
    0x2a1bc55: call   1e847c0 <GameCore::Game::Stats::Uninitialize()@plt>
    0x2a1bc5a: lea    rdi,[rbx+0x1c0]
    0x2a1bc61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a1bc66: lea    rdi,[rbx+0x1a0]
    0x2a1bc6d: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bc72: lea    rdi,[rbx+0x188]
    0x2a1bc79: call   1f26a70 <FAutoVariable<float, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bc7e: lea    rdi,[rbx+0x170]
    0x2a1bc85: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bc8a: lea    rdi,[rbx+0x158]
    0x2a1bc91: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bc96: lea    rdi,[rbx+0x140]
    0x2a1bc9d: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bca2: lea    rdi,[rbx+0x128]
    0x2a1bca9: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bcae: lea    rdi,[rbx+0x110]
    0x2a1bcb5: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bcba: lea    rdi,[rbx+0xe0]
    0x2a1bcc1: call   1e19d80 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bcc6: lea    rdi,[rbx+0xb0]
    0x2a1bccd: call   1e860b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bcd2: lea    rdi,[rbx+0x18]
    0x2a1bcd6: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a1bcdb: mov    rdi,rbx
    0x2a1bcde: add    rsp,0x8
    0x2a1bce2: pop    rbx
    0x2a1bce3: pop    r14
    0x2a1bce5: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2a1bcea: mov    r14,rax
    0x2a1bced: lea    rdi,[rbx+0x1c0]
    0x2a1bcf4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a1bcf9: lea    rdi,[rbx+0x1a0]
    0x2a1bd00: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd05: lea    rdi,[rbx+0x188]
    0x2a1bd0c: call   1f26a70 <FAutoVariable<float, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd11: lea    rdi,[rbx+0x170]
    0x2a1bd18: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd1d: lea    rdi,[rbx+0x158]
    0x2a1bd24: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd29: lea    rdi,[rbx+0x140]
    0x2a1bd30: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd35: lea    rdi,[rbx+0x128]
    0x2a1bd3c: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd41: lea    rdi,[rbx+0x110]
    0x2a1bd48: call   1efc9d0 <FAutoVariable<int, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd4d: lea    rdi,[rbx+0xe0]
    0x2a1bd54: call   1e19d80 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd59: lea    rdi,[rbx+0xb0]
    0x2a1bd60: call   1e860b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Stats>::~FAutoVariable()@plt>
    0x2a1bd65: lea    rdi,[rbx+0x18]
    0x2a1bd69: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a1bd6e: mov    rdi,rbx
    0x2a1bd71: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2a1bd76: mov    rdi,r14
    0x2a1bd79: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2a1bc40";
}
// XP2 pending 0x2a1bd80
c6::stats::GameStats::~GameStats() {
    /* XP2 assembly
    0x2a1bd80: push   rbx
    0x2a1bd81: mov    rbx,rdi
    0x2a1bd84: call   1e49d60 <GameCore::Game::Stats::~Stats()@plt>
    0x2a1bd89: mov    rdi,rbx
    0x2a1bd8c: pop    rbx
    0x2a1bd8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a1bd80";
}
#endif // XP2 scaffold
