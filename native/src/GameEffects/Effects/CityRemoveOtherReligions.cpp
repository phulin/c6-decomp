#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f2a0
const char * CityRemoveOtherReligions::GetTypeName() { return "EFFECT_CITY_REMOVE_OTHER_RELIGIONS"; }

// Linux XP2 RVA 0x235f2b0
void CityRemoveOtherReligions::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235f2c0
bool CityRemoveOtherReligions::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects
