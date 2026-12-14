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
