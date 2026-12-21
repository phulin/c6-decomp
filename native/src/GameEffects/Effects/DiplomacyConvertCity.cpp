#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2366b50
bool GameEffects::Effects::DiplomacyConvertCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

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

} // namespace GameEffects::Effects
