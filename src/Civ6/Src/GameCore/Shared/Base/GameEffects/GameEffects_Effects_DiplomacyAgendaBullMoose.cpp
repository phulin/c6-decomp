#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DiplomacyAgendaBullMoose.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f420
const char * DiplomacyAgendaBullMoose::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BULL_MOOSE"; }

// Linux XP2 RVA 0x235f430
void DiplomacyAgendaBullMoose::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235f440
bool DiplomacyAgendaBullMoose::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x235f460
bool DiplomacyAgendaBullMoose::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    const GameCore::Map::Instance & map = GameCore::Map::Get();
    uint plotsOfGoodAppeal = 0;
    uint plotsOfBadAppeal = 0;
    uint numCities = object->GetCities().GetCount();

    for (int i = 0; i < map.GetPlotCount(); ++i) {
        const GameCore::Map::Plot::Instance * const & plot = map.GetPlotUnchecked(i);
        if (plot->GetOwner() == object->GetID()) {
            if (plot->GetAppeal() >= 4) {
                ++plotsOfGoodAppeal;
            } else if (plot->GetAppeal() <= 1) {
                ++plotsOfBadAppeal;
            }
        }
    }

    if (plotsOfGoodAppeal > plotsOfBadAppeal
        && plotsOfGoodAppeal - plotsOfBadAppeal >= numCities * 2) {
        diploAdjustment = 8;
    } else if (plotsOfBadAppeal > plotsOfGoodAppeal
        && plotsOfBadAppeal - plotsOfGoodAppeal >= numCities) {
        diploAdjustment = -8;
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x235f780
bool DiplomacyAgendaBullMoose::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x235f790
bool GameEffects::Effects::DiplomacyAgendaBullMoose::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f7a0
const char * DiplomacyAgendaBullMoose::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    int value = 0;
    if (int(other) != -1) value = GetCurrentValue(other);
    if (value > 0) return "LOC_DIPLO_MODIFIER_BULL_MOOSE_POSITIVE_APPEAL";
    return "LOC_DIPLO_MODIFIER_BULL_MOOSE_NEGATIVE_APPEAL";
}

// Linux XP2 RVA 0x235f820
void DiplomacyAgendaBullMoose::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>> autoregDiplomacyAgendaBullMoose;

} // namespace
