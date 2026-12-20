#include "GameEffects/Effects/AdjustCityAmenitiesFromGovernors.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a29a0
const char * AdjustCityAmenitiesFromGovernors::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS"; }

// Linux XP2 RVA 0x23a29b0
void AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
