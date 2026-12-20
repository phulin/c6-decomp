#include "GameCore/AI/RockBandAnalyzer.hpp"

#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x202b690
RockBandAnalyzer::RockBandAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b6c0
void RockBandAnalyzer::Initialize(RockBandAnalysis::Rows & analyzers, GameCore::PlayerTypes owner) {
    m_analyzers = &analyzers;
    m_owner = owner;
}

namespace {

void collectVenues(RockBandAnalysis::Rows& rows, const Map::Instance& map, int owner,
                   const Simulation::CultureOperations::Tourism* tourism) {
    const auto& visibility = map.GetPlayerVisibility(owner);
    const auto& yields = map.GetImprovementYields();
    const auto* parks = tourism ? &tourism->parks : map.parks;
    for (unsigned index = 0; index < map.GetPlotCount(); ++index) {
        if (!visibility.IsRevealed(index)) continue;
        const auto& tile = yields.plots.at(index);
        const int opponent = tile.GetOwner();
        if (opponent == -1 || opponent == owner || !map.game.IsMajor(opponent)) continue;
        const auto* city = City::CManager::GetCity(Simulation::TeleportOperations::GetOwningCity(tile), map.build);
        if (!city) continue;

        FixedPoint value{0};
        std::vector<int> buildings;
        (void)yields.GetBuildingsAtLocation(city->GetBuildings(), index, buildings);
        if (tourism) {
            for (int type : buildings) value += FixedPoint{tourism->GetTourismBombValueBuilding(type)};
            if (!tile.IsDistrictPillaged() && yields.IsWonderComplete(tile))
                value += FixedPoint{tourism->GetTourismBombValueWonders()};
        }
        const auto* districts = city->GetDistricts().production;
        const auto* placed = districts ? districts->GetDistrictAt(static_cast<int>(index)) : nullptr;
        const int district = placed ? placed->GetType() : -1;
        const int improvement = tile.GetImprovementType();
        const auto location = map.GetPlotXY(index);
        const bool park = parks && parks->IsNationalPark(location);
        if (value > FixedPoint{0} || district != -1 || improvement != -1 || park)
            rows.emplace_back().Initialize(PlayerTypes{opponent}, location, value, DistrictTypes{district},
                                           ImprovementTypes{improvement}, park);
    }
}

void assignBands(RockBandAnalysis::Rows& rows, const Map::Instance& map, const Player::Instance& player,
                 const Simulation::CultureOperations::Tourism& tourism) {
    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    const auto* units = player.GetUnits();
    if (!units) return;
    ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> bands;
    bands.reserve(units->GetCount());
    for (const auto& unit : units->GetList().Native())
        if (tourism.CanEverTourismBomb(&unit)) bands.push_back(&unit);
    if (bands.empty()) return;

    // Linux XP2 RVA 0x2031b40
    const auto profit = [&](unsigned i, unsigned j, int) -> unsigned {
        const auto& row = rows.at(j);
        const auto location = row.Location();
        if (!location.IsValid()) return 0;
        const auto* plot = map.GetPlot(location);
        Simulation::CultureOperations::Requirement requirement;
        if (!tourism.CanTourismBomb(plot, bands[i], requirement)) return 0;
        auto value = row.BaseValue();
        const auto& band = bands[i]->GetRockBand();
        if (row.District() != DistrictTypes{-1})
            value += FixedPoint{band.GetModifiedTourismBombValueDistrict(int(row.District()))};
        if (row.Improvement() != ImprovementTypes{-1})
            value += FixedPoint{band.GetModifiedRockbandLevelImprovement(int(row.Improvement()))};
        if (row.IsNationalPark()) value += FixedPoint{band.GetModifiedRockbandLevelNationaPark()};
        const auto& yields = map.GetImprovementYields();
        if (yields.plots.at(plot->index).IsNaturalWonder(yields.defs))
            value += FixedPoint{band.GetModifiedRockbandLevelNaturalWonder()};
        const auto* culture = map.game.GetPlayer(int(row.Opponent()))->GetCulture();
        if (culture) value += FixedPoint{culture->GetStaycationers()};
        value -= FixedPoint{2 * map.GetPlotDistance(bands[i]->GetLocation(), location)};
        return value.AsInt();
    };
    // Linux XP2 RVA 0x2031fe0
    const auto assign = [&](unsigned i, int destination, int previous, int) {
        if (previous >= 0) rows.at(previous).BestUnit() = UINT32_MAX;
        rows.at(destination).BestUnit() = bands[i]->GetID();
        return -1;
    };
    // Linux XP2 RVA 0x2032180
    const auto select = [](IntVector weights, IntVector profits, unsigned capacity) {
        IntVector selected(weights.size(), 0);
        if (capacity) {
            const auto best = std::max_element(profits.begin(), profits.end());
            if (best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        }
        return selected;
    };
    generalized_assignment(bands.size(), rows.size(), [](IntVector&) {}, profit,
        [](unsigned, unsigned) { return 1u; }, [](unsigned) { return 1u; }, assign, select, 1);
}

} // namespace

// Linux XP2 RVA 0x202b6d0
void RockBandAnalyzer::Execute(const uint32_t) {
    /* XP2 assembly
    0x202b6d0: push   rbp
    0x202b6d1: push   r15
    0x202b6d3: push   r14
    0x202b6d5: push   r13
    0x202b6d7: push   r12
    0x202b6d9: push   rbx
    0x202b6da: sub    rsp,0x1c8
    0x202b6e1: mov    r14,rdi
    0x202b6e4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x202b6e9: mov    r15,rax
    0x202b6ec: mov    rdi,QWORD PTR [r14+0x28]
    0x202b6f0: test   rdi,rdi
    0x202b6f3: je     202bbff
    0x202b6f9: call   1fb0f50 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202b6fe: mov    esi,DWORD PTR [r14+0x30]
    0x202b702: mov    rdi,r15
    0x202b705: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x202b70a: mov    r13,rax
    0x202b70d: mov    rdi,r15
    0x202b710: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x202b715: test   eax,eax
    0x202b717: mov    QWORD PTR [rsp+0x20],r14
    0x202b71c: jle    202b9c3
    0x202b722: xor    ebp,ebp
    0x202b724: mov    QWORD PTR [rsp+0x28],r13
    0x202b729: nop    DWORD PTR [rax+0x0]
    0x202b730: mov    rdi,r13
    0x202b733: mov    esi,ebp
    0x202b735: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x202b73a: test   al,al
    0x202b73c: je     202b9b0
    0x202b742: mov    rax,QWORD PTR [r15]
    0x202b745: mov    rdi,r15
    0x202b748: mov    esi,ebp
    0x202b74a: call   QWORD PTR [rax+0x48]
    0x202b74d: mov    r12,rax
    0x202b750: mov    rdi,r12
    0x202b753: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b758: cmp    eax,0xffffffff
    0x202b75b: je     202b9b0
    0x202b761: mov    rdi,r12
    0x202b764: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b769: cmp    eax,DWORD PTR [r14+0x30]
    0x202b76d: je     202b9b0
    0x202b773: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x202b778: mov    rbx,rax
    0x202b77b: mov    rdi,r12
    0x202b77e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b783: mov    rdi,rbx
    0x202b786: lea    rbx,[rsp+0x30]
    0x202b78b: mov    esi,eax
    0x202b78d: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x202b792: test   al,al
    0x202b794: je     202b9b0
    0x202b79a: xor    esi,esi
    0x202b79c: lea    rdi,[rsp+0x8]
    0x202b7a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b7a6: lea    rdi,[rsp+0x48]
    0x202b7ab: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202b7b0: mov    rax,QWORD PTR [r12]
    0x202b7b4: mov    rdi,r12
    0x202b7b7: call   QWORD PTR [rax+0x38]
    0x202b7ba: mov    rdi,rbx
    0x202b7bd: mov    rsi,rax
    0x202b7c0: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x202b7c5: mov    rdi,rbx
    0x202b7c8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x202b7cd: mov    rbx,rax
    0x202b7d0: test   rbx,rbx
    0x202b7d3: je     202b98d
    0x202b7d9: mov    rdi,rbx
    0x202b7dc: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x202b7e1: mov    rdi,rax
    0x202b7e4: mov    esi,ebp
    0x202b7e6: lea    rdx,[rsp+0x48]
    0x202b7eb: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x202b7f0: mov    QWORD PTR [rsp+0x10],rbx
    0x202b7f5: lea    rbx,[rsp+0x48]
    0x202b7fa: mov    rdi,rbx
    0x202b7fd: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b802: mov    r14,rax
    0x202b805: mov    rdi,rbx
    0x202b808: lea    rbx,[rsp+0x30]
    0x202b80d: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b812: mov    r13,rax
    0x202b815: cmp    r14,r13
    0x202b818: je     202b848
    0x202b81a: nop    WORD PTR [rax+rax*1+0x0]
    0x202b820: mov    edi,DWORD PTR [r14]
    0x202b823: call   1f3b340 <GameCore::Rules::Tourism::GetTourismBombValueBuilding(GameCore::BuildingTypes)@plt>
    0x202b828: mov    rdi,rbx
    0x202b82b: mov    esi,eax
    0x202b82d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b832: lea    rdi,[rsp+0x8]
    0x202b837: mov    rsi,rbx
    0x202b83a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202b83f: add    r14,0x4
    0x202b843: cmp    r13,r14
    0x202b846: jne    202b820
    0x202b848: mov    rax,QWORD PTR [r12]
    0x202b84c: mov    rdi,r12
    0x202b84f: call   QWORD PTR [rax+0x38]
    0x202b852: mov    r14,QWORD PTR [rsp+0x10]
    0x202b857: mov    rdi,rax
    0x202b85a: call   1f1f810 <GameCore::Map::Plot::CityAttributes::IsDistrictPillaged() const@plt>
    0x202b85f: test   al,al
    0x202b861: jne    202b895
    0x202b863: mov    rax,QWORD PTR [r12]
    0x202b867: mov    rdi,r12
    0x202b86a: call   QWORD PTR [rax+0x38]
    0x202b86d: mov    rdi,rax
    0x202b870: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x202b875: test   al,al
    0x202b877: je     202b895
    0x202b879: call   1eb9450 <GameCore::Rules::Tourism::GetTourismBombValueWonders()@plt>
    0x202b87e: mov    rdi,rbx
    0x202b881: mov    esi,eax
    0x202b883: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b888: lea    rdi,[rsp+0x8]
    0x202b88d: mov    rsi,rbx
    0x202b890: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202b895: mov    rdi,r14
    0x202b898: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x202b89d: mov    rdi,rax
    0x202b8a0: mov    esi,ebp
    0x202b8a2: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x202b8a7: test   rax,rax
    0x202b8aa: je     202b8ba
    0x202b8ac: mov    rdi,rax
    0x202b8af: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x202b8b4: mov    DWORD PTR [rsp+0x10],eax
    0x202b8b8: jmp    202b8c2
    0x202b8ba: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x202b8c2: mov    rdi,r12
    0x202b8c5: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x202b8ca: mov    DWORD PTR [rsp+0x1c],eax
    0x202b8ce: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x202b8d3: mov    r14,rax
    0x202b8d6: lea    rdi,[rsp+0x80]
    0x202b8de: mov    rsi,r12
    0x202b8e1: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x202b8e6: mov    rdi,r14
    0x202b8e9: lea    rsi,[rsp+0x80]
    0x202b8f1: call   1f528e0 <GameCore::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x202b8f6: mov    r13d,eax
    0x202b8f9: xor    esi,esi
    0x202b8fb: mov    rdi,rbx
    0x202b8fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b903: lea    rdi,[rsp+0x8]
    0x202b908: mov    rsi,rbx
    0x202b90b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202b910: mov    ecx,DWORD PTR [rsp+0x1c]
    0x202b914: and    ecx,DWORD PTR [rsp+0x10]
    0x202b918: cmp    ecx,0xffffffff
    0x202b91b: setne  cl
    0x202b91e: or     cl,al
    0x202b920: or     cl,r13b
    0x202b923: cmp    cl,0x1
    0x202b926: jne    202b98d
    0x202b928: mov    rax,QWORD PTR [rsp+0x20]
    0x202b92d: mov    rdi,QWORD PTR [rax+0x28]
    0x202b931: call   1e4c9b0 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x202b936: mov    QWORD PTR [rsp+0x68],rax
    0x202b93b: mov    rdi,r12
    0x202b93e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b943: mov    r14d,eax
    0x202b946: mov    rdi,rbx
    0x202b949: mov    rsi,r12
    0x202b94c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x202b951: lea    r12,[rsp+0x78]
    0x202b956: mov    rdi,r12
    0x202b959: lea    rsi,[rsp+0x8]
    0x202b95e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b963: sub    rsp,0x8
    0x202b967: movzx  eax,r13b
    0x202b96b: mov    rdi,QWORD PTR [rsp+0x70]
    0x202b970: mov    esi,r14d
    0x202b973: mov    rdx,rbx
    0x202b976: mov    rcx,r12
    0x202b979: mov    r8d,DWORD PTR [rsp+0x18]
    0x202b97e: mov    r9d,DWORD PTR [rsp+0x24]
    0x202b983: push   rax
    0x202b984: call   1f12fa0 <GameCore::AI::RockBandAnalysis::Initialize(GameCore::PlayerTypes, GameCore::PlotCoord const&, FixedPointT<8u>, GameCore::DistrictTypes, GameCore::ImprovementTypes, bool)@plt>
    0x202b989: add    rsp,0x10
    0x202b98d: lea    rdi,[rsp+0x48]
    0x202b992: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202b997: mov    r14,QWORD PTR [rsp+0x20]
    0x202b99c: mov    r13,QWORD PTR [rsp+0x28]
    0x202b9a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202b9b0: add    ebp,0x1
    0x202b9b3: mov    rdi,r15
    0x202b9b6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x202b9bb: cmp    ebp,eax
    0x202b9bd: jl     202b730
    0x202b9c3: mov    rbx,QWORD PTR [r14+0x28]
    0x202b9c7: mov    rdi,rbx
    0x202b9ca: call   1f69810 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202b9cf: mov    esi,eax
    0x202b9d1: mov    rdi,rbx
    0x202b9d4: call   1e532d0 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x202b9d9: lea    rdi,[rsp+0x30]
    0x202b9de: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202b9e3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x202b9e8: mov    esi,DWORD PTR [r14+0x30]
    0x202b9ec: mov    rdi,rax
    0x202b9ef: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x202b9f4: mov    rbp,rax
    0x202b9f7: mov    rdi,rbp
    0x202b9fa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202b9ff: mov    rdi,rax
    0x202ba02: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x202ba07: mov    esi,eax
    0x202ba09: lea    rdi,[rsp+0x30]
    0x202ba0e: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202ba13: mov    rdi,rbp
    0x202ba16: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202ba1b: mov    rbp,rax
    0x202ba1e: mov    rdi,rbp
    0x202ba21: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x202ba26: mov    QWORD PTR [rsp+0x48],rax
    0x202ba2b: mov    rdi,rbp
    0x202ba2e: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x202ba33: mov    QWORD PTR [rsp+0x8],rax
    0x202ba38: lea    rdi,[rsp+0x48]
    0x202ba3d: lea    rsi,[rsp+0x8]
    0x202ba42: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202ba47: test   al,al
    0x202ba49: je     202ba9e
    0x202ba4b: lea    rbp,[rsp+0x48]
    0x202ba50: lea    r14,[rsp+0x30]
    0x202ba55: lea    r12,[rsp+0x70]
    0x202ba5a: lea    r13,[rsp+0x8]
    0x202ba5f: nop
    0x202ba60: mov    rdi,rbp
    0x202ba63: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x202ba68: mov    rbx,rax
    0x202ba6b: mov    rdi,rbx
    0x202ba6e: call   1ef2310 <GameCore::Rules::Tourism::CanEverTourismBomb(GameCore::Unit::Instance const*)@plt>
    0x202ba73: test   al,al
    0x202ba75: je     202ba87
    0x202ba77: mov    QWORD PTR [rsp+0x70],rbx
    0x202ba7c: mov    rdi,r14
    0x202ba7f: mov    rsi,r12
    0x202ba82: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x202ba87: mov    rdi,rbp
    0x202ba8a: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x202ba8f: mov    rdi,rbp
    0x202ba92: mov    rsi,r13
    0x202ba95: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202ba9a: test   al,al
    0x202ba9c: jne    202ba60
    0x202ba9e: lea    rbp,[rsp+0x30]
    0x202baa3: mov    rdi,rbp
    0x202baa6: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202baab: test   eax,eax
    0x202baad: je     202bbf0
    0x202bab3: mov    rdi,rbp
    0x202bab6: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202babb: mov    DWORD PTR [rsp+0x28],eax
    0x202babf: mov    r13,QWORD PTR [rsp+0x20]
    0x202bac4: mov    rdi,QWORD PTR [r13+0x28]
    0x202bac8: call   1f69810 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202bacd: mov    r12d,eax
    0x202bad0: lea    rdi,[rsp+0xd0]
    0x202bad8: call   202bcb0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_3, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_3)>
    0x202badd: mov    QWORD PTR [rsp+0x88],rbp
    0x202bae5: mov    QWORD PTR [rsp+0x90],r13
    0x202baed: mov    QWORD PTR [rsp+0x98],r15
    0x202baf5: sub    rsp,0x20
    0x202baf9: mov    rax,QWORD PTR [rsp+0xb8]
    0x202bb01: mov    QWORD PTR [rsp+0x10],rax
    0x202bb06: movups xmm0,XMMWORD PTR [rsp+0xa8]
    0x202bb0e: movups XMMWORD PTR [rsp],xmm0
    0x202bb12: lea    rdi,[rsp+0xc0]
    0x202bb1a: call   202bcc0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_4, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_4)>
    0x202bb1f: add    rsp,0x20
    0x202bb23: lea    rbx,[rsp+0x190]
    0x202bb2b: mov    rdi,rbx
    0x202bb2e: call   202bcf0 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_5, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_5)>
    0x202bb33: lea    r15,[rsp+0x160]
    0x202bb3b: mov    rdi,r15
    0x202bb3e: call   202bd00 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_6, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_6)>
    0x202bb43: lea    r14,[rsp+0x130]
    0x202bb4b: mov    rdi,r14
    0x202bb4e: mov    rsi,rbp
    0x202bb51: mov    rdx,r13
    0x202bb54: call   202bd10 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_7, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_7)>
    0x202bb59: lea    rbp,[rsp+0x100]
    0x202bb61: mov    rdi,rbp
    0x202bb64: call   202bd30 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_8, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_8)>
    0x202bb69: lea    rdi,[rsp+0x48]
    0x202bb6e: mov    esi,DWORD PTR [rsp+0x28]
    0x202bb72: mov    edx,r12d
    0x202bb75: lea    rcx,[rsp+0xd0]
    0x202bb7d: lea    r8,[rsp+0xa0]
    0x202bb85: mov    r9,rbx
    0x202bb88: push   0x1
    0x202bb8a: push   rbp
    0x202bb8b: push   r14
    0x202bb8d: push   r15
    0x202bb8f: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x202bb94: add    rsp,0x20
    0x202bb98: lea    rdi,[rsp+0x100]
    0x202bba0: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x202bba5: lea    rdi,[rsp+0x130]
    0x202bbad: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x202bbb2: lea    rdi,[rsp+0x160]
    0x202bbba: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x202bbbf: lea    rdi,[rsp+0x190]
    0x202bbc7: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x202bbcc: lea    rdi,[rsp+0xa0]
    0x202bbd4: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x202bbd9: lea    rdi,[rsp+0xd0]
    0x202bbe1: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x202bbe6: lea    rdi,[rsp+0x48]
    0x202bbeb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x202bbf0: lea    rdi,[rsp+0x30]
    0x202bbf5: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bbfa: mov    r14,QWORD PTR [rsp+0x20]
    0x202bbff: mov    BYTE PTR [r14+0x34],0x1
    0x202bc04: add    rsp,0x1c8
    0x202bc0b: pop    rbx
    0x202bc0c: pop    r12
    0x202bc0e: pop    r13
    0x202bc10: pop    r14
    0x202bc12: pop    r15
    0x202bc14: pop    rbp
    0x202bc15: ret
    0x202bc16: mov    rbx,rax
    0x202bc19: lea    rdi,[rsp+0x100]
    0x202bc21: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x202bc26: lea    rdi,[rsp+0x130]
    0x202bc2e: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x202bc33: lea    rdi,[rsp+0x160]
    0x202bc3b: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x202bc40: lea    rdi,[rsp+0x190]
    0x202bc48: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x202bc4d: lea    rdi,[rsp+0xa0]
    0x202bc55: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x202bc5a: lea    rdi,[rsp+0xd0]
    0x202bc62: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x202bc67: jmp    202bc80
    0x202bc69: jmp    202bc7d
    0x202bc6b: jmp    202bc7d
    0x202bc6d: jmp    202bc7d
    0x202bc6f: jmp    202bc8c
    0x202bc71: jmp    202bc8c
    0x202bc73: jmp    202bc8c
    0x202bc75: jmp    202bc8c
    0x202bc77: jmp    202bc8c
    0x202bc79: jmp    202bc7d
    0x202bc7b: jmp    202bc8c
    0x202bc7d: mov    rbx,rax
    0x202bc80: lea    rdi,[rsp+0x30]
    0x202bc85: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bc8a: jmp    202bc99
    0x202bc8c: mov    rbx,rax
    0x202bc8f: lea    rdi,[rsp+0x48]
    0x202bc94: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bc99: mov    rdi,rbx
    0x202bc9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto* map = Context::Globals::GetMap();
    if (m_analyzers) {
        m_analyzers->clear();
        if (map) {
            const auto* worlds = map->game.operation_worlds;
            const auto* tourism = worlds ? worlds->culture : nullptr;
            collectVenues(*m_analyzers, *map, int(m_owner), tourism);
            const auto* player = map->game.GetPlayer(int(m_owner));
            if (tourism && player) assignBands(*m_analyzers, *map, *player, *tourism);
        }
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x20362a0
void RockBandAnalyzer::ResetTurn() {
    m_isUpdated = false;
}

// Linux XP2 RVA 0x203bc80
RockBandAnalyzer::~RockBandAnalyzer() = default;

} // namespace GameCore::AI
