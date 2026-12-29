#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>> autoregDiplomacyConvertCity;
}
