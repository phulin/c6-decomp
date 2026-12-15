#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char* boostType) {
    m_BoostType = boostType ? boostType : "";
    m_BoostTypeHash = boostType ? GameCore::Utilities::MakeHash(boostType) : 0;
}

// Linux XP2 RVA 0x22245e0
BoostName::BoostName() = default;

// Linux XP2 RVA 0x2278e40
// Linux XP2 RVA 0x2278e70
BoostName::~BoostName() = default;

// Linux XP2 RVA 0x231af60
void BoostName::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af90
const char* BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284330
    [[nodiscard]] std::int32_t BoostName::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2224620
    void BoostName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b01c0
    void BoostName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22b06e0
    [[nodiscard]] std::uint32_t BoostName::GetTypeHash() const { return m_BoostTypeHash; }

    // Linux XP2 RVA 0x2224630
    void BoostName::SetBoostValue(std::int32_t boostValue) { m_BoostValue = boostValue; }

    // Linux XP2 RVA 0x1fccba0
    [[nodiscard]] std::int32_t BoostName::GetBoostValue() const { return m_BoostValue; }

}
