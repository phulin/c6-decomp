#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d88ac0
void HeroResourceInspire::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d88b40
std::unique_ptr<HeroResourceInspire> HeroResourceInspire::Create(HeroCommands& state) {
    return std::make_unique<HeroResourceInspire>(state);
}

// Linux XP2 RVA 0x2d88bb0
HeroResourceInspire::HeroResourceInspire(HeroCommands& state)
    : HeroBaseHandler(state, 0x5ea3895f) {
    m_iRewardScience = state.science;
    m_iRewardCulture = state.culture;
    Initialize();
}

// Linux XP2 RVA 0x2d88c40
bool HeroResourceInspire::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* plot = current(actor);
    if (!plot) return false;
    return PlotHasValidTarget(actor, *plot, results) || preview;
}

// Linux XP2 RVA 0x2d88cc0
bool HeroResourceInspire::PlotHasValidTarget(const Actor& actor, const HeroPlot& plot, Values* results) const {
    if (!visible(actor, plot)) return false;
    const auto& rules = state.resources->build.yields;
    const auto& tile = rules.plots.at(plot.index);
    if (tile.resource == -1)
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_LUXURY_OR_BONUS_RESOURCE");
    bool allowed = true;
    if (tile.IsCity(rules.defs)) allowed = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_CITY_CENTER");
    if (std::size_t(tile.resource) >= rules.defs.resources.size()) return false;
    const auto type = rules.defs.resources[tile.resource].class_hash;
    if (type != 0xa3fcd07b && type != 0xa9f06a65)
        allowed = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_LUXURY_OR_BONUS_RESOURCE");
    if (tile.owner != -1) {
        const auto& relations = state.relations;
        const auto& player = relations.player(actor.unit.owner);
        if (player.HasAllied(tile.owner, relations) || player.HasPermanentAlliance(tile.owner, relations))
            allowed = failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_ON_ALLIED_PLOT");
    }
    return allowed;
}

// Linux XP2 RVA 0x2d88f50
void HeroResourceInspire::Start(Actor& actor, const Command& command) {
    const auto* plot = current(actor);
    if (!plot) return;
    auto& build = state.resources->build;
    const auto& tile = build.yields.plots.at(plot->index);
    state.resources->SetResourceType(*plot, -1, 0);
    if (tile.improvement != -1) build.SetImprovementType(plot, -1, -1, -1, false);
    const int owner = actor.unit.owner;
    const int science = GetCurrentScaledValue(owner, m_iRewardScience, true);
    const int culture = GetCurrentScaledValue(owner, m_iRewardCulture, true);
    const auto& types = build.yields.defs.types;
    if (science > 0) grant(actor, types.science, science);
    if (culture > 0) grant(actor, types.culture, culture);
    report(actor, 0x81748a58, actor.unit, actor.unit.GetLocation());
    const auto at = plot->location;
    actor.operations.Send({Simulation::SkipTurn::EventType(0x1f1c4132), 0, at.x, at.y, at});
    if (m_iGrievances > 0 && tile.owner != -1 && tile.owner != owner)
        state.relations.player(tile.owner).ApplyGrievancesFromPlayer(owner, m_iGrievances, state.relations,
            units().game.GetCurrentGameTurn(), "LOC_DIPLO_GRIEVANCE_LOG_HERO_ACTION_TERRITORY");
    HeroBaseHandler::Start(actor, command);
}

// XP2 pending 0x2d892e0
Localization::String HeroResourceInspire::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d892e0: push   rbp
    0x2d892e1: push   r15
    0x2d892e3: push   r14
    0x2d892e5: push   r13
    0x2d892e7: push   r12
    0x2d892e9: push   rbx
    0x2d892ea: push   rax
    0x2d892eb: mov    r14,rcx
    0x2d892ee: mov    ebp,edx
    0x2d892f0: mov    rbx,rsi
    0x2d892f3: mov    r12,rdi
    0x2d892f6: mov    rax,QWORD PTR [rbx]
    0x2d892f9: mov    edx,DWORD PTR [rbx+0x24]
    0x2d892fc: mov    ecx,0x1
    0x2d89301: mov    rdi,rbx
    0x2d89304: mov    esi,ebp
    0x2d89306: call   QWORD PTR [rax+0x50]
    0x2d89309: mov    r13d,eax
    0x2d8930c: mov    rax,QWORD PTR [rbx]
    0x2d8930f: mov    edx,DWORD PTR [rbx+0x28]
    0x2d89312: mov    ecx,0x1
    0x2d89317: mov    rdi,rbx
    0x2d8931a: mov    esi,ebp
    0x2d8931c: call   QWORD PTR [rax+0x50]
    0x2d8931f: mov    r15d,eax
    0x2d89322: mov    rdi,r12
    0x2d89325: mov    rsi,rbx
    0x2d89328: mov    edx,ebp
    0x2d8932a: mov    rcx,r14
    0x2d8932d: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d89332: mov    rdi,r12
    0x2d89335: mov    esi,r13d
    0x2d89338: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8933d: mov    rdi,r12
    0x2d89340: mov    esi,r15d
    0x2d89343: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d89348: mov    rax,r12
    0x2d8934b: add    rsp,0x8
    0x2d8934f: pop    rbx
    0x2d89350: pop    r12
    0x2d89352: pop    r13
    0x2d89354: pop    r14
    0x2d89356: pop    r15
    0x2d89358: pop    rbp
    0x2d89359: ret
    0x2d8935a: mov    rbx,rax
    0x2d8935d: mov    rdi,r12
    0x2d89360: call   1e2f960 <Localization::String::~String()@plt>
    0x2d89365: mov    rdi,rbx
    0x2d89368: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d892e0);
}

// XP2 pending 0x2d89370
GameCore::Unit::Commands::Request HeroResourceInspire::MakeRequest() {
    /* XP2 assembly
    0x2d89370: push   r14
    0x2d89372: push   rbx
    0x2d89373: push   rax
    0x2d89374: mov    rbx,rdi
    0x2d89377: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8937c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d89381: mov    rcx,QWORD PTR [rax]
    0x2d89384: mov    esi,0x5ea3895f
    0x2d89389: mov    rdi,rax
    0x2d8938c: call   QWORD PTR [rcx+0x90]
    0x2d89392: mov    DWORD PTR [rbx],eax
    0x2d89394: mov    rax,rbx
    0x2d89397: add    rsp,0x8
    0x2d8939b: pop    rbx
    0x2d8939c: pop    r14
    0x2d8939e: ret
    0x2d8939f: mov    r14,rax
    0x2d893a2: mov    rdi,rbx
    0x2d893a5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d893aa: mov    rdi,r14
    0x2d893ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d89370);
}

// Linux XP2 RVA 0x2d893c0
HeroResourceInspire::~HeroResourceInspire() = default;

} // namespace GameCore::Unit::Commands
