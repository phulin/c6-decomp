#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x2232e80
Era_XP1::Era_XP1() = default;

// Linux XP2 RVA 0x227ba60
// Linux XP2 RVA 0x227ba90
Era_XP1::~Era_XP1() = default;

// Linux XP2 RVA 0x231bdf0
void Era_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be20
const char* Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2232ed0
    void Era_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c8ca0
    void Era_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2232ee0
    void Era_XP1::SetGameEraMaximumTurns(const std::optional<std::int32_t>& gameEraMaximumTurns) { m_GameEraMaximumTurns = gameEraMaximumTurns; }

    // Linux XP2 RVA 0x2232ef0
    void Era_XP1::SetGameEraMinimumTurns(const std::optional<std::int32_t>& gameEraMinimumTurns) { m_GameEraMinimumTurns = gameEraMinimumTurns; }

    // Linux XP2 RVA 0x2232f00
    void Era_XP1::SetLiberatedEnvoys(std::int32_t liberatedEnvoys) { m_LiberatedEnvoys = liberatedEnvoys; }

    // Linux XP2 RVA 0x299de10
    [[nodiscard]] std::optional<std::int32_t> Era_XP1::GetGameEraMaximumTurns() const { return m_GameEraMaximumTurns; }

    // Linux XP2 RVA 0x299ddf0
    [[nodiscard]] std::optional<std::int32_t> Era_XP1::GetGameEraMinimumTurns() const { return m_GameEraMinimumTurns; }

    // Linux XP2 RVA 0x2b25ae0
    [[nodiscard]] std::int32_t Era_XP1::GetLiberatedEnvoys() const { return m_LiberatedEnvoys; }

    // Linux XP2 RVA 0x22c91d0
    [[nodiscard]] std::uint32_t Era_XP1::GetTypeHash() const { return m_EraTypeHash; }

}
