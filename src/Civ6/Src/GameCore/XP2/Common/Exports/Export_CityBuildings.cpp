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
#include "au/GameCore/Exports/CityBuildings.cpp.h"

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
