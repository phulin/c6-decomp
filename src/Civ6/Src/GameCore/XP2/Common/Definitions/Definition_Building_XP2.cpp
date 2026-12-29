#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "au/GameCore/Definition/Building_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b0b0
const char * Building_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x21ee3b0
void Building_XP2::SetResourceTypeConvertedToPower(const char * resourceTypeConvertedToPower) {
    if (resourceTypeConvertedToPower) m_ResourceTypeConvertedToPower = ::String::Basic(resourceTypeConvertedToPower);
    else m_ResourceTypeConvertedToPower.Clear();
}

} // namespace GameCore::Definition
