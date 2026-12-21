#include "String/BasicT.inl"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222a910
void GameCore::Definition::CoastalLowland::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b8e40
void GameCore::Definition::CoastalLowland::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b9370
uint32 GameCore::Definition::CoastalLowland::GetTypeHash() const {
    return m_CoastalLowlandTypeHash;
}

// Linux XP2 RVA 0x295e880
uint32 GameCore::Definition::CoastalLowland::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2974470
uint32 GameCore::Definition::CoastalLowland::GetFloodedEventHash() const {
    return m_FloodedEventHash;
}

// Linux XP2 RVA 0x2974480
uint32 GameCore::Definition::CoastalLowland::GetSubmergedEventHash() const {
    return m_SubmergedEventHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0270
void CoastalLowland::SetCoastalLowlandType(const char * coastalLowlandType) {
    if (coastalLowlandType) m_CoastalLowlandType = coastalLowlandType;
    else m_CoastalLowlandType.Empty();
    m_CoastalLowlandTypeHash = coastalLowlandType ? GameCore::Utilities::MakeHash(coastalLowlandType) : 0;
}

// Linux XP2 RVA 0x21f02b0
void CoastalLowland::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21f02d0
void CoastalLowland::SetFloodedEvent(const char * floodedEvent) {
    if (floodedEvent) m_FloodedEvent = floodedEvent;
    else m_FloodedEvent.Empty();
    m_FloodedEventHash = floodedEvent ? GameCore::Utilities::MakeHash(floodedEvent) : 0;
}

// Linux XP2 RVA 0x21f0310
void CoastalLowland::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f0330
void CoastalLowland::SetSubmergedEvent(const char * submergedEvent) {
    if (submergedEvent) m_SubmergedEvent = submergedEvent;
    else m_SubmergedEvent.Empty();
    m_SubmergedEventHash = submergedEvent ? GameCore::Utilities::MakeHash(submergedEvent) : 0;
}

// Linux XP2 RVA 0x231b460
void CoastalLowland::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b490
const char * CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}

// Linux XP2 RVA 0x295e9f0
const char * CoastalLowland::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x222a860
CoastalLowland::CoastalLowland() = default;

// Linux XP2 RVA 0x227a140
// Linux XP2 RVA 0x227a190
CoastalLowland::~CoastalLowland() = default;

} // namespace GameCore::Definition
