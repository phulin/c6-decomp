#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe680
void Happiness_XP1::SetHappinessType(const char* happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? GameCore::Utilities::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x22398c0
Happiness_XP1::Happiness_XP1() = default;

// Linux XP2 RVA 0x227d150
// Linux XP2 RVA 0x227d180
Happiness_XP1::~Happiness_XP1() = default;

// Linux XP2 RVA 0x231c9a0
void Happiness_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c9d0
const char* Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2239900
    void Happiness_XP1::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dc240
    void Happiness_XP1::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2239910
    void Happiness_XP1::SetIdentityPerTurnChange(std::int32_t identityPerTurnChange) { m_IdentityPerTurnChange = identityPerTurnChange; }

    // Linux XP2 RVA 0x2be5940
    [[nodiscard]] std::int32_t Happiness_XP1::GetIdentityPerTurnChange() const { return m_IdentityPerTurnChange; }

    // Linux XP2 RVA 0x22dc770
    [[nodiscard]] std::uint32_t Happiness_XP1::GetTypeHash() const { return m_HappinessTypeHash; }

}
