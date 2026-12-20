#include "GameEffects/Effects/DiplomacyAgendaEnvironment.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361b00
const char* DiplomacyAgendaEnvironment::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ENVIRONMENT"; }

// Linux XP2 RVA 0x2361b10
void DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2361b20
int DiplomacyAgendaEnvironment::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    const auto& owner = *GetOwner();
    const int other = int(otherPlayer);
    const int met = owner.GetDiplomacy()->GetMetEra(other, Context().relations);
    const int eras = met == -1 ? 1 : 1 + std::max(0, owner.GetEra() - met);
    const auto& stats = *owner.GetStats();
    const unsigned allowance = unsigned(eras) * m_iScoreAllowancePerEra;
    const unsigned removed = unsigned(stats.GetMetOtherPlayerPlotFeatureRemovedCount(other)) * m_iPlotFeatureRemovedValue;
    unsigned total = std::min(0, int(allowance - removed));
    total += unsigned(stats.GetMetOtherPlayerParkConstructedCount(other)) * m_iNationalParkConstructedValue;
    total += unsigned(stats.GetMetOtherPlayerPlacedForestCount(other)) * m_iForestPlacedValue;
    const int score = std::min(m_iMaxDiploMagnitude, std::max(int(0u - m_iMaxDiploMagnitude), int(total)));
    return score > m_iHighScoreThreshold || score < m_iLowScoreThreshold ? score : 0;
}

// Linux XP2 RVA 0x2361c40
bool DiplomacyAgendaEnvironment::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iPlotFeatureRemovedValue = GameCore::FixedPoint::AsInt(args.GetNumericValue("PlotFeatureRemovalValue", 1 * 256));
    m_iForestPlacedValue = GameCore::FixedPoint::AsInt(args.GetNumericValue("ForestPlacedValue", 1 * 256));
    m_iNationalParkConstructedValue = GameCore::FixedPoint::AsInt(args.GetNumericValue("NationalParkConstructionValue", 1 * 256));
    m_iMaxDiploMagnitude = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxDiploModifierMagnitude", 10 * 256));
    m_iHighScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("HighThreshold", 5 * 256));
    m_iLowScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("LowThreshold", -3 * 256));
    m_iScoreAllowancePerEra = GameCore::FixedPoint::AsInt(args.GetNumericValue("ScoreAllowancePerEra", 2 * 256));
    return true;
}

// Linux XP2 RVA 0x2361eb0
bool DiplomacyAgendaEnvironment::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int value = CalculateScore(GameCore::PlayerTypes(object->GetID()));
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2361ef0
bool DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2361f00
bool DiplomacyAgendaEnvironment::SupportsRemove() const { return false; }

// XP2 pending 0x2361f10
void DiplomacyAgendaEnvironment::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2361f10: push   rbx
    0x2361f11: sub    rsp,0x10
    0x2361f15: mov    rax,QWORD PTR [rcx]
    0x2361f18: mov    QWORD PTR [rsp],rax
    0x2361f1c: mov    rax,QWORD PTR [rcx+0x8]
    0x2361f20: mov    QWORD PTR [rsp+0x8],rax
    0x2361f25: test   rax,rax
    0x2361f28: je     2361f33
    0x2361f2a: lock add QWORD PTR [rax+0x8],0x1
    0x2361f33: mov    rcx,rsp
    0x2361f36: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2361f3b: mov    rdi,rsp
    0x2361f3e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361f43: add    rsp,0x10
    0x2361f47: pop    rbx
    0x2361f48: ret
    0x2361f49: mov    rbx,rax
    0x2361f4c: mov    rdi,rsp
    0x2361f4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361f54: mov    rdi,rbx
    0x2361f57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2361f10);
}

// Linux XP2 RVA 0x2433d90
const char * DiplomacyAgendaEnvironment::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ENVIRONMENT";
}

} // namespace GameEffects::Effects
