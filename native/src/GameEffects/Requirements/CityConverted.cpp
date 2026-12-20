#include "GameEffects/Requirements/CityConverted.hpp"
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

// Linux XP2 RVA 0x23b0020
void CityConverted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b00e0
// Linux XP2 RVA 0x23b0140
CityConverted::~CityConverted() {
    m_OnCityConvertedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0010
const char* CityConverted::GetTypeName() {
    return "REQUIREMENT_CITY_CONVERTED";
}

} // namespace GameEffects::Requirements
