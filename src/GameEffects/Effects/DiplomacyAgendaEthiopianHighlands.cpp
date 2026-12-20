#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f910
const char* DiplomacyAgendaEthiopianHighlands::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ETHIOPIAN_HIGHLANDS"; }

// Linux XP2 RVA 0x235f920
void DiplomacyAgendaEthiopianHighlands::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235f930
bool DiplomacyAgendaEthiopianHighlands::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_nearHillsPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("NearHillsPenalty", 3 * 256));
    m_offHillsBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinWarLengthTuns", 3 * 256));
    m_iMaxDiploMagnitude = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxDiploModifierMagnitude", 25 * 256));
    m_iHighScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("HighThreshold", 5 * 256));
    m_iLowScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("LowThreshold", -5 * 256));
    return true;
}

// Linux XP2 RVA 0x235faf0
const char * DiplomacyAgendaEthiopianHighlands::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value >= m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_POSITIVE";
    if (value <= m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ETHIOPIAN_HIGHLANDS";
}

// Linux XP2 RVA 0x235fb40
int DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    const auto& owner = *GetOwner();
    (void)owner.game->GetCurrentGameTurn();
    const auto& knowledge = owner.GetTargets().GetKnowledgeBase();
    if (!owner.GetDiplomacy()->HasMet(int(otherPlayer), Context().relations)) return 0;
    const auto& cities = *owner.game->GetPlayer(int(otherPlayer))->GetCities();
    const auto& map = *owner.game->GetMap();
    const auto& yields = map.GetImprovementBuilder().yields;
    unsigned total = 0;
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const auto& city = it->second;
        const auto key = city.GetComponentID();
        if (!knowledge.GetKnownCity({key.GetOwner(), key.GetID()})) continue;
        const auto* center = map.grid.GetPlot(city.GetLocation());
        int hills = 0;
        // Linux XP2 RVA 0x23fcd90
        const auto countHill = [&](const GameCore::Map::Plot::Instance* plot) {
            if (plot->tile().IsHills(yields.defs)) ++hills;
        };
        map.grid.IterateRing(center, 1, [&](const auto* plot) {
            const auto view = map.View(plot->index);
            countHill(&view);
        });
        if (yields.plots.at(center->index).IsHills(yields.defs) || hills >= 3) total -= m_nearHillsPenalty;
        else total += m_offHillsBonus;
    }
    const int score = std::min(m_iMaxDiploMagnitude, std::max(int(0u - m_iMaxDiploMagnitude), int(total)));
    return score >= m_iHighScoreThreshold || score <= m_iLowScoreThreshold ? score : 0;
}

// Linux XP2 RVA 0x235fd50
bool DiplomacyAgendaEthiopianHighlands::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int value = CalculateScore(GameCore::PlayerTypes(object->GetID()));
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235fd90
bool DiplomacyAgendaEthiopianHighlands::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235fdb0
bool DiplomacyAgendaEthiopianHighlands::SupportsRemove() const { return false; }

// XP2 pending 0x235fdc0
void DiplomacyAgendaEthiopianHighlands::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235fdc0: push   rbx
    0x235fdc1: sub    rsp,0x10
    0x235fdc5: mov    rax,QWORD PTR [rcx]
    0x235fdc8: mov    QWORD PTR [rsp],rax
    0x235fdcc: mov    rax,QWORD PTR [rcx+0x8]
    0x235fdd0: mov    QWORD PTR [rsp+0x8],rax
    0x235fdd5: test   rax,rax
    0x235fdd8: je     235fde3
    0x235fdda: lock add QWORD PTR [rax+0x8],0x1
    0x235fde3: mov    rcx,rsp
    0x235fde6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235fdeb: mov    rdi,rsp
    0x235fdee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235fdf3: add    rsp,0x10
    0x235fdf7: pop    rbx
    0x235fdf8: ret
    0x235fdf9: mov    rbx,rax
    0x235fdfc: mov    rdi,rsp
    0x235fdff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235fe04: mov    rdi,rbx
    0x235fe07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x235fdc0);
}

} // namespace GameEffects::Effects
