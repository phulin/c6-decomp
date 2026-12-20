#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f420
const char* DiplomacyAgendaBullMoose::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BULL_MOOSE"; }

// Linux XP2 RVA 0x235f430
void DiplomacyAgendaBullMoose::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235f440
bool DiplomacyAgendaBullMoose::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x235f460
bool DiplomacyAgendaBullMoose::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto& map = *object->game->GetMap();
    const auto& yields = map.GetImprovementBuilder().yields;
    const unsigned cities = object->GetCities()->Size();
    unsigned high = 0, low = 0;
    for (int i = 0; i < int(map.grid.GetPlotCount()); ++i) {
        const auto& plot = yields.plots.at(i);
        if (plot.GetOwner() != object->GetID()) continue;
        const auto& tile = *map.grid.GetPlot(i);
        if (yields.GetAppeal(tile) >= 4) ++high;
        else if (yields.GetAppeal(tile) < 2) ++low;
    }
    int value = 0;
    if (high > low && high - low >= 2 * cities) value = 8;
    else if (low > high && low - high >= cities) value = -8;
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235f780
bool DiplomacyAgendaBullMoose::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x235f790
bool DiplomacyAgendaBullMoose::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235f7a0
const char * DiplomacyAgendaBullMoose::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) > 0
        ? "LOC_DIPLO_MODIFIER_BULL_MOOSE_POSITIVE_APPEAL"
        : "LOC_DIPLO_MODIFIER_BULL_MOOSE_NEGATIVE_APPEAL";
}

// XP2 pending 0x235f820
void DiplomacyAgendaBullMoose::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235f820: push   rbx
    0x235f821: sub    rsp,0x10
    0x235f825: mov    rax,QWORD PTR [rcx]
    0x235f828: mov    QWORD PTR [rsp],rax
    0x235f82c: mov    rax,QWORD PTR [rcx+0x8]
    0x235f830: mov    QWORD PTR [rsp+0x8],rax
    0x235f835: test   rax,rax
    0x235f838: je     235f843
    0x235f83a: lock add QWORD PTR [rax+0x8],0x1
    0x235f843: mov    rcx,rsp
    0x235f846: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235f84b: mov    rdi,rsp
    0x235f84e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f853: add    rsp,0x10
    0x235f857: pop    rbx
    0x235f858: ret
    0x235f859: mov    rbx,rax
    0x235f85c: mov    rdi,rsp
    0x235f85f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f864: mov    rdi,rbx
    0x235f867: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x235f820);
}

} // namespace GameEffects::Effects
