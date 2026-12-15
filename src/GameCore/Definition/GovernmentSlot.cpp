#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
    m_GovernmentSlotTypeHash = governmentSlotType ? GameCore::Utilities::MakeHash(governmentSlotType) : 0;
}

// Linux XP2 RVA 0x21faf70
void GovernmentSlot::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2236350
GovernmentSlot::GovernmentSlot() = default;

// Linux XP2 RVA 0x227c600
// Linux XP2 RVA 0x227c630
GovernmentSlot::~GovernmentSlot() = default;

// Linux XP2 RVA 0x231c430
void GovernmentSlot::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29c6000
const char* GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2294ee0
    [[nodiscard]] std::int32_t GovernmentSlot::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22363b0
    void GovernmentSlot::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d3030
    void GovernmentSlot::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22363c0
    void GovernmentSlot::SetIsAllowsAnyPolicy(bool allowsAnyPolicy) { m_AllowsAnyPolicy = allowsAnyPolicy; }

    // Linux XP2 RVA 0x20e2de0
    [[nodiscard]] const char* GovernmentSlot::GetTypeName() const { return m_GovernmentSlotType.c_str(); }

    // Linux XP2 RVA 0x203b490
    [[nodiscard]] bool GovernmentSlot::IsAllowsAnyPolicy() const { return m_AllowsAnyPolicy; }

    // Linux XP2 RVA 0x2036810
    [[nodiscard]] std::uint32_t GovernmentSlot::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x203c3e0
    [[nodiscard]] std::uint32_t GovernmentSlot::GetTypeHash() const { return m_GovernmentSlotTypeHash; }

}
