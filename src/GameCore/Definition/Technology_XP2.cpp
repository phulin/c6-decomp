#include "GameCore/Definition/Technology_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2271e70
Technology_XP2::Technology_XP2() = default;

// Linux XP2 RVA 0x2280c80
// Linux XP2 RVA 0x2280cb0
Technology_XP2::~Technology_XP2() = default;

// Linux XP2 RVA 0x231e8c0
void Technology_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e8f0
const char* Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x230a680
    void Technology_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2219ac0
    void Technology_XP2::SetTechnologyType(const char* value) {
        m_TechnologyType = value ? value : "";
        m_TechnologyTypeHash = value ? GameCore::Utilities::MakeHash(m_TechnologyType.c_str()) : 0;
    }

    // Linux XP2 RVA 0x2271ec0
    void Technology_XP2::SetIsHiddenUntilPrereqComplete(bool value) { m_HiddenUntilPrereqComplete = value; }

    // Linux XP2 RVA 0x2271ed0
    void Technology_XP2::SetIsRandomPrereqs(bool value) { m_RandomPrereqs = value; }

    // Linux XP2 RVA 0x2b8e690
    [[nodiscard]] bool Technology_XP2::IsHiddenUntilPrereqComplete() const { return m_HiddenUntilPrereqComplete; }

    // Linux XP2 RVA 0x2a2e730
    [[nodiscard]] bool Technology_XP2::IsRandomPrereqs() const { return m_RandomPrereqs; }

    // Linux XP2 RVA 0x230abb0
    [[nodiscard]] std::uint32_t Technology_XP2::GetTypeHash() const { return m_TechnologyTypeHash; }

    // Linux XP2 RVA 0x2271eb0
    void Technology_XP2::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
