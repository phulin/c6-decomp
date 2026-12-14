#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d87420
void HeroKillWeakerUnit::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d874a0
std::unique_ptr<HeroKillWeakerUnit> HeroKillWeakerUnit::Create(HeroCommands& state) {
    return std::make_unique<HeroKillWeakerUnit>(state);
}

// Linux XP2 RVA 0x2d87510
HeroKillWeakerUnit::HeroKillWeakerUnit(HeroCommands& state)
    : HeroBaseHandler(state, 0x19d6e65c) {
    m_iRange = state.kill_range;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    Initialize();
}

// Linux XP2 RVA 0x2d875a0
bool HeroKillWeakerUnit::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    if (!actor.unit.GetLocation().IsValid()) return false;
    return targets(*this, actor, command, preview, results, m_iRange);
}

// Linux XP2 RVA 0x2d87850
bool HeroKillWeakerUnit::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const {
    auto& grid = units().occupants;
    if (!grid.GetUnitCount(plot.location)) return false;
    if (!visible(actor, plot)) return false;
    const auto& hero = actor.unit;
    for (auto id : grid.GetUnits(plot.location, hero.GetLocationLayer(grid))) {
        if (!state.relations.IsAtWar(hero.owner, id.owner)) continue;
        const auto* unit = find(id);
        if (!unit) continue;
        const auto& moving = movement(*unit).units.at(id.id);
        if (Simulation::Fortify::IsCombat(moving) && unit->health.GetCombat(true) < hero.health.GetCombat(true))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d879e0
void HeroKillWeakerUnit::Start(Actor& actor, const Command& command) {
    const auto at = target(command);
    if (!at.IsValid() || !units().game.map) return;
    auto& hero = actor.unit;
    auto& grid = units().occupants;
    HeroUnit* selected = nullptr;
    for (auto id : grid.GetUnits(at)) {
        if (id.owner == hero.owner) continue;
        auto* other = find(id);
        if (!other) continue;
        const auto& moving = movement(*other).units.at(id.id);
        if (!Simulation::Fortify::IsCombat(moving) || other->health.GetCombat(true) >= hero.health.GetCombat(true))
            continue;
        if (!selected) selected = other;
        if (moving.domain == actor.operations.unit.domain) {
            selected = other;
            break;
        }
    }
    if (!selected) return;
    const auto source = hero.GetLocation();
    actor.operations.Send({Simulation::SkipTurn::EventType(0x58692e31), 0, source.x, source.y, selected->GetLocation()});
    state.manager.world->cities.DelayedDestroy(selected);
    finish(actor, command);
}

// Linux XP2 RVA 0x2d87c80
std::shared_ptr<Simulation::UnitCommands::Parameters> HeroKillWeakerUnit::MakeParameters() const {
    return std::make_shared<GameCore::Unit::Commands::Upgrade::Location>();
}

// XP2 pending 0x2d87d10
bool HeroKillWeakerUnit::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d87d10: push   r14
    0x2d87d12: push   rbx
    0x2d87d13: sub    rsp,0x18
    0x2d87d17: mov    rbx,rsi
    0x2d87d1a: mov    r14,rdi
    0x2d87d1d: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d87d22: mov    rcx,QWORD PTR [rax]
    0x2d87d25: mov    esi,0x19d6e65c
    0x2d87d2a: mov    rdi,rax
    0x2d87d2d: call   QWORD PTR [rcx+0x90]
    0x2d87d33: mov    DWORD PTR [rbx],eax
    0x2d87d35: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d87d3a: mov    rcx,QWORD PTR [rax]
    0x2d87d3d: mov    rdi,rax
    0x2d87d40: mov    rsi,rbx
    0x2d87d43: call   QWORD PTR [rcx+0xa0]
    0x2d87d49: mov    rax,QWORD PTR [rbx+0x8]
    0x2d87d4d: mov    QWORD PTR [rsp+0x8],rax
    0x2d87d52: mov    rax,QWORD PTR [rbx+0x10]
    0x2d87d56: mov    QWORD PTR [rsp+0x10],rax
    0x2d87d5b: test   rax,rax
    0x2d87d5e: je     2d87d69
    0x2d87d60: lock add QWORD PTR [rax+0x8],0x1
    0x2d87d69: lea    rbx,[rsp+0x8]
    0x2d87d6e: mov    rdi,rbx
    0x2d87d71: call   1e7b5c0 <GameCore::Unit::Commands::HeroKillWeakerUnit::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d87d76: lea    rdi,[rax+0xc]
    0x2d87d7a: mov    rsi,r14
    0x2d87d7d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d87d82: mov    rdi,rbx
    0x2d87d85: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d87d8a: mov    al,0x1
    0x2d87d8c: add    rsp,0x18
    0x2d87d90: pop    rbx
    0x2d87d91: pop    r14
    0x2d87d93: ret
    */
    xp2::unimplemented(0x2d87d10);
}

// XP2 pending 0x2d87ec0
const xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * HeroKillWeakerUnit::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d87ec0: mov    rax,QWORD PTR [rdi]
    0x2d87ec3: ret
    */
    xp2::unimplemented(0x2d87ec0);
}

// XP2 pending 0x2d87ed0
xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * HeroKillWeakerUnit::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d87ed0: mov    rax,QWORD PTR [rdi]
    0x2d87ed3: ret
    */
    xp2::unimplemented(0x2d87ed0);
}

// Linux XP2 RVA 0x2d87ee0
HeroKillWeakerUnit::~HeroKillWeakerUnit() = default;

} // namespace GameCore::Unit::Commands
