#include "String/BasicT.inl"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2241f80
void GameCore::Definition::PrevailingWind::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241f90
void GameCore::Definition::PrevailingWind::SetMaximumLatitude(int32 maximumLatitude) {
    this->m_MaximumLatitude = maximumLatitude;
}

// Linux XP2 RVA 0x2241fa0
void GameCore::Definition::PrevailingWind::SetMinimumLatitude(int32 minimumLatitude) {
    this->m_MinimumLatitude = minimumLatitude;
}

// Linux XP2 RVA 0x2241fb0
void GameCore::Definition::PrevailingWind::SetWeight(int32 weight) {
    this->m_Weight = weight;
}

// Linux XP2 RVA 0x22f0e30
void GameCore::Definition::PrevailingWind::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974810
int32 GameCore::Definition::PrevailingWind::GetMinimumLatitude() const {
    return m_MinimumLatitude;
}

// Linux XP2 RVA 0x2974820
int32 GameCore::Definition::PrevailingWind::GetMaximumLatitude() const {
    return m_MaximumLatitude;
}

// Linux XP2 RVA 0x2974830
int32 GameCore::Definition::PrevailingWind::GetWeight() const {
    return m_Weight;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205c70
void PrevailingWind::SetDirectionType(const char * directionType) {
    if (directionType) {
        m_DirectionType = directionType;
    } else {
        m_DirectionType.Empty();
    }
}

// Linux XP2 RVA 0x231d550
void PrevailingWind::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2974800
const char * PrevailingWind::GetDirectionType() const { return m_DirectionType.c_str(); }

// Linux XP2 RVA 0x2241f40
PrevailingWind::PrevailingWind() = default;

// Linux XP2 RVA 0x227ea40
// Linux XP2 RVA 0x227ea70
PrevailingWind::~PrevailingWind() = default;

} // namespace GameCore::Definition
