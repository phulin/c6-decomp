#include "GameEffects/Effects/GovernorAdjustCityCopyStrategicsForImport.hpp"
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

// Linux XP2 RVA 0x23dca40
const char * GovernorAdjustCityCopyStrategicsForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT"; }

// Linux XP2 RVA 0x23dca50
void GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dca60
bool GovernorAdjustCityCopyStrategicsForImport::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

} // namespace GameEffects::Effects
