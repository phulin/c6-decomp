#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/UnitModifierValue.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce3b0
GameEffectAnalysis::AnalysisData* AdjustUnitMovement::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<MoveData>();
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20ce490
bool AdjustUnitMovement::Analyze(GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    /* XP2 assembly
    0x20ce490: push   r15
    0x20ce492: push   r14
    0x20ce494: push   r12
    0x20ce496: push   rbx
    0x20ce497: sub    rsp,0x38
    0x20ce49b: mov    r14,rdx
    0x20ce49e: mov    rbx,rsi
    0x20ce4a1: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce4a8: test   rdi,rdi
    0x20ce4ab: je     20ce587
    0x20ce4b1: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20ce4b6: test   al,al
    0x20ce4b8: jne    20ce587
    0x20ce4be: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce4c5: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x20ce4ca: test   al,al
    0x20ce4cc: je     20ce587
    0x20ce4d2: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce4d9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20ce4de: test   rax,rax
    0x20ce4e1: je     20ce587
    0x20ce4e7: cvtsi2ss xmm0,DWORD PTR [r14+0x8]
    0x20ce4ed: mulss  xmm0,DWORD PTR [rip+0xd3c8df]        # 2e0add4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x34>
    0x20ce4f5: movss  DWORD PTR [rsp+0xc],xmm0
    0x20ce4fb: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ce502: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ce507: mov    r14,rax
    0x20ce50a: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ce511: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ce516: mov    rdi,r14
    0x20ce519: mov    esi,eax
    0x20ce51b: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20ce520: xorps  xmm0,xmm0
    0x20ce523: cvtsi2ss xmm0,eax
    0x20ce527: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x20ce52d: lea    r14,[rsp+0x8]
    0x20ce532: mov    rdi,r14
    0x20ce535: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce53a: lea    r15,[rsp+0x30]
    0x20ce53f: mov    rdi,r15
    0x20ce542: mov    rsi,r14
    0x20ce545: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce54a: mov    rax,QWORD PTR [rip+0x1a3a577]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20ce551: mov    edx,DWORD PTR [rax]
    0x20ce553: mov    r14,rsp
    0x20ce556: xor    ecx,ecx
    0x20ce558: mov    r8d,0xffffffff
    0x20ce55e: mov    rdi,r14
    0x20ce561: mov    rsi,r15
    0x20ce564: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20ce569: mov    rdi,r14
    0x20ce56c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce571: mov    ecx,DWORD PTR [rbx+0xc0]
    0x20ce577: cmp    ecx,eax
    0x20ce579: cmovl  ecx,eax
    0x20ce57c: mov    DWORD PTR [rbx+0xc0],ecx
    0x20ce582: jmp    20ce630
    0x20ce587: mov    rsi,QWORD PTR [rbx+0x70]
    0x20ce58b: test   rsi,rsi
    0x20ce58e: je     20ce630
    0x20ce594: mov    rax,QWORD PTR [rip+0x1a3e2bd]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20ce59b: mov    edx,DWORD PTR [rax]
    0x20ce59d: lea    r15,[rsp+0x18]
    0x20ce5a2: mov    rdi,r15
    0x20ce5a5: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20ce5aa: mov    esi,DWORD PTR [r14+0x8]
    0x20ce5ae: mov    r14,rsp
    0x20ce5b1: mov    rdi,r14
    0x20ce5b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce5b9: lea    r12,[rsp+0x20]
    0x20ce5be: mov    rdi,r12
    0x20ce5c1: mov    rsi,r15
    0x20ce5c4: mov    rdx,r14
    0x20ce5c7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ce5cc: mov    rax,QWORD PTR [rip+0x1a3a4f5]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20ce5d3: mov    edx,DWORD PTR [rax]
    0x20ce5d5: lea    r14,[rsp+0x28]
    0x20ce5da: xor    ecx,ecx
    0x20ce5dc: mov    r8d,0xffffffff
    0x20ce5e2: mov    rdi,r14
    0x20ce5e5: mov    rsi,r12
    0x20ce5e8: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20ce5ed: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ce5f5: lea    r15,[rsp+0x10]
    0x20ce5fa: mov    rdi,r15
    0x20ce5fd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce602: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20ce608: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20ce60f: lea    r12,[rsp+0x8]
    0x20ce614: mov    rdi,r12
    0x20ce617: mov    rsi,r14
    0x20ce61a: mov    rdx,r15
    0x20ce61d: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20ce622: mov    rdi,r12
    0x20ce625: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce62a: add    DWORD PTR [rbx+0xc0],eax
    0x20ce630: mov    al,0x1
    0x20ce632: add    rsp,0x38
    0x20ce636: pop    rbx
    0x20ce637: pop    r12
    0x20ce639: pop    r14
    0x20ce63b: pop    r15
    0x20ce63d: ret
    */
    const auto* unit = analysis.Unit;
    const auto* data = static_cast<const MoveData*>(baseData);
    const auto normalize = [](FixedPoint amount) {
        const auto type = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_COMBAT");
        return ValueManager::NormalizePseudoYields(amount, PseudoYieldTypes(type), nullptr, PlayerTypes{-1});
    };
    if (unit && !unit->operations.IsDelayedDeath() &&
        Simulation::Fortify::IsCombat(analysis.Player->GetUnits()->movement.units.at(unit->GetID())) &&
        unit->GetPlot(Context::Globals::GetMap()->grid)) {
        const auto cost = Simulation::UnitModifierValue::Cost(analysis);
        const auto value = normalize(FixedPoint{float(cost) * (float(data->m_amount) * 0.33f)});
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue, value.AsInt());
    } else if (const auto* city = analysis.City) {
        const auto* rates = city->yields ? &*city->yields : city->m_pCityBuildAI ? city->m_pCityBuildAI->yields : nullptr;
        if (!rates) throw std::logic_error("city movement analysis needs current yields");
        const auto production = Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION");
        auto amount = FixedPoint::FromRaw(rates->GetYield(production));
        amount *= FixedPoint{data->m_amount};
        const auto bonus = ValueManager::DiscountTimedIncomeStream(normalize(amount), FixedPoint{analysis.DiscountRate},
                                                                   analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus.AsInt()));
    }
    return true;
}

// Linux XP2 RVA 0x20df120
AdjustUnitMovement::MoveData::MoveData() = default;

// Linux XP2 RVA 0x20e1a60
AdjustUnitMovement::MoveData::~MoveData() = default;

} // namespace GameCore::AI
