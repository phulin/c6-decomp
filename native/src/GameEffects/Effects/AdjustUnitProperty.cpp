#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitProperty.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a930
const char * AdjustUnitProperty::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235a940
void AdjustUnitProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a950
bool AdjustUnitProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

} // namespace GameEffects::Effects
