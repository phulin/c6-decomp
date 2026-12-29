#include <cstring>
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildings.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildings.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ad10
CityBuildings::CityBuildings(GameCore::City::Buildings * pkBuildings)
    : m_pkBuildings(pkBuildings), m_pkCacheBuildings(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ad50
CityBuildings::CityBuildings(const GameCore::Cache::City::Buildings * pkBuildings)
    : m_pkBuildings(nullptr), m_pkCacheBuildings(pkBuildings), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7ae00
void CityBuildings::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7acf0
void CityBuildings::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ad00
void * CityBuildings::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7ada0
void * CityBuildings::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityBuildings1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityBuildings1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7afd0
bool CityBuildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildings ? m_pkBuildings->HasBuilding(eBuilding) : m_pkCacheBuildings->HasBuilding(eBuilding);
}

// Linux XP2 RVA 0x2c7afb0
bool CityBuildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildings ? m_pkBuildings->IsPillaged(eBuilding) : m_pkCacheBuildings->IsPillaged(eBuilding);
}

// Linux XP2 RVA 0x2c7aff0
int CityBuildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildings ? m_pkBuildings->GetBuildingLocation(eBuilding)
        : m_pkCacheBuildings->GetBuildingLocation(eBuilding);
}

// Linux XP2 RVA 0x2c7ae30
unsigned int CityBuildings::GetBuildingLocationListSize() const {
    return static_cast<unsigned int>(m_pkBuildings ? m_pkBuildings->m_aiBuildingLoc.size()
        : m_pkCacheBuildings->m_kValues.m_aiBuildingLoc.size());
}

// Linux XP2 RVA 0x2c7ae60
unsigned int CityBuildings::GetBuildingLocationList(short * pkBuffer, unsigned int uiBufferSize) const {
    if (pkBuffer) {
        const short * pkSource;
        unsigned int uiCount;
        if (m_pkBuildings) {
            pkSource = m_pkBuildings->m_aiBuildingLoc.data();
            uiCount = static_cast<unsigned int>(m_pkBuildings->m_aiBuildingLoc.size()) > uiBufferSize
                ? uiBufferSize : static_cast<unsigned int>(m_pkBuildings->m_aiBuildingLoc.size());
        } else {
            pkSource = m_pkCacheBuildings->m_kValues.m_aiBuildingLoc.data();
            uiCount = static_cast<unsigned int>(m_pkCacheBuildings->m_kValues.m_aiBuildingLoc.size()) > uiBufferSize
                ? uiBufferSize : static_cast<unsigned int>(m_pkCacheBuildings->m_kValues.m_aiBuildingLoc.size());
        }
        if (uiCount) {
            std::memcpy(pkBuffer, pkSource, uiCount * sizeof(short));
            return uiCount;
        }
        return 0;
    }
    return static_cast<unsigned int>(m_pkBuildings ? m_pkBuildings->m_aiBuildingLoc.size()
            : m_pkCacheBuildings->m_kValues.m_aiBuildingLoc.size());
}

// Linux XP2 RVA 0x2c7af20
unsigned int CityBuildings::GetWonderCount() const {
    const auto & aiLocations = m_pkBuildings ? m_pkBuildings->m_aiBuildingLoc
        : m_pkCacheBuildings->m_kValues.m_aiBuildingLoc;
    const auto & definitions = GameCore::Definitions::GetBuildingDefinitions();
    definitions.GetCount();
    unsigned int uiCount = 0;
    for (const auto & definition : definitions) {
        if (aiLocations[definition->GetCollectionIndex()] >= 0) if (definition->IsIsWonder()) ++uiCount;
    }
    return uiCount;
}

} // namespace GameCore::Exports
