#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85800
void HeroDestroyDevelopment::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d85880
std::unique_ptr<HeroDestroyDevelopment> HeroDestroyDevelopment::Create(HeroCommands& state) {
    return std::make_unique<HeroDestroyDevelopment>(state);
}

// Linux XP2 RVA 0x2d858f0
HeroDestroyDevelopment::HeroDestroyDevelopment(HeroCommands& state)
    : HeroBaseHandler(state, 0x55fbb654) {
    Initialize();
}

// Linux XP2 RVA 0x2d85940
bool HeroDestroyDevelopment::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* plot = current(actor);
    if (!plot) return false;
    const auto& cities = state.manager.world->cities;
    const auto& tile = cities.plots.at(plot->index);
    if (tile.owner == -1 || !state.relations.IsAtWar(actor.unit.owner, tile.owner))
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS") || preview;
    if (tile.district == -1)
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_DISTRICT") || preview;
    const auto* record = city(*plot);
    const auto* districts = record ? record->queue.effects.districts : nullptr;
    const auto* district = districts ? districts->GetDistrictAt(plot->index) : nullptr;
    if (!district) return false;
    bool legal = true;
    if (Simulation::Harvest::IsCityCenter(record, *district, *units().game.map))
        legal = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_CITY_CENTER");
    if (district->IsPillaged())
        legal = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_DISTRICT_PILLAGED");
    if (cities.yield_rules->plots.at(plot->index).GetWonderType() != -1)
        legal = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_WONDER");
    return legal || preview;
}

// Linux XP2 RVA 0x2d85c00
void HeroDestroyDevelopment::Start(Actor& actor, const Command& command) {
    const auto* plot = current(actor);
    auto* record = plot ? city(*plot) : nullptr;
    if (!record || !record->queue.effects.districts) return;
    auto& districts = *record->queue.effects.districts;
    const auto* district = districts.GetDistrictAt(plot->index);
    if (!district) return;
    std::vector<int> buildings;
    record->EditBuildings().GetBuildingsAtLocation(plot->index, buildings);
    for (int type : buildings) record->EditBuildings().RemoveBuilding(type, {}, &record->queue);
    districts.SetPillaged(district->GetType(), plot->location, true, actor.unit.owner, -1, record->queue);
    finish(actor, command, 0x4d091d3d);
}

// XP2 pending 0x2d85e20
GameCore::Unit::Commands::Request HeroDestroyDevelopment::MakeRequest() {
    /* XP2 assembly
    0x2d85e20: push   r14
    0x2d85e22: push   rbx
    0x2d85e23: push   rax
    0x2d85e24: mov    rbx,rdi
    0x2d85e27: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d85e2c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d85e31: mov    rcx,QWORD PTR [rax]
    0x2d85e34: mov    esi,0x55fbb654
    0x2d85e39: mov    rdi,rax
    0x2d85e3c: call   QWORD PTR [rcx+0x90]
    0x2d85e42: mov    DWORD PTR [rbx],eax
    0x2d85e44: mov    rax,rbx
    0x2d85e47: add    rsp,0x8
    0x2d85e4b: pop    rbx
    0x2d85e4c: pop    r14
    0x2d85e4e: ret
    0x2d85e4f: mov    r14,rax
    0x2d85e52: mov    rdi,rbx
    0x2d85e55: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d85e5a: mov    rdi,r14
    0x2d85e5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d85e20);
}

// Linux XP2 RVA 0x2d85e70
HeroDestroyDevelopment::~HeroDestroyDevelopment() = default;

} // namespace GameCore::Unit::Commands
