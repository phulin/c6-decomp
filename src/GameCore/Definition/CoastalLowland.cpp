#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0270
void CoastalLowland::SetCoastalLowlandType(const char* coastalLowlandType) {
    m_CoastalLowlandType = coastalLowlandType ? coastalLowlandType : "";
    m_CoastalLowlandTypeHash = coastalLowlandType ? GameCore::Utilities::MakeHash(coastalLowlandType) : 0;
}

// Linux XP2 RVA 0x21f02b0
void CoastalLowland::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f02d0
void CoastalLowland::SetFloodedEvent(const char* floodedEvent) {
    m_FloodedEvent = floodedEvent ? floodedEvent : "";
    m_FloodedEventHash = floodedEvent ? GameCore::Utilities::MakeHash(floodedEvent) : 0;
}

// Linux XP2 RVA 0x21f0310
void CoastalLowland::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f0330
void CoastalLowland::SetSubmergedEvent(const char* submergedEvent) {
    m_SubmergedEvent = submergedEvent ? submergedEvent : "";
    m_SubmergedEventHash = submergedEvent ? GameCore::Utilities::MakeHash(submergedEvent) : 0;
}

// Linux XP2 RVA 0x222a860
CoastalLowland::CoastalLowland() = default;

// Linux XP2 RVA 0x227a140
// Linux XP2 RVA 0x227a190
CoastalLowland::~CoastalLowland() = default;

// Linux XP2 RVA 0x231b460
void CoastalLowland::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b490
const char* CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222a910
    void CoastalLowland::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b8e40
    void CoastalLowland::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x295e9f0
    [[nodiscard]] const char* CoastalLowland::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x295e880
    [[nodiscard]] std::uint32_t CoastalLowland::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2974470
    [[nodiscard]] std::uint32_t CoastalLowland::GetFloodedEventHash() const { return m_FloodedEventHash; }

    // Linux XP2 RVA 0x2974480
    [[nodiscard]] std::uint32_t CoastalLowland::GetSubmergedEventHash() const { return m_SubmergedEventHash; }

    // Linux XP2 RVA 0x22b9370
    [[nodiscard]] std::uint32_t CoastalLowland::GetTypeHash() const { return m_CoastalLowlandTypeHash; }

}
