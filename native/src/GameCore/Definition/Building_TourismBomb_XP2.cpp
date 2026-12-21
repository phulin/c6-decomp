#include "String/BasicT.inl"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2227860
void GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2227870
void GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int32 tourismBombValue) {
    this->m_TourismBombValue = tourismBombValue;
}

// Linux XP2 RVA 0x2287b10
int32 GameCore::Definition::Building_TourismBomb_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b20f0
void GameCore::Definition::Building_TourismBomb_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b2620
uint32 GameCore::Definition::Building_TourismBomb_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2bf3c50
int32 GameCore::Definition::Building_TourismBomb_XP2::GetTourismBombValue() const {
    return m_TourismBombValue;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2287b30
void Building_TourismBomb_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x231b040
void Building_TourismBomb_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b070
const char * Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x2227820
Building_TourismBomb_XP2::Building_TourismBomb_XP2() = default;

// Linux XP2 RVA 0x2279680
// Linux XP2 RVA 0x22796b0
Building_TourismBomb_XP2::~Building_TourismBomb_XP2() = default;

} // namespace GameCore::Definition
