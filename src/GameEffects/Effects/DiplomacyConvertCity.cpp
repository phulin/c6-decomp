#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyConvertCity.cpp.h"

// Linux XP2 RVA 0x2366b50
bool GameEffects::Effects::DiplomacyConvertCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366a90
bool DiplomacyConvertCity::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    object->GetID();
    if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(GetOwner()->GetID(), object->GetID()) > 0 ||
        GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(object->GetID(), GetOwner()->GetID()) > 0) {
        SetModifierValue(m_ConversionPenalty);
    } else
        SetModifierValue(0);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23669e0
const char * DiplomacyConvertCity::GetTypeName() { return "EFFECT_DIPLOMACY_CONVERT_CITY"; }

// Linux XP2 RVA 0x23669f0
void DiplomacyConvertCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x24340c0
const char * DiplomacyConvertCity::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CONVERT_CITY";
}

// Linux XP2 RVA 0x2366b40
bool DiplomacyConvertCity::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2366a00
bool DiplomacyConvertCity::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ConversionPenalty = unsigned(args.GetNumericValue("ConversionPenalty", 2).AsInt());
    return true;
}


// Linux XP2 RVA 0x2366b60
void DiplomacyConvertCity::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << static_cast<int>(m_ConversionPenalty);
    str.NameArgument(str.GetArgumentCount(), "ConversionPenalty");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>> autoregDiplomacyConvertCity;
}
