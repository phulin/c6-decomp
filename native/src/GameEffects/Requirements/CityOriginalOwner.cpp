#include "GameEffects/Requirements/CityOriginalOwner.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23778d0
const char * CityOriginalOwner::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_OWNER"; }

// Linux XP2 RVA 0x23778e0
void CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
