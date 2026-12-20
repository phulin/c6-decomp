#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Experience.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "Simulation/Combat/WMDTargets.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db93b0
bool WMDStrike::Register(Simulation::UnitOperations::Registry& registry, Combat::Manager& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db93e0
std::unique_ptr<WMDStrike> WMDStrike::Create(Combat::Manager& world) {
    return std::make_unique<WMDStrike>(world);
}

// Linux XP2 RVA 0x2db9e00
GameCore::Unit::Operations::Types::TypeHash WMDStrike::GetOperationHash() {
    return Types::TypeHash::WMD_STRIKE;
}

// Linux XP2 RVA 0x2db95c0
WMDStrike::WMDStrike(Combat::Manager& state)
    : PreviewHandler(unsigned(GetOperationHash())), world(state) {}

// Linux XP2 RVA 0x2db9f70
WMDStrike::~WMDStrike() = default;

// Linux XP2 RVA 0x2db96a0
bool WMDStrike::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& order,
                         std::optional<PlotCoord>, bool exclusion, Simulation::UnitOperations::Results* results) const {
    const auto& actor = world.actor(manager.unit);
    const auto& unit = actor.xp.state.unit;
    if (!unit.IsCombat() || !world.CanUseWMD(actor, nullptr)) return false;
    if (exclusion) return true;
    const auto* p = GetParameters(order.parameters.get());
    if (!p || p->eWMDType == WMDTypes(-1)) return false;
    const auto owner = PlayerTypes(unit.GetOwner());
    if (owner == PlayerTypes(-1)) return false;
    using Reason = Simulation::UnitOperations::Results::Report::Reason;
    const auto& player = Context::Globals::GetPlayer(owner);
    if (!player.m_pkWMDs || player.GetWMDs().GetWeaponCount(p->eWMDType) <= 0) {
        if (results) results->reports[0x87150719].push_back({Reason::no_warheads});
        return false;
    }
    if (!world.CanDeployWMD(&actor, 0, nullptr)) {
        if (results) results->reports[0x87150719].push_back({Reason::too_damaged});
        return false;
    }
    const auto* map = Context::Globals::GetMap();
    const auto* weapon = Definitions::GetWMDDefinitions().At(unsigned(p->eWMDType));
    if (!map || !weapon) return false;
    const int range = manager.unit.GetDomain() == 1 ? actor.GetRange() : weapon->GetICBMStrikeRange();
    const Simulation::Combat::WMDTargets targets{*map, owner, p->eWMDType, unit.GetLocation(),
                                                range, weapon->GetBlastRadius()};
    if (p->target.IsValid()) return targets.Allowed(p->target);
    if (!results) return true;
    std::vector<unsigned> plots;
    if (!targets.Collect(plots)) return false;
    results->arrays[0x7341ab55] = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x2db95f0
bool WMDStrike::Update(Manager& manager, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    const auto* p = GetParameters(node.parameters.get());
    if (!p) return false;
    // Resolution can remove this node from the operation queue.
    const auto weapon = p->eWMDType;
    const auto target = p->target;
    auto& unit = world.actor(manager.unit).xp.state.unit;
    world.WMDStrikeInto(&unit, target, weapon);
    data.done = true;
    world.sight.units.game.GetSignals().unit_wmd_strike.Emit(&unit, world.sight.tiles.map.GetPlot(target), int(weapon));
    return false;
}

// Linux XP2 RVA 0x2db9bc0
std::shared_ptr<Simulation::SkipTurn::Parameters> WMDStrike::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// Linux XP2 RVA 0x2db9f90
WMDStrike::ClassParameters* WMDStrike::EditParameters(Simulation::SkipTurn::Parameters* p) const {
    return dynamic_cast<ClassParameters*>(p);
}

// Linux XP2 RVA 0x2db9fa0
const WMDStrike::ClassParameters* WMDStrike::GetParameters(const Simulation::SkipTurn::Parameters* p) const {
    return dynamic_cast<const ClassParameters*>(p);
}

// Linux XP2 RVA 0x2db9eb0
WMDStrike::ClassParameters::ClassParameters() : eWMDType{} {}

// Linux XP2 RVA 0x2db9f50
WMDStrike::ClassParameters::~ClassParameters() = default;

// Linux XP2 RVA 0x2db9450
bool WMDStrike::ClassParameters::Write(Serialization::OStream& out) const {
    WriteStream(out.bytes);
    return true;
}

// Linux XP2 RVA 0x2db94a0
bool WMDStrike::ClassParameters::Read(Serialization::IStream& in) {
    ReadStream(in.bytes);
    return true;
}

void WMDStrike::ClassParameters::WriteStream(std::ostream& out) const {
    namespace wire = Simulation::MessageStream;
    wire::Write(out, 1);
    wire::Write(out, modifiers);
    Serialization::WriteIndexToHash(out, unsigned(eWMDType), Definitions::GetWMDDefinitions());
    wire::Write(out, target);
}

void WMDStrike::ClassParameters::ReadStream(std::istream& in) {
    namespace wire = Simulation::MessageStream;
    int version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    eWMDType = WMDTypes(Serialization::ReadHashToIndex(in, Definitions::GetWMDDefinitions()));
    wire::Read(in, target);
}

// Linux XP2 RVA 0x2db94f0
bool WMDStrike::ClassParameters::Read(const ::Data::TypedVariantMap& fields) {
    Simulation::UnitOperations::Arguments args;
    for (unsigned key : {0xdc096efau, 0x53777b05u, 0x4a6c4a44u})
        if (const auto* field = fields.FindVariant(key)) args[key] = field->AsInt();
    return Read(args);
}

bool WMDStrike::ClassParameters::Read(const Simulation::UnitOperations::Arguments& args) {
    const auto it = args.find(0xdc096efa);
    eWMDType = it == args.end() ? WMDTypes(-1) : GameCore::Types::GetIndex(WMDTypes(it->second));
    SharedParameters::SingleLocation::Read(args, 0x53777b05, 0x4a6c4a44, target);
    return true;
}

// XP2 pending 0x2db9420
GameCore::UnitOperationTypes WMDStrike::GetOperationType() {
    /* XP2 assembly
    0x2db9420: push   r14
    0x2db9422: push   rbx
    0x2db9423: push   rax
    0x2db9424: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2db9429: mov    rbx,rax
    0x2db942c: mov    rax,QWORD PTR [rbx]
    0x2db942f: mov    r14,QWORD PTR [rax+0xa0]
    0x2db9436: call   1ec8600 <GameCore::Unit::Operations::WMDStrike::GetOperationHash()@plt>
    0x2db943b: mov    rdi,rbx
    0x2db943e: mov    esi,eax
    0x2db9440: mov    rax,r14
    0x2db9443: add    rsp,0x8
    0x2db9447: pop    rbx
    0x2db9448: pop    r14
    0x2db944a: jmp    rax
    */
    xp2::unimplemented(0x2db9420);
}

// XP2 pending 0x2db9ad0
bool WMDStrike::MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2db9ad0: push   rbp
    0x2db9ad1: push   r15
    0x2db9ad3: push   r14
    0x2db9ad5: push   r13
    0x2db9ad7: push   r12
    0x2db9ad9: push   rbx
    0x2db9ada: sub    rsp,0x28
    0x2db9ade: mov    r13,rdx
    0x2db9ae1: mov    r15,rsi
    0x2db9ae4: mov    r14d,edi
    0x2db9ae7: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2db9aec: mov    rbp,rax
    0x2db9aef: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9af3: mov    rbx,QWORD PTR [rax+0x98]
    0x2db9afa: call   1ec8600 <GameCore::Unit::Operations::WMDStrike::GetOperationHash()@plt>
    0x2db9aff: mov    rdi,rbp
    0x2db9b02: mov    esi,eax
    0x2db9b04: call   rbx
    0x2db9b06: mov    rbp,rax
    0x2db9b09: test   rbp,rbp
    0x2db9b0c: je     2db9ba3
    0x2db9b12: mov    rdi,rbp
    0x2db9b15: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2db9b1a: mov    DWORD PTR [r13+0x0],eax
    0x2db9b1e: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b22: mov    r12,rsp
    0x2db9b25: mov    rdi,r12
    0x2db9b28: mov    rsi,rbp
    0x2db9b2b: call   QWORD PTR [rax+0x80]
    0x2db9b31: mov    rax,QWORD PTR [rsp]
    0x2db9b35: mov    rcx,QWORD PTR [rsp+0x8]
    0x2db9b3a: xorps  xmm0,xmm0
    0x2db9b3d: movaps XMMWORD PTR [rsp],xmm0
    0x2db9b41: mov    rdx,QWORD PTR [r13+0x8]
    0x2db9b45: mov    QWORD PTR [rsp+0x18],rdx
    0x2db9b4a: mov    QWORD PTR [r13+0x8],rax
    0x2db9b4e: mov    rax,QWORD PTR [r13+0x10]
    0x2db9b52: mov    QWORD PTR [rsp+0x20],rax
    0x2db9b57: mov    QWORD PTR [r13+0x10],rcx
    0x2db9b5b: lea    rdi,[rsp+0x18]
    0x2db9b60: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2db9b65: mov    rdi,r12
    0x2db9b68: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2db9b6d: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b71: mov    rsi,QWORD PTR [r13+0x8]
    0x2db9b75: mov    rdi,rbp
    0x2db9b78: call   QWORD PTR [rax+0x88]
    0x2db9b7e: lea    rdi,[rax+0xc]
    0x2db9b82: mov    rsi,r15
    0x2db9b85: call   1eb8300 <GameCore::SharedParameters::Location0::SetAsLocation0(GameCore::PlotCoord const&)@plt>
    0x2db9b8a: mov    rax,QWORD PTR [rbp+0x0]
    0x2db9b8e: mov    rsi,QWORD PTR [r13+0x8]
    0x2db9b92: mov    rdi,rbp
    0x2db9b95: call   QWORD PTR [rax+0x88]
    0x2db9b9b: mov    DWORD PTR [rax+0x14],r14d
    0x2db9b9f: mov    al,0x1
    0x2db9ba1: jmp    2db9ba5
    0x2db9ba3: xor    eax,eax
    0x2db9ba5: add    rsp,0x28
    0x2db9ba9: pop    rbx
    0x2db9baa: pop    r12
    0x2db9bac: pop    r13
    0x2db9bae: pop    r14
    0x2db9bb0: pop    r15
    0x2db9bb2: pop    rbp
    0x2db9bb3: ret
    */
    xp2::unimplemented(0x2db9ad0);
}

// XP2 pending 0x2db9550
std::string WMDStrike::ClassParameters::toString() const {
    /* XP2 assembly
    0x2db9550: push   rbp
    0x2db9551: push   r14
    0x2db9553: push   rbx
    0x2db9554: sub    rsp,0x10
    0x2db9558: mov    rbx,rsi
    0x2db955b: mov    r14,rdi
    0x2db955e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2db9563: mov    esi,0x80
    0x2db9568: mov    rdi,r14
    0x2db956b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2db9570: mov    ebp,DWORD PTR [rbx+0x14]
    0x2db9573: mov    edi,ebp
    0x2db9575: call   1f45850 <GameCore::Types::GetName(GameCore::WMDTypes)@plt>
    0x2db957a: mov    rcx,rax
    0x2db957d: mov    eax,DWORD PTR [rbx+0x8]
    0x2db9580: mov    r8d,DWORD PTR [rbx+0xc]
    0x2db9584: mov    r9d,DWORD PTR [rbx+0x10]
    0x2db9588: mov    DWORD PTR [rsp],eax
    0x2db958b: lea    rsi,[rip+0x1df6b8]        # 2f98c4a <typeinfo name for GameCore::Unit::Operations::Upgrade+0x8a>
    0x2db9592: xor    eax,eax
    0x2db9594: mov    rdi,r14
    0x2db9597: mov    edx,ebp
    0x2db9599: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2db959e: mov    rax,r14
    0x2db95a1: add    rsp,0x10
    0x2db95a5: pop    rbx
    0x2db95a6: pop    r14
    0x2db95a8: pop    rbp
    0x2db95a9: ret
    0x2db95aa: mov    rbx,rax
    0x2db95ad: mov    rdi,r14
    0x2db95b0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2db95b5: mov    rdi,rbx
    0x2db95b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db9550);
}

} // namespace GameCore::Unit::Operations
