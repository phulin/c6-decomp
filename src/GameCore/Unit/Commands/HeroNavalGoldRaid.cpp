#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d87f00
void HeroNavalGoldRaid::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d87f80
std::unique_ptr<HeroNavalGoldRaid> HeroNavalGoldRaid::Create(HeroCommands& state) {
    return std::make_unique<HeroNavalGoldRaid>(state);
}

// Linux XP2 RVA 0x2d87ff0
HeroNavalGoldRaid::HeroNavalGoldRaid(HeroCommands& state)
    : HeroBaseHandler(state, 0x9b988476) {
    m_iBaseRaidGold = state.gold;
    Initialize();
}

// Linux XP2 RVA 0x2d88070
bool HeroNavalGoldRaid::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    // Linux XP2 RVA 0x2d88a30
    auto collect = [this, &actor](const HeroPlot* plot, std::vector<int>& plots) {
        if (plot && PlotHasValidTarget(actor, *plot)) plots.push_back(plot->index);
    };
    return targets(*this, actor, command, preview, results, 1, collect);
}

// Linux XP2 RVA 0x2d88310
bool HeroNavalGoldRaid::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const {
    auto& grid = units().occupants;
    if (!visible(actor, plot)) return false;
    const auto& hero = actor.unit;
    for (auto id : grid.GetUnits(plot.location, hero.GetLocationLayer(grid))) {
        if (!state.relations.IsAtWar(hero.owner, int(id.GetOwner()))) continue;
        const auto* unit = find(id);
        if (!unit) continue;
        const auto& moving = movement(*unit).units.at(id.GetID());
        if (Simulation::Fortify::IsCombat(moving) && moving.domain == 0) return true;
    }
    const auto& cities = state.manager.world->cities;
    const int improvement = cities.plots.at(plot.index).improvement;
    const int camp = state.manager.world->improvements
        ? state.manager.world->improvements->GetBarbarianCampImprovement() : cities.barbarian_camp;
    return improvement != -1 && improvement == camp;
}

// Linux XP2 RVA 0x2d88480
void HeroNavalGoldRaid::Start(Actor& actor, const Command& command) {
    const auto* parameters = GetParameters(command.parameters);
    if (!parameters) return;
    const auto at = parameters->target;
    if (!at.IsValid() || !units().game.map) return;
    auto& hero = actor.unit;
    auto& grid = units().occupants;
    HeroUnit* ship = nullptr;
    for (auto id : grid.GetUnits(at, hero.GetLocationLayer(grid))) {
        auto* other = find(id);
        if (other && movement(*other).units.at(id.GetID()).domain == 0) {
            ship = other;
            break;
        }
    }
    if (!ship) {
        if (units().clans_active) state.clans->ClearCamp(at, hero.owner, &hero);
        else units().entry->UnitActivateImprovement(&hero, units().game.map->GetPlot(at));
    }
    const auto location = ship ? ship->GetLocation() : at;
    actor.operations.Send({Simulation::SkipTurn::EventType(0x202a89dd), 0, location.x, location.y, location});
    if (ship) Simulation::Combat::ChangeDamage(ship->health, 50, hero.owner, *state.health);
    grant(actor, state.manager.world->cities.yield_rules->defs.types.gold,
          GetCurrentScaledValue(hero.owner, m_iBaseRaidGold, true));
    HeroBaseHandler::Start(actor, command);
}

// XP2 pending 0x2d887d0
Localization::String HeroNavalGoldRaid::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d887d0: push   rbp
    0x2d887d1: push   r15
    0x2d887d3: push   r14
    0x2d887d5: push   r12
    0x2d887d7: push   rbx
    0x2d887d8: mov    r14,rcx
    0x2d887db: mov    ebp,edx
    0x2d887dd: mov    rbx,rsi
    0x2d887e0: mov    r15,rdi
    0x2d887e3: mov    rax,QWORD PTR [rbx]
    0x2d887e6: mov    edx,DWORD PTR [rbx+0x24]
    0x2d887e9: mov    ecx,0x1
    0x2d887ee: mov    rdi,rbx
    0x2d887f1: mov    esi,ebp
    0x2d887f3: call   QWORD PTR [rax+0x50]
    0x2d887f6: mov    r12d,eax
    0x2d887f9: mov    rdi,r15
    0x2d887fc: mov    rsi,rbx
    0x2d887ff: mov    edx,ebp
    0x2d88801: mov    rcx,r14
    0x2d88804: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d88809: mov    rdi,r15
    0x2d8880c: mov    esi,r12d
    0x2d8880f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d88814: mov    rax,r15
    0x2d88817: pop    rbx
    0x2d88818: pop    r12
    0x2d8881a: pop    r14
    0x2d8881c: pop    r15
    0x2d8881e: pop    rbp
    0x2d8881f: ret
    0x2d88820: mov    rbx,rax
    0x2d88823: mov    rdi,r15
    0x2d88826: call   1e2f960 <Localization::String::~String()@plt>
    0x2d8882b: mov    rdi,rbx
    0x2d8882e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d887d0);
}

// Linux XP2 RVA 0x2d88840
std::shared_ptr<Simulation::UnitCommands::Parameters> HeroNavalGoldRaid::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// XP2 pending 0x2d888d0
bool HeroNavalGoldRaid::MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest) {
    /* XP2 assembly
    0x2d888d0: push   r14
    0x2d888d2: push   rbx
    0x2d888d3: sub    rsp,0x18
    0x2d888d7: mov    rbx,rsi
    0x2d888da: mov    r14,rdi
    0x2d888dd: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d888e2: mov    rcx,QWORD PTR [rax]
    0x2d888e5: mov    esi,0x9b988476
    0x2d888ea: mov    rdi,rax
    0x2d888ed: call   QWORD PTR [rcx+0x90]
    0x2d888f3: mov    DWORD PTR [rbx],eax
    0x2d888f5: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d888fa: mov    rcx,QWORD PTR [rax]
    0x2d888fd: mov    rdi,rax
    0x2d88900: mov    rsi,rbx
    0x2d88903: call   QWORD PTR [rcx+0xa0]
    0x2d88909: mov    rax,QWORD PTR [rbx+0x8]
    0x2d8890d: mov    QWORD PTR [rsp+0x8],rax
    0x2d88912: mov    rax,QWORD PTR [rbx+0x10]
    0x2d88916: mov    QWORD PTR [rsp+0x10],rax
    0x2d8891b: test   rax,rax
    0x2d8891e: je     2d88929
    0x2d88920: lock add QWORD PTR [rax+0x8],0x1
    0x2d88929: lea    rbx,[rsp+0x8]
    0x2d8892e: mov    rdi,rbx
    0x2d88931: call   1fa7720 <GameCore::Unit::Commands::HeroNavalGoldRaid::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x2d88936: lea    rdi,[rax+0xc]
    0x2d8893a: mov    rsi,r14
    0x2d8893d: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2d88942: mov    rdi,rbx
    0x2d88945: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d8894a: mov    al,0x1
    0x2d8894c: add    rsp,0x18
    0x2d88950: pop    rbx
    0x2d88951: pop    r14
    0x2d88953: ret
    */
    xp2::unimplemented(0x2d888d0);
}

// Linux XP2 RVA 0x2d88a80
const HeroNavalGoldRaid::ClassParameters* HeroNavalGoldRaid::GetParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<const ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d88a90
HeroNavalGoldRaid::ClassParameters* HeroNavalGoldRaid::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d88aa0
HeroNavalGoldRaid::~HeroNavalGoldRaid() = default;

} // namespace GameCore::Unit::Commands
