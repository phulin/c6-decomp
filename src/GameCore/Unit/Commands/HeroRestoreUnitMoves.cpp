#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"

#include "HeroCommandState.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d893e0
void HeroRestoreUnitMoves::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d89460
std::unique_ptr<HeroRestoreUnitMoves> HeroRestoreUnitMoves::Create(HeroCommands& state) {
    return std::make_unique<HeroRestoreUnitMoves>(state);
}

// Linux XP2 RVA 0x2d894d0
HeroRestoreUnitMoves::HeroRestoreUnitMoves(HeroCommands& state)
    : HeroBaseHandler(state, 0x5fb835b2) {
    m_iRange = state.restore_range;
    m_iChargesRequired = 0;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    Initialize();
}

// Linux XP2 RVA 0x2d89560
bool HeroRestoreUnitMoves::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    if (!actor.unit.GetLocation().IsValid()) return false;
    return targets(*this, actor, command, preview, results, m_iRange);
}

// Linux XP2 RVA 0x2d89810
bool HeroRestoreUnitMoves::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const {
    auto& grid = units().occupants;
    if (!grid.GetUnitCount(plot.location)) return false;
    const auto& hero = actor.unit;
    for (auto id : grid.GetUnits(plot.location, hero.GetLocationLayer(grid))) {
        if (id.owner != hero.owner || id.id == hero.id) continue;
        const auto* unit = find(id);
        if (!unit) continue;
        const auto& moving = movement(*unit).units.at(id.id);
        if (moving.HasMoved()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d89910
void HeroRestoreUnitMoves::Start(Actor& actor, const Command& command) {
    const auto at = target(command);
    if (!at.IsValid() || !units().game.map) return;
    auto& hero = actor.unit;
    auto& grid = units().occupants;
    for (auto id : grid.GetUnits(at)) {
        if (id.owner != hero.owner) continue;
        auto* other = find(id);
        if (!other) continue;
        restore(*other);
        report(actor, 0x1a542b65, *other, other->GetLocation());
    }
    finish(actor, command);
}

// Linux XP2 RVA 0x2d89b20
std::shared_ptr<Simulation::UnitCommands::Parameters> HeroRestoreUnitMoves::MakeParameters() const {
    return std::make_shared<GameCore::Unit::Commands::Upgrade::Location>();
}

// XP2 pending 0x2d89bb0
bool HeroRestoreUnitMoves::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d89bb0: push   r14
    0x2d89bb2: push   rbx
    0x2d89bb3: sub    rsp,0x18
    0x2d89bb7: mov    rbx,rsi
    0x2d89bba: mov    r14,rdi
    0x2d89bbd: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89bc2: mov    rcx,QWORD PTR [rax]
    0x2d89bc5: mov    esi,0x5fb835b2
    0x2d89bca: mov    rdi,rax
    0x2d89bcd: call   QWORD PTR [rcx+0x90]
    0x2d89bd3: mov    DWORD PTR [rbx],eax
    0x2d89bd5: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89bda: mov    rcx,QWORD PTR [rax]
    0x2d89bdd: mov    rdi,rax
    0x2d89be0: mov    rsi,rbx
    0x2d89be3: call   QWORD PTR [rcx+0xa0]
    0x2d89be9: mov    rax,QWORD PTR [rbx+0x8]
    0x2d89bed: mov    QWORD PTR [rsp+0x8],rax
    0x2d89bf2: mov    rax,QWORD PTR [rbx+0x10]
    0x2d89bf6: mov    QWORD PTR [rsp+0x10],rax
    0x2d89bfb: test   rax,rax
    0x2d89bfe: je     2d89c09
    0x2d89c00: lock add QWORD PTR [rax+0x8],0x1
    0x2d89c09: lea    rbx,[rsp+0x8]
    0x2d89c0e: mov    rdi,rbx
    0x2d89c11: call   1fb64b0 <GameCore::Unit::Commands::HeroRestoreUnitMoves::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d89c16: lea    rdi,[rax+0xc]
    0x2d89c1a: mov    rsi,r14
    0x2d89c1d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d89c22: mov    rdi,rbx
    0x2d89c25: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d89c2a: mov    al,0x1
    0x2d89c2c: add    rsp,0x18
    0x2d89c30: pop    rbx
    0x2d89c31: pop    r14
    0x2d89c33: ret
    */
    xp2::unimplemented(0x2d89bb0);
}

// XP2 pending 0x2d89d60
const xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * HeroRestoreUnitMoves::GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d89d60: mov    rax,QWORD PTR [rdi]
    0x2d89d63: ret
    */
    xp2::unimplemented(0x2d89d60);
}

// XP2 pending 0x2d89d70
xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2d89d70: mov    rax,QWORD PTR [rdi]
    0x2d89d73: ret
    */
    xp2::unimplemented(0x2d89d70);
}

// Linux XP2 RVA 0x2d89d80
HeroRestoreUnitMoves::~HeroRestoreUnitMoves() = default;

} // namespace GameCore::Unit::Commands
