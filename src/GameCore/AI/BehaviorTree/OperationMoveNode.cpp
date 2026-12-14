#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Commands/Relocation.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Hex/GridPolicy_Base.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {
namespace {
bool operationNpc(const Player::Instance& player) {
    const auto& config = player.game->GetConfiguration(player.id);
    return config.IsMinor() || config.level == Simulation::Initialization::barbarian;
}

bool pastRally(const PlotCoord& unit, const PlotCoord& rally, const PlotCoord& target) {
    const auto hex = [](const PlotCoord& p) { return HEXVec_i(Simulation::Hexspace::PlotXToX(p), p.y); };
    const auto a = hex(unit), b = hex(rally), c = hex(target);
    const auto product = [](unsigned x, unsigned y, unsigned z) { return (x - y) * (y - z); };
    return int(product(a.i, b.i, c.i) + product(a.j, b.j, c.j) + product(a.k, b.k, c.k)) < 0;
}

using MoveCandidates = std::vector<const Unit::Instance*>;

// XP2 expands the connected group one band at a time. Only the most recent
// band participates in ordering and admitting the next one.
MoveCandidates::iterator connectedEnd(MoveCandidates& units, const Map::IInstance& map,
                                      PlotCoord point, int spacing, bool first) {
    auto start = units.begin();
    auto end = std::find_if_not(start, units.end(), [&](auto* u) {
        return map.GetPlotDistance(u->GetLocation(), point) <= spacing;
    });
    while (first && spacing > 0 && start != end) {
        const auto nearest = [&](auto* unit) {
            int best = -1;
            for (auto it = start; it != end; ++it) {
                const auto d = map.GetPlotDistance(unit->GetLocation(), (*it)->GetLocation());
                if (best < 0 || d < best) best = d;
            }
            return best;
        };
        std::sort(end, units.end(), [&](auto* a, auto* b) { return nearest(a) < nearest(b); });
        // The scan at 0x26fb2cd starts at the beginning of the current band.
        auto next = std::find_if_not(start, units.end(), [&](auto* unit) { return nearest(unit) <= spacing; });
        start = end;
        end = next;
    }
    return end;
}

unsigned operationRegion(const Player::Instance& player, const Map::IInstance::Plot* plot) {
    if (!plot || !player.game->map_instance) return UINT32_MAX;
    const auto* region = player.game->map_instance->View(plot->index).GetRegion();
    return region ? region->GetID() : UINT32_MAX;
}

void alternateDestination(Player::Instance& player, Unit::Instance& unit, PlotCoord& destination, int radius) {
    const auto& map = *player.game->map;
    const auto& occupants = player.game->grants->occupants;
    const auto& formations = *player.game->commands->worlds.formation;
    const auto region = operationRegion(player, map.GetPlot(destination));
    const auto center = destination;
    int best = -1;
    bool sameRegion = false;
    map.IterateNeighbors(center, radius, [&](const auto* plot) {
        const auto candidate = operationRegion(player, plot);
        const bool same = candidate != UINT32_MAX && candidate == region;
        const auto distance = map.GetPlotDistance(unit.GetLocation(), plot->location);
        if (best != -1 && (same == sameRegion ? distance >= best : !same)) return;
        if (unit.GetPlot(map) != plot) {
            const auto layer = unit.GetLocationLayer(occupants);
            for (const auto& other : occupants.GetUnits(plot->location, layer)) {
                if (other.owner == unit.GetOwner() &&
                    !formations.CanAddUnit(unit.GetOwner(), unit.GetFormationID(*player.game->grants), other.id)) return;
            }
        }
        if (!player.game->grants->IsValidLocation(unit, plot->location, 0, nullptr, INT32_MAX)) return;
        best = distance;
        destination = plot->location;
        sameRegion = same;
    });
}

void operationParadrop(Player::Instance& player, Unit::Instance& unit, PlotCoord destination) {
    auto& commands = *player.game->commands;
    Simulation::UnitCommands::Actor actor{commands.worlds.formation->operations(unit), unit, nullptr,
                                          &player.game->processor};
    Unit::Commands::Request request;
    Simulation::UnitCommands::Values results;
    if (!Unit::Commands::Paradrop::MakeRequests(commands, PlotCoord::Default(), request) ||
        !commands.CanStart(actor, request, false, &results)) return;
    const auto& map = *player.game->map;
    const auto* plot = map.GetPlot(destination);
    int best = -1, selected = -1;
    for (auto index : results.arrays[Simulation::RelocationCommands::targets]) {
        const auto distance = map.GetPlotDistance(plot ? plot->index : -1, index);
        if (best < 0 || distance < best) {
            best = distance;
            selected = index;
        }
    }
    if (selected >= 0 && Unit::Commands::Paradrop::MakeRequests(commands, map.GetPlotXY(selected), request))
        commands.Start(actor, request);
}
} // namespace

// Linux XP2 RVA 0x26fa1d0
GameCore::AI::BehaviorTree::ACTION_STATE OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fa1d0: push   rbp
    0x26fa1d1: push   r15
    0x26fa1d3: push   r14
    0x26fa1d5: push   r13
    0x26fa1d7: push   r12
    0x26fa1d9: push   rbx
    0x26fa1da: sub    rsp,0x1a8
    0x26fa1e1: mov    r14,rdx
    0x26fa1e4: mov    QWORD PTR [rsp+0x88],rsi
    0x26fa1ec: mov    r12,rdi
    0x26fa1ef: mov    BYTE PTR [r12+0x70],0x0
    0x26fa1f5: mov    rdi,r14
    0x26fa1f8: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26fa1fd: mov    r15,rax
    0x26fa200: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fa205: mov    QWORD PTR [rsp+0x60],rax
    0x26fa20a: lea    rbx,[r12+0x30]
    0x26fa20f: mov    rdi,rbx
    0x26fa212: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa217: test   rax,rax
    0x26fa21a: je     26fa228
    0x26fa21c: mov    rdi,rbx
    0x26fa21f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa224: mov    eax,DWORD PTR [rax]
    0x26fa226: jmp    26fa22d
    0x26fa228: mov    eax,0x1
    0x26fa22d: mov    DWORD PTR [rsp+0x54],eax
    0x26fa231: lea    rbx,[r12+0x10]
    0x26fa236: mov    rdi,rbx
    0x26fa239: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa23e: test   rax,rax
    0x26fa241: je     26fa25b
    0x26fa243: mov    rdi,rbx
    0x26fa246: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa24b: mov    eax,DWORD PTR [rax]
    0x26fa24d: test   eax,eax
    0x26fa24f: jns    26fa25d
    0x26fa251: mov    ebx,0x4
    0x26fa256: jmp    26fb670
    0x26fa25b: xor    eax,eax
    0x26fa25d: mov    DWORD PTR [rsp+0x6c],eax
    0x26fa261: cmp    DWORD PTR [r12+0x7c],0x0
    0x26fa267: jne    26fa359
    0x26fa26d: mov    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa276: lea    rbx,[r12+0x40]
    0x26fa27b: mov    rdi,rbx
    0x26fa27e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa283: test   rax,rax
    0x26fa286: je     26fa359
    0x26fa28c: mov    rdi,rbx
    0x26fa28f: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa294: test   rax,rax
    0x26fa297: mov    QWORD PTR [rsp+0x78],r14
    0x26fa29c: je     26fa2b8
    0x26fa29e: mov    rdi,rbx
    0x26fa2a1: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26fa2a6: mov    rdi,rax
    0x26fa2a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fa2ae: mov    rdi,rax
    0x26fa2b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26fa2b6: jmp    26fa2bd
    0x26fa2b8: mov    eax,0xffffffff
    0x26fa2bd: mov    QWORD PTR [rsp+0x38],r15
    0x26fa2c2: mov    DWORD PTR [rsp+0xb8],eax
    0x26fa2c9: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26fa2ce: mov    r14,rax
    0x26fa2d1: mov    rdi,r14
    0x26fa2d4: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x26fa2d9: mov    rbp,rax
    0x26fa2dc: mov    rdi,r14
    0x26fa2df: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fa2e4: mov    rbx,rax
    0x26fa2e7: lea    rax,[rsp+0xb8]
    0x26fa2ef: mov    QWORD PTR [rsp+0xd0],rax
    0x26fa2f7: cmp    rbp,rbx
    0x26fa2fa: je     26fa334
    0x26fa2fc: lea    r15,[rsp+0xd0]
    0x26fa304: lea    r13,[rsp+0xa0]
    0x26fa30c: nop    DWORD PTR [rax+0x0]
    0x26fa310: mov    rax,QWORD PTR [rbp+0x0]
    0x26fa314: mov    QWORD PTR [rsp+0xa0],rax
    0x26fa31c: mov    rdi,r15
    0x26fa31f: mov    rsi,r13
    0x26fa322: call   26fe9e0 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x26fa327: test   al,al
    0x26fa329: jne    26fa334
    0x26fa32b: add    rbp,0x8
    0x26fa32f: cmp    rbx,rbp
    0x26fa332: jne    26fa310
    0x26fa334: mov    rdi,r14
    0x26fa337: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x26fa33c: cmp    rbp,rax
    0x26fa33f: je     26fa34f
    0x26fa341: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fa345: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x26fa34a: mov    DWORD PTR [r12+0x7c],eax
    0x26fa34f: mov    r14,QWORD PTR [rsp+0x78]
    0x26fa354: mov    r15,QWORD PTR [rsp+0x38]
    0x26fa359: cmp    DWORD PTR [r12+0x78],0x0
    0x26fa35f: jne    26fa399
    0x26fa361: mov    rdi,r15
    0x26fa364: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa369: mov    rbx,rax
    0x26fa36c: mov    rdi,r15
    0x26fa36f: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa374: mov    rbp,rax
    0x26fa377: cmp    rbx,rbp
    0x26fa37a: je     26fa399
    0x26fa37c: nop    DWORD PTR [rax+0x0]
    0x26fa380: mov    rdi,rbx
    0x26fa383: call   1f9ef30 <GameCore::AI::Operation::OperationTeam::AddUnitList()@plt>
    0x26fa388: mov    DWORD PTR [r12+0x78],eax
    0x26fa38d: add    rbx,0x118
    0x26fa394: cmp    rbp,rbx
    0x26fa397: jne    26fa380
    0x26fa399: cmp    DWORD PTR [r12+0x74],0x0
    0x26fa39f: jne    26fa3d9
    0x26fa3a1: mov    rdi,r15
    0x26fa3a4: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa3a9: mov    rbx,rax
    0x26fa3ac: mov    rdi,r15
    0x26fa3af: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa3b4: mov    rbp,rax
    0x26fa3b7: cmp    rbx,rbp
    0x26fa3ba: je     26fa3d9
    0x26fa3bc: nop    DWORD PTR [rax+0x0]
    0x26fa3c0: mov    rdi,rbx
    0x26fa3c3: call   1f9ef30 <GameCore::AI::Operation::OperationTeam::AddUnitList()@plt>
    0x26fa3c8: mov    DWORD PTR [r12+0x74],eax
    0x26fa3cd: add    rbx,0x118
    0x26fa3d4: cmp    rbp,rbx
    0x26fa3d7: jne    26fa3c0
    0x26fa3d9: mov    rdi,r15
    0x26fa3dc: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26fa3e1: mov    r13,rax
    0x26fa3e4: mov    rdi,r15
    0x26fa3e7: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26fa3ec: cmp    r13,rax
    0x26fa3ef: je     26fb662
    0x26fa3f5: lea    rcx,[r12+0x20]
    0x26fa3fa: mov    QWORD PTR [rsp+0x108],rcx
    0x26fa402: lea    rcx,[r12+0x50]
    0x26fa407: mov    QWORD PTR [rsp+0xf8],rcx
    0x26fa40f: mov    cl,0x1
    0x26fa411: mov    DWORD PTR [rsp+0x84],ecx
    0x26fa418: xor    ecx,ecx
    0x26fa41a: mov    QWORD PTR [rsp+0x70],rcx
    0x26fa41f: lea    rbp,[rsp+0xa0]
    0x26fa427: mov    QWORD PTR [rsp+0x100],rax
    0x26fa42f: mov    rdi,r15
    0x26fa432: call   1ee2a40 <GameCore::AI::Operation::Operation::IsEmergencyOperation() const@plt>
    0x26fa437: movzx  edx,al
    0x26fa43a: mov    rdi,r13
    0x26fa43d: mov    rsi,QWORD PTR [rsp+0x88]
    0x26fa445: call   1f3fb00 <GameCore::AI::Operation::OperationTeam::IsReady(GameCore::Player::Instance const*, bool) const@plt>
    0x26fa44a: test   al,al
    0x26fa44c: je     26fa45e
    0x26fa44e: mov    rdi,r13
    0x26fa451: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26fa456: test   eax,eax
    0x26fa458: je     26faaf9
    0x26fa45e: mov    rdi,r12
    0x26fa461: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa466: test   rax,rax
    0x26fa469: mov    DWORD PTR [rsp+0x2c],ebx
    0x26fa46d: je     26fa480
    0x26fa46f: mov    rdi,r12
    0x26fa472: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa477: mov    esi,DWORD PTR [rax]
    0x26fa479: jmp    26fa485
    0x26fa47b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa480: mov    esi,0x1
    0x26fa485: mov    rdi,r13
    0x26fa488: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fa48d: lea    rbx,[rsp+0x30]
    0x26fa492: mov    rdi,rbx
    0x26fa495: mov    rsi,rax
    0x26fa498: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa49d: mov    rdi,rbx
    0x26fa4a0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fa4a5: test   al,al
    0x26fa4a7: je     26fb631
    0x26fa4ad: mov    rdi,rbp
    0x26fa4b0: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fa4b5: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4ba: test   esi,esi
    0x26fa4bc: je     26fa510
    0x26fa4be: mov    rdi,r13
    0x26fa4c1: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fa4c6: test   al,al
    0x26fa4c8: je     26fa510
    0x26fa4ca: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4cf: mov    rdi,r13
    0x26fa4d2: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fa4d7: mov    rdi,rbp
    0x26fa4da: mov    rsi,rax
    0x26fa4dd: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fa4e2: mov    esi,DWORD PTR [r12+0x78]
    0x26fa4e7: mov    rdi,r13
    0x26fa4ea: call   1e014c0 <GameCore::AI::Operation::OperationTeam::GetUnitListLocation(unsigned int)@plt>
    0x26fa4ef: mov    rdi,rax
    0x26fa4f2: lea    rsi,[rsp+0x30]
    0x26fa4f7: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fa4fc: test   al,al
    0x26fa4fe: je     26fa557
    0x26fa500: lea    rdi,[rsp+0xa0]
    0x26fa508: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26fa50d: jmp    26fa557
    0x26fa50f: nop
    0x26fa510: mov    rdi,r13
    0x26fa513: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26fa518: mov    rbx,rax
    0x26fa51b: mov    rdi,r13
    0x26fa51e: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26fa523: mov    rbp,rax
    0x26fa526: cmp    rbx,rbp
    0x26fa529: je     26fa557
    0x26fa52b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa530: mov    eax,DWORD PTR [rbx]
    0x26fa532: mov    DWORD PTR [rsp+0xd0],eax
    0x26fa539: lea    rdi,[rsp+0xa0]
    0x26fa541: lea    rsi,[rsp+0xd0]
    0x26fa549: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26fa54e: add    rbx,0x4
    0x26fa552: cmp    rbp,rbx
    0x26fa555: jne    26fa530
    0x26fa557: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fa55f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fa564: lea    rbp,[rsp+0xa0]
    0x26fa56c: test   rax,rax
    0x26fa56f: je     26fa583
    0x26fa571: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fa579: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fa57e: cmp    BYTE PTR [rax],0x0
    0x26fa581: jne    26fa5b3
    0x26fa583: mov    rdi,r13
    0x26fa586: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26fa58b: mov    rdi,rax
    0x26fa58e: call   1e581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x26fa593: mov    rbx,rax
    0x26fa596: mov    rdi,r13
    0x26fa599: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26fa59e: mov    rdi,rax
    0x26fa5a1: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fa5a6: mov    rdi,rbp
    0x26fa5a9: mov    rsi,rbx
    0x26fa5ac: mov    edx,eax
    0x26fa5ae: call   1e74200 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const*, unsigned int)@plt>
    0x26fa5b3: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa5b9: sete   BYTE PTR [rsp+0x2b]
    0x26fa5be: lea    rbx,[rsp+0xb8]
    0x26fa5c6: mov    rdi,rbx
    0x26fa5c9: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fa5ce: mov    rdi,r13
    0x26fa5d1: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26fa5d6: mov    esi,eax
    0x26fa5d8: mov    rdi,rbx
    0x26fa5db: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26fa5e0: mov    QWORD PTR [rsp+0x78],r14
    0x26fa5e5: mov    rdi,r13
    0x26fa5e8: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26fa5ed: mov    r14,rax
    0x26fa5f0: mov    QWORD PTR [rsp+0x38],r15
    0x26fa5f5: mov    rdi,r13
    0x26fa5f8: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26fa5fd: mov    r15,rax
    0x26fa600: cmp    r14,r15
    0x26fa603: mov    QWORD PTR [rsp+0xf0],r13
    0x26fa60b: je     26faabd
    0x26fa611: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fa620: mov    ebp,DWORD PTR [r14]
    0x26fa623: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fa62b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fa630: mov    rdi,rax
    0x26fa633: mov    esi,ebp
    0x26fa635: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fa63a: mov    QWORD PTR [rsp+0x58],rax
    0x26fa63f: test   rax,rax
    0x26fa642: je     26faab0
    0x26fa648: mov    rdi,rax
    0x26fa64b: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x26fa650: mov    rdi,rax
    0x26fa653: call   1e74ca0 <GameCore::Unit::MovementModifiers::CanParadrop() const@plt>
    0x26fa658: test   al,al
    0x26fa65a: jne    26faab0
    0x26fa660: lea    r13,[rsp+0xa0]
    0x26fa668: mov    rdi,r13
    0x26fa66b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fa670: mov    rbx,rax
    0x26fa673: mov    rdi,r13
    0x26fa676: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa67b: cmp    rbx,rax
    0x26fa67e: je     26fa69f
    0x26fa680: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa688: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fa690: cmp    DWORD PTR [rbx],ebp
    0x26fa692: je     26fa6a7
    0x26fa694: add    rbx,0x4
    0x26fa698: cmp    rax,rbx
    0x26fa69b: jne    26fa690
    0x26fa69d: jmp    26fa6a7
    0x26fa69f: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa6a7: lea    rdi,[rsp+0xa0]
    0x26fa6af: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa6b4: cmp    rbx,rax
    0x26fa6b7: je     26fa75e
    0x26fa6bd: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa6c3: je     26faab0
    0x26fa6c9: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa6ce: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fa6d3: mov    esi,DWORD PTR [r12+0x7c]
    0x26fa6d8: mov    edi,eax
    0x26fa6da: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fa6df: test   al,al
    0x26fa6e1: je     26fa770
    0x26fa6e7: lea    r13,[rsp+0xa0]
    0x26fa6ef: mov    rdi,r13
    0x26fa6f2: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fa6f7: mov    rbx,rax
    0x26fa6fa: mov    rdi,r13
    0x26fa6fd: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa702: mov    rbp,rax
    0x26fa705: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa70a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fa70f: mov    DWORD PTR [rsp+0xd0],eax
    0x26fa716: mov    rdi,rbx
    0x26fa719: mov    rsi,rbp
    0x26fa71c: lea    rdx,[rsp+0xd0]
    0x26fa724: call   1fa6f40 <unsigned int* std::__1::remove<unsigned int*, unsigned int>(unsigned int*, unsigned int*, unsigned int const&)@plt>
    0x26fa729: mov    rbx,rax
    0x26fa72c: mov    rdi,r13
    0x26fa72f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fa734: mov    rdi,r13
    0x26fa737: mov    rsi,rbx
    0x26fa73a: mov    rdx,rax
    0x26fa73d: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fa742: mov    al,0x1
    0x26fa744: mov    QWORD PTR [rsp+0x70],rax
    0x26fa749: mov    r13,QWORD PTR [rsp+0xf0]
    0x26fa751: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa757: jne    26fa77c
    0x26fa759: jmp    26faab0
    0x26fa75e: lea    rdi,[rsp+0xb8]
    0x26fa766: lea    rsi,[rsp+0x58]
    0x26fa76b: call   1f195d0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const* const&)@plt>
    0x26fa770: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fa776: je     26faab0
    0x26fa77c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa781: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fa786: mov    esi,DWORD PTR [r12+0x7c]
    0x26fa78b: mov    edi,eax
    0x26fa78d: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fa792: test   al,al
    0x26fa794: je     26faab0
    0x26fa79a: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa79f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa7a4: mov    rdi,rax
    0x26fa7a7: lea    rsi,[rsp+0x30]
    0x26fa7ac: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fa7b1: test   al,al
    0x26fa7b3: je     26fa7f1
    0x26fa7b5: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa7ba: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fa7bf: mov    rbx,rax
    0x26fa7c2: lea    rdi,[rsp+0x148]
    0x26fa7ca: lea    rsi,[rsp+0x30]
    0x26fa7cf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa7d4: mov    edx,0x14
    0x26fa7d9: mov    rdi,rbx
    0x26fa7dc: lea    rsi,[rsp+0x148]
    0x26fa7e4: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26fa7e9: test   eax,eax
    0x26fa7eb: je     26fa946
    0x26fa7f1: mov    rdi,r12
    0x26fa7f4: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa7f9: mov    BYTE PTR [rsp+0x2b],0x1
    0x26fa7fe: test   rax,rax
    0x26fa801: je     26faab0
    0x26fa807: mov    rdi,r12
    0x26fa80a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa80f: cmp    DWORD PTR [rax],0x0
    0x26fa812: jne    26faab0
    0x26fa818: mov    esi,0x1
    0x26fa81d: mov    rdi,r13
    0x26fa820: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fa825: lea    rdi,[rsp+0x110]
    0x26fa82d: mov    rsi,rax
    0x26fa830: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa835: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa83a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa83f: mov    rdi,rax
    0x26fa842: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa847: mov    ebx,eax
    0x26fa849: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa84e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fa853: mov    edx,DWORD PTR [rax+0x4]
    0x26fa856: lea    rdi,[rsp+0xd0]
    0x26fa85e: mov    esi,ebx
    0x26fa860: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa865: lea    rdi,[rsp+0x30]
    0x26fa86a: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa86f: mov    edx,DWORD PTR [rsp+0x34]
    0x26fa873: lea    rdi,[rsp+0x40]
    0x26fa878: mov    esi,eax
    0x26fa87a: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa87f: lea    rdi,[rsp+0x110]
    0x26fa887: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26fa88c: mov    edx,DWORD PTR [rsp+0x114]
    0x26fa893: lea    rdi,[rsp+0x90]
    0x26fa89b: mov    esi,eax
    0x26fa89d: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26fa8a2: mov    esi,DWORD PTR [rsp+0xd0]
    0x26fa8a9: mov    edx,DWORD PTR [rsp+0xd4]
    0x26fa8b0: sub    esi,DWORD PTR [rsp+0x40]
    0x26fa8b4: sub    edx,DWORD PTR [rsp+0x44]
    0x26fa8b8: mov    ecx,DWORD PTR [rsp+0xd8]
    0x26fa8bf: sub    ecx,DWORD PTR [rsp+0x48]
    0x26fa8c3: lea    rdi,[rsp+0x128]
    0x26fa8cb: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26fa8d0: mov    esi,DWORD PTR [rsp+0x40]
    0x26fa8d4: mov    edx,DWORD PTR [rsp+0x44]
    0x26fa8d8: sub    esi,DWORD PTR [rsp+0x90]
    0x26fa8df: sub    edx,DWORD PTR [rsp+0x94]
    0x26fa8e6: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fa8ea: sub    ecx,DWORD PTR [rsp+0x98]
    0x26fa8f1: lea    rdi,[rsp+0x118]
    0x26fa8f9: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26fa8fe: mov    eax,DWORD PTR [rsp+0x118]
    0x26fa905: mov    ecx,DWORD PTR [rsp+0x11c]
    0x26fa90c: imul   eax,DWORD PTR [rsp+0x128]
    0x26fa914: imul   ecx,DWORD PTR [rsp+0x12c]
    0x26fa91c: add    ecx,eax
    0x26fa91e: mov    eax,DWORD PTR [rsp+0x120]
    0x26fa925: imul   eax,DWORD PTR [rsp+0x130]
    0x26fa92d: add    eax,ecx
    0x26fa92f: mov    eax,0x1
    0x26fa934: mov    ecx,DWORD PTR [rsp+0x2c]
    0x26fa938: cmovs  ecx,eax
    0x26fa93b: jns    26faaa7
    0x26fa941: jmp    26fb4c6
    0x26fa946: mov    rdi,r12
    0x26fa949: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa94e: test   rax,rax
    0x26fa951: je     26fa964
    0x26fa953: mov    rdi,r12
    0x26fa956: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fa95b: cmp    DWORD PTR [rax],0x1
    0x26fa95e: jne    26fb612
    0x26fa964: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa969: call   1e04590 <GameCore::AI::Operation::Operation::HasBackupTarget() const@plt>
    0x26fa96e: test   al,al
    0x26fa970: je     26fa9cd
    0x26fa972: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa977: call   1f11b50 <GameCore::AI::Operation::Operation::SwitchToBackupTarget()@plt>
    0x26fa97c: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fa981: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26fa986: mov    rax,QWORD PTR [rax]
    0x26fa989: mov    QWORD PTR [rsp+0x30],rax
    0x26fa98e: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa993: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fa998: mov    rbx,rax
    0x26fa99b: lea    rdi,[rsp+0x140]
    0x26fa9a3: lea    rsi,[rsp+0x30]
    0x26fa9a8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fa9ad: xor    edx,edx
    0x26fa9af: mov    rdi,rbx
    0x26fa9b2: lea    rsi,[rsp+0x140]
    0x26fa9ba: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26fa9bf: test   eax,eax
    0x26fa9c1: setne  al
    0x26fa9c4: test   al,al
    0x26fa9c6: je     26fa9d7
    0x26fa9c8: jmp    26faa8e
    0x26fa9cd: xor    eax,eax
    0x26fa9cf: test   al,al
    0x26fa9d1: jne    26faa8e
    0x26fa9d7: mov    ecx,DWORD PTR [r12+0x7c]
    0x26fa9dc: test   ecx,ecx
    0x26fa9de: jne    26faa8e
    0x26fa9e4: mov    rdi,QWORD PTR [rsp+0x58]
    0x26fa9e9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26fa9ee: mov    ebp,0x3
    0x26fa9f3: test   rax,rax
    0x26fa9f6: je     26fb617
    0x26fa9fc: mov    rdi,QWORD PTR [rsp+0x58]
    0x26faa01: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26faa06: mov    rdi,rax
    0x26faa09: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x26faa0e: mov    rdi,rax
    0x26faa11: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x26faa16: mov    ebx,eax
    0x26faa18: mov    rdi,QWORD PTR [rsp+0x88]
    0x26faa20: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x26faa25: mov    rdi,rax
    0x26faa28: lea    rsi,[rsp+0x30]
    0x26faa2d: mov    edx,ebx
    0x26faa2f: call   1f5d0e0 <GameCore::AI::GrandStrategic::GetBestSettleLocationInArea(GameCore::PlotCoord&, unsigned int) const@plt>
    0x26faa34: test   eax,eax
    0x26faa36: jle    26fb617
    0x26faa3c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26faa41: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26faa46: mov    rbx,rax
    0x26faa49: lea    rdi,[rsp+0x138]
    0x26faa51: lea    rsi,[rsp+0x30]
    0x26faa56: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26faa5b: xor    edx,edx
    0x26faa5d: mov    rdi,rbx
    0x26faa60: lea    rsi,[rsp+0x138]
    0x26faa68: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26faa6d: test   eax,eax
    0x26faa6f: je     26fb617
    0x26faa75: mov    BYTE PTR [rsp+0x2b],0x1
    0x26faa7a: mov    rdi,QWORD PTR [rsp+0x38]
    0x26faa7f: lea    rsi,[rsp+0x30]
    0x26faa84: mov    rdx,rsi
    0x26faa87: call   1efebb0 <GameCore::AI::Operation::Operation::SetTargetAndRallyPoints(GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x26faa8c: jmp    26faab0
    0x26faa8e: test   al,al
    0x26faa90: mov    eax,0x3
    0x26faa95: mov    ecx,DWORD PTR [rsp+0x2c]
    0x26faa99: cmove  ecx,eax
    0x26faa9c: mov    BYTE PTR [rsp+0x2b],0x1
    0x26faaa1: je     26fb4c6
    0x26faaa7: mov    DWORD PTR [rsp+0x2c],ecx
    0x26faaab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26faab0: add    r14,0x4
    0x26faab4: cmp    r14,r15
    0x26faab7: jne    26fa620
    0x26faabd: mov    r14,QWORD PTR [rsp+0x78]
    0x26faac2: mov    rdi,r14
    0x26faac5: call   1f90280 <GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const@plt>
    0x26faaca: mov    r15,QWORD PTR [rsp+0x38]
    0x26faacf: lea    rbp,[rsp+0xa0]
    0x26faad7: lea    rbx,[rsp+0xb8]
    0x26faadf: test   BYTE PTR [rsp+0x2b],0x1
    0x26faae4: jne    26fab06
    0x26faae6: xor    al,0x1
    0x26faae8: je     26fab06
    0x26faaea: mov    DWORD PTR [rsp+0x2c],0x3
    0x26faaf2: xor    ebx,ebx
    0x26faaf4: jmp    26fb5db
    0x26faaf9: mov    rax,QWORD PTR [rsp+0x100]
    0x26fab01: jmp    26fb600
    0x26fab06: mov    rdi,rbx
    0x26fab09: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fab0e: mov    r14,rax
    0x26fab11: mov    rdi,rbx
    0x26fab14: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fab19: lea    rcx,[rsp+0x60]
    0x26fab1e: mov    QWORD PTR [rsp+0xd0],rcx
    0x26fab26: mov    r15,rax
    0x26fab29: lea    rax,[rsp+0x30]
    0x26fab2e: mov    QWORD PTR [rsp+0xd8],rax
    0x26fab36: mov    rax,r15
    0x26fab39: sub    rax,r14
    0x26fab3c: mov    rbx,rax
    0x26fab3f: sar    rbx,0x3
    0x26fab43: mov    ebp,0x0
    0x26fab48: mov    r9d,0x0
    0x26fab4e: cmp    rax,0x401
    0x26fab54: jl     26fab64
    0x26fab56: mov    rdi,rbx
    0x26fab59: call   1e5ce30 <std::__1::pair<GameCore::Unit::Instance const**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance const*>(long)@plt>
    0x26fab5e: mov    rbp,rax
    0x26fab61: mov    r9,rdx
    0x26fab64: mov    rdi,r14
    0x26fab67: mov    rsi,r15
    0x26fab6a: lea    r14,[rsp+0xd0]
    0x26fab72: mov    rdx,r14
    0x26fab75: mov    rcx,rbx
    0x26fab78: mov    r8,rbp
    0x26fab7b: call   26fea00 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_1&, GameCore::Unit::Instance const**>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_1&, std::__1::iterator_traits<GameCore::Unit::Instance const**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance const**>::value_type*, long)>
    0x26fab80: test   rbp,rbp
    0x26fab83: je     26fab8d
    0x26fab85: mov    rdi,rbp
    0x26fab88: call   1e79f60 <operator delete(void*)@plt>
    0x26fab8d: lea    rbx,[rsp+0xb8]
    0x26fab95: mov    rdi,rbx
    0x26fab98: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fab9d: test   BYTE PTR [rsp+0x84],0x1
    0x26faba5: mov    r15,QWORD PTR [rsp+0x38]
    0x26fabaa: je     26facd9
    0x26fabb0: test   eax,eax
    0x26fabb2: je     26facd9
    0x26fabb8: mov    rdi,rbx
    0x26fabbb: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fabc0: xor    esi,esi
    0x26fabc2: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fabc7: mov    rdi,QWORD PTR [rax]
    0x26fabca: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fabcf: lea    rbp,[rsp+0xa0]
    0x26fabd7: mov    rdi,rbx
    0x26fabda: mov    rsi,rax
    0x26fabdd: lea    rdx,[rsp+0x30]
    0x26fabe2: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fabe7: mov    r14d,eax
    0x26fabea: cmp    r14d,DWORD PTR [rsp+0x6c]
    0x26fabef: setle  al
    0x26fabf2: setle  BYTE PTR [r12+0x70]
    0x26fabf8: mov    bl,0x1
    0x26fabfa: jle    26fb0dd
    0x26fac00: mov    BYTE PTR [rsp+0x2a],al
    0x26fac04: xor    esi,esi
    0x26fac06: lea    rbx,[rsp+0xb8]
    0x26fac0e: mov    rdi,rbx
    0x26fac11: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fac16: mov    r15,QWORD PTR [rax]
    0x26fac19: test   BYTE PTR [rsp+0x2b],0x1
    0x26fac1e: je     26fac77
    0x26fac20: mov    rdi,rbx
    0x26fac23: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fac28: mov    rbp,rax
    0x26fac2b: mov    rdi,rbx
    0x26fac2e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fac33: mov    rbx,rax
    0x26fac36: mov    QWORD PTR [rsp+0xd0],r12
    0x26fac3e: cmp    rbp,rbx
    0x26fac41: je     26fac61
    0x26fac43: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fac47: lea    rdi,[rsp+0xd0]
    0x26fac4f: call   26ff620 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_2::operator()(GameCore::Unit::Instance const*) const>
    0x26fac54: test   al,al
    0x26fac56: jne    26fac61
    0x26fac58: add    rbp,0x8
    0x26fac5c: cmp    rbx,rbp
    0x26fac5f: jne    26fac43
    0x26fac61: lea    rdi,[rsp+0xb8]
    0x26fac69: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fac6e: cmp    rbp,rax
    0x26fac71: je     26fac77
    0x26fac73: mov    r15,QWORD PTR [rbp+0x0]
    0x26fac77: mov    rdi,r15
    0x26fac7a: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fac7f: test   rax,rax
    0x26fac82: mov    ebx,DWORD PTR [rsp+0x6c]
    0x26fac86: lea    rbp,[rsp+0xa0]
    0x26fac8e: mov    cl,BYTE PTR [rsp+0x2a]
    0x26fac92: je     26facc1
    0x26fac94: mov    rdi,r15
    0x26fac97: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fac9c: mov    edx,0x1
    0x26faca1: mov    ecx,0x1
    0x26faca6: xor    r9d,r9d
    0x26faca9: mov    rdi,rax
    0x26facac: lea    rsi,[rsp+0x30]
    0x26facb1: mov    r8d,ebx
    0x26facb4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26facb9: cmp    r14d,ebx
    0x26facbc: setle  cl
    0x26facbf: or     cl,al
    0x26facc1: cmp    BYTE PTR [r12+0x70],0x0
    0x26facc7: je     26faebe
    0x26faccd: mov    ebx,ecx
    0x26faccf: mov    r15,QWORD PTR [rsp+0x38]
    0x26facd4: jmp    26fb0dd
    0x26facd9: lea    rbp,[rsp+0xa0]
    0x26face1: mov    rdi,rbp
    0x26face4: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26face9: test   eax,eax
    0x26faceb: je     26fad4c
    0x26faced: mov    rdi,r14
    0x26facf0: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26facf5: mov    rdi,rbp
    0x26facf8: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26facfd: mov    rdi,rbp
    0x26fad00: mov    rbp,rax
    0x26fad03: jmp    26fad11
    0x26fad05: add    rbp,0x4
    0x26fad09: lea    rdi,[rsp+0xa0]
    0x26fad11: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fad16: cmp    rbp,rax
    0x26fad19: je     26fad53
    0x26fad1b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fad23: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fad28: mov    esi,DWORD PTR [rbp+0x0]
    0x26fad2b: mov    rdi,rax
    0x26fad2e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fad33: mov    QWORD PTR [rsp+0x40],rax
    0x26fad38: test   rax,rax
    0x26fad3b: je     26fad05
    0x26fad3d: mov    rdi,r14
    0x26fad40: lea    rsi,[rsp+0x40]
    0x26fad45: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fad4a: jmp    26fad05
    0x26fad4c: xor    ebx,ebx
    0x26fad4e: jmp    26fb0dd
    0x26fad53: mov    rdi,r14
    0x26fad56: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fad5b: test   eax,eax
    0x26fad5d: je     26fb0cb
    0x26fad63: mov    rdi,r14
    0x26fad66: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fad6b: mov    rdi,r14
    0x26fad6e: mov    r14,rax
    0x26fad71: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fad76: lea    rcx,[rsp+0x60]
    0x26fad7b: mov    QWORD PTR [rsp+0x40],rcx
    0x26fad80: mov    r15,rax
    0x26fad83: lea    rax,[rsp+0x30]
    0x26fad88: mov    QWORD PTR [rsp+0x48],rax
    0x26fad8d: mov    rax,r15
    0x26fad90: sub    rax,r14
    0x26fad93: mov    rbx,rax
    0x26fad96: sar    rbx,0x3
    0x26fad9a: mov    ebp,0x0
    0x26fad9f: mov    r9d,0x0
    0x26fada5: cmp    rax,0x401
    0x26fadab: jl     26fadbb
    0x26fadad: mov    rdi,rbx
    0x26fadb0: call   1e170a0 <std::__1::pair<GameCore::Unit::Instance**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance*>(long)@plt>
    0x26fadb5: mov    rbp,rax
    0x26fadb8: mov    r9,rdx
    0x26fadbb: mov    rdi,r14
    0x26fadbe: mov    rsi,r15
    0x26fadc1: lea    r14,[rsp+0x40]
    0x26fadc6: mov    rdx,r14
    0x26fadc9: mov    rcx,rbx
    0x26fadcc: mov    r8,rbp
    0x26fadcf: call   2700350 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_6&, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_6&, std::__1::iterator_traits<GameCore::Unit::Instance**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance**>::value_type*, long)>
    0x26fadd4: test   rbp,rbp
    0x26fadd7: je     26fade1
    0x26fadd9: mov    rdi,rbp
    0x26faddc: call   1e79f60 <operator delete(void*)@plt>
    0x26fade1: lea    rbx,[rsp+0xd0]
    0x26fade9: mov    rdi,rbx
    0x26fadec: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fadf1: mov    rax,QWORD PTR [rax]
    0x26fadf4: mov    QWORD PTR [rsp+0x40],rax
    0x26fadf9: lea    rdi,[rsp+0xb8]
    0x26fae01: mov    rsi,r14
    0x26fae04: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26fae09: mov    r15,QWORD PTR [rsp+0x38]
    0x26fae0e: mov    rdi,rbx
    0x26fae11: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fae16: mov    rdi,QWORD PTR [rax]
    0x26fae19: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fae1e: mov    r14d,eax
    0x26fae21: lea    rbp,[rsp+0xa0]
    0x26fae29: mov    rdi,rbp
    0x26fae2c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fae31: mov    rbx,rax
    0x26fae34: mov    rdi,rbp
    0x26fae37: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fae3c: mov    rbp,rax
    0x26fae3f: mov    DWORD PTR [rsp+0x40],r14d
    0x26fae44: cmp    rbx,rbp
    0x26fae47: je     26fae65
    0x26fae49: lea    r14,[rsp+0x40]
    0x26fae4e: mov    esi,DWORD PTR [rbx]
    0x26fae50: mov    rdi,r14
    0x26fae53: call   2700f70 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_7::operator()(unsigned int) const>
    0x26fae58: test   al,al
    0x26fae5a: jne    26fae65
    0x26fae5c: add    rbx,0x4
    0x26fae60: cmp    rbp,rbx
    0x26fae63: jne    26fae4e
    0x26fae65: lea    rbp,[rsp+0xa0]
    0x26fae6d: mov    rdi,rbp
    0x26fae70: mov    rsi,rbx
    0x26fae73: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x26fae78: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fae7d: xor    esi,esi
    0x26fae7f: lea    rdi,[rsp+0xb8]
    0x26fae87: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26fae8c: mov    rdi,QWORD PTR [rax]
    0x26fae8f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fae94: mov    rdi,rbx
    0x26fae97: mov    rsi,rax
    0x26fae9a: lea    rdx,[rsp+0x30]
    0x26fae9f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26faea4: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26faea8: setle  bl
    0x26faeab: setle  BYTE PTR [r12+0x70]
    0x26faeb1: lea    r14,[rsp+0xd0]
    0x26faeb9: jmp    26fb0d5
    0x26faebe: mov    BYTE PTR [rsp+0x2a],cl
    0x26faec2: mov    rdi,rbp
    0x26faec5: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26faeca: test   eax,eax
    0x26faecc: mov    r15,QWORD PTR [rsp+0x38]
    0x26faed1: je     26fb4bb
    0x26faed7: lea    rdi,[rsp+0xd0]
    0x26faedf: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26faee4: mov    rdi,rbp
    0x26faee7: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26faeec: mov    r14,rax
    0x26faeef: mov    rdi,rbp
    0x26faef2: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26faef7: mov    r15,rax
    0x26faefa: cmp    r14,r15
    0x26faefd: jne    26faf4b
    0x26faeff: jmp    26faf90
    0x26faf04: mov    rbp,QWORD PTR [rsp+0x60]
    0x26faf09: mov    rdi,rbx
    0x26faf0c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26faf11: mov    rdi,rbp
    0x26faf14: mov    rsi,rax
    0x26faf17: lea    rdx,[rsp+0x30]
    0x26faf1c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26faf21: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26faf25: jg     26faf87
    0x26faf27: mov    BYTE PTR [r12+0x70],0x1
    0x26faf2d: mov    QWORD PTR [rsp+0x40],rbx
    0x26faf32: lea    rdi,[rsp+0xb8]
    0x26faf3a: lea    rsi,[rsp+0x40]
    0x26faf3f: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26faf44: mov    BYTE PTR [rsp+0x2a],0x1
    0x26faf49: jmp    26faf87
    0x26faf4b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26faf53: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26faf58: mov    esi,DWORD PTR [r14]
    0x26faf5b: mov    rdi,rax
    0x26faf5e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26faf63: mov    rbx,rax
    0x26faf66: test   rbx,rbx
    0x26faf69: je     26faf77
    0x26faf6b: mov    rdi,rbx
    0x26faf6e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26faf73: test   al,al
    0x26faf75: je     26faf04
    0x26faf77: lea    rdi,[rsp+0xd0]
    0x26faf7f: mov    rsi,r14
    0x26faf82: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26faf87: add    r14,0x4
    0x26faf8b: cmp    r15,r14
    0x26faf8e: jne    26faf4b
    0x26faf90: lea    rbp,[rsp+0xa0]
    0x26faf98: mov    rdi,rbp
    0x26faf9b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fafa0: mov    rbx,rax
    0x26fafa3: mov    rdi,rbp
    0x26fafa6: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fafab: mov    rdi,rbx
    0x26fafae: mov    rsi,rax
    0x26fafb1: lea    r14,[rsp+0xd0]
    0x26fafb9: mov    rdx,r14
    0x26fafbc: call   26fb760 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_3>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_3)>
    0x26fafc1: mov    rbx,rax
    0x26fafc4: mov    rdi,rbp
    0x26fafc7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fafcc: mov    rdi,rbp
    0x26fafcf: mov    rsi,rbx
    0x26fafd2: mov    rdx,rax
    0x26fafd5: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fafda: cmp    BYTE PTR [r12+0x70],0x0
    0x26fafe0: je     26fb0b8
    0x26fafe6: lea    rbx,[rsp+0xb8]
    0x26fafee: mov    rdi,rbx
    0x26faff1: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26faff6: mov    r14,rax
    0x26faff9: mov    rdi,rbx
    0x26faffc: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb001: lea    rcx,[rsp+0x60]
    0x26fb006: mov    QWORD PTR [rsp+0x40],rcx
    0x26fb00b: mov    r15,rax
    0x26fb00e: lea    rax,[rsp+0x30]
    0x26fb013: mov    QWORD PTR [rsp+0x48],rax
    0x26fb018: mov    rax,r15
    0x26fb01b: sub    rax,r14
    0x26fb01e: mov    rbx,rax
    0x26fb021: sar    rbx,0x3
    0x26fb025: mov    ebp,0x0
    0x26fb02a: mov    r9d,0x0
    0x26fb030: cmp    rax,0x401
    0x26fb036: jl     26fb046
    0x26fb038: mov    rdi,rbx
    0x26fb03b: call   1e5ce30 <std::__1::pair<GameCore::Unit::Instance const**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance const*>(long)@plt>
    0x26fb040: mov    rbp,rax
    0x26fb043: mov    r9,rdx
    0x26fb046: mov    rdi,r14
    0x26fb049: mov    rsi,r15
    0x26fb04c: lea    rdx,[rsp+0x40]
    0x26fb051: mov    rcx,rbx
    0x26fb054: mov    r8,rbp
    0x26fb057: call   26ff690 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_4&, GameCore::Unit::Instance const**>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_4&, std::__1::iterator_traits<GameCore::Unit::Instance const**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance const**>::value_type*, long)>
    0x26fb05c: test   rbp,rbp
    0x26fb05f: lea    r14,[rsp+0xd0]
    0x26fb067: je     26fb071
    0x26fb069: mov    rdi,rbp
    0x26fb06c: call   1e79f60 <operator delete(void*)@plt>
    0x26fb071: lea    rbp,[rsp+0xa0]
    0x26fb079: mov    rdi,rbp
    0x26fb07c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb081: mov    rbx,rax
    0x26fb084: mov    rdi,rbp
    0x26fb087: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb08c: mov    rdi,rbx
    0x26fb08f: mov    rsi,rax
    0x26fb092: lea    rdx,[rsp+0xb8]
    0x26fb09a: call   26fb7e0 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_5>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_5)>
    0x26fb09f: mov    rbx,rax
    0x26fb0a2: mov    rdi,rbp
    0x26fb0a5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb0aa: mov    rdi,rbp
    0x26fb0ad: mov    rsi,rbx
    0x26fb0b0: mov    rdx,rax
    0x26fb0b3: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fb0b8: mov    rdi,r14
    0x26fb0bb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb0c0: mov    al,BYTE PTR [rsp+0x2a]
    0x26fb0c4: mov    ebx,eax
    0x26fb0c6: jmp    26faccf
    0x26fb0cb: xor    ebx,ebx
    0x26fb0cd: lea    rbp,[rsp+0xa0]
    0x26fb0d5: mov    rdi,r14
    0x26fb0d8: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb0dd: mov    rdi,QWORD PTR [rsp+0xf8]
    0x26fb0e5: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fb0ea: test   rax,rax
    0x26fb0ed: je     26fb11b
    0x26fb0ef: mov    rdi,QWORD PTR [rsp+0xf8]
    0x26fb0f7: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fb0fc: cmp    BYTE PTR [rax],0x0
    0x26fb0ff: je     26fb11b
    0x26fb101: mov    BYTE PTR [r12+0x70],0x0
    0x26fb107: mov    DWORD PTR [rsp+0x2c],0x2
    0x26fb10f: xor    ebx,ebx
    0x26fb111: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb116: jmp    26fb5db
    0x26fb11b: test   BYTE PTR [rsp+0x70],0x1
    0x26fb120: jne    26fb15a
    0x26fb122: and    bl,0x1
    0x26fb125: or     bl,BYTE PTR [r12+0x70]
    0x26fb12a: je     26fb15a
    0x26fb12c: mov    rdi,r12
    0x26fb12f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb134: test   rax,rax
    0x26fb137: je     26fb146
    0x26fb139: mov    rdi,r12
    0x26fb13c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb141: cmp    DWORD PTR [rax],0x1
    0x26fb144: jne    26fb15a
    0x26fb146: xor    ebx,ebx
    0x26fb148: mov    DWORD PTR [rsp+0x2c],0x1
    0x26fb150: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb155: jmp    26fb5db
    0x26fb15a: lea    rbx,[rsp+0xb8]
    0x26fb162: mov    rdi,rbx
    0x26fb165: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb16a: mov    QWORD PTR [rsp+0x40],rax
    0x26fb16f: mov    rdi,rbx
    0x26fb172: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb177: mov    rbp,rax
    0x26fb17a: mov    rdi,rbx
    0x26fb17d: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb182: mov    rbx,rax
    0x26fb185: mov    eax,DWORD PTR [rsp+0x54]
    0x26fb189: mov    DWORD PTR [rsp+0x190],eax
    0x26fb190: lea    rdi,[rsp+0x194]
    0x26fb198: lea    rsi,[rsp+0x30]
    0x26fb19d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fb1a2: lea    rax,[rsp+0x60]
    0x26fb1a7: mov    QWORD PTR [rsp+0x1a0],rax
    0x26fb1af: cmp    rbp,rbx
    0x26fb1b2: je     26fb1d5
    0x26fb1b4: lea    r14,[rsp+0x190]
    0x26fb1bc: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fb1c0: mov    rdi,r14
    0x26fb1c3: call   2700f80 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_8::operator()(GameCore::Unit::Instance const*) const>
    0x26fb1c8: test   al,al
    0x26fb1ca: je     26fb1d5
    0x26fb1cc: add    rbp,0x8
    0x26fb1d0: cmp    rbx,rbp
    0x26fb1d3: jne    26fb1bc
    0x26fb1d5: mov    QWORD PTR [rsp+0x90],rbp
    0x26fb1dd: test   BYTE PTR [rsp+0x84],0x1
    0x26fb1e5: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb1ea: je     26fb30e
    0x26fb1f0: mov    eax,DWORD PTR [rsp+0x54]
    0x26fb1f4: test   eax,eax
    0x26fb1f6: jle    26fb30e
    0x26fb1fc: mov    rbx,QWORD PTR [rsp+0x40]
    0x26fb201: mov    rbp,QWORD PTR [rsp+0x90]
    0x26fb209: cmp    rbx,rbp
    0x26fb20c: je     26fb30e
    0x26fb212: lea    rax,[rsp+0xb8]
    0x26fb21a: mov    rdi,rax
    0x26fb21d: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb222: lea    rcx,[rsp+0x40]
    0x26fb227: mov    QWORD PTR [rsp+0x150],rcx
    0x26fb22f: lea    rcx,[rsp+0x90]
    0x26fb237: mov    QWORD PTR [rsp+0x158],rcx
    0x26fb23f: lea    rcx,[rsp+0x60]
    0x26fb244: mov    QWORD PTR [rsp+0x160],rcx
    0x26fb24c: mov    rcx,QWORD PTR [rsp+0x160]
    0x26fb254: mov    QWORD PTR [rsp+0x10],rcx
    0x26fb259: movups xmm0,XMMWORD PTR [rsp+0x150]
    0x26fb261: movups XMMWORD PTR [rsp],xmm0
    0x26fb265: mov    rdi,rbp
    0x26fb268: mov    rsi,rax
    0x26fb26b: call   26fb860 <void ASL::StdLib::Sort::sort<GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_9>(GameCore::Unit::Instance const**, GameCore::Unit::Instance const**, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_9)>
    0x26fb270: mov    rax,rbp
    0x26fb273: sub    rax,rbx
    0x26fb276: mov    rbp,QWORD PTR [rsp+0x40]
    0x26fb27b: add    rax,rbp
    0x26fb27e: mov    QWORD PTR [rsp+0x90],rax
    0x26fb286: lea    rdi,[rsp+0xb8]
    0x26fb28e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb293: lea    rcx,[rsp+0x40]
    0x26fb298: mov    QWORD PTR [rsp+0xd0],rcx
    0x26fb2a0: lea    rcx,[rsp+0x90]
    0x26fb2a8: mov    QWORD PTR [rsp+0xd8],rcx
    0x26fb2b0: lea    rcx,[rsp+0x54]
    0x26fb2b5: mov    QWORD PTR [rsp+0xe0],rcx
    0x26fb2bd: mov    rbx,rax
    0x26fb2c0: lea    rax,[rsp+0x60]
    0x26fb2c5: mov    QWORD PTR [rsp+0xe8],rax
    0x26fb2cd: cmp    rbp,rbx
    0x26fb2d0: je     26fb2f0
    0x26fb2d2: mov    rsi,QWORD PTR [rbp+0x0]
    0x26fb2d6: lea    rdi,[rsp+0xd0]
    0x26fb2de: call   2701ae0 <GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_10::operator()(GameCore::Unit::Instance const*) const>
    0x26fb2e3: test   al,al
    0x26fb2e5: je     26fb2f0
    0x26fb2e7: add    rbp,0x8
    0x26fb2eb: cmp    rbx,rbp
    0x26fb2ee: jne    26fb2d2
    0x26fb2f0: mov    rbx,QWORD PTR [rsp+0x90]
    0x26fb2f8: mov    QWORD PTR [rsp+0x40],rbx
    0x26fb2fd: mov    QWORD PTR [rsp+0x90],rbp
    0x26fb305: cmp    rbp,rbx
    0x26fb308: jne    26fb212
    0x26fb30e: mov    rbp,QWORD PTR [rsp+0x90]
    0x26fb316: lea    rdi,[rsp+0xb8]
    0x26fb31e: call   1e5ea00 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb323: mov    rbx,rax
    0x26fb326: mov    al,0x1
    0x26fb328: test   BYTE PTR [rsp+0x84],0x1
    0x26fb330: je     26fb356
    0x26fb332: mov    ecx,DWORD PTR [rsp+0x54]
    0x26fb336: test   ecx,ecx
    0x26fb338: je     26fb356
    0x26fb33a: sub    rbx,rbp
    0x26fb33d: shr    rbx,0x2
    0x26fb341: and    ebx,0xfffffffe
    0x26fb344: lea    rdi,[rsp+0xb8]
    0x26fb34c: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fb351: cmp    ebx,eax
    0x26fb353: setb   al
    0x26fb356: and    BYTE PTR [r12+0x70],al
    0x26fb35b: mov    esi,DWORD PTR [r12+0x74]
    0x26fb360: mov    rdi,r13
    0x26fb363: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fb368: lea    rbp,[rsp+0xa0]
    0x26fb370: lea    rbx,[rsp+0xb8]
    0x26fb378: test   al,al
    0x26fb37a: je     26fb391
    0x26fb37c: mov    esi,DWORD PTR [r12+0x74]
    0x26fb381: mov    rdi,r13
    0x26fb384: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fb389: mov    rdi,rax
    0x26fb38c: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26fb391: cmp    DWORD PTR [rsp+0x54],0x0
    0x26fb396: jle    26fb4af
    0x26fb39c: mov    rdi,rbp
    0x26fb39f: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26fb3a4: test   eax,eax
    0x26fb3a6: je     26fb4af
    0x26fb3ac: mov    rdi,rbx
    0x26fb3af: call   1f0a7a0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb3b4: mov    QWORD PTR [rsp+0x40],rax
    0x26fb3b9: mov    rdi,rbp
    0x26fb3bc: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb3c1: mov    rbx,rax
    0x26fb3c4: mov    rdi,rbp
    0x26fb3c7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb3cc: lea    rcx,[rsp+0x40]
    0x26fb3d1: mov    QWORD PTR [rsp+0x168],rcx
    0x26fb3d9: lea    rcx,[rsp+0x90]
    0x26fb3e1: mov    QWORD PTR [rsp+0x170],rcx
    0x26fb3e9: lea    rcx,[rsp+0x54]
    0x26fb3ee: mov    QWORD PTR [rsp+0x178],rcx
    0x26fb3f6: lea    rcx,[rsp+0x60]
    0x26fb3fb: mov    QWORD PTR [rsp+0x180],rcx
    0x26fb403: mov    rcx,QWORD PTR [rsp+0x88]
    0x26fb40b: mov    QWORD PTR [rsp+0x188],rcx
    0x26fb413: mov    rcx,QWORD PTR [rsp+0x188]
    0x26fb41b: mov    QWORD PTR [rsp+0x20],rcx
    0x26fb420: movups xmm0,XMMWORD PTR [rsp+0x168]
    0x26fb428: movups xmm1,XMMWORD PTR [rsp+0x178]
    0x26fb430: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26fb435: movups XMMWORD PTR [rsp],xmm0
    0x26fb439: mov    rdi,rbx
    0x26fb43c: mov    rsi,rax
    0x26fb43f: call   26fb890 <unsigned int* std::__1::remove_if<unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_11>(unsigned int*, unsigned int*, GameCore::AI::BehaviorTree::OperationMoveNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_11)>
    0x26fb444: mov    r14,rax
    0x26fb447: mov    rdi,rbp
    0x26fb44a: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb44f: mov    rbp,r14
    0x26fb452: cmp    r14,rax
    0x26fb455: je     26fb4d3
    0x26fb457: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fb45f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fb464: mov    esi,DWORD PTR [rbp+0x0]
    0x26fb467: mov    rdi,rax
    0x26fb46a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fb46f: test   rax,rax
    0x26fb472: je     26fb497
    0x26fb474: mov    rbx,QWORD PTR [rsp+0x60]
    0x26fb479: mov    rdi,rax
    0x26fb47c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fb481: mov    rdi,rbx
    0x26fb484: mov    rsi,rax
    0x26fb487: lea    rdx,[rsp+0x30]
    0x26fb48c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26fb491: cmp    eax,DWORD PTR [rsp+0x6c]
    0x26fb495: jle    26fb4cd
    0x26fb497: add    rbp,0x4
    0x26fb49b: lea    rdi,[rsp+0xa0]
    0x26fb4a3: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb4a8: cmp    rbp,rax
    0x26fb4ab: jne    26fb457
    0x26fb4ad: jmp    26fb4d3
    0x26fb4af: xor    eax,eax
    0x26fb4b1: mov    QWORD PTR [rsp+0x70],rax
    0x26fb4b6: jmp    26fb5ce
    0x26fb4bb: mov    al,BYTE PTR [rsp+0x2a]
    0x26fb4bf: mov    ebx,eax
    0x26fb4c1: jmp    26fb0dd
    0x26fb4c6: mov    ebp,ecx
    0x26fb4c8: jmp    26fb617
    0x26fb4cd: mov    BYTE PTR [r12+0x70],0x1
    0x26fb4d3: lea    rbx,[rsp+0xa0]
    0x26fb4db: mov    rdi,rbx
    0x26fb4de: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb4e3: mov    rdi,rbx
    0x26fb4e6: mov    rsi,r14
    0x26fb4e9: mov    rdx,rax
    0x26fb4ec: call   1e08e60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*, unsigned int*)@plt>
    0x26fb4f1: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fb4f7: je     26fb56b
    0x26fb4f9: mov    rdi,rbx
    0x26fb4fc: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fb501: mov    rbp,rax
    0x26fb504: mov    rdi,rbx
    0x26fb507: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fb50c: mov    r14,rax
    0x26fb50f: cmp    rbp,r14
    0x26fb512: je     26fb56b
    0x26fb514: xor    eax,eax
    0x26fb516: mov    QWORD PTR [rsp+0x70],rax
    0x26fb51b: mov    rdi,QWORD PTR [rsp+0x88]
    0x26fb523: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fb528: mov    esi,DWORD PTR [rbp+0x0]
    0x26fb52b: mov    rdi,rax
    0x26fb52e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fb533: test   rax,rax
    0x26fb536: je     26fb560
    0x26fb538: mov    rdi,rax
    0x26fb53b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fb540: mov    esi,DWORD PTR [r12+0x7c]
    0x26fb545: mov    edi,eax
    0x26fb547: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fb54c: mov    cl,0x1
    0x26fb54e: test   al,al
    0x26fb550: jne    26fb559
    0x26fb552: mov    rax,QWORD PTR [rsp+0x70]
    0x26fb557: mov    ecx,eax
    0x26fb559: mov    eax,ecx
    0x26fb55b: mov    QWORD PTR [rsp+0x70],rax
    0x26fb560: add    rbp,0x4
    0x26fb564: cmp    r14,rbp
    0x26fb567: jne    26fb51b
    0x26fb569: jmp    26fb572
    0x26fb56b: xor    eax,eax
    0x26fb56d: mov    QWORD PTR [rsp+0x70],rax
    0x26fb572: mov    esi,DWORD PTR [r12+0x78]
    0x26fb577: mov    rdi,r13
    0x26fb57a: call   1e7c920 <GameCore::AI::Operation::OperationTeam::HasUnitList(unsigned int) const@plt>
    0x26fb57f: lea    rbp,[rsp+0xa0]
    0x26fb587: test   al,al
    0x26fb589: je     26fb5a3
    0x26fb58b: mov    esi,DWORD PTR [r12+0x78]
    0x26fb590: mov    rdi,r13
    0x26fb593: call   1f54c00 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int)@plt>
    0x26fb598: mov    rdi,rax
    0x26fb59b: mov    rsi,rbp
    0x26fb59e: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fb5a3: mov    esi,DWORD PTR [r12+0x78]
    0x26fb5a8: mov    rdi,r13
    0x26fb5ab: call   1eb08b0 <GameCore::AI::Operation::OperationTeam::HasUnitListLocation(unsigned int) const@plt>
    0x26fb5b0: test   al,al
    0x26fb5b2: je     26fb5c9
    0x26fb5b4: mov    esi,DWORD PTR [r12+0x78]
    0x26fb5b9: mov    rdi,r13
    0x26fb5bc: call   1e014c0 <GameCore::AI::Operation::OperationTeam::GetUnitListLocation(unsigned int)@plt>
    0x26fb5c1: mov    rcx,QWORD PTR [rsp+0x30]
    0x26fb5c6: mov    QWORD PTR [rax],rcx
    0x26fb5c9: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb5ce: mov    bl,0x1
    0x26fb5d0: mov    DWORD PTR [rsp+0x84],0x0
    0x26fb5db: lea    rdi,[rsp+0xb8]
    0x26fb5e3: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb5e8: mov    rdi,rbp
    0x26fb5eb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb5f0: test   bl,bl
    0x26fb5f2: mov    rax,QWORD PTR [rsp+0x100]
    0x26fb5fa: mov    ebx,DWORD PTR [rsp+0x2c]
    0x26fb5fe: je     26fb670
    0x26fb600: add    r13,0x118
    0x26fb607: cmp    r13,rax
    0x26fb60a: jne    26fa42f
    0x26fb610: jmp    26fb656
    0x26fb612: mov    ebp,0x1
    0x26fb617: xor    ebx,ebx
    0x26fb619: mov    DWORD PTR [rsp+0x2c],ebp
    0x26fb61d: mov    r14,QWORD PTR [rsp+0x78]
    0x26fb622: mov    r15,QWORD PTR [rsp+0x38]
    0x26fb627: lea    rbp,[rsp+0xa0]
    0x26fb62f: jmp    26fb5db
    0x26fb631: mov    rdi,r12
    0x26fb634: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb639: test   rax,rax
    0x26fb63c: je     26fb684
    0x26fb63e: mov    rdi,r12
    0x26fb641: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fb646: xor    ecx,ecx
    0x26fb648: cmp    DWORD PTR [rax],0x0
    0x26fb64b: setne  cl
    0x26fb64e: lea    ebx,[rcx+rcx*1]
    0x26fb651: add    ebx,0x1
    0x26fb654: jmp    26fb670
    0x26fb656: mov    ebx,0x2
    0x26fb65b: test   BYTE PTR [rsp+0x70],0x1
    0x26fb660: jne    26fb670
    0x26fb662: cmp    BYTE PTR [r12+0x70],0x1
    0x26fb668: mov    ebx,0x1
    0x26fb66d: adc    ebx,0x0
    0x26fb670: mov    eax,ebx
    0x26fb672: add    rsp,0x1a8
    0x26fb679: pop    rbx
    0x26fb67a: pop    r12
    0x26fb67c: pop    r13
    0x26fb67e: pop    r14
    0x26fb680: pop    r15
    0x26fb682: pop    rbp
    0x26fb683: ret
    0x26fb684: mov    ebx,0x3
    0x26fb689: jmp    26fb670
    0x26fb68b: jmp    26fb6d2
    0x26fb68d: mov    rbx,rax
    0x26fb690: test   rbp,rbp
    0x26fb693: je     26fb6d5
    0x26fb695: mov    rdi,rbp
    0x26fb698: call   1e79f60 <operator delete(void*)@plt>
    0x26fb69d: jmp    26fb6d5
    0x26fb69f: jmp    26fb6d2
    0x26fb6a1: jmp    26fb733
    0x26fb6a6: jmp    26fb702
    0x26fb6a8: mov    rbx,rax
    0x26fb6ab: test   rbp,rbp
    0x26fb6ae: je     26fb705
    0x26fb6b0: mov    rdi,rbp
    0x26fb6b3: call   1e79f60 <operator delete(void*)@plt>
    0x26fb6b8: jmp    26fb705
    0x26fb6ba: jmp    26fb733
    0x26fb6bc: jmp    26fb733
    0x26fb6be: jmp    26fb733
    0x26fb6c0: jmp    26fb733
    0x26fb6c2: jmp    26fb733
    0x26fb6c4: jmp    26fb702
    0x26fb6c6: jmp    26fb733
    0x26fb6c8: jmp    26fb733
    0x26fb6ca: jmp    26fb733
    0x26fb6cc: jmp    26fb733
    0x26fb6ce: jmp    26fb733
    0x26fb6d0: jmp    26fb733
    0x26fb6d2: mov    rbx,rax
    0x26fb6d5: lea    rdi,[rsp+0xd0]
    0x26fb6dd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb6e2: jmp    26fb736
    0x26fb6e4: jmp    26fb733
    0x26fb6e6: jmp    26fb733
    0x26fb6e8: mov    rbx,rax
    0x26fb6eb: test   rbp,rbp
    0x26fb6ee: je     26fb736
    0x26fb6f0: mov    rdi,rbp
    0x26fb6f3: call   1e79f60 <operator delete(void*)@plt>
    0x26fb6f8: jmp    26fb736
    0x26fb6fa: jmp    26fb733
    0x26fb6fc: jmp    26fb733
    0x26fb6fe: jmp    26fb733
    0x26fb700: jmp    26fb733
    0x26fb702: mov    rbx,rax
    0x26fb705: lea    rdi,[rsp+0xd0]
    0x26fb70d: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb712: jmp    26fb736
    0x26fb714: jmp    26fb733
    0x26fb716: jmp    26fb733
    0x26fb718: mov    rbx,rax
    0x26fb71b: jmp    26fb743
    0x26fb71d: mov    rbx,rax
    0x26fb720: jmp    26fb743
    0x26fb722: mov    rbx,rax
    0x26fb725: jmp    26fb743
    0x26fb727: jmp    26fb733
    0x26fb729: mov    rbx,rax
    0x26fb72c: jmp    26fb743
    0x26fb72e: mov    rbx,rax
    0x26fb731: jmp    26fb743
    0x26fb733: mov    rbx,rax
    0x26fb736: lea    rdi,[rsp+0xb8]
    0x26fb73e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb743: lea    rdi,[rsp+0xa0]
    0x26fb74b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fb750: mov    rdi,rbx
    0x26fb753: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    auto& state = data.get<OperationMoveData>();
    state.GoodPosition = false;
    if (!operationNpc(owner)) return BT_FAILURE;
    auto* operation = currentTree.EditOperation();
    if (!operation) return BT_ERROR;
    const auto& map = *owner.game->map;
    const int spacing = state.InterUnitDistance.Get() ? *state.InterUnitDistance.Get() : 1;
    const int near = state.NearestUnit.Get() ? *state.NearestUnit.Get() : 0;
    if (near < 0) return BT_ERROR;
    if (state.LeaderAiType == UnitAITypes{0}) {
        state.LeaderAiType = UnitAITypes{-1};
        if (const auto* tag = state.LeaderUnitTag.Get()) {
            const auto hash = Utilities::MakeHash(tag->c_str());
            for (const auto& type : Definitions::GetUnitAiTypeDefinitions()) {
                if (type->GetAiTypeHash() != hash) continue;
                state.LeaderAiType = UnitAITypes(type->GetCollectionIndex());
                break;
            }
        }
    }
    if (!state.VerifyRequestId)
        for (auto& team : *operation) state.VerifyRequestId = team.AddUnitList();
    if (!state.RequestId)
        for (auto& team : *operation) state.RequestId = team.AddUnitList();

    const auto find = [&](unsigned id) { return owner.roster->grants.FindByID(id); };
    const auto leader = [&](const Unit::Instance* unit) {
        return UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), state.LeaderAiType);
    };
    const bool needLeader = state.LeaderAiType != UnitAITypes{-1};
    bool first = true, waitingForLeader = false;
    for (auto& team : *operation) {
        if (team.IsReady(&owner, operation->IsEmergencyOperation()) && !team.size()) continue;
        const int position = state.MovePosition.Get() ? *state.MovePosition.Get() : 1;
        if (unsigned(position) >= team.m_opPositions.size()) return BT_ERROR;
        auto point = team.GetOpPosition(Operation::OPERATION_POINTS(position));
        if (!point.IsValid()) return position == 0 ? BT_SUCCESS : BT_FAILURE;
        IdList verify;
        if (state.VerifyRequestId && team.HasUnitList(state.VerifyRequestId)) {
            verify = team.GetUnitList(state.VerifyRequestId);
            if (team.GetUnitListLocation(state.VerifyRequestId) != point) verify.clear();
        } else {
            for (auto id : team) verify.push_back(id);
        }
        if (!state.IgnoreNewRecruits.Get() || !*state.IgnoreNewRecruits.Get()) {
            const auto& recruits = team.GetNewUnits();
            verify.insert(verify.end(), recruits.begin(), recruits.end());
        }

        bool hasLeader = !needLeader;
        MoveCandidates units;
        units.reserve(team.size());
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || owner.GetUnits()->movement.units.at(unit->GetID()).GetMovementModifiers().CanParadrop()) continue;
            if (std::find(verify.begin(), verify.end(), id) == verify.end()) {
                units.push_back(unit);
            } else {
                if (!needLeader || !leader(unit)) continue;
                std::erase(verify, unit->GetID());
                waitingForLeader = true;
            }
            if (!needLeader || !leader(unit)) continue;
            const auto canMove = [&](unsigned flags) {
                const Simulation::SkipTurn::MoveExecution preview(owner.game->commands->worlds.formation->operations(*unit));
                return preview.TestMoveTo(point, flags) != 0;
            };
            if (unit->GetLocation() == point || canMove(0x14)) {
                if (position == 0 && pastRally(unit->GetLocation(), point,
                                             team.GetOpPosition(Operation::OPERATION_POINTS{1}))) return BT_SUCCESS;
            } else {
                if (position != 1) return BT_SUCCESS;
                if (!operation->HasBackupTarget()) return BT_FAILURE;
                operation->SwitchToBackupTarget();
                point = operation->GetTargetPoint();
                if (!canMove(0)) return BT_FAILURE;
            }
            hasLeader = true;
        }
        if (!currentTree.CanRecruit() && !hasLeader) return BT_FAILURE;

        const auto distance = [&](const Unit::Instance* unit) { return map.GetPlotDistance(unit->GetLocation(), point); };
        const auto closer = [&](auto* a, auto* b) { return distance(a) < distance(b); };
        std::stable_sort(units.begin(), units.end(), closer);
        bool reachable = false;
        if (first && !units.empty()) {
            state.GoodPosition = distance(units.front()) <= near;
            reachable = state.GoodPosition;
            if (!state.GoodPosition) {
                auto* selected = units.front();
                if (hasLeader) {
                    auto it = std::find_if(units.begin(), units.end(), leader);
                    if (it != units.end()) selected = *it;
                }
                if (const auto* planner = selected->GetAiPlanner())
                    reachable = planner->CanReach(point, 1, true, near, nullptr);
                IdList dead;
                for (auto id : verify) {
                    const auto* unit = find(id);
                    if (!unit || unit->operations.IsDelayedDeath()) dead.push_back(id);
                    else if (distance(unit) <= near) {
                        reachable = state.GoodPosition = true;
                        units.push_back(unit);
                    }
                }
                std::erase_if(verify, [&](auto id) { return std::find(dead.begin(), dead.end(), id) != dead.end(); });
                if (state.GoodPosition) {
                    std::stable_sort(units.begin(), units.end(), closer);
                    std::erase_if(verify, [&](auto id) {
                        return std::ranges::any_of(units, [&](auto* unit) { return unit->GetID() == id; });
                    });
                }
            }
        } else if (!verify.empty()) {
            MoveCandidates saved;
            for (auto id : verify)
                if (auto* unit = find(id)) saved.push_back(unit);
            if (!saved.empty()) {
                std::stable_sort(saved.begin(), saved.end(), closer);
                units.push_back(saved.front());
                const auto promoted = std::find(verify.begin(), verify.end(), saved.front()->GetID());
                if (promoted != verify.end()) verify.erase(promoted);
                reachable = state.GoodPosition = distance(units.front()) <= near;
            }
        }
        if (state.AlwaysRunning.Get() && *state.AlwaysRunning.Get()) {
            state.GoodPosition = false;
            return BT_RUNNING;
        }
        if (!waitingForLeader && (reachable || state.GoodPosition) && position == 1) return BT_SUCCESS;

        auto connected = connectedEnd(units, map, point, spacing, first);
        if (first && spacing && 2 * (units.end() - connected) >= std::ssize(units)) state.GoodPosition = false;
        if (team.HasUnitList(state.RequestId)) team.GetUnitList(state.RequestId).clear();
        waitingForLeader = false;
        if (spacing > 0 && !verify.empty()) {
            const auto removed = std::remove_if(verify.begin(), verify.end(), [&](unsigned id) {
                auto* unit = find(id);
                if (!unit) return true;
                return std::any_of(units.begin(), connected, [&](auto* member) {
                    return map.GetPlotDistance(unit->GetLocation(), member->GetLocation()) <= spacing;
                });
            });
            // Native code examines the compacted tail before erasing it.
            for (auto it = removed; it != verify.end(); ++it) {
                if (auto* unit = find(*it); unit && distance(unit) <= near) {
                    state.GoodPosition = true;
                    break;
                }
            }
            verify.erase(removed, verify.end());
            if (needLeader)
                for (auto id : verify)
                    if (auto* unit = find(id); unit && leader(unit)) waitingForLeader = true;
            if (team.HasUnitList(state.VerifyRequestId)) team.GetUnitList(state.VerifyRequestId) = verify;
            if (team.HasUnitListLocation(state.VerifyRequestId)) team.GetUnitListLocation(state.VerifyRequestId) = point;
        }
        first = false;
    }
    return !waitingForLeader && state.GoodPosition ? BT_SUCCESS : BT_RUNNING;
}

// XP2 pending 0x26fb920
const char * OperationMoveNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fb920: push   rbp
    0x26fb921: push   r15
    0x26fb923: push   r14
    0x26fb925: push   r13
    0x26fb927: push   r12
    0x26fb929: push   rbx
    0x26fb92a: push   rax
    0x26fb92b: mov    r14,rcx
    0x26fb92e: mov    rbp,rdx
    0x26fb931: mov    r12d,esi
    0x26fb934: mov    rbx,rdi
    0x26fb937: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb93c: test   rax,rax
    0x26fb93f: je     26fb94e
    0x26fb941: mov    rdi,rbx
    0x26fb944: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26fb949: mov    r13d,DWORD PTR [rax]
    0x26fb94c: jmp    26fb951
    0x26fb94e: xor    r13d,r13d
    0x26fb951: mov    rdi,rbp
    0x26fb954: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fb959: mov    r15,rax
    0x26fb95c: test   r15,r15
    0x26fb95f: je     26fb98a
    0x26fb961: lea    rbp,[rip+0x81d974]        # 2f192dc <typeinfo name for GameCore::AI::PlayerComponent+0x8c>
    0x26fb968: test   r12d,r12d
    0x26fb96b: je     26fbaae
    0x26fb971: cmp    r12d,0x5
    0x26fb975: je     26fbaae
    0x26fb97b: cmp    BYTE PTR [rbx+0x70],0x0
    0x26fb97f: je     26fb996
    0x26fb981: lea    rsi,[rip+0x80b7b3]        # 2f0713b <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x13b>
    0x26fb988: jmp    26fb99d
    0x26fb98a: lea    rbp,[rip+0x80b79d]        # 2f0712e <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x12e>
    0x26fb991: jmp    26fbaae
    0x26fb996: lea    rsi,[rip+0x80b7b2]        # 2f0714f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x14f>
    0x26fb99d: mov    rdi,r14
    0x26fb9a0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26fb9a5: mov    rdi,rsp
    0x26fb9a8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26fb9ad: mov    rdi,r15
    0x26fb9b0: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fb9b5: mov    rbx,rax
    0x26fb9b8: mov    rdi,r15
    0x26fb9bb: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fb9c0: mov    r15,rax
    0x26fb9c3: cmp    rbx,r15
    0x26fb9c6: je     26fba9b
    0x26fb9cc: mov    ebp,r13d
    0x26fb9cf: lea    r12,[rip+0x80b52a]        # 2f06f00 <typeinfo name for GameCore::AI::BehaviorTree::OperationSiegeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_7+0x90>
    0x26fb9d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fb9e0: mov    rdi,rbx
    0x26fb9e3: mov    esi,r13d
    0x26fb9e6: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fb9eb: cmp    r13d,0x5
    0x26fb9ef: ja     26fba80
    0x26fb9f5: movsxd rcx,DWORD PTR [r12+rbp*4]
    0x26fb9f9: add    rcx,r12
    0x26fb9fc: jmp    rcx
    0x26fb9fe: mov    edx,DWORD PTR [rax]
    0x26fba00: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba03: xor    eax,eax
    0x26fba05: mov    rdi,rsp
    0x26fba08: lea    rsi,[rip+0x80b74b]        # 2f0715a <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x15a>
    0x26fba0f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba14: jmp    26fba80
    0x26fba16: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba20: mov    edx,DWORD PTR [rax]
    0x26fba22: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba25: xor    eax,eax
    0x26fba27: mov    rdi,rsp
    0x26fba2a: lea    rsi,[rip+0x80b75e]        # 2f0718f <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x18f>
    0x26fba31: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba36: jmp    26fba80
    0x26fba38: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba40: mov    edx,DWORD PTR [rax]
    0x26fba42: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba45: xor    eax,eax
    0x26fba47: mov    rdi,rsp
    0x26fba4a: lea    rsi,[rip+0x80b71f]        # 2f07170 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x170>
    0x26fba51: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba56: jmp    26fba80
    0x26fba58: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fba60: mov    edx,DWORD PTR [rax]
    0x26fba62: mov    ecx,DWORD PTR [rax+0x4]
    0x26fba65: xor    eax,eax
    0x26fba67: mov    rdi,rsp
    0x26fba6a: lea    rsi,[rip+0x80b717]        # 2f07188 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x188>
    0x26fba71: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26fba76: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fba80: mov    rdi,r14
    0x26fba83: mov    rsi,rsp
    0x26fba86: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26fba8b: add    rbx,0x118
    0x26fba92: cmp    r15,rbx
    0x26fba95: jne    26fb9e0
    0x26fba9b: mov    rdi,r14
    0x26fba9e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fbaa3: mov    rbp,rax
    0x26fbaa6: mov    rdi,rsp
    0x26fbaa9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbaae: mov    rax,rbp
    0x26fbab1: add    rsp,0x8
    0x26fbab5: pop    rbx
    0x26fbab6: pop    r12
    0x26fbab8: pop    r13
    0x26fbaba: pop    r14
    0x26fbabc: pop    r15
    0x26fbabe: pop    rbp
    0x26fbabf: ret
    0x26fbac0: jmp    26fbac6
    0x26fbac2: jmp    26fbac6
    0x26fbac4: jmp    26fbac6
    0x26fbac6: mov    rbx,rax
    0x26fbac9: mov    rdi,rsp
    0x26fbacc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26fbad1: mov    rdi,rbx
    0x26fbad4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fb920);
}

// Linux XP2 RVA 0x26fbae0
void OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fbae0: push   rbp
    0x26fbae1: push   r15
    0x26fbae3: push   r14
    0x26fbae5: push   r13
    0x26fbae7: push   r12
    0x26fbae9: push   rbx
    0x26fbaea: sub    rsp,0x1f8
    0x26fbaf1: mov    QWORD PTR [rsp+0x28],rcx
    0x26fbaf6: mov    rbx,rsi
    0x26fbaf9: mov    rbp,rdi
    0x26fbafc: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbb01: test   rax,rax
    0x26fbb04: mov    QWORD PTR [rsp+0x58],rbp
    0x26fbb09: je     26fbb1b
    0x26fbb0b: mov    rdi,rbp
    0x26fbb0e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbb13: mov    eax,DWORD PTR [rax]
    0x26fbb15: mov    DWORD PTR [rsp+0x44],eax
    0x26fbb19: jmp    26fbb23
    0x26fbb1b: mov    DWORD PTR [rsp+0x44],0x0
    0x26fbb23: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26fbb28: mov    QWORD PTR [rsp],rax
    0x26fbb2c: mov    rdi,rbx
    0x26fbb2f: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26fbb34: mov    rbx,rax
    0x26fbb37: mov    rdi,rbx
    0x26fbb3a: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fbb3f: mov    r13,rax
    0x26fbb42: mov    QWORD PTR [rsp+0x50],rbx
    0x26fbb47: mov    rdi,rbx
    0x26fbb4a: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fbb4f: mov    r14,rax
    0x26fbb52: cmp    r13,r14
    0x26fbb55: je     26fbbd0
    0x26fbb57: nop    WORD PTR [rax+rax*1+0x0]
    0x26fbb60: mov    rdi,r13
    0x26fbb63: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fbb68: mov    rbx,rax
    0x26fbb6b: mov    rdi,r13
    0x26fbb6e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fbb73: mov    r12,rax
    0x26fbb76: cmp    rbx,r12
    0x26fbb79: je     26fbbc4
    0x26fbb7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fbb80: mov    ebp,DWORD PTR [rbx]
    0x26fbb82: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbb87: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fbb8c: mov    rdi,rax
    0x26fbb8f: mov    esi,ebp
    0x26fbb91: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fbb96: mov    r15,rax
    0x26fbb99: test   r15,r15
    0x26fbb9c: je     26fbbbb
    0x26fbb9e: mov    rdi,r15
    0x26fbba1: call   1f66b90 <GameCore::Unit::Instance::HasPendingOperations() const@plt>
    0x26fbba6: test   al,al
    0x26fbba8: je     26fbbbb
    0x26fbbaa: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fbbaf: mov    rcx,QWORD PTR [rax]
    0x26fbbb2: mov    rdi,rax
    0x26fbbb5: mov    rsi,r15
    0x26fbbb8: call   QWORD PTR [rcx+0x70]
    0x26fbbbb: add    rbx,0x4
    0x26fbbbf: cmp    r12,rbx
    0x26fbbc2: jne    26fbb80
    0x26fbbc4: add    r13,0x118
    0x26fbbcb: cmp    r13,r14
    0x26fbbce: jne    26fbb60
    0x26fbbd0: mov    rbp,QWORD PTR [rsp+0x50]
    0x26fbbd5: mov    rdi,rbp
    0x26fbbd8: call   1e58290 <GameCore::AI::Operation::Operation::IsReady() const@plt>
    0x26fbbdd: test   al,al
    0x26fbbdf: mov    r12,QWORD PTR [rsp+0x58]
    0x26fbbe4: je     26fbbfa
    0x26fbbe6: cmp    BYTE PTR [r12+0x70],0x0
    0x26fbbec: je     26fbbfa
    0x26fbbee: cmp    DWORD PTR [r12+0x7c],0xffffffff
    0x26fbbf4: je     26fc870
    0x26fbbfa: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbbff: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26fbc04: test   al,al
    0x26fbc06: jne    26fc870
    0x26fbc0c: mov    rdi,rbp
    0x26fbc0f: call   1e04980 <GameCore::AI::Operation::Operation::GetCombatStrength() const@plt>
    0x26fbc14: mov    r14d,eax
    0x26fbc17: mov    rdi,rbp
    0x26fbc1a: call   1e551b0 <GameCore::AI::Operation::Operation::GetTargetStrength() const@plt>
    0x26fbc1f: mov    r15d,eax
    0x26fbc22: lea    rbx,[r12+0x30]
    0x26fbc27: mov    rdi,rbx
    0x26fbc2a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbc2f: test   rax,rax
    0x26fbc32: je     26fbc44
    0x26fbc34: mov    rdi,rbx
    0x26fbc37: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26fbc3c: mov    eax,DWORD PTR [rax]
    0x26fbc3e: mov    DWORD PTR [rsp+0x34],eax
    0x26fbc42: jmp    26fbc4c
    0x26fbc44: mov    DWORD PTR [rsp+0x34],0x1
    0x26fbc4c: mov    rdi,rbp
    0x26fbc4f: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26fbc54: mov    rbx,rax
    0x26fbc57: mov    rdi,rbp
    0x26fbc5a: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26fbc5f: mov    r13,rax
    0x26fbc62: cmp    rbx,r13
    0x26fbc65: je     26fc870
    0x26fbc6b: lea    rax,[r12+0x60]
    0x26fbc70: mov    QWORD PTR [rsp+0x78],rax
    0x26fbc75: mov    DWORD PTR [rsp+0x74],r14d
    0x26fbc7a: mov    DWORD PTR [rsp+0x70],r15d
    0x26fbc7f: mov    QWORD PTR [rsp+0xb8],r13
    0x26fbc87: jmp    26fc500
    0x26fbc8c: mov    rdi,QWORD PTR [rsp]
    0x26fbc90: mov    rax,QWORD PTR [rdi]
    0x26fbc93: call   QWORD PTR [rax+0xc0]
    0x26fbc99: mov    rbx,rax
    0x26fbc9c: mov    r15,QWORD PTR [rsp+0x58]
    0x26fbca1: mov    rdi,rbp
    0x26fbca4: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26fbca9: mov    rdi,rbx
    0x26fbcac: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbcb1: mov    edx,eax
    0x26fbcb3: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26fbcb8: mov    r14,rax
    0x26fbcbb: mov    eax,DWORD PTR [rsp+0x70]
    0x26fbcbf: cmp    DWORD PTR [rsp+0x74],eax
    0x26fbcc3: jge    26fbcf2
    0x26fbcc5: xor    esi,esi
    0x26fbcc7: mov    rdi,rbp
    0x26fbcca: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26fbccf: test   eax,eax
    0x26fbcd1: je     26fbcec
    0x26fbcd3: mov    rdi,rbp
    0x26fbcd6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbcdb: mov    esi,0x2
    0x26fbce0: mov    rdi,rax
    0x26fbce3: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26fbce8: test   al,al
    0x26fbcea: je     26fbcf2
    0x26fbcec: or     r13d,0x8
    0x26fbcf0: jmp    26fbd1d
    0x26fbcf2: xor    esi,esi
    0x26fbcf4: mov    rdi,rbp
    0x26fbcf7: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26fbcfc: test   eax,eax
    0x26fbcfe: jne    26fbd1d
    0x26fbd00: mov    rdi,rbp
    0x26fbd03: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd08: mov    rdi,rax
    0x26fbd0b: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbd10: mov    ecx,r13d
    0x26fbd13: or     ecx,0x8
    0x26fbd16: cmp    eax,0x1
    0x26fbd19: cmove  r13d,ecx
    0x26fbd1d: mov    rdi,rbp
    0x26fbd20: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26fbd25: cmp    eax,0x2
    0x26fbd28: jne    26fbd4e
    0x26fbd2a: mov    rdi,rbp
    0x26fbd2d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd32: mov    esi,0x3
    0x26fbd37: mov    rdi,rax
    0x26fbd3a: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26fbd3f: mov    ecx,r13d
    0x26fbd42: or     ecx,0x8000
    0x26fbd48: test   al,al
    0x26fbd4a: cmove  r13d,ecx
    0x26fbd4e: mov    rdi,rbp
    0x26fbd51: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbd56: mov    rdi,rax
    0x26fbd59: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbd5e: xor    ebx,ebx
    0x26fbd60: cmp    eax,0x1
    0x26fbd63: ja     26fbd86
    0x26fbd65: mov    rdi,rbp
    0x26fbd68: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fbd6d: mov    esi,DWORD PTR [r15+0x7c]
    0x26fbd71: mov    edi,eax
    0x26fbd73: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fbd78: test   al,al
    0x26fbd7a: jne    26fbd86
    0x26fbd7c: mov    rdi,rbp
    0x26fbd7f: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26fbd84: mov    ebx,eax
    0x26fbd86: mov    eax,DWORD PTR [rsp+0x34]
    0x26fbd8a: cmp    eax,ebx
    0x26fbd8c: cmovle ebx,eax
    0x26fbd8f: mov    rdi,rbp
    0x26fbd92: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fbd97: mov    rdi,rax
    0x26fbd9a: mov    rsi,r12
    0x26fbd9d: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26fbda2: test   al,al
    0x26fbda4: je     26fbe37
    0x26fbdaa: mov    QWORD PTR [rsp+0x1b0],0x0
    0x26fbdb6: mov    edx,0x40
    0x26fbdbb: xor    ecx,ecx
    0x26fbdbd: mov    r8d,0x7fffffff
    0x26fbdc3: mov    rdi,rbp
    0x26fbdc6: mov    rsi,r12
    0x26fbdc9: lea    r9,[rsp+0x190]
    0x26fbdd1: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x26fbdd6: test   eax,eax
    0x26fbdd8: je     26fbdf2
    0x26fbdda: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fbddf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fbde4: mov    edi,eax
    0x26fbde6: mov    rsi,r14
    0x26fbde9: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x26fbdee: test   al,al
    0x26fbdf0: je     26fbe01
    0x26fbdf2: lea    rdi,[rsp+0x190]
    0x26fbdfa: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fbdff: jmp    26fbe2b
    0x26fbe01: mov    rdi,rbp
    0x26fbe04: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbe09: xor    edx,edx
    0x26fbe0b: mov    rdi,rax
    0x26fbe0e: mov    rsi,r14
    0x26fbe11: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26fbe16: mov    r14d,eax
    0x26fbe19: lea    rdi,[rsp+0x190]
    0x26fbe21: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fbe26: test   r14d,r14d
    0x26fbe29: je     26fbe37
    0x26fbe2b: test   ebx,ebx
    0x26fbe2d: mov    eax,0x1
    0x26fbe32: cmovle ebx,eax
    0x26fbe35: jmp    26fbe85
    0x26fbe37: cmp    DWORD PTR [rsp+0x34],0x0
    0x26fbe3c: jle    26fbe85
    0x26fbe3e: cmp    DWORD PTR [r15+0x7c],0xffffffff
    0x26fbe43: je     26fbe85
    0x26fbe45: mov    rdi,rbp
    0x26fbe48: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fbe4d: mov    rdi,rax
    0x26fbe50: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fbe55: cmp    eax,0x1
    0x26fbe58: jne    26fbe85
    0x26fbe5a: mov    rdi,rbp
    0x26fbe5d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fbe62: mov    esi,DWORD PTR [r15+0x7c]
    0x26fbe66: mov    edi,eax
    0x26fbe68: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x26fbe6d: test   al,al
    0x26fbe6f: mov    r15,QWORD PTR [rsp+0x10]
    0x26fbe74: jne    26fbe80
    0x26fbe76: test   ebx,ebx
    0x26fbe78: mov    eax,0x1
    0x26fbe7d: cmovle ebx,eax
    0x26fbe80: mov    r14d,ebx
    0x26fbe83: jmp    26fbe8d
    0x26fbe85: mov    r14d,ebx
    0x26fbe88: mov    r15,QWORD PTR [rsp+0x10]
    0x26fbe8d: lea    rdi,[rsp+0xd0]
    0x26fbe95: mov    rsi,r12
    0x26fbe98: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fbe9d: test   r15,r15
    0x26fbea0: je     26fbf55
    0x26fbea6: mov    edx,0x2
    0x26fbeab: xor    ecx,ecx
    0x26fbead: mov    rdi,r15
    0x26fbeb0: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbeb5: mov    r8d,r14d
    0x26fbeb8: mov    r9,r12
    0x26fbebb: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fbec0: test   al,al
    0x26fbec2: je     26fbf55
    0x26fbec8: mov    rdi,QWORD PTR [rsp]
    0x26fbecc: mov    rax,QWORD PTR [rdi]
    0x26fbecf: mov    rsi,r12
    0x26fbed2: call   QWORD PTR [rax+0x78]
    0x26fbed5: mov    rdi,rax
    0x26fbed8: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbedd: test   rax,rax
    0x26fbee0: je     26fbfb1
    0x26fbee6: mov    rdi,QWORD PTR [rsp]
    0x26fbeea: mov    rax,QWORD PTR [rdi]
    0x26fbeed: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbef2: call   QWORD PTR [rax+0x78]
    0x26fbef5: mov    rdi,rax
    0x26fbef8: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbefd: test   rax,rax
    0x26fbf00: je     26fbfb1
    0x26fbf06: mov    rdi,QWORD PTR [rsp]
    0x26fbf0a: mov    rax,QWORD PTR [rdi]
    0x26fbf0d: mov    rsi,r12
    0x26fbf10: call   QWORD PTR [rax+0x78]
    0x26fbf13: mov    rdi,rax
    0x26fbf16: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf1b: mov    rdi,rax
    0x26fbf1e: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbf23: mov    ebx,eax
    0x26fbf25: mov    rdi,QWORD PTR [rsp]
    0x26fbf29: mov    rax,QWORD PTR [rdi]
    0x26fbf2c: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fbf31: call   QWORD PTR [rax+0x78]
    0x26fbf34: mov    rdi,rax
    0x26fbf37: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf3c: mov    rdi,rax
    0x26fbf3f: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbf44: test   r14d,r14d
    0x26fbf47: jle    26fbfb1
    0x26fbf49: cmp    ebx,eax
    0x26fbf4b: mov    ebx,r14d
    0x26fbf4e: jne    26fbf60
    0x26fbf50: jmp    26fc087
    0x26fbf55: mov    ebx,r14d
    0x26fbf58: test   ebx,ebx
    0x26fbf5a: jle    26fc087
    0x26fbf60: mov    rax,QWORD PTR [rsp+0xd0]
    0x26fbf68: mov    QWORD PTR [rsp+0x20],rax
    0x26fbf6d: mov    DWORD PTR [rsp+0x108],0xffffffff
    0x26fbf78: mov    rdi,QWORD PTR [rsp]
    0x26fbf7c: mov    rax,QWORD PTR [rdi]
    0x26fbf7f: mov    rsi,r12
    0x26fbf82: call   QWORD PTR [rax+0x78]
    0x26fbf85: mov    rdi,rax
    0x26fbf88: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbf8d: test   rax,rax
    0x26fbf90: je     26fbfb9
    0x26fbf92: mov    rdi,QWORD PTR [rsp]
    0x26fbf96: mov    rax,QWORD PTR [rdi]
    0x26fbf99: mov    rsi,r12
    0x26fbf9c: call   QWORD PTR [rax+0x78]
    0x26fbf9f: mov    rdi,rax
    0x26fbfa2: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x26fbfa7: mov    rdi,rax
    0x26fbfaa: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x26fbfaf: jmp    26fbfbe
    0x26fbfb1: mov    ebx,r14d
    0x26fbfb4: jmp    26fc087
    0x26fbfb9: mov    eax,0xffffffff
    0x26fbfbe: mov    BYTE PTR [rsp+0x90],0x0
    0x26fbfc6: mov    rbx,QWORD PTR [rsp]
    0x26fbfca: lea    rcx,[rsp+0x108]
    0x26fbfd2: mov    QWORD PTR [rsp+0x160],rcx
    0x26fbfda: lea    rcx,[rsp+0x90]
    0x26fbfe2: mov    QWORD PTR [rsp+0x168],rcx
    0x26fbfea: mov    rcx,rsp
    0x26fbfed: mov    QWORD PTR [rsp+0x170],rcx
    0x26fbff5: mov    QWORD PTR [rsp+0x178],r12
    0x26fbffd: mov    DWORD PTR [rsp+0x180],eax
    0x26fc004: mov    QWORD PTR [rsp+0x188],rbp
    0x26fc00c: sub    rsp,0x30
    0x26fc010: movups xmm0,XMMWORD PTR [rsp+0x190]
    0x26fc018: movups xmm1,XMMWORD PTR [rsp+0x1a0]
    0x26fc020: movups xmm2,XMMWORD PTR [rsp+0x1b0]
    0x26fc028: movups XMMWORD PTR [rsp+0x20],xmm2
    0x26fc02d: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26fc032: movups XMMWORD PTR [rsp],xmm0
    0x26fc036: lea    rbp,[rsp+0x1f0]
    0x26fc03e: mov    rdi,rbp
    0x26fc041: call   26fc950 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13, void>(GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13)>
    0x26fc046: add    rsp,0x30
    0x26fc04a: mov    rdi,rbx
    0x26fc04d: mov    rsi,r12
    0x26fc050: mov    ebx,r14d
    0x26fc053: mov    edx,ebx
    0x26fc055: mov    rcx,rbp
    0x26fc058: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26fc05d: mov    rdi,rbp
    0x26fc060: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26fc065: mov    rdi,r12
    0x26fc068: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fc06d: test   al,al
    0x26fc06f: jne    26fc082
    0x26fc071: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc076: mov    rax,QWORD PTR [rax]
    0x26fc079: mov    QWORD PTR [rsp+0x20],rax
    0x26fc07e: or     r13d,0x10
    0x26fc082: mov    rbp,QWORD PTR [rsp+0x8]
    0x26fc087: mov    rdi,rbp
    0x26fc08a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc08f: lea    rdi,[rsp+0x88]
    0x26fc097: mov    rsi,rax
    0x26fc09a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26fc09f: mov    esi,0x1
    0x26fc0a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0a9: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fc0ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0b3: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x26fc0b8: mov    rdi,rax
    0x26fc0bb: call   1e74ca0 <GameCore::Unit::MovementModifiers::CanParadrop() const@plt>
    0x26fc0c0: test   al,al
    0x26fc0c2: je     26fc102
    0x26fc0c4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc0c9: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26fc0ce: mov    rdi,rax
    0x26fc0d1: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26fc0d6: test   r15,r15
    0x26fc0d9: je     26fc102
    0x26fc0db: cmp    eax,0x1
    0x26fc0de: jne    26fc102
    0x26fc0e0: mov    edx,0x2
    0x26fc0e5: xor    ecx,ecx
    0x26fc0e7: xor    r9d,r9d
    0x26fc0ea: mov    rdi,r15
    0x26fc0ed: mov    rsi,QWORD PTR [rsp+0x18]
    0x26fc0f2: mov    r8d,ebx
    0x26fc0f5: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26fc0fa: test   al,al
    0x26fc0fc: je     26fc22e
    0x26fc102: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26fc107: mov    rbx,rax
    0x26fc10a: mov    rax,QWORD PTR [rbx]
    0x26fc10d: mov    rbp,QWORD PTR [rax+0x68]
    0x26fc111: mov    esi,DWORD PTR [rsp+0x20]
    0x26fc115: mov    edx,DWORD PTR [rsp+0x24]
    0x26fc119: lea    r14,[rsp+0x108]
    0x26fc121: mov    rdi,r14
    0x26fc124: mov    ecx,r13d
    0x26fc127: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26fc12c: xor    ecx,ecx
    0x26fc12e: mov    rdi,rbx
    0x26fc131: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc136: mov    rdx,r14
    0x26fc139: call   rbp
    0x26fc13b: mov    rdi,r14
    0x26fc13e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fc143: cmp    QWORD PTR [rsp+0x38],0x0
    0x26fc149: je     26fc4da
    0x26fc14f: mov    rax,QWORD PTR [rsp+0x38]
    0x26fc154: mov    rax,QWORD PTR [rax]
    0x26fc157: mov    rax,QWORD PTR [rax+0x10]
    0x26fc15b: mov    QWORD PTR [rsp+0x10],rax
    0x26fc160: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fc165: mov    rdi,rax
    0x26fc168: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fc16d: mov    DWORD PTR [rsp+0x6c],eax
    0x26fc171: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc176: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fc17b: mov    DWORD PTR [rsp+0x68],eax
    0x26fc17f: mov    rdi,QWORD PTR [rsp+0x50]
    0x26fc184: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fc189: mov    rdi,rax
    0x26fc18c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fc191: mov    QWORD PTR [rsp+0xb0],rax
    0x26fc199: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26fc19e: mov    rbx,rax
    0x26fc1a1: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1a6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fc1ab: mov    rdi,rbx
    0x26fc1ae: mov    esi,eax
    0x26fc1b0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26fc1b5: mov    rdi,rax
    0x26fc1b8: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26fc1bd: mov    r13,rax
    0x26fc1c0: mov    r12d,DWORD PTR [rsp+0x88]
    0x26fc1c8: mov    ebp,DWORD PTR [rsp+0x8c]
    0x26fc1cf: mov    ebx,DWORD PTR [rsp+0x20]
    0x26fc1d3: mov    r14d,DWORD PTR [rsp+0x24]
    0x26fc1d8: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1dd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc1e2: mov    r15d,DWORD PTR [rax]
    0x26fc1e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fc1ea: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc1ef: mov    r10d,DWORD PTR [rax+0x4]
    0x26fc1f3: mov    eax,0x0
    0x26fc1f8: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fc1fd: lea    rsi,[rip+0x80afd7]        # 2f071db <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1db>
    0x26fc204: mov    edx,DWORD PTR [rsp+0x6c]
    0x26fc208: mov    ecx,DWORD PTR [rsp+0x68]
    0x26fc20c: mov    r8,QWORD PTR [rsp+0xb0]
    0x26fc214: mov    r9,r13
    0x26fc217: push   r10
    0x26fc219: push   r15
    0x26fc21b: push   r14
    0x26fc21d: push   rbx
    0x26fc21e: push   rbp
    0x26fc21f: push   r12
    0x26fc221: call   QWORD PTR [rsp+0x40]
    0x26fc225: add    rsp,0x30
    0x26fc229: jmp    26fc4da
    0x26fc22e: lea    rdi,[rsp+0x90]
    0x26fc236: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fc23b: lea    rbx,[rsp+0x108]
    0x26fc243: mov    rdi,rbx
    0x26fc246: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x26fc24b: lea    rbp,[rsp+0x80]
    0x26fc253: mov    rdi,rbp
    0x26fc256: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fc25b: mov    rdi,rbp
    0x26fc25e: lea    rsi,[rsp+0x90]
    0x26fc266: call   1fb09e0 <GameCore::Unit::Commands::Paradrop::MakeRequests(GameCore::PlotCoord const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fc26b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fc270: mov    rbp,QWORD PTR [rax]
    0x26fc273: xor    ecx,ecx
    0x26fc275: mov    rdi,rax
    0x26fc278: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc27d: lea    rdx,[rsp+0x90]
    0x26fc285: mov    r8,rbx
    0x26fc288: call   QWORD PTR [rbp+0x50]
    0x26fc28b: test   al,al
    0x26fc28d: je     26fc396
    0x26fc293: mov    esi,0x7341ab55
    0x26fc298: mov    rdi,rbx
    0x26fc29b: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x26fc2a0: mov    rdi,rax
    0x26fc2a3: call   1ec9200 <int const* Data::TypedVariant::GetAs<int>() const@plt>
    0x26fc2a8: mov    r13,rax
    0x26fc2ab: mov    esi,0x7341ab55
    0x26fc2b0: mov    rdi,rbx
    0x26fc2b3: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x26fc2b8: mov    rdi,rax
    0x26fc2bb: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x26fc2c0: mov    r14d,eax
    0x26fc2c3: mov    rdi,QWORD PTR [rsp]
    0x26fc2c7: mov    rax,QWORD PTR [rdi]
    0x26fc2ca: lea    rbp,[rsp+0x20]
    0x26fc2cf: mov    rsi,rbp
    0x26fc2d2: call   QWORD PTR [rax+0x78]
    0x26fc2d5: test   rax,rax
    0x26fc2d8: je     26fc2f4
    0x26fc2da: mov    rdi,QWORD PTR [rsp]
    0x26fc2de: mov    rax,QWORD PTR [rdi]
    0x26fc2e1: mov    rsi,rbp
    0x26fc2e4: call   QWORD PTR [rax+0x78]
    0x26fc2e7: mov    rdi,rax
    0x26fc2ea: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26fc2ef: mov    r15d,eax
    0x26fc2f2: jmp    26fc2fa
    0x26fc2f4: mov    r15d,0xffffffff
    0x26fc2fa: test   r14d,r14d
    0x26fc2fd: jle    26fc396
    0x26fc303: movsxd r14,r14d
    0x26fc306: mov    r12d,0xffffffff
    0x26fc30c: xor    ebx,ebx
    0x26fc30e: mov    ebp,0xffffffff
    0x26fc313: mov    rdi,QWORD PTR [rsp]
    0x26fc317: mov    edx,DWORD PTR [r13+rbx*4+0x0]
    0x26fc31c: mov    esi,r15d
    0x26fc31f: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x26fc324: test   ebp,ebp
    0x26fc326: js     26fc32c
    0x26fc328: cmp    eax,ebp
    0x26fc32a: jge    26fc333
    0x26fc32c: mov    r12d,DWORD PTR [r13+rbx*4+0x0]
    0x26fc331: mov    ebp,eax
    0x26fc333: add    rbx,0x1
    0x26fc337: cmp    rbx,r14
    0x26fc33a: jl     26fc313
    0x26fc33c: test   r12d,r12d
    0x26fc33f: lea    rbx,[rsp+0x108]
    0x26fc347: js     26fc396
    0x26fc349: mov    rdi,QWORD PTR [rsp]
    0x26fc34d: mov    rax,QWORD PTR [rdi]
    0x26fc350: mov    esi,r12d
    0x26fc353: call   QWORD PTR [rax+0x48]
    0x26fc356: lea    rdi,[rsp+0x80]
    0x26fc35e: mov    rsi,rax
    0x26fc361: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26fc366: lea    rdi,[rsp+0x80]
    0x26fc36e: lea    rsi,[rsp+0x90]
    0x26fc376: call   1fb09e0 <GameCore::Unit::Commands::Paradrop::MakeRequests(GameCore::PlotCoord const&, GameCore::Unit::Commands::Request*)@plt>
    0x26fc37b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fc380: mov    rcx,QWORD PTR [rax]
    0x26fc383: mov    rdi,rax
    0x26fc386: mov    rsi,QWORD PTR [rsp+0x8]
    0x26fc38b: lea    rdx,[rsp+0x90]
    0x26fc393: call   QWORD PTR [rcx+0x68]
    0x26fc396: mov    rdi,rbx
    0x26fc399: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26fc39e: lea    rdi,[rsp+0x90]
    0x26fc3a6: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fc3ab: cmp    QWORD PTR [rsp+0x38],0x0
    0x26fc3b1: jne    26fc14f
    0x26fc3b7: jmp    26fc4da
    0x26fc3bc: nop    DWORD PTR [rax+0x0]
    0x26fc3c0: mov    QWORD PTR [rsp+0x48],rbp
    0x26fc3c5: mov    rdi,QWORD PTR [rbp+0x0]
    0x26fc3c9: mov    QWORD PTR [rsp+0x8],rdi
    0x26fc3ce: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26fc3d3: mov    QWORD PTR [rsp+0x10],rax
    0x26fc3d8: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc3dd: mov    r14d,DWORD PTR [rax]
    0x26fc3e0: mov    r13d,DWORD PTR [rax+0x4]
    0x26fc3e4: mov    rdi,QWORD PTR [rsp]
    0x26fc3e8: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x26fc3ed: mov    r15d,eax
    0x26fc3f0: mov    rdi,QWORD PTR [rsp]
    0x26fc3f4: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x26fc3f9: mov    ebp,eax
    0x26fc3fb: mov    rdi,QWORD PTR [rsp]
    0x26fc3ff: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x26fc404: mov    ebx,eax
    0x26fc406: mov    rdi,QWORD PTR [rsp]
    0x26fc40a: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x26fc40f: mov    r12d,eax
    0x26fc412: movzx  edx,bl
    0x26fc415: mov    edi,r14d
    0x26fc418: mov    esi,r15d
    0x26fc41b: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x26fc420: mov    r14d,eax
    0x26fc423: movzx  edx,r12b
    0x26fc427: mov    edi,r13d
    0x26fc42a: mov    esi,ebp
    0x26fc42c: call   1ec4af0 <GameCore::Map::CoordRange(int, int, bool)@plt>
    0x26fc431: test   r14d,r14d
    0x26fc434: js     26fc460
    0x26fc436: cmp    eax,ebp
    0x26fc438: jge    26fc460
    0x26fc43a: cmp    r14d,r15d
    0x26fc43d: jge    26fc460
    0x26fc43f: test   eax,eax
    0x26fc441: js     26fc460
    0x26fc443: lea    r12,[rsp+0x20]
    0x26fc448: mov    rdi,r12
    0x26fc44b: mov    esi,r14d
    0x26fc44e: mov    edx,eax
    0x26fc450: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x26fc455: jmp    26fc46d
    0x26fc457: nop    WORD PTR [rax+rax*1+0x0]
    0x26fc460: lea    r12,[rsp+0x20]
    0x26fc465: mov    rdi,r12
    0x26fc468: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26fc46d: mov    rdi,QWORD PTR [rsp+0x78]
    0x26fc472: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fc477: mov    rbp,QWORD PTR [rsp+0x8]
    0x26fc47c: test   rax,rax
    0x26fc47f: je     26fc4a3
    0x26fc481: mov    rdi,QWORD PTR [rsp+0x78]
    0x26fc486: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26fc48b: cmp    BYTE PTR [rax],0x0
    0x26fc48e: je     26fc4a3
    0x26fc490: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc495: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x26fc49a: mov    ebx,0x1000
    0x26fc49f: test   al,al
    0x26fc4a1: je     26fc4a8
    0x26fc4a3: mov    ebx,0x1001
    0x26fc4a8: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x26fc4ad: mov    rdi,rax
    0x26fc4b0: call   1f56a60 <GameCore::Game::GlobalParameters::PLOT_WATER_DAMAGE_BASE() const@plt>
    0x26fc4b5: mov    r13d,ebx
    0x26fc4b8: or     r13d,0x80
    0x26fc4bf: test   eax,eax
    0x26fc4c1: cmovle r13d,ebx
    0x26fc4c5: test   rbp,rbp
    0x26fc4c8: je     26fc4da
    0x26fc4ca: mov    rdi,rbp
    0x26fc4cd: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fc4d2: test   al,al
    0x26fc4d4: je     26fbc8c
    0x26fc4da: mov    rbp,QWORD PTR [rsp+0x48]
    0x26fc4df: add    rbp,0x8
    0x26fc4e3: cmp    rbp,QWORD PTR [rsp+0xc8]
    0x26fc4eb: jne    26fc3c0
    0x26fc4f1: jmp    26fc823
    0x26fc4f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc500: mov    rdi,rbx
    0x26fc503: mov    esi,DWORD PTR [rsp+0x44]
    0x26fc507: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26fc50c: mov    QWORD PTR [rsp+0x18],rax
    0x26fc511: mov    rdi,rax
    0x26fc514: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26fc519: test   al,al
    0x26fc51b: je     26fc860
    0x26fc521: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fc526: mov    rcx,QWORD PTR [rax]
    0x26fc529: mov    esi,0x52137a3f
    0x26fc52e: mov    rdi,rax
    0x26fc531: call   QWORD PTR [rcx+0x48]
    0x26fc534: mov    QWORD PTR [rsp+0x38],rax
    0x26fc539: lea    rdi,[rsp+0xf0]
    0x26fc541: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fc546: mov    esi,DWORD PTR [r12+0x74]
    0x26fc54b: test   esi,esi
    0x26fc54d: je     26fc567
    0x26fc54f: mov    rdi,rbx
    0x26fc552: call   1f6f410 <GameCore::AI::Operation::OperationTeam::GetUnitList(unsigned int) const@plt>
    0x26fc557: lea    rdi,[rsp+0xf0]
    0x26fc55f: mov    rsi,rax
    0x26fc562: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26fc567: lea    rdi,[rsp+0xd8]
    0x26fc56f: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fc574: mov    rdi,rbx
    0x26fc577: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26fc57c: mov    rbp,rax
    0x26fc57f: mov    rdi,rbx
    0x26fc582: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26fc587: mov    r13,rax
    0x26fc58a: mov    QWORD PTR [rsp+0xc0],rbx
    0x26fc592: cmp    rbp,r13
    0x26fc595: je     26fc76d
    0x26fc59b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fc5a0: mov    r14d,DWORD PTR [rbp+0x0]
    0x26fc5a4: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc5a9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fc5ae: mov    rdi,rax
    0x26fc5b1: mov    esi,r14d
    0x26fc5b4: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fc5b9: mov    QWORD PTR [rsp+0x108],rax
    0x26fc5c1: test   rax,rax
    0x26fc5c4: je     26fc760
    0x26fc5ca: mov    rdi,rax
    0x26fc5cd: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fc5d2: test   al,al
    0x26fc5d4: jne    26fc760
    0x26fc5da: mov    rsi,QWORD PTR [rsp+0x108]
    0x26fc5e2: lea    rdi,[rsp+0x60]
    0x26fc5e7: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26fc5ec: xor    esi,esi
    0x26fc5ee: lea    rbx,[rsp+0x90]
    0x26fc5f6: mov    rdi,rbx
    0x26fc5f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26fc5fe: lea    rdi,[rsp+0x60]
    0x26fc603: mov    rsi,rbx
    0x26fc606: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26fc60b: test   al,al
    0x26fc60d: jne    26fc760
    0x26fc613: lea    r15,[rsp+0xf0]
    0x26fc61b: mov    rdi,r15
    0x26fc61e: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc623: mov    rbx,rax
    0x26fc626: mov    rdi,r15
    0x26fc629: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc62e: cmp    rbx,rax
    0x26fc631: je     26fc64e
    0x26fc633: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc640: cmp    DWORD PTR [rbx],r14d
    0x26fc643: je     26fc64e
    0x26fc645: add    rbx,0x4
    0x26fc649: cmp    rax,rbx
    0x26fc64c: jne    26fc640
    0x26fc64e: lea    rdi,[rsp+0xf0]
    0x26fc656: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc65b: cmp    rbx,rax
    0x26fc65e: je     26fc745
    0x26fc664: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc66c: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26fc671: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc679: mov    esi,0x1
    0x26fc67e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26fc683: mov    rax,QWORD PTR [rsp+0x38]
    0x26fc688: test   rax,rax
    0x26fc68b: je     26fc760
    0x26fc691: mov    rax,QWORD PTR [rax]
    0x26fc694: mov    r15,QWORD PTR [rax+0x10]
    0x26fc698: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fc69d: mov    rdi,rax
    0x26fc6a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fc6a5: mov    DWORD PTR [rsp+0x8],eax
    0x26fc6a9: mov    rdi,QWORD PTR [rsp+0x28]
    0x26fc6ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fc6b3: mov    DWORD PTR [rsp+0x48],eax
    0x26fc6b7: mov    rdi,QWORD PTR [rsp+0x50]
    0x26fc6bc: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fc6c1: mov    rdi,rax
    0x26fc6c4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fc6c9: mov    QWORD PTR [rsp+0x10],rax
    0x26fc6ce: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26fc6d3: mov    rbx,rax
    0x26fc6d6: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc6de: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26fc6e3: mov    rdi,rbx
    0x26fc6e6: mov    esi,eax
    0x26fc6e8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26fc6ed: mov    rdi,rax
    0x26fc6f0: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26fc6f5: mov    r14,rax
    0x26fc6f8: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc700: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc705: mov    ebx,DWORD PTR [rax]
    0x26fc707: mov    rdi,QWORD PTR [rsp+0x108]
    0x26fc70f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26fc714: mov    r10d,DWORD PTR [rax+0x4]
    0x26fc718: mov    eax,0x0
    0x26fc71d: mov    rdi,QWORD PTR [rsp+0x38]
    0x26fc722: lea    rsi,[rip+0x80aa7d]        # 2f071a6 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1a6>
    0x26fc729: mov    edx,DWORD PTR [rsp+0x8]
    0x26fc72d: mov    ecx,DWORD PTR [rsp+0x48]
    0x26fc731: mov    r8,QWORD PTR [rsp+0x10]
    0x26fc736: mov    r9,r14
    0x26fc739: push   r10
    0x26fc73b: push   rbx
    0x26fc73c: call   r15
    0x26fc73f: add    rsp,0x10
    0x26fc743: jmp    26fc760
    0x26fc745: lea    rdi,[rsp+0xd8]
    0x26fc74d: lea    rsi,[rsp+0x108]
    0x26fc755: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26fc75a: nop    WORD PTR [rax+rax*1+0x0]
    0x26fc760: add    rbp,0x4
    0x26fc764: cmp    rbp,r13
    0x26fc767: jne    26fc5a0
    0x26fc76d: lea    rbx,[rsp+0xd8]
    0x26fc775: mov    rdi,rbx
    0x26fc778: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc77d: mov    r14,rax
    0x26fc780: mov    rdi,rbx
    0x26fc783: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc788: mov    rcx,rsp
    0x26fc78b: mov    QWORD PTR [rsp+0x108],rcx
    0x26fc793: mov    r13,rax
    0x26fc796: mov    rax,QWORD PTR [rsp+0x18]
    0x26fc79b: mov    QWORD PTR [rsp+0x110],rax
    0x26fc7a3: mov    rax,r13
    0x26fc7a6: sub    rax,r14
    0x26fc7a9: mov    rbx,rax
    0x26fc7ac: sar    rbx,0x3
    0x26fc7b0: mov    ebp,0x0
    0x26fc7b5: mov    r9d,0x0
    0x26fc7bb: cmp    rax,0x401
    0x26fc7c1: jl     26fc7d1
    0x26fc7c3: mov    rdi,rbx
    0x26fc7c6: call   1e170a0 <std::__1::pair<GameCore::Unit::Instance**, long> std::__1::get_temporary_buffer<GameCore::Unit::Instance*>(long)@plt>
    0x26fc7cb: mov    rbp,rax
    0x26fc7ce: mov    r9,rdx
    0x26fc7d1: mov    rdi,r14
    0x26fc7d4: mov    rsi,r13
    0x26fc7d7: lea    rdx,[rsp+0x108]
    0x26fc7df: mov    rcx,rbx
    0x26fc7e2: mov    r8,rbp
    0x26fc7e5: call   2701c00 <void std::__1::__stable_sort<GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_12&, GameCore::Unit::Instance**>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_12&, std::__1::iterator_traits<GameCore::Unit::Instance**>::difference_type, std::__1::iterator_traits<GameCore::Unit::Instance**>::value_type*, long)>
    0x26fc7ea: test   rbp,rbp
    0x26fc7ed: je     26fc7f7
    0x26fc7ef: mov    rdi,rbp
    0x26fc7f2: call   1e79f60 <operator delete(void*)@plt>
    0x26fc7f7: lea    rbx,[rsp+0xd8]
    0x26fc7ff: mov    rdi,rbx
    0x26fc802: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fc807: mov    rbp,rax
    0x26fc80a: mov    rdi,rbx
    0x26fc80d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fc812: mov    QWORD PTR [rsp+0xc8],rax
    0x26fc81a: cmp    rbp,rax
    0x26fc81d: jne    26fc3c0
    0x26fc823: lea    rdi,[rsp+0xd8]
    0x26fc82b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc830: lea    rdi,[rsp+0xf0]
    0x26fc838: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc83d: mov    r12,QWORD PTR [rsp+0x58]
    0x26fc842: mov    rbx,QWORD PTR [rsp+0xc0]
    0x26fc84a: mov    r13,QWORD PTR [rsp+0xb8]
    0x26fc852: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26fc860: add    rbx,0x118
    0x26fc867: cmp    rbx,r13
    0x26fc86a: jne    26fc500
    0x26fc870: add    rsp,0x1f8
    0x26fc877: pop    rbx
    0x26fc878: pop    r12
    0x26fc87a: pop    r13
    0x26fc87c: pop    r14
    0x26fc87e: pop    r15
    0x26fc880: pop    rbp
    0x26fc881: ret
    0x26fc882: jmp    26fc898
    0x26fc884: jmp    26fc898
    0x26fc886: jmp    26fc898
    0x26fc888: jmp    26fc898
    0x26fc88a: jmp    26fc898
    0x26fc88c: mov    rbx,rax
    0x26fc88f: jmp    26fc8a8
    0x26fc891: jmp    26fc91f
    0x26fc896: jmp    26fc898
    0x26fc898: mov    rbx,rax
    0x26fc89b: lea    rdi,[rsp+0x108]
    0x26fc8a3: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x26fc8a8: lea    rdi,[rsp+0x90]
    0x26fc8b0: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fc8b5: jmp    26fc922
    0x26fc8b7: mov    rbx,rax
    0x26fc8ba: lea    rdi,[rsp+0x1c0]
    0x26fc8c2: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26fc8c7: jmp    26fc922
    0x26fc8c9: jmp    26fc91f
    0x26fc8cb: mov    rbx,rax
    0x26fc8ce: lea    rdi,[rsp+0x108]
    0x26fc8d6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26fc8db: jmp    26fc922
    0x26fc8dd: jmp    26fc91f
    0x26fc8df: jmp    26fc91f
    0x26fc8e1: mov    rbx,rax
    0x26fc8e4: lea    rdi,[rsp+0x190]
    0x26fc8ec: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26fc8f1: jmp    26fc922
    0x26fc8f3: jmp    26fc91f
    0x26fc8f5: mov    rbx,rax
    0x26fc8f8: test   rbp,rbp
    0x26fc8fb: je     26fc922
    0x26fc8fd: mov    rdi,rbp
    0x26fc900: call   1e79f60 <operator delete(void*)@plt>
    0x26fc905: jmp    26fc922
    0x26fc907: jmp    26fc91f
    0x26fc909: jmp    26fc91f
    0x26fc90b: jmp    26fc91f
    0x26fc90d: mov    rbx,rax
    0x26fc910: jmp    26fc92f
    0x26fc912: mov    rbx,rax
    0x26fc915: jmp    26fc92f
    0x26fc917: jmp    26fc91f
    0x26fc919: jmp    26fc91f
    0x26fc91b: jmp    26fc91f
    0x26fc91d: jmp    26fc91f
    0x26fc91f: mov    rbx,rax
    0x26fc922: lea    rdi,[rsp+0xd8]
    0x26fc92a: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc92f: lea    rdi,[rsp+0xf0]
    0x26fc937: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fc93c: mov    rdi,rbx
    0x26fc93f: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!operationNpc(player)) return;
    auto& state = data.get<OperationMoveData>();
    const int position = state.MovePosition.Get() ? *state.MovePosition.Get() : 0;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return;
    const auto& map = *player.game->map;
    const auto find = [&](unsigned id) { return player.EditUnits()->FindByID(id); };
    for (const auto& team : *operation) {
        for (auto id : team) {
            auto* unit = find(id);
            if (unit && unit->operations.HasPendingOperations())
                player.game->commands->worlds.formation->operations(*unit).Clear();
        }
    }
    if (operation->IsReady() && state.GoodPosition && state.LeaderAiType == UnitAITypes{-1}) return;
    if (!player.IsAI(player.game->config)) return;
    const bool weaker = operation->GetCombatStrength() < operation->GetTargetStrength();
    const int spacing = state.InterUnitDistance.Get() ? *state.InterUnitDistance.Get() : 1;
    for (const auto& team : *operation) {
        if (unsigned(position) >= team.m_opPositions.size()) continue;
        const auto& point = team.GetOpPosition(Operation::OPERATION_POINTS(position));
        if (!point.IsValid()) continue;
        IdList held;
        if (state.RequestId && !team.m_memberStorage.empty()) held = team.GetUnitList(state.RequestId);
        std::vector<Unit::Instance*> moving;
        for (auto id : team) {
            auto* unit = find(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto moves = FixedPointT<8>::FromRaw(player.GetUnits()->movement.units.at(unit->GetID()).GetMovesRemaining());
            if (moves == FixedPointT<8>{}) continue;
            if (std::find(held.begin(), held.end(), id) != held.end()) {
                player.game->commands->worlds.formation->lifetime.FinishMoves(*unit);
                player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            } else {
                moving.push_back(unit);
            }
        }
        std::stable_sort(moving.begin(), moving.end(), [&](auto* a, auto* b) {
            return map.GetPlotDistance(a->GetLocation(), point) < map.GetPlotDistance(b->GetLocation(), point);
        });
        for (auto* unit : moving) {
            const auto* planner = unit->GetAiPlanner();
            const auto* plot = map.GetPlot(point);
            auto destination = plot ? plot->location : PlotCoord::Default();
            const bool explore = state.CanExplore.Get() && *state.CanExplore.Get() &&
                                 !player.game->IsBarbarian(player.id);
            unsigned flags = explore ? 0x1000 : 0x1001;
            if (const auto* parameters = Context::Globals::GetParameters();
                parameters && parameters->PLOT_WATER_DAMAGE_BASE() > 0) flags |= 0x80;
            if (unit->operations.IsDelayedDeath()) continue;
            auto& grants = *player.game->grants;
            auto& orders = player.game->commands->worlds.formation->operations(*unit);
            if (!orders.formation || !orders.moves || !orders.moves->placement_rules)
                throw std::logic_error("operation movement requires formation and placement bindings");
            const auto& group = orders.formation->formation;
            const auto count = Simulation::FormationCommands::GetUnitCount(group);
            const auto& rules = *orders.moves->placement_rules;
            const auto occupants = rules.occupants(point, unit->GetLocationLayer(grants.occupants));
            const bool unarmed = !unit->health.GetCombat(false);
            if ((weaker && (unarmed || group.IncludesUnitOfClass(grants, 2))) ||
                (unarmed && count == 1)) flags |= 8;
            if (orders.unit.GetDomain() == 2 && !group.IncludesUnitOfClass(grants, 3)) flags |= 0x8000;
            const bool leader = count <= 1 && UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), state.LeaderAiType);
            int radius = std::min(spacing, count > 1 || leader ? 0 : unit->range);
            if (unit->GetLocation() != destination &&
                (!grants.IsValidLocation(*unit, destination, 0x40, nullptr, INT32_MAX) ||
                 rules.HasVisibleEnemyUnit(player.id, occupants) ||
                 rules.GetFriendlyUnitsOfTypeCount(occupants, false))) {
                radius = std::max(radius, 1);
            } else if (spacing > 0 && state.LeaderAiType != UnitAITypes{-1} && count == 1 && !leader) {
                radius = std::max(radius, 1);
            }
            const auto original = destination;
            const bool reached = planner && planner->CanReach(point, 2, false, radius, &destination);
            if (radius > 0) {
                const auto region = operationRegion(player, map.GetPlot(destination));
                const auto goal = operationRegion(player, plot);
                if (!reached || (region != UINT32_MAX && goal != UINT32_MAX && region != goal)) {
                    destination = original;
                    alternateDestination(player, *unit, destination, radius);
                    if (!destination.IsValid()) {
                        destination = point;
                        flags |= 0x10;
                    }
                }
            }
            player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            if (orders.unit.GetMovementModifiers().CanParadrop() && count == 1 && planner &&
                !planner->CanReach(point, 2, false, radius, nullptr)) {
                operationParadrop(player, *unit, destination);
            } else {
                orders.Add(Unit::Operations::MoveTo::MakeRequest(orders.context, destination.x, destination.y, flags));
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
