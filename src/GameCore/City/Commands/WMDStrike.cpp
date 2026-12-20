#include "GameCore/City/Commands/WMDStrike.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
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
#include "GameCore/Definition/Improvement.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace Simulation::Combat {

bool WMDTargets::Allowed(PlotCoord target) const {
    const int distance = map.grid.GetPlotDistance(source, target);
    if (distance > range || distance <= radius) return false;
    const auto* tile = map.grid.GetPlot(target);
    const auto& vision = map.GetPlayerVisibility(int(owner));
    if (!tile || !vision.IsRevealed(tile->GetLocation())) return false;
    return StrengthRules{}.CanWMDStrikePlot(GameCore::PlayerTypes(vision.GetPlayerID()),
                                           weapon, map.BorrowPlot(tile->index));
}

bool WMDTargets::Collect(std::vector<unsigned>& out) const {
    if (range <= radius) return false;
    std::vector<unsigned> plots;
    const auto& vision = map.GetPlayerVisibility(int(owner));
    // Linux XP2 RVA 0x281fb00 0x2db9d40
    const auto visit = [&](const GameCore::Map::IInstance::Plot* plot) {
        const auto location = plot->GetLocation();
        if (!vision.IsRevealed(location)) return;
        const int distance = map.grid.GetPlotDistance(source, location);
        if (distance > range || distance <= radius) return;
        if (StrengthRules{}.CanWMDStrikePlot(GameCore::PlayerTypes(vision.GetPlayerID()),
                                             weapon, map.BorrowPlot(plot->index)))
            plots.push_back(plot->index);
    };
    map.grid.IterateNeighbors(source, range, visit);
    if (plots.empty()) return false;
    out = std::move(plots);
    return true;
}

} // namespace Simulation::Combat

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281f180
void WMDStrike::Register(Manager& manager) {
    manager.Register(Create());
}

// Linux XP2 RVA 0x281f1b0
std::unique_ptr<WMDStrike> WMDStrike::Create() {
    return std::make_unique<WMDStrike>();
}

// Linux XP2 RVA 0x281f1f0
WMDStrike::WMDStrike() {
    hash = Simulation::CityCommand::wmd_strike;
}

// Linux XP2 RVA 0x281fdb0
WMDStrike::~WMDStrike() = default;

bool WMDStrike::Supported() const { return true; }

// Linux XP2 RVA 0x281f3d0
bool WMDStrike::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& order,
                         bool exclusion, Simulation::CityCommandResults* results) const {
    const auto* strike = std::get_if<Simulation::CityCommand::Strike>(&order.parameters);
    if (!manager.context || !strike) return false;
    const auto owner = PlayerTypes(manager.context->city.key.owner);
    const auto* map = Context::Globals::GetMap();
    if (owner == PlayerTypes(-1) || !map) return false;
    const auto* tile = map->grid.GetPlot(strike->source);
    if (!tile) return false;
    const auto* plot = map->BorrowPlot(tile->index);
    const auto improvement = plot->GetImprovementType();
    if (improvement == ImprovementTypes(-1) || plot->IsImprovementPillaged()) return false;
    const auto* row = Definitions::GetImprovementDefinitions().At(unsigned(improvement));
    if (row && !row->GetWeaponSlots()) return false;
    if (exclusion) return true;
    if (strike->weapon == WMDTypes(-1)) return false;
    const auto& player = Context::Globals::GetPlayer(owner);
    if (!player.m_pkWMDs || player.GetWMDs().GetWeaponCount(strike->weapon) <= 0) {
        if (results) results->no_warheads = true;
        return false;
    }
    const auto* weapon = Definitions::GetWMDDefinitions().At(unsigned(strike->weapon));
    if (!weapon) return false;
    const Simulation::Combat::WMDTargets targets{*map, owner, strike->weapon, strike->source,
        weapon->GetICBMStrikeRange(), weapon->GetBlastRadius()};
    if (strike->target.IsValid()) return targets.Allowed(strike->target);
    return results && targets.Collect(results->plots);
}

// Linux XP2 RVA 0x281f7b0
bool WMDStrike::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& order) const {
    const auto* strike = std::get_if<Simulation::CityCommand::Strike>(&order.parameters);
    const auto* ctx = manager.context;
    if (!ctx || !ctx->combat || !strike || !strike->source.IsValid() || !strike->target.IsValid() ||
        strike->weapon == WMDTypes(-1)) return false;
    const auto site = ctx->combat->launch_sites.find(ctx->city_district);
    if (site == ctx->combat->launch_sites.end() || !site->second || !site->second->strike ||
        &site->second->strike->city != &ctx->city) return false;
    ctx->combat->WMDStrikeInto(ctx->city_district, strike->source, strike->target, strike->weapon);
    ctx->BaseStart(hash);
    ctx->combat->sight.units.game.GetSignals().city_wmd_strike.Emit(
        &ctx->city, ctx->combat->sight.tiles.map.GetPlot(strike->target), int(strike->weapon));
    return true;
}

// Linux XP2 RVA 0x281fdd0
bool WMDStrike::UpdatesEndTurnBlockingState() const { return false; }

bool WMDStrike::UpdatesBlocking(const Simulation::CityCommandManager&) const {
    return UpdatesEndTurnBlockingState();
}

// Linux XP2 RVA 0x281f8c0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

std::shared_ptr<BaseHandler::Payload> WMDStrike::NewParameters() const {
    return std::static_pointer_cast<ClassParameters>(MakeParameters());
}

// Linux XP2 RVA 0x281fde0
WMDStrike::ClassParameters* WMDStrike::EditParameters(SharedParameters::Instance* p) const {
    return dynamic_cast<ClassParameters*>(p);
}

// Linux XP2 RVA 0x281fdf0
const WMDStrike::ClassParameters* WMDStrike::GetParameters(const SharedParameters::Instance* p) const {
    return dynamic_cast<const ClassParameters*>(p);
}

// Linux XP2 RVA 0x281f940
void WMDStrike::SetParameters(const PlotCoord& location, SharedParameters::Instance* p) const {
    EditParameters(p)->source = location;
}

// Linux XP2 RVA 0x281fce0
WMDStrike::ClassParameters::ClassParameters()
    : source(PlotCoord::Default()), target(PlotCoord::Default()), eWMDType{-1} {}

// Linux XP2 RVA 0x281fd90
WMDStrike::ClassParameters::~ClassParameters() = default;

Simulation::CityCommand::Payload WMDStrike::ClassParameters::Decode(const Map::IInstance*) const {
    return Simulation::CityCommand::Strike{source, target, eWMDType};
}

// Linux XP2 RVA 0x281f210
bool WMDStrike::ClassParameters::Write(Serialization::OStream& out) const {
    return Write(out.bytes);
}

// Linux XP2 RVA 0x281f270
bool WMDStrike::ClassParameters::Read(Serialization::IStream& in) {
    return Read(in.bytes);
}

bool WMDStrike::ClassParameters::Write(std::ostream& out) const {
    namespace wire = Simulation::MessageStream;
    wire::Write(out, 1);
    wire::Write(out, modifiers);
    wire::Write(out, eWMDType);
    wire::Write(out, source);
    wire::Write(out, target);
    return true;
}

bool WMDStrike::ClassParameters::Read(std::istream& in) {
    namespace wire = Simulation::MessageStream;
    int version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    wire::Read(in, eWMDType);
    wire::Read(in, source);
    wire::Read(in, target);
    return true;
}

// Linux XP2 RVA 0x281f2d0
bool WMDStrike::ClassParameters::Read(const ::Data::TypedVariantMap& fields) {
    Simulation::CityCommandRequests::Arguments args;
    for (unsigned key : {0x53777b05u, 0x4a6c4a44u, 0x24704b93u, 0x3d6b7ad2u, 0xa7c79e07u})
        if (const auto* field = fields.FindVariant(key)) args[key] = field->AsInt();
    return ReadArguments(args);
}

bool WMDStrike::ClassParameters::Read(const Simulation::CityCommandRequests::Inputs& in) {
    return ReadArguments(in.args);
}

bool WMDStrike::ClassParameters::ReadArguments(const Simulation::CityCommandRequests::Arguments& args) {
    const bool first = SharedParameters::SingleLocation::Read(args, 0x53777b05, 0x4a6c4a44, source);
    const bool second = SharedParameters::SingleLocation::Read(args, 0x24704b93, 0x3d6b7ad2, target);
    if (auto it = args.find(0xa7c79e07); it != args.end()) eWMDType = WMDTypes(it->second);
    return first && second;
}

// XP2 pending 0x281f960
bool WMDStrike::MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281f960: push   r15
    0x281f962: push   r14
    0x281f964: push   r12
    0x281f966: push   rbx
    0x281f967: sub    rsp,0x28
    0x281f96b: mov    r15,rsi
    0x281f96e: mov    r14,rdi
    0x281f971: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281f976: mov    rcx,QWORD PTR [rax]
    0x281f979: mov    esi,0x28a1a8d9
    0x281f97e: mov    rdi,rax
    0x281f981: call   QWORD PTR [rcx+0x78]
    0x281f984: mov    rbx,rax
    0x281f987: test   rbx,rbx
    0x281f98a: je     281f9fe
    0x281f98c: mov    rdi,rbx
    0x281f98f: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281f994: mov    DWORD PTR [r15],eax
    0x281f997: mov    rax,QWORD PTR [rbx]
    0x281f99a: mov    r12,rsp
    0x281f99d: mov    rdi,r12
    0x281f9a0: mov    rsi,rbx
    0x281f9a3: call   QWORD PTR [rax+0x30]
    0x281f9a6: mov    rax,QWORD PTR [rsp]
    0x281f9aa: mov    rcx,QWORD PTR [rsp+0x8]
    0x281f9af: xorps  xmm0,xmm0
    0x281f9b2: movaps XMMWORD PTR [rsp],xmm0
    0x281f9b6: mov    rdx,QWORD PTR [r15+0x8]
    0x281f9ba: mov    QWORD PTR [rsp+0x18],rdx
    0x281f9bf: mov    QWORD PTR [r15+0x8],rax
    0x281f9c3: mov    rax,QWORD PTR [r15+0x10]
    0x281f9c7: mov    QWORD PTR [rsp+0x20],rax
    0x281f9cc: mov    QWORD PTR [r15+0x10],rcx
    0x281f9d0: lea    rdi,[rsp+0x18]
    0x281f9d5: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281f9da: mov    rdi,r12
    0x281f9dd: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281f9e2: mov    DWORD PTR [r15+0x18],0x0
    0x281f9ea: mov    rax,QWORD PTR [rbx]
    0x281f9ed: mov    rdx,QWORD PTR [r15+0x8]
    0x281f9f1: mov    rdi,rbx
    0x281f9f4: mov    rsi,r14
    0x281f9f7: call   QWORD PTR [rax+0x58]
    0x281f9fa: mov    al,0x1
    0x281f9fc: jmp    281fa00
    0x281f9fe: xor    eax,eax
    0x281fa00: add    rsp,0x28
    0x281fa04: pop    rbx
    0x281fa05: pop    r12
    0x281fa07: pop    r14
    0x281fa09: pop    r15
    0x281fa0b: ret
    */
    xp2::unimplemented(0x281f960);
}

// XP2 pending 0x281f340
std::string WMDStrike::ClassParameters::toString() const {
    /* XP2 assembly
    0x281f340: push   rbp
    0x281f341: push   r15
    0x281f343: push   r14
    0x281f345: push   rbx
    0x281f346: push   rax
    0x281f347: mov    rbx,rsi
    0x281f34a: mov    r14,rdi
    0x281f34d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281f352: mov    esi,0x80
    0x281f357: mov    rdi,r14
    0x281f35a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281f35f: mov    r15d,DWORD PTR [rbx+0x8]
    0x281f363: mov    edi,DWORD PTR [rbx+0x1c]
    0x281f366: call   1f45850 <GameCore::Types::GetName(GameCore::WMDTypes)@plt>
    0x281f36b: mov    rcx,rax
    0x281f36e: mov    r8d,DWORD PTR [rbx+0x1c]
    0x281f372: mov    r9d,DWORD PTR [rbx+0xc]
    0x281f376: mov    r10d,DWORD PTR [rbx+0x10]
    0x281f37a: mov    ebp,DWORD PTR [rbx+0x14]
    0x281f37d: mov    ebx,DWORD PTR [rbx+0x18]
    0x281f380: sub    rsp,0x8
    0x281f384: lea    rsi,[rip+0x6f939a]        # 2f18725 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::SwapTileOwner::ClassParameters>+0xb5>
    0x281f38b: mov    eax,0x0
    0x281f390: mov    rdi,r14
    0x281f393: mov    edx,r15d
    0x281f396: push   rbx
    0x281f397: push   rbp
    0x281f398: push   r10
    0x281f39a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281f39f: add    rsp,0x20
    0x281f3a3: mov    rax,r14
    0x281f3a6: add    rsp,0x8
    0x281f3aa: pop    rbx
    0x281f3ab: pop    r14
    0x281f3ad: pop    r15
    0x281f3af: pop    rbp
    0x281f3b0: ret
    0x281f3b1: mov    rbx,rax
    0x281f3b4: mov    rdi,r14
    0x281f3b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281f3bc: mov    rdi,rbx
    0x281f3bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281f340);
}

} // namespace GameCore::City::Commands
