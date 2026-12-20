#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/RandomEvents/Operations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include <algorithm>
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace Simulation::DisasterDamage {

GameCore::Unit::Instance* Operations::Actor(const GameCore::Unit::Operations::Manager& manager) const {
    auto* unit = damage.lifetime.EditUnit({GameCore::PlayerTypes(manager.context.owner), manager.context.unit_id, GameCore::Player::ComponentID::UNIT});
    if (!unit || &unit->operations != &manager.operations) return nullptr;
    const auto& roster = damage.builder.game.grants.players.at(unit->owner).movement;
    return &roster.units.at(unit->id) == &manager.unit ? unit : nullptr;
}

bool Operations::ForeignTerritory(Id owner, Id plot) const {
    const auto other = damage.builder.yields.plots.at(plot).owner;
    return other != -1 && other != owner && !damage.at_war(owner, other);
}

void Operations::ProduceCarbon(Id owner, Hash operation) const {
    for (const auto& row : operations) {
        if (row.GetTypeHash() != operation) continue;
        auto& game = damage.builder.game.grants.game;
        damage.events.climate.SequesterCarbon(owner, Id(0u - row.GetCO2Production()), game.IsMajor(owner));
        break;
    }
}

} // namespace Simulation::DisasterDamage

namespace GameCore::Unit::Operations::XP3 {
namespace sim = Simulation::SkipTurn;
namespace runtime = Simulation::UnitOperations;

// Linux XP2 RVA 0x2d99400
bool CauseDisaster::Register(runtime::Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d99430
std::unique_ptr<CauseDisaster> CauseDisaster::Create(Rules& rules) {
    return std::unique_ptr<CauseDisaster>(new CauseDisaster(rules));
}

// XP2 pending 0x2d99470
GameCore::UnitOperationTypes CauseDisaster::GetOperationType() {
    /* XP2 assembly
    0x2d99470: push   r14
    0x2d99472: push   rbx
    0x2d99473: push   rax
    0x2d99474: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d99479: mov    rbx,rax
    0x2d9947c: mov    rax,QWORD PTR [rbx]
    0x2d9947f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d99486: call   1f4d350 <GameCore::Unit::Operations::XP3::CauseDisaster::GetOperationHash()@plt>
    0x2d9948b: mov    rdi,rbx
    0x2d9948e: mov    esi,eax
    0x2d99490: mov    rax,r14
    0x2d99493: add    rsp,0x8
    0x2d99497: pop    rbx
    0x2d99498: pop    r14
    0x2d9949a: jmp    rax
    */
    xp2::unimplemented(0x2d99470);
}

// Linux XP2 RVA 0x2d994a0
CauseDisaster::CauseDisaster(Rules& rules)
    : PreviewHandler(std::uint32_t(GetOperationHash())), rules(rules) {}

// Linux XP2 RVA 0x2d994d0
bool CauseDisaster::CanStart(const GameCore::Unit::Operations::Manager& actor, const sim::Operation&,
                             std::optional<Simulation::PlotCoord> location, bool exclusion,
                             runtime::Results* results) const {
    const auto* unit = rules.Actor(actor);
    if (!unit || unit->GetDisasterCharges() <= 0 || !actor.unit.CanMove()) return false;
    const auto& damage = rules.damage;
    const auto* type = unit->GetDefinition(damage.builder.game.grants);
    if (!type) return false;
    const auto row = std::ranges::find(rules.units, type->hash, &GameCore::Definition::Unit_XP2::GetTypeHash);
    if (row == rules.units.end() || !row->IsCanCauseDisasters()) return false;
    if (exclusion) return true;
    const auto* plot = damage.builder.yields.map.GetPlot(location.value_or(unit->GetLocation()));
    if (!plot) return false;
    using Reason = runtime::Results::Report::Reason;
    if (results && rules.ForeignTerritory(unit->owner, plot->index))
        results->reports[0x87150719].push_back({Reason::foreign_disaster});
    const bool possible = damage.IsPossibleToTriggerEventForTile(unit->owner, plot->index);
    if (!possible && results) results->reports[0x87150719].push_back({Reason::no_disaster});
    return possible;
}

// Linux XP2 RVA 0x2d996b0
void CauseDisaster::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, sim::StartData&) const {
    auto* unit = rules.Actor(actor);
    if (!unit) return;
    auto& damage = rules.damage;
    const auto* plot = damage.builder.yields.map.GetPlot(unit->GetLocation());
    if (!plot) return;
    auto choices = damage.GetPossibleTriggerableEventsForTile(unit->owner, plot->index);
    if (choices.empty()) return; // Guard a stale request before indexing the list.
    auto event = ChooseEvent(choices);
    event.plot = plot->index;
    actor.Send({sim::EventType::started, hash, 0});
    auto& game = damage.builder.game.grants.game;
    damage.events.ApplyEvent(damage.world, event, game.GetCurrentGameTurn(), game.gameplay);
    unit->ChangeDisasterCharges(-1, &actor.effects);
    rules.ProduceCarbon(unit->owner, hash);
    if (unit->GetDisasterCharges() > 0) damage.lifetime.FinishMoves(*unit);
    else {
        actor.Send({sim::EventType(0xc1300ee7), 0, 0});
        damage.builder.game.DelayedDestroy(unit);
    }
}

// Linux XP2 RVA 0x2d998d0
Simulation::World::PossibleEvent& CauseDisaster::ChooseEvent(std::vector<Simulation::World::PossibleEvent>& choices) const {
    auto& game = rules.damage.builder.game.grants.game;
    return choices[game.GetRandNum(std::uint16_t(choices.size()))];
}

// XP2 pending 0x2d99910
bool CauseDisaster::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2d99910: push   r15
    0x2d99912: push   r14
    0x2d99914: push   rbx
    0x2d99915: sub    rsp,0x20
    0x2d99919: mov    r14,rsi
    0x2d9991c: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d99921: mov    rcx,QWORD PTR [rax]
    0x2d99924: mov    esi,0xa92585ad
    0x2d99929: mov    rdi,rax
    0x2d9992c: call   QWORD PTR [rcx+0x98]
    0x2d99932: mov    rbx,rax
    0x2d99935: test   rbx,rbx
    0x2d99938: je     2d99997
    0x2d9993a: mov    rdi,rbx
    0x2d9993d: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2d99942: mov    DWORD PTR [r14],eax
    0x2d99945: mov    rax,QWORD PTR [rbx]
    0x2d99948: mov    r15,rsp
    0x2d9994b: mov    rdi,r15
    0x2d9994e: mov    rsi,rbx
    0x2d99951: call   QWORD PTR [rax+0x80]
    0x2d99957: mov    rax,QWORD PTR [rsp]
    0x2d9995b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d99960: xorps  xmm0,xmm0
    0x2d99963: movaps XMMWORD PTR [rsp],xmm0
    0x2d99967: mov    rdx,QWORD PTR [r14+0x8]
    0x2d9996b: mov    QWORD PTR [rsp+0x10],rdx
    0x2d99970: mov    QWORD PTR [r14+0x8],rax
    0x2d99974: mov    rax,QWORD PTR [r14+0x10]
    0x2d99978: mov    QWORD PTR [rsp+0x18],rax
    0x2d9997d: mov    QWORD PTR [r14+0x10],rcx
    0x2d99981: lea    rdi,[rsp+0x10]
    0x2d99986: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9998b: mov    rdi,r15
    0x2d9998e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d99993: mov    al,0x1
    0x2d99995: jmp    2d99999
    0x2d99997: xor    eax,eax
    0x2d99999: add    rsp,0x20
    0x2d9999d: pop    rbx
    0x2d9999e: pop    r14
    0x2d999a0: pop    r15
    0x2d999a2: ret
    */
    xp2::unimplemented(0x2d99910);
}

// Linux XP2 RVA 0x2d999b0
GameCore::Unit::Operations::Types::TypeHash CauseDisaster::GetOperationHash() {
    return Types::TypeHash::CAUSE_DISASTER;
}

// Linux XP2 RVA 0x2d99a40
CauseDisaster::~CauseDisaster() = default;

} // namespace GameCore::Unit::Operations::XP3
