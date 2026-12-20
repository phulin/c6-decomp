#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85e90
void HeroForceLevyMilitary::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d85f10
std::unique_ptr<HeroForceLevyMilitary> HeroForceLevyMilitary::Create(HeroCommands& state) {
    return std::make_unique<HeroForceLevyMilitary>(state);
}

// Linux XP2 RVA 0x2d85f80
HeroForceLevyMilitary::HeroForceLevyMilitary(HeroCommands& state)
    : HeroBaseHandler(state, 0xe6a84cbe) {
    Initialize();
}

// Linux XP2 RVA 0x2d85fd0
bool HeroForceLevyMilitary::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* plot = current(actor);
    if (!plot) return false;
    const int minor = state.manager.world->cities.plots.at(plot->index).owner;
    if (minor == -1 || !units().game.IsMinor(minor))
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_IN_SUZERAIN_TERRITORY") || preview;
    return CanLevyPlayerMilitary(actor.unit.owner, minor, results) || preview;
}

// Linux XP2 RVA 0x2d861b0
bool HeroForceLevyMilitary::CanLevyPlayerMilitary(int owner, int minor, Values* results) const {
    if (owner == -1 || minor == -1) return false;
    const auto& player = state.envoys->players.at(minor).levy;
    if (player.GetSuzerain() != owner)
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_SUZERAIN_OF_CITY");
    if (player.HasLevyActive())
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_LEVY_ACTIVE");
    for (const auto& [id, unit] : units().players.at(minor).GetList())
        if (Simulation::DismissalCommands::CanBeLevied(units(), unit, minor)) return true;
    return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_LEVY_AVAILABLE");
}

// Linux XP2 RVA 0x2d86390
void HeroForceLevyMilitary::Start(Actor& actor, const Command& command) {
    const auto* plot = current(actor);
    if (!plot) return;
    const auto& cities = state.manager.world->cities;
    const int minor = cities.plots.at(plot->index).owner;
    const auto owner = actor.unit.owner;
    auto& levies = *state.envoys->levies;
    const auto cost = levies.GetLevyMilitaryCost(owner, minor);
    const auto& types = cities.yield_rules->defs.types;
    units().GrantYield(owner, types.gold, static_cast<int>(std::uint32_t(cost) << 8), types);
    levies.LevyMilitary(owner, minor);
    finish(actor, command, 0xfe5ae7d7);
}

// XP2 pending 0x2d864f0
GameCore::Unit::Commands::Request HeroForceLevyMilitary::MakeRequest() {
    /* XP2 assembly
    0x2d864f0: push   r14
    0x2d864f2: push   rbx
    0x2d864f3: push   rax
    0x2d864f4: mov    rbx,rdi
    0x2d864f7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d864fc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d86501: mov    rcx,QWORD PTR [rax]
    0x2d86504: mov    esi,0xe6a84cbe
    0x2d86509: mov    rdi,rax
    0x2d8650c: call   QWORD PTR [rcx+0x90]
    0x2d86512: mov    DWORD PTR [rbx],eax
    0x2d86514: mov    rax,rbx
    0x2d86517: add    rsp,0x8
    0x2d8651b: pop    rbx
    0x2d8651c: pop    r14
    0x2d8651e: ret
    0x2d8651f: mov    r14,rax
    0x2d86522: mov    rdi,rbx
    0x2d86525: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8652a: mov    rdi,r14
    0x2d8652d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d864f0);
}

// Linux XP2 RVA 0x2d86540
HeroForceLevyMilitary::~HeroForceLevyMilitary() = default;

} // namespace GameCore::Unit::Commands
