#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Unit/Instance.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d89da0
void HeroTransformUnit::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d89e20
std::unique_ptr<HeroTransformUnit> HeroTransformUnit::Create(HeroCommands& state) {
    return std::make_unique<HeroTransformUnit>(state);
}

// Linux XP2 RVA 0x2d89e90
HeroTransformUnit::HeroTransformUnit(HeroCommands& state)
    : HeroBaseHandler(state, 0xa46efbb1) {
    m_uiTargetUnitTypeHash = GameCore::Utilities::MakeHash("UNIT_QUESTING_KNIGHT");
    const int type = units().FindIndex(m_uiTargetUnitTypeHash);
    m_iTargetUnitLifespan = type == -1 ? 10 : units().GetUnitBaseLifespan(type);
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    Initialize();
}

// Linux XP2 RVA 0x2d89f30
bool HeroTransformUnit::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    if (!units().FindUnitDefinition(m_uiTargetUnitTypeHash)) return false;
    // Linux XP2 RVA 0x2d8a880
    auto collect = [this, &actor](const HeroPlot* plot, std::vector<int>& plots) {
        if (plot && PlotHasValidTarget(actor, *plot)) plots.push_back(plot->index);
    };
    return targets(*this, actor, command, preview, results, 1, collect);
}

// Linux XP2 RVA 0x2d8a220
bool HeroTransformUnit::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const {
    auto& grid = units().occupants;
    if (!grid.GetUnitCount(plot.location)) return false;
    if (!visible(actor, plot)) return false;
    const auto& hero = actor.unit;
    for (auto id : grid.GetUnits(plot.location, hero.GetLocationLayer(grid))) {
        if (int(id.GetOwner()) != hero.owner || id.GetID() == hero.id) continue;
        auto* unit = find(id);
        if (!unit) continue;
        const auto& moving = movement(*unit).units.at(id.GetID());
        const auto* type = unit->GetDefinition(units());
        if (!type || type->hash == m_uiTargetUnitTypeHash || !Simulation::Fortify::IsCombat(moving) ||
            moving.domain != 2) continue;
        const auto* formation = movement(*unit).GetFormation(id.GetID());
        if (!formation || Simulation::FormationCommands::GetUnitCount(*formation) > 1) continue;
        // The first qualifying formation decides the result, even on rejection.
        return !unit->GetHero().IsHero() && GameCore::Utilities::MakeHash(type->promotion_class.c_str()) != 0x0d3ca786;
    }
    return false;
}

// Linux XP2 RVA 0x2d8a3e0
void HeroTransformUnit::Start(Actor& actor, const Command& command) {
    const auto* parameters = GetParameters(command.parameters);
    if (!parameters) return;
    const auto at = parameters->target;
    if (!at.IsValid() || !units().game.map) return;
    auto& hero = actor.unit;
    auto& grid = units().occupants;
    if (!units().FindUnitDefinition(m_uiTargetUnitTypeHash)) return;
    for (auto id : grid.GetUnits(at, hero.GetLocationLayer(grid))) {
        auto* other = find(id);
        if (!other || !other->GetLocation().IsValid()) continue;
        const auto location = other->GetLocation();
        const auto damage = other->health.damage;
        const auto owner = hero.owner;
        if (other == &hero) return; // A malformed order would invalidate the command actor.
        state.manager.world->lifetime->DestroyUnit(other, false);
        auto* knight = state.manager.world->lifetime->Create(owner, m_uiTargetUnitTypeHash, location.x, location.y);
        if (!knight) return;
        knight->health.SetDamage(damage, *state.health);
        restore(*knight);
        break;
    }
    finish(actor, command);
}

// XP2 pending 0x2d8a650
Localization::String HeroTransformUnit::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d8a650: push   r14
    0x2d8a652: push   rbx
    0x2d8a653: push   rax
    0x2d8a654: mov    rbx,rsi
    0x2d8a657: mov    r14,rdi
    0x2d8a65a: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d8a65f: mov    esi,DWORD PTR [rbx+0x24]
    0x2d8a662: mov    rdi,r14
    0x2d8a665: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8a66a: mov    rax,r14
    0x2d8a66d: add    rsp,0x8
    0x2d8a671: pop    rbx
    0x2d8a672: pop    r14
    0x2d8a674: ret
    0x2d8a675: mov    rbx,rax
    0x2d8a678: mov    rdi,r14
    0x2d8a67b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8a680: mov    rdi,rbx
    0x2d8a683: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d8a650);
}

// Linux XP2 RVA 0x2d8a690
std::shared_ptr<Simulation::UnitCommands::Parameters> HeroTransformUnit::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// XP2 pending 0x2d8a720
bool HeroTransformUnit::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d8a720: push   r14
    0x2d8a722: push   rbx
    0x2d8a723: sub    rsp,0x18
    0x2d8a727: mov    rbx,rsi
    0x2d8a72a: mov    r14,rdi
    0x2d8a72d: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8a732: mov    rcx,QWORD PTR [rax]
    0x2d8a735: mov    esi,0xa46efbb1
    0x2d8a73a: mov    rdi,rax
    0x2d8a73d: call   QWORD PTR [rcx+0x90]
    0x2d8a743: mov    DWORD PTR [rbx],eax
    0x2d8a745: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8a74a: mov    rcx,QWORD PTR [rax]
    0x2d8a74d: mov    rdi,rax
    0x2d8a750: mov    rsi,rbx
    0x2d8a753: call   QWORD PTR [rcx+0xa0]
    0x2d8a759: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8a75d: mov    QWORD PTR [rsp+0x8],rax
    0x2d8a762: mov    rax,QWORD PTR [rbx+0x10]
    0x2d8a766: mov    QWORD PTR [rsp+0x10],rax
    0x2d8a76b: test   rax,rax
    0x2d8a76e: je     2d8a779
    0x2d8a770: lock add QWORD PTR [rax+0x8],0x1
    0x2d8a779: lea    rbx,[rsp+0x8]
    0x2d8a77e: mov    rdi,rbx
    0x2d8a781: call   1e615f0 <GameCore::Unit::Commands::HeroTransformUnit::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d8a786: lea    rdi,[rax+0xc]
    0x2d8a78a: mov    rsi,r14
    0x2d8a78d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d8a792: mov    rdi,rbx
    0x2d8a795: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8a79a: mov    al,0x1
    0x2d8a79c: add    rsp,0x18
    0x2d8a7a0: pop    rbx
    0x2d8a7a1: pop    r14
    0x2d8a7a3: ret
    */
    xp2::unimplemented(0x2d8a720);
}

// Linux XP2 RVA 0x2d8a8d0
const HeroTransformUnit::ClassParameters* HeroTransformUnit::GetParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<const ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d8a8e0
HeroTransformUnit::ClassParameters* HeroTransformUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d8a8f0
HeroTransformUnit::~HeroTransformUnit() = default;

} // namespace GameCore::Unit::Commands
