#include "GameCore/Definition/Season.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217630
void Season::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2217650
void Season::SetSeasonType(const char* seasonType) {
    m_SeasonType = seasonType ? seasonType : "";
    m_SeasonTypeHash = seasonType ? GameCore::Utilities::MakeHash(seasonType) : 0;
}

// Linux XP2 RVA 0x226e1e0
Season::Season() = default;

// Linux XP2 RVA 0x2280320
// Linux XP2 RVA 0x2280350
Season::~Season() = default;

// Linux XP2 RVA 0x231e310
void Season::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e340
const char* Season::GetTypeName() const {
    return m_SeasonType.c_str();
}

// Linux XP2 RVA 0x29651f0
const char* Season::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226e240
    void Season::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2303c50
    void Season::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2304180
    [[nodiscard]] std::uint32_t Season::GetTypeHash() const { return m_SeasonTypeHash; }

}
