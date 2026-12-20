#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362870
const char* DiplomacyAgendaKublaiPax::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KUBLAI_PAX"; }

// Linux XP2 RVA 0x2362880
void DiplomacyAgendaKublaiPax::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2362890
bool DiplomacyAgendaKublaiPax::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_topMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxBonus", 10 * 256));
    m_topThirdMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPenalty", 5 * 256));
    m_bottomHalfMilitaryPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPenalty", -5 * 256));
    m_gptBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("IncrementPeace", 5 * 256));
    m_gptPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("IncrementWar", -5 * 256));
    return true;
}

// Linux XP2 RVA 0x2362a50
const char * DiplomacyAgendaKublaiPax::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) < 0
        ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_NEGATIVE"
        : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_POSITIVE";
}

// XP2 pending 0x2362a80
int DiplomacyAgendaKublaiPax::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x2362a80: xor    eax,eax
    0x2362a82: ret
    */
    xp2::unimplemented(0x2362a80);
}

// Linux XP2 RVA 0x2362a90
bool DiplomacyAgendaKublaiPax::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        (void)GetOwner()->GetStats()->GetMilitaryStrength(-1, false);
        const int subject = object->GetStats()->GetMilitaryStrength(-1, false);
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += manager.GetPlayer(id)->GetStats()->GetMilitaryStrength(-1, false) > subject;
        }
        if (rank == 1) value = m_topMilitaryBonus;
        else if (rank <= 0.33f * count) value = m_topThirdMilitaryBonus;
        else if (rank >= 0.5f * count) value = m_bottomHalfMilitaryPenalty;
        const auto income = [](const GameCore::Player::Instance* player) {
            const auto& inputs = player->active_upkeep()->gold;
            const auto& treasury = *player->GetTreasury();
            const unsigned yield = treasury.GetGoldYield(inputs);
            return GameCore::FixedPoint::AsInt(int(yield - treasury.CalculateTotalMaintenance(inputs).Value()));
        };
        const float ours = income(GetOwner());
        const float theirs = income(object);
        if (theirs > ours * 1.25f) value = int(unsigned(value) + m_gptBonus);
        else if (theirs < ours * 0.75f) value = int(unsigned(value) + m_gptPenalty);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2362d60
bool DiplomacyAgendaKublaiPax::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2362d70
bool DiplomacyAgendaKublaiPax::SupportsRemove() const { return false; }

// XP2 pending 0x2362d80
void DiplomacyAgendaKublaiPax::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2362d80: push   rbx
    0x2362d81: sub    rsp,0x10
    0x2362d85: mov    rax,QWORD PTR [rcx]
    0x2362d88: mov    QWORD PTR [rsp],rax
    0x2362d8c: mov    rax,QWORD PTR [rcx+0x8]
    0x2362d90: mov    QWORD PTR [rsp+0x8],rax
    0x2362d95: test   rax,rax
    0x2362d98: je     2362da3
    0x2362d9a: lock add QWORD PTR [rax+0x8],0x1
    0x2362da3: mov    rcx,rsp
    0x2362da6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2362dab: mov    rdi,rsp
    0x2362dae: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362db3: add    rsp,0x10
    0x2362db7: pop    rbx
    0x2362db8: ret
    0x2362db9: mov    rbx,rax
    0x2362dbc: mov    rdi,rsp
    0x2362dbf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362dc4: mov    rdi,rbx
    0x2362dc7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2362d80);
}

} // namespace GameEffects::Effects
