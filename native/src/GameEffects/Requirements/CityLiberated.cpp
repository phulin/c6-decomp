#include "GameEffects/Requirements/CityLiberated.hpp"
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

// Linux XP2 RVA 0x23b3510
void CityLiberated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3620
// Linux XP2 RVA 0x23b3680
CityLiberated::~CityLiberated() {
    m_OnCityLiberatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3500
const char* CityLiberated::GetTypeName() {
    return "REQUIREMENT_CITY_LIBERATED";
}

} // namespace GameEffects::Requirements
