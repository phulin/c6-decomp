#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Combat/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83940
void HeroAreaDamageHeal::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d839c0
std::unique_ptr<HeroAreaDamageHeal> HeroAreaDamageHeal::Create(HeroCommands& state) {
    return std::make_unique<HeroAreaDamageHeal>(state);
}

// Linux XP2 RVA 0x2d83a30
HeroAreaDamageHeal::HeroAreaDamageHeal(HeroCommands& state)
    : HeroBaseHandler(state, 0x2b5d4664) {
    m_iStrength = state.strength;
    Initialize();
}

// Linux XP2 RVA 0x2d83ab0
bool HeroAreaDamageHeal::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto at = actor.unit.GetLocation();
    const auto* map = units().game.map;
    if (!at.IsValid() || !map) return false;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = map->GetAdjacentPlot(at, dir);
        if (plot && PlotHasValidTarget(actor, *plot)) return true;
    }
    failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
    return preview;
}

// Linux XP2 RVA 0x2d83bb0
bool HeroAreaDamageHeal::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const {
    auto& grid = units().occupants;
    if (!grid.GetUnitCount(plot.location) || !visible(actor, plot)) return false;
    const auto& hero = actor.unit;
    for (auto id : grid.GetUnits(plot.location, hero.GetLocationLayer(grid))) {
        if (int(id.GetOwner()) == hero.owner && id.GetID() == hero.id) continue;
        const auto* unit = find(id);
        if (unit && !unit->health.IsDead() &&
            ((hero.owner == int(id.GetOwner()) && unit->health.damage > 0) ||
             state.relations.IsAtWar(hero.owner, int(id.GetOwner())))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d83d40
void HeroAreaDamageHeal::Start(Actor& actor, const Command& command) {
    const auto& hero = actor.unit;
    const auto at = hero.GetLocation();
    const auto* map = units().game.map;
    if (!at.IsValid() || !map) return;
    auto& grid = units().occupants;
    for (int dir = 0; dir < 6; ++dir) {
        const auto location = map->GetAdjacentPlotLocation(at, dir);
        if (!location.IsValid()) continue;
        for (int layer = 0; layer < grid.GetLayerCount(); ++layer) {
            const auto& occupants = grid.GetUnitsByIndex(location, layer);
            // Delayed death can remove a target from the live grid.
            for (auto id : std::vector(occupants.begin(), occupants.end())) {
                const bool friendly = int(id.GetOwner()) == hero.owner;
                if (friendly ? id.GetID() == hero.id : !state.relations.IsAtWar(hero.owner, int(id.GetOwner()))) continue;
                auto* unit = find(id);
                if (!unit) continue;
                Simulation::Combat::ChangeDamage(unit->health, friendly ? -m_iStrength : m_iStrength, -1, *state.health);
                report(actor, friendly ? 0xef523425 : 0xb085ed8d, *unit, unit->GetLocation());
            }
        }
    }
    finish(actor, command);
}

// XP2 pending 0x2d840a0
Localization::String HeroAreaDamageHeal::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d840a0: push   r14
    0x2d840a2: push   rbx
    0x2d840a3: push   rax
    0x2d840a4: mov    rbx,rsi
    0x2d840a7: mov    r14,rdi
    0x2d840aa: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d840af: mov    esi,DWORD PTR [rbx+0x24]
    0x2d840b2: mov    rdi,r14
    0x2d840b5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d840ba: mov    rax,r14
    0x2d840bd: add    rsp,0x8
    0x2d840c1: pop    rbx
    0x2d840c2: pop    r14
    0x2d840c4: ret
    0x2d840c5: mov    rbx,rax
    0x2d840c8: mov    rdi,r14
    0x2d840cb: call   1e2f960 <Localization::String::~String()@plt>
    0x2d840d0: mov    rdi,rbx
    0x2d840d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d840a0);
}

// XP2 pending 0x2d840e0
GameCore::Unit::Commands::Request HeroAreaDamageHeal::MakeRequest() {
    /* XP2 assembly
    0x2d840e0: push   r14
    0x2d840e2: push   rbx
    0x2d840e3: push   rax
    0x2d840e4: mov    rbx,rdi
    0x2d840e7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d840ec: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d840f1: mov    rcx,QWORD PTR [rax]
    0x2d840f4: mov    esi,0x2b5d4664
    0x2d840f9: mov    rdi,rax
    0x2d840fc: call   QWORD PTR [rcx+0x90]
    0x2d84102: mov    DWORD PTR [rbx],eax
    0x2d84104: mov    rax,rbx
    0x2d84107: add    rsp,0x8
    0x2d8410b: pop    rbx
    0x2d8410c: pop    r14
    0x2d8410e: ret
    0x2d8410f: mov    r14,rax
    0x2d84112: mov    rdi,rbx
    0x2d84115: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8411a: mov    rdi,r14
    0x2d8411d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d840e0);
}

// Linux XP2 RVA 0x2d84130
HeroAreaDamageHeal::~HeroAreaDamageHeal() = default;

} // namespace GameCore::Unit::Commands
