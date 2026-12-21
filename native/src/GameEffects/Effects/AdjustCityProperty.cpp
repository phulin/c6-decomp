#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23476b0
const char * AdjustCityProperty::GetTypeName() { return "EFFECT_ADJUST_CITY_PROPERTY"; }

// Linux XP2 RVA 0x23476c0
void AdjustCityProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23476d0
bool AdjustCityProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

} // namespace GameEffects::Effects
