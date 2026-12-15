#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa560
void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? GameCore::Utilities::MakeHash(subTypeGoodyHut) : 0;
}

// Linux XP2 RVA 0x2235ba0
GoodyHutSubType_XP2::GoodyHutSubType_XP2() = default;

// Linux XP2 RVA 0x227c410
// Linux XP2 RVA 0x227c440
GoodyHutSubType_XP2::~GoodyHutSubType_XP2() = default;

// Linux XP2 RVA 0x231c260
void GoodyHutSubType_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c290
const char* GoodyHutSubType_XP2::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2235be0
    void GoodyHutSubType_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d0470
    void GoodyHutSubType_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2235bf0
    void GoodyHutSubType_XP2::SetIsCityState(bool cityState) { m_CityState = cityState; }

    // Linux XP2 RVA 0x2235c00
    void GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) { m_StrategicResources = strategicResources; }

    // Linux XP2 RVA 0x2b07c60
    [[nodiscard]] bool GoodyHutSubType_XP2::IsCityState() const { return m_CityState; }

    // Linux XP2 RVA 0x2b07c70
    [[nodiscard]] bool GoodyHutSubType_XP2::IsStrategicResources() const { return m_StrategicResources; }

    // Linux XP2 RVA 0x22d09a0
    [[nodiscard]] std::uint32_t GoodyHutSubType_XP2::GetTypeHash() const { return m_SubTypeGoodyHutHash; }

}
