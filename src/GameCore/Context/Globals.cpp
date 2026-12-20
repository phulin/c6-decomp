#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "Serialization/GameStream.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x1fcc320
GameCore::Game::Instance * Globals::GetGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x1fe31d0
GameCore::Interfaces::ILoggingManager1 * Globals::GetLogging() {
    return ms_pkLoggingManager;
}

// Linux XP2 RVA 0x1fe4cb0
const GameCore::Game::GlobalParameters * Globals::GetParameters() {
    return ms_pkParameters;
}

// Linux XP2 RVA 0x2003e60
const GameCore::Configuration::Game::Instance * Globals::GetConfiguration() {
    return ms_pkConfiguration;
}

// Linux XP2 RVA 0x206d4f0
GameCore::Context::Instance * Globals::GetContext() {
    return ms_pkCurrentContext;
}

// Linux XP2 RVA 0x2103fb0
GameCore::Interfaces::IEngineUtility1 * Globals::GetEngineUtility() {
    return ms_pkEngineUtility;
}

// Linux XP2 RVA 0x2171660
GameCore::Interfaces::IScriptSystem1 * Globals::GetScriptSystem() {
    return ms_pkScriptSystem;
}

// Linux XP2 RVA 0x21e3ef0
GameCore::Game::Instance * Globals::EditGame() {
    return ms_pkCurrentGame;
}

// Linux XP2 RVA 0x263d820
GameCore::Configuration::Game::Instance * Globals::EditConfiguration() {
    return ms_pkConfiguration;
}

// Linux XP2 RVA 0x263d880
GameCore::Context::Instance * Globals::EditContext() {
    return ms_pkCurrentContext;
}

// Linux XP2 RVA 0x290b8a0
const GameCore::Map::Instance * Globals::GetMap() {
    const auto* context = GetContext();
    if (!context) return nullptr;
    const auto& game = context->GetStream().game;
    return game.GetMap();
}

// Linux XP2 RVA 0x290b8b0
GameCore::Map::Instance* Globals::EditMap() {
    auto* game = EditGame();
    if (game && game->components && game->components->state)
        return game->components->state->game.EditMap();
    auto* context = GetContext();
    return context ? context->GetStream().game.EditMap() : nullptr;
}

// Linux XP2 RVA 0x290b8c0
GameCore::Interfaces::ILogFile1 * Globals::GetLogFile() {
    return ms_pkLoggingManager ? ms_pkLoggingManager->GetLogFile(0x2a318542) : nullptr;
}

// Linux XP2 RVA 0x290b8e0
Database::IDatabaseConnection1 * Globals::GetConfigurationDatabase() {
    return GetContext()->GetConfigurationDatabase();
}

// Linux XP2 RVA 0x290b8f0
Database::IDatabaseConnection1 * Globals::GetGameplayDatabase() {
    return GetContext()->GetGameplayDatabase();
}

// Linux XP2 RVA 0x290b900
const GameCore::Definition::Repository * Globals::GetDefinitions() {
    return GetContext()->GetDefinitions();
}

// Linux XP2 RVA 0x290b910
const GameCore::Tag::Repository * Globals::GetTags() {
    return GetContext()->GetTags();
}

// Linux XP2 RVA 0x290b920
GameCore::Player::Manager & Globals::GetPlayerManager() {
    return *ms_pkCurrentGame->components->ActiveManager();
}

namespace {

GameCore::Player::Instance& CurrentPlayer(PlayerTypes id) {
    auto* game = Globals::GetGame();
    auto* registry = game ? game->components : nullptr;
    auto* context = Globals::GetContext();
    auto* current = registry && registry->state ? &registry->state->game :
                    context ? &context->GetStream().game : nullptr;
    if (!current) throw std::logic_error("no active player context");
    auto* player = current->GameGetPlayer(int(id));
    if (!player) throw std::logic_error("unallocated player slot");
    return *player;
}

} // namespace

// Linux XP2 RVA 0x290b930
GameCore::Player::Instance& Globals::GetPlayer(PlayerTypes id) {
    return CurrentPlayer(id);
}

// Linux XP2 RVA 0x290b950
GameCore::Player::Instance& Globals::EditPlayer(PlayerTypes id) {
    return CurrentPlayer(id);
}

// XP2 pending 0x290b970
bool Globals::IsPlayerHuman(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x290b970: push   rax
    0x290b971: mov    eax,edi
    0x290b973: mov    rcx,QWORD PTR [rip+0x120359e]        # 3b0ef18 <GameCore::Context::Globals::ms_pkCurrentGame-0xf6290>
    0x290b97a: mov    rdi,QWORD PTR [rcx]
    0x290b97d: mov    esi,eax
    0x290b97f: call   1ea2a50 <GameCore::Game::Instance::GetPlayer(GameCore::PlayerTypes)@plt>
    0x290b984: mov    rdi,rax
    0x290b987: pop    rax
    0x290b988: jmp    1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    */
    xp2::unimplemented(0x290b970);
}

// Linux XP2 RVA 0x290b9b0
const GameCore::Map::Player::Visibility::Instance & Globals::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return GetMap()->GetPlayerVisibility(static_cast<int>(ePlayer));
}

// Linux XP2 RVA 0x290b9d0
const GameCore::Map::Player::Visibility::Manager & Globals::GetPlayerVisibility() {
    return GetMap()->GetPlayerVisibility();
}

// Linux XP2 RVA 0x290b9e0
GameCore::Map::Player::Visibility::Manager & Globals::EditPlayerVisibility() {
    return EditMap()->GetPlayerVisibility();
}

// Linux XP2 RVA 0x290ba20
GameCore::PlayerTypes Globals::GetLocalPlayer() {
    return PlayerTypes(ms_pkCurrentGame->components->state->game.GetLocalPlayer());
}

// Linux XP2 RVA 0x290ba30
GameCore::PlayerTypes Globals::GetLocalObserver() {
    return PlayerTypes(ms_pkCurrentGame->components->state->game.GetLocalObserver());
}

// Linux XP2 RVA 0x290ba40
const GameCore::Map::Player::Visibility::Instance & Globals::GetLocalObserverVisibility() {
    return GetMap()->GetPlayerVisibility(int(GetLocalObserver()));
}

// Linux XP2 RVA 0x290ba80
void Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    /* XP2 assembly
    0x290ba80: push   r15
    0x290ba82: push   r14
    0x290ba84: push   rbx
    0x290ba85: mov    rbx,rdi
    0x290ba88: mov    r14,QWORD PTR [rip+0x1207db9]        # 3b13848 <GameCore::Context::Globals::ms_pkEngineUtility-0xf1970>
    0x290ba8f: mov    rdi,QWORD PTR [r14]
    0x290ba92: test   rdi,rdi
    0x290ba95: je     290ba9c
    0x290ba97: call   1ee1800 <GameCore::Interfaces::ICvUnknown::operator delete(void*)@plt>
    0x290ba9c: test   rbx,rbx
    0x290ba9f: je     290bae0
    0x290baa1: mov    rax,QWORD PTR [rbx]
    0x290baa4: mov    r15,QWORD PTR [rax]
    0x290baa7: call   1f57ad0 <GameCore::Interfaces::IEngineUtility1::GetInterfaceId()@plt>
    0x290baac: mov    rdi,rbx
    0x290baaf: mov    rsi,rax
    0x290bab2: call   r15
    0x290bab5: mov    QWORD PTR [r14],rax
    0x290bab8: test   rax,rax
    0x290babb: je     290bae7
    0x290babd: mov    rcx,QWORD PTR [rax]
    0x290bac0: mov    rdi,rax
    0x290bac3: call   QWORD PTR [rcx+0x10]
    0x290bac6: mov    rdi,QWORD PTR [r14]
    0x290bac9: mov    rcx,QWORD PTR [rip+0x1207320]        # 3b12df0 <GameCore::Context::Globals::ms_pkScriptSystem-0xf23d0>
    0x290bad0: mov    QWORD PTR [rcx],rax
    0x290bad3: test   rdi,rdi
    0x290bad6: je     290bb11
    0x290bad8: mov    rax,QWORD PTR [rdi]
    0x290badb: call   QWORD PTR [rax+0x18]
    0x290bade: jmp    290baf7
    0x290bae0: mov    QWORD PTR [r14],0x0
    0x290bae7: mov    rax,QWORD PTR [rip+0x1207302]        # 3b12df0 <GameCore::Context::Globals::ms_pkScriptSystem-0xf23d0>
    0x290baee: mov    QWORD PTR [rax],0x0
    0x290baf5: xor    eax,eax
    0x290baf7: mov    rcx,QWORD PTR [rip+0x120853a]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x290bafe: mov    QWORD PTR [rcx],rax
    0x290bb01: cmp    QWORD PTR [r14],0x0
    0x290bb05: je     290bb1f
    0x290bb07: pop    rbx
    0x290bb08: pop    r14
    0x290bb0a: pop    r15
    0x290bb0c: jmp    1f98160 <GameCore::Events::Register()@plt>
    0x290bb11: mov    rax,QWORD PTR [rip+0x1208520]        # 3b14038 <GameCore::Context::Globals::ms_pkLoggingManager-0xf1190>
    0x290bb18: mov    QWORD PTR [rax],0x0
    0x290bb1f: pop    rbx
    0x290bb20: pop    r14
    0x290bb22: pop    r15
    0x290bb24: ret
    */
    if (pkInterface) xp2::unimplemented(0x290ba80);
    // The simulator borrows these interfaces from its host.
    ms_pkEngineUtility = nullptr;
    ms_pkScriptSystem = nullptr;
    ms_pkLoggingManager = nullptr;
}

// Linux XP2 RVA 0x290bb30
bool Globals::IsUnserializing() {
    using WorldBuilder::Manager;
    bool loading = Manager::ms_pkInstance && Manager::GetInstance().IsUnserializing();
    if (GetContext()) loading |= GetContext()->IsLoading();
    return loading;
}

// Linux XP2 RVA 0x290bb60
bool Globals::IsGenerating() {
    using WorldBuilder::Manager;
    bool generating = Manager::ms_pkInstance && Manager::GetInstance().IsGenerating();
    if (GetContext()) generating |= GetContext()->GetStream().game.IsGenerating();
    return generating;
}

// Linux XP2 RVA 0x290bb80
bool Globals::IsShuttingDown() {
    if (!GetGame()) return true;
    // The active context owns the simulator's game lifecycle state.
    const auto* context = GetContext();
    return context && context->GetStream().game.IsUninitializing();
}

} // namespace GameCore::Context
