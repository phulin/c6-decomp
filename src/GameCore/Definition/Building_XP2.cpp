#include "GameCore/Definition/BuildingPower.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Building_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "au/GameCore/Definition/Building_XP2.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x231b0b0
const char * Building_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}



















// Linux XP2 RVA 0x21ee370
void Building_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.Empty();
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}





























// Linux XP2 RVA 0x21ee3b0
void Building_XP2::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    if (resourceTypeConvertedToPower) m_ResourceTypeConvertedToPower = ::String::Basic(resourceTypeConvertedToPower);
    else m_ResourceTypeConvertedToPower.Clear();
}





} // namespace GameCore::Definition
