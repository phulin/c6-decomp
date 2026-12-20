#include "GameCore/Game/RandomEvents/Operations.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations::XP3 {
namespace sim = Simulation::SkipTurn;
namespace runtime = Simulation::UnitOperations;

// Linux XP2 RVA 0x2dab700
bool SacrificeUnit::Register(runtime::Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dab730
std::unique_ptr<SacrificeUnit> SacrificeUnit::Create(Rules& rules) {
    return std::unique_ptr<SacrificeUnit>(new SacrificeUnit(rules));
}

// XP2 pending 0x2dab770
GameCore::UnitOperationTypes SacrificeUnit::GetOperationType() {
    /* XP2 assembly
    0x2dab770: push   r14
    0x2dab772: push   rbx
    0x2dab773: push   rax
    0x2dab774: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dab779: mov    rbx,rax
    0x2dab77c: mov    rax,QWORD PTR [rbx]
    0x2dab77f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dab786: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dab78b: mov    rdi,rbx
    0x2dab78e: mov    esi,eax
    0x2dab790: mov    rax,r14
    0x2dab793: add    rsp,0x8
    0x2dab797: pop    rbx
    0x2dab798: pop    r14
    0x2dab79a: jmp    rax
    */
    xp2::unimplemented(0x2dab770);
}

// Linux XP2 RVA 0x2dab7a0
SacrificeUnit::SacrificeUnit(Rules& rules)
    : PreviewHandler(std::uint32_t(GetOperationHash())), rules(rules) {}

namespace {

bool can_sacrifice(const Simulation::Initialization::StartingGrants& grants,
                   const GameCore::Unit::Instance& actor,
                   const GameCore::Unit::Instance* target) {
    return target && target->GetOwner() == actor.GetOwner() && target->health.GetCombat(true) != 0 &&
           Simulation::Harvest::GetFormationClass(grants, *target) == 0;
}

} // namespace

// Linux XP2 RVA 0x2dab7d0
bool SacrificeUnit::CanStart(const GameCore::Unit::Operations::Manager& actor, const sim::Operation& request,
                             std::optional<Simulation::PlotCoord>, bool exclusion, runtime::Results* results) const {
    if (!actor.unit.CanMove()) return false;
    const auto* unit = rules.Actor(actor);
    if (!unit || !unit->GetLocation().IsValid()) return false;
    const auto& map = rules.damage.builder.yields.map;
    const auto origin = unit->GetLocation();
    if (exclusion) return true;
    const auto* parameters = GetParameters(request.parameters.get());
    const auto target = parameters ? parameters->AsLocation() : Simulation::PlotCoord::Default();
    if (target.IsValid())
        return map.GetPlotDistance(origin, target) <= 1 && IsValidTile(target, *unit);
    if (!results) return true;
    auto& plots = results->arrays[0x7341ab55];
    plots.clear();
    const auto collect = [&](Simulation::PlotCoord tile) {
        if (IsValidTile(tile, *unit)) plots.push_back(map.GetPlotIndex(tile));
    };
    collect(origin);
    // Linux XP2 RVA 0x2dac170
    map.IterateRing(origin, 1, [this, unit, &plots](const GameCore::Map::IInstance::Plot* plot) {
        if (plot && IsValidTile(plot->location, *unit)) plots.push_back(plot->index);
    });
    results->arrays[0x257d8b5f].assign(plots.size(), 0x34fec04d);
    if (plots.empty())
        results->reports[0x87150719].push_back({runtime::Results::Report::Reason::no_sacrifice});
    return !plots.empty();
}

// Linux XP2 RVA 0x2dabb40
bool SacrificeUnit::IsValidTile(Simulation::PlotCoord tile, const GameCore::Unit::Instance& unit) const {
    const auto& damage = rules.damage;
    const auto* plot = damage.builder.yields.map.GetPlot(tile);
    if (!plot || !rules.features.IsTileEruptionSusceptible(plot->index)) return false;
    const auto& grants = damage.builder.game.grants;
    for (auto key : grants.occupants.GetUnits(tile, unit.GetLocationLayer(grants.occupants)))
        if (can_sacrifice(grants, unit, damage.lifetime.EditUnit(key))) return true;
    return false;
}

// Linux XP2 RVA 0x2dabc80
void SacrificeUnit::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node, sim::StartData& data) const {
    data.remove = true;
    auto* unit = rules.Actor(actor);
    if (!unit) return;
    auto& damage = rules.damage;
    auto& grants = damage.builder.game.grants;
    const auto* parameters = GetParameters(node.parameters.get());
    const auto tile = parameters ? parameters->AsLocation() : Simulation::PlotCoord::Default();
    if (!damage.builder.yields.map.GetPlot(tile)) return;
    const auto& keys = grants.occupants.GetUnits(tile, unit->GetLocationLayer(grants.occupants));
    // DelayedDestroy removes the victim from the live container during traversal.
    for (auto key : std::vector(keys.begin(), keys.end())) {
        auto* target = damage.lifetime.EditUnit(key);
        if (!can_sacrifice(grants, *unit, target)) continue;
        grants.game.GetSignals().unit_sacrificed.Emit(target, unit);
        actor.effects.Send(target->owner, target->id, {sim::EventType(0xee3a2c37), 0, {}, {}, target->GetLocation()});
        actor.effects.Send(target->owner, target->id, {sim::EventType(0xc1300ee7), 0, 0});
        damage.builder.game.DelayedDestroy(target);
        damage.lifetime.FinishMoves(*unit);
        rules.ProduceCarbon(unit->owner, hash);
    }
}

// XP2 pending 0x2dabe90
GameCore::Unit::Operations::Request SacrificeUnit::MakeRequest() {
    /* XP2 assembly
    0x2dabe90: push   rbx
    0x2dabe91: mov    rbx,rdi
    0x2dabe94: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x2dabe99: mov    rdi,rbx
    0x2dabe9c: mov    esi,eax
    0x2dabe9e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2dabea3: mov    rax,rbx
    0x2dabea6: pop    rbx
    0x2dabea7: ret
    */
    xp2::unimplemented(0x2dabe90);
}

// XP2 pending 0x2dabeb0
bool SacrificeUnit::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2dabeb0: push   r15
    0x2dabeb2: push   r14
    0x2dabeb4: push   rbx
    0x2dabeb5: sub    rsp,0x20
    0x2dabeb9: mov    r14,rsi
    0x2dabebc: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dabec1: mov    rcx,QWORD PTR [rax]
    0x2dabec4: mov    esi,0x6e290af6
    0x2dabec9: mov    rdi,rax
    0x2dabecc: call   QWORD PTR [rcx+0x98]
    0x2dabed2: mov    rbx,rax
    0x2dabed5: test   rbx,rbx
    0x2dabed8: je     2dabf37
    0x2dabeda: mov    rdi,rbx
    0x2dabedd: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2dabee2: mov    DWORD PTR [r14],eax
    0x2dabee5: mov    rax,QWORD PTR [rbx]
    0x2dabee8: mov    r15,rsp
    0x2dabeeb: mov    rdi,r15
    0x2dabeee: mov    rsi,rbx
    0x2dabef1: call   QWORD PTR [rax+0x80]
    0x2dabef7: mov    rax,QWORD PTR [rsp]
    0x2dabefb: mov    rcx,QWORD PTR [rsp+0x8]
    0x2dabf00: xorps  xmm0,xmm0
    0x2dabf03: movaps XMMWORD PTR [rsp],xmm0
    0x2dabf07: mov    rdx,QWORD PTR [r14+0x8]
    0x2dabf0b: mov    QWORD PTR [rsp+0x10],rdx
    0x2dabf10: mov    QWORD PTR [r14+0x8],rax
    0x2dabf14: mov    rax,QWORD PTR [r14+0x10]
    0x2dabf18: mov    QWORD PTR [rsp+0x18],rax
    0x2dabf1d: mov    QWORD PTR [r14+0x10],rcx
    0x2dabf21: lea    rdi,[rsp+0x10]
    0x2dabf26: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabf2b: mov    rdi,r15
    0x2dabf2e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabf33: mov    al,0x1
    0x2dabf35: jmp    2dabf39
    0x2dabf37: xor    eax,eax
    0x2dabf39: add    rsp,0x20
    0x2dabf3d: pop    rbx
    0x2dabf3e: pop    r14
    0x2dabf40: pop    r15
    0x2dabf42: ret
    */
    xp2::unimplemented(0x2dabeb0);
}

// XP2 pending 0x2dabf50
bool SacrificeUnit::MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2dabf50: push   r15
    0x2dabf52: push   r14
    0x2dabf54: push   r12
    0x2dabf56: push   rbx
    0x2dabf57: sub    rsp,0x28
    0x2dabf5b: mov    r15,rsi
    0x2dabf5e: mov    r14,rdi
    0x2dabf61: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dabf66: mov    rbx,rax
    0x2dabf69: mov    rax,QWORD PTR [rbx]
    0x2dabf6c: mov    r12,QWORD PTR [rax+0x98]
    0x2dabf73: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dabf78: mov    rdi,rbx
    0x2dabf7b: mov    esi,eax
    0x2dabf7d: call   r12
    0x2dabf80: mov    rbx,rax
    0x2dabf83: test   rbx,rbx
    0x2dabf86: je     2dabffe
    0x2dabf88: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x2dabf8d: mov    DWORD PTR [r15],eax
    0x2dabf90: mov    rax,QWORD PTR [rbx]
    0x2dabf93: mov    r12,rsp
    0x2dabf96: mov    rdi,r12
    0x2dabf99: mov    rsi,rbx
    0x2dabf9c: call   QWORD PTR [rax+0x80]
    0x2dabfa2: mov    rax,QWORD PTR [rsp]
    0x2dabfa6: mov    rcx,QWORD PTR [rsp+0x8]
    0x2dabfab: xorps  xmm0,xmm0
    0x2dabfae: movaps XMMWORD PTR [rsp],xmm0
    0x2dabfb2: mov    rdx,QWORD PTR [r15+0x8]
    0x2dabfb6: mov    QWORD PTR [rsp+0x18],rdx
    0x2dabfbb: mov    QWORD PTR [r15+0x8],rax
    0x2dabfbf: mov    rax,QWORD PTR [r15+0x10]
    0x2dabfc3: mov    QWORD PTR [rsp+0x20],rax
    0x2dabfc8: mov    QWORD PTR [r15+0x10],rcx
    0x2dabfcc: lea    rdi,[rsp+0x18]
    0x2dabfd1: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabfd6: mov    rdi,r12
    0x2dabfd9: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabfde: mov    rax,QWORD PTR [rbx]
    0x2dabfe1: mov    rsi,QWORD PTR [r15+0x8]
    0x2dabfe5: mov    rdi,rbx
    0x2dabfe8: call   QWORD PTR [rax+0x88]
    0x2dabfee: lea    rdi,[rax+0xc]
    0x2dabff2: mov    rsi,r14
    0x2dabff5: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2dabffa: mov    al,0x1
    0x2dabffc: jmp    2dac000
    0x2dabffe: xor    eax,eax
    0x2dac000: add    rsp,0x28
    0x2dac004: pop    rbx
    0x2dac005: pop    r12
    0x2dac007: pop    r14
    0x2dac009: pop    r15
    0x2dac00b: ret
    */
    xp2::unimplemented(0x2dabf50);
}

// Linux XP2 RVA 0x2dac010
std::shared_ptr<sim::Parameters> SacrificeUnit::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2dac1d0
GameCore::Unit::Operations::Types::TypeHash SacrificeUnit::GetOperationHash() {
    return Types::TypeHash::SOOTHSAYER_SACRIFICE;
}

// Linux XP2 RVA 0x2dac380
SacrificeUnit::~SacrificeUnit() = default;

// Linux XP2 RVA 0x2dac3a0
GameCore::SharedParameters::SingleLocation* SacrificeUnit::EditParameters(sim::Parameters* parameters) const {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2dac3b0
const GameCore::SharedParameters::SingleLocation* SacrificeUnit::GetParameters(const sim::Parameters* parameters) const {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

} // namespace GameCore::Unit::Operations::XP3
