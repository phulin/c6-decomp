#include "String/BasicT.inl"
#include "GameCore/Definition/Season.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226e240
void GameCore::Definition::Season::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2303c50
void GameCore::Definition::Season::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2304180
uint32 GameCore::Definition::Season::GetTypeHash() const {
    return m_SeasonTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217630
void Season::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2217650
void Season::SetSeasonType(const char * seasonType) {
    if (seasonType) {
        m_SeasonType = seasonType;
        m_SeasonTypeHash = GameCore::Utilities::MakeHash(seasonType);
    } else {
        m_SeasonType.Empty();
        m_SeasonTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e310
void Season::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e340
const char * Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char * Season::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x226e1e0
Season::Season() = default;

// Linux XP2 RVA 0x2280320
// Linux XP2 RVA 0x2280350
Season::~Season() = default;

} // namespace GameCore::Definition
