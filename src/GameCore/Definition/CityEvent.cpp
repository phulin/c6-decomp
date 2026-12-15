#include "GameCore/Definition/CityEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed40
void CityEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? GameCore::Utilities::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2228420
CityEvent::CityEvent() = default;

// Linux XP2 RVA 0x22798c0
// Linux XP2 RVA 0x22798f0
CityEvent::~CityEvent() = default;

// Linux XP2 RVA 0x231b200
void CityEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b230
const char* CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210e160
    [[nodiscard]] std::int32_t CityEvent::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2228460
    void CityEvent::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x210e150
    [[nodiscard]] std::uint32_t CityEvent::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22b53a0
    void CityEvent::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22b58c0
    [[nodiscard]] std::uint32_t CityEvent::GetTypeHash() const { return m_EventTypeHash; }

}
