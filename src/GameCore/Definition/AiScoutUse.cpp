#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char* scoutUseType) {
    m_ScoutUseType = scoutUseType ? scoutUseType : "";
    m_ScoutUseTypeHash = scoutUseType ? GameCore::Utilities::MakeHash(scoutUseType) : 0;
}

// Linux XP2 RVA 0x2221810
AiScoutUse::AiScoutUse() = default;

// Linux XP2 RVA 0x2278510
// Linux XP2 RVA 0x2278540
AiScoutUse::~AiScoutUse() = default;

// Linux XP2 RVA 0x231ab50
void AiScoutUse::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ab80
const char* AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210f9c0
    [[nodiscard]] std::int32_t AiScoutUse::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2221850
    void AiScoutUse::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a9a90
    void AiScoutUse::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x210f9b0
    [[nodiscard]] std::uint32_t AiScoutUse::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2151410
    [[nodiscard]] std::uint32_t AiScoutUse::GetTypeHash() const { return m_ScoutUseTypeHash; }

}
