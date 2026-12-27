#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaBullMoose.cpp.h"

// Linux XP2 RVA 0x235f790
bool GameEffects::Effects::DiplomacyAgendaBullMoose::SupportsRemove() const {
    return false;
}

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
            } else if (plot->GetAppeal() < 2) {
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
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x235f780
bool DiplomacyAgendaBullMoose::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x235f7a0
const char * DiplomacyAgendaBullMoose::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const char * result = "LOC_DIPLO_MODIFIER_BULL_MOOSE_NEGATIVE_APPEAL";
    if (int(other) != -1) {
        result = GetCurrentValue(other) > 0
            ? "LOC_DIPLO_MODIFIER_BULL_MOOSE_POSITIVE_APPEAL"
            : "LOC_DIPLO_MODIFIER_BULL_MOOSE_NEGATIVE_APPEAL";
    }
    return result;
}


// Linux XP2 RVA 0x235f820
void DiplomacyAgendaBullMoose::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>> autoregDiplomacyAgendaBullMoose;
}
