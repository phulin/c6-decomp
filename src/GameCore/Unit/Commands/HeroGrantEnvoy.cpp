#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86560
void HeroGrantEnvoy::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d865e0
std::unique_ptr<HeroGrantEnvoy> HeroGrantEnvoy::Create(HeroCommands& state) {
    return std::make_unique<HeroGrantEnvoy>(state);
}

// Linux XP2 RVA 0x2d86650
HeroGrantEnvoy::HeroGrantEnvoy(HeroCommands& state)
    : HeroBaseHandler(state, 0xbd267d77) {
    m_iSuzerainFaith = state.faith;
    Initialize();
}

// Linux XP2 RVA 0x2d866d0
bool HeroGrantEnvoy::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* map = units().game.map;
    const auto at = actor.unit.GetLocation();
    if (!at.IsValid() || !map) return false;
    int wars = 0;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = map->GetAdjacentPlot(at, dir);
        if (!plot) continue;
        const auto analysis = AnalyzePlotTarget(actor, *plot);
        if (analysis == 0xda37b136 || analysis == 0x4e5bd999) return true;
        if (analysis == 0x295106dc) ++wars;
    }
    if (!wars) failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
    while (wars-- > 0) failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_CITY_AT_WAR");
    return preview;
}

// Linux XP2 RVA 0x2d868c0
std::uint32_t HeroGrantEnvoy::AnalyzePlotTarget(const Actor& actor, const HeroPlot& plot) const {
    const auto& tile = state.manager.world->cities.plots.at(plot.index);
    if (!tile.city || !units().game.IsMinor(tile.owner)) return 0x2dd33302;
    if (state.relations.IsAtWar(tile.owner, actor.unit.owner)) return 0x295106dc;
    return city(plot) ? 0xda37b136 : 0x2dd33302;
}

// Linux XP2 RVA 0x2d86970
void HeroGrantEnvoy::Start(Actor& actor, const Command& command) {
    const auto* map = units().game.map;
    const auto at = actor.unit.GetLocation();
    if (!at.IsValid() || !map) return;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = map->GetAdjacentPlot(at, dir);
        if (!plot || AnalyzePlotTarget(actor, *plot) != 0xda37b136) continue;
        const auto& cities = state.manager.world->cities;
        const auto owner = actor.unit.owner;
        const int minor = cities.plots.at(plot->index).owner;
        auto& envoys = *state.envoys;
        if (envoys.GetSuzerain(minor) == owner)
            grant(actor, cities.yield_rules->defs.types.faith, GetCurrentScaledValue(owner, m_iSuzerainFaith, true));
        const auto loc = plot->location;
        actor.operations.Send({Simulation::SkipTurn::EventType(0x956ea850), 0, loc.x, loc.y, loc});
        (void)envoys.players.at(owner).influence.GiveFreeTokenToPlayer(
            envoys.Owner(owner), envoys.Target(minor, owner), envoys);
        break;
    }
    finish(actor, command);
}

// XP2 pending 0x2d86c00
Localization::String HeroGrantEnvoy::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d86c00: push   rbp
    0x2d86c01: push   r15
    0x2d86c03: push   r14
    0x2d86c05: push   r12
    0x2d86c07: push   rbx
    0x2d86c08: mov    r14,rcx
    0x2d86c0b: mov    ebp,edx
    0x2d86c0d: mov    rbx,rsi
    0x2d86c10: mov    r15,rdi
    0x2d86c13: mov    rax,QWORD PTR [rbx]
    0x2d86c16: mov    edx,DWORD PTR [rbx+0x24]
    0x2d86c19: mov    ecx,0x1
    0x2d86c1e: mov    rdi,rbx
    0x2d86c21: mov    esi,ebp
    0x2d86c23: call   QWORD PTR [rax+0x50]
    0x2d86c26: mov    r12d,eax
    0x2d86c29: mov    rdi,r15
    0x2d86c2c: mov    rsi,rbx
    0x2d86c2f: mov    edx,ebp
    0x2d86c31: mov    rcx,r14
    0x2d86c34: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d86c39: mov    rdi,r15
    0x2d86c3c: mov    esi,r12d
    0x2d86c3f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d86c44: mov    rax,r15
    0x2d86c47: pop    rbx
    0x2d86c48: pop    r12
    0x2d86c4a: pop    r14
    0x2d86c4c: pop    r15
    0x2d86c4e: pop    rbp
    0x2d86c4f: ret
    0x2d86c50: mov    rbx,rax
    0x2d86c53: mov    rdi,r15
    0x2d86c56: call   1e2f960 <Localization::String::~String()@plt>
    0x2d86c5b: mov    rdi,rbx
    0x2d86c5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d86c00);
}

// XP2 pending 0x2d86c70
GameCore::Unit::Commands::Request HeroGrantEnvoy::MakeRequest() {
    /* XP2 assembly
    0x2d86c70: push   r14
    0x2d86c72: push   rbx
    0x2d86c73: push   rax
    0x2d86c74: mov    rbx,rdi
    0x2d86c77: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d86c7c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d86c81: mov    rcx,QWORD PTR [rax]
    0x2d86c84: mov    esi,0xbd267d77
    0x2d86c89: mov    rdi,rax
    0x2d86c8c: call   QWORD PTR [rcx+0x90]
    0x2d86c92: mov    DWORD PTR [rbx],eax
    0x2d86c94: mov    rax,rbx
    0x2d86c97: add    rsp,0x8
    0x2d86c9b: pop    rbx
    0x2d86c9c: pop    r14
    0x2d86c9e: ret
    0x2d86c9f: mov    r14,rax
    0x2d86ca2: mov    rdi,rbx
    0x2d86ca5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d86caa: mov    rdi,r14
    0x2d86cad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d86c70);
}

// Linux XP2 RVA 0x2d86cc0
HeroGrantEnvoy::~HeroGrantEnvoy() = default;

} // namespace GameCore::Unit::Commands
