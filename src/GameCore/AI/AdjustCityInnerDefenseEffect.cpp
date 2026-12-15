#include "GameCore/AI/AdjustCityInnerDefenseEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1590
GameEffectAnalysis::AnalysisData* AdjustCityInnerDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &InnerDefenseData::m_amount);
}

// Linux XP2 RVA 0x20c1680
bool AdjustCityInnerDefenseEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    /* XP2 assembly
    0x20c1680: push   rbp
    0x20c1681: push   r15
    0x20c1683: push   r14
    0x20c1685: push   r12
    0x20c1687: push   rbx
    0x20c1688: sub    rsp,0x20
    0x20c168c: mov    rbp,rdx
    0x20c168f: mov    rbx,rsi
    0x20c1692: test   rbp,rbp
    0x20c1695: je     20c170a
    0x20c1697: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c169b: mov    r14b,0x1
    0x20c169e: test   rdi,rdi
    0x20c16a1: je     20c170d
    0x20c16a3: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c16a8: lea    r15,[rsp+0x18]
    0x20c16ad: xor    edx,edx
    0x20c16af: mov    rdi,r15
    0x20c16b2: mov    rsi,rax
    0x20c16b5: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x20c16ba: lea    r12,[rsp+0x10]
    0x20c16bf: xor    esi,esi
    0x20c16c1: mov    rdi,r12
    0x20c16c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c16c9: mov    rdi,r15
    0x20c16cc: mov    rsi,r12
    0x20c16cf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c16d4: test   al,al
    0x20c16d6: je     20c170d
    0x20c16d8: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c16dc: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c16e1: lea    r15,[rsp+0x8]
    0x20c16e6: xor    edx,edx
    0x20c16e8: mov    rdi,r15
    0x20c16eb: mov    rsi,rax
    0x20c16ee: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x20c16f3: mov    rdi,r15
    0x20c16f6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c16fb: test   eax,eax
    0x20c16fd: jle    20c170d
    0x20c16ff: mov    eax,DWORD PTR [rbp+0x8]
    0x20c1702: add    DWORD PTR [rbx+0xc0],eax
    0x20c1708: jmp    20c170d
    0x20c170a: xor    r14d,r14d
    0x20c170d: mov    eax,r14d
    0x20c1710: add    rsp,0x20
    0x20c1714: pop    rbx
    0x20c1715: pop    r12
    0x20c1717: pop    r14
    0x20c1719: pop    r15
    0x20c171b: pop    rbp
    0x20c171c: ret
    */
    const auto* data = static_cast<const InnerDefenseData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    auto* ai = analysis.City->m_pCityBuildAI;
    const auto* center = analysis.City->GetDistrict();
    if (!ai || ai->GetCity() != analysis.City || !center || !center->defenses) return false;

    auto& city = *ai->GetCity();
    const int owner = city.GetOwner();
    const auto& units = ai->manager().roster.player.world.cities.grants;
    if (units.game.IsFreeCities(owner)) return false;
    const auto& player = units.players.at(owner);
    const auto* parameters = Context::Globals::GetParameters();
    const int minimum = parameters ? parameters->COMBAT_MINIMUM_CITY_STRIKE_STRENGTH() : 0;
    Simulation::CityDefenses defenses;
    defenses.max_ranged_strength_trained = player.statistics
        ? player.statistics->GetMaxRangedStrengthTrained(minimum) : std::max(player.max_ranged, minimum);
    std::vector<std::optional<int>> hitPoints;
    for (const auto& building : Definitions::GetBuildingDefinitions())
        hitPoints.push_back(building->GetOuterDefenseHitPoints());
    defenses.building_hit_points = hitPoints;

    const auto* strength = ai->manager().district_strength;
    const Simulation::CityRangeAttack::District district{{owner, center->id}, city.GetLocation(), city,
        *center->defenses, defenses, {}, center->IsComplete(), center->IsPillaged(), nullptr, strength};
    if (district.Strength() <= 0) return true;
    if (!strength) return false;
    if (FixedPoint::FromRaw(district.GetDefenseStrength(false)).AsInt() > 0)
        Simulation::YieldAnalysis::Accumulate(analysis, data->m_amount);
    return true;
}

// Linux XP2 RVA 0x20ddd90
AdjustCityInnerDefenseEffect::InnerDefenseData::InnerDefenseData() = default;

// Linux XP2 RVA 0x20e1050
AdjustCityInnerDefenseEffect::InnerDefenseData::~InnerDefenseData() = default;

} // namespace GameCore::AI
