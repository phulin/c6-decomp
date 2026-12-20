#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84b60
void HeroCreateRandomResource::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d84be0
std::unique_ptr<HeroCreateRandomResource> HeroCreateRandomResource::Create(HeroCommands& state) {
    return std::make_unique<HeroCreateRandomResource>(state);
}

// Linux XP2 RVA 0x2d84c50
HeroCreateRandomResource::HeroCreateRandomResource(HeroCommands& state)
    : HeroBaseHandler(state, 0xdfda903b) {
    Initialize();
}

// Linux XP2 RVA 0x2d84ca0
bool HeroCreateRandomResource::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* plot = current(actor);
    if (!plot) return false;
    const auto& rules = state.resources->build.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.owner != -1) return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_OWNED_PLOT") || preview;
    if (tile.resource != -1) return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_RESOURCE") || preview;
    if (tile.improvement != -1) return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_IMPROVEMENT") || preview;
    for (int i = 0; i < int(rules.defs.resources.size()); ++i)
        if (ResourceIsValidAtTarget(i, *plot)) return true;
    return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_VALID_RESOURCES") || preview;
}

// Linux XP2 RVA 0x2d84f00
bool HeroCreateRandomResource::ResourceIsValidAtTarget(int index, const HeroPlot& plot) const {
    const auto& definitions = state.resources->build.yields.defs.resources;
    if (std::size_t(index) >= definitions.size()) return false;
    const auto& resource = definitions[index];
    return (resource.class_hash == 0xa3fcd07b || resource.class_hash == 0xa9f06a65) &&
           (resource.frequency > 0 || resource.sea_frequency > 0) &&
           state.resources->reveal.CanHaveResource(&plot, index, false, *state.land);
}

// Linux XP2 RVA 0x2d84f80
void HeroCreateRandomResource::Start(Actor& actor, const Command& command) {
    const auto* plot = current(actor);
    if (!plot) return;
    auto& resources = *state.resources;
    const auto& definitions = resources.build.yields.defs.resources;
    auto& game = units().game;
    const auto& economy = resources.build.economy;
    const bool restrict = economy && economy->manager.IsActive();
    GameCore::Utilities::WeightedVector<int, 1> choices;
    for (int i = 0; i < int(definitions.size()); ++i) {
        if (restrict && resources.resource_count.at(i) <= 0) continue;
        if (ResourceIsValidAtTarget(i, *plot)) choices.push_back(i, 90 + game.GetRandNum(20));
    }
    const auto selected = choices.ChooseByWeight(
        [&](std::uint16_t bound, const char*) { return game.GetRandNum(bound); },
        "[HeroCreateRandomResource::Start] Selecting ResourceType by weight");
    if (selected == -1) return;
    resources.SetResourceType(*plot, selected, 1);
    report(actor, 0x869c969e, actor.unit, actor.unit.GetLocation());
    finish(actor, command);
}

// XP2 pending 0x2d85240
GameCore::Unit::Commands::Request HeroCreateRandomResource::MakeRequest() {
    /* XP2 assembly
    0x2d85240: push   r14
    0x2d85242: push   rbx
    0x2d85243: push   rax
    0x2d85244: mov    rbx,rdi
    0x2d85247: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8524c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d85251: mov    rcx,QWORD PTR [rax]
    0x2d85254: mov    esi,0xdfda903b
    0x2d85259: mov    rdi,rax
    0x2d8525c: call   QWORD PTR [rcx+0x90]
    0x2d85262: mov    DWORD PTR [rbx],eax
    0x2d85264: mov    rax,rbx
    0x2d85267: add    rsp,0x8
    0x2d8526b: pop    rbx
    0x2d8526c: pop    r14
    0x2d8526e: ret
    0x2d8526f: mov    r14,rax
    0x2d85272: mov    rdi,rbx
    0x2d85275: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8527a: mov    rdi,r14
    0x2d8527d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d85240);
}

// Linux XP2 RVA 0x2d853a0
HeroCreateRandomResource::~HeroCreateRandomResource() = default;

} // namespace GameCore::Unit::Commands
