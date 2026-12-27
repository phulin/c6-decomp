#include "GameCore/Definition/ResourcePower.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "au/GameCore/Definition/Resource_Consumption.cpp.h"

namespace GameCore::Definition {













// Linux XP2 RVA 0x231de60
const char * Resource_Consumption::GetTypeName() const {
    return m_ResourceType.c_str();
}











// Linux XP2 RVA 0x2215a80
void Resource_Consumption::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = ::String::Basic(obsoleteTech);
    else m_ObsoleteTech.Clear();
}





// Linux XP2 RVA 0x2215ae0
void Resource_Consumption::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}













} // namespace GameCore::Definition
