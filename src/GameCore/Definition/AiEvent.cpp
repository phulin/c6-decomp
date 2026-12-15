#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8770
void AiEvent::SetEventType(const char* eventType) {
    m_EventType = eventType ? eventType : "";
    m_EventTypeHash = eventType ? GameCore::Utilities::MakeHash(eventType) : 0;
}

// Linux XP2 RVA 0x2221480
AiEvent::AiEvent() = default;

// Linux XP2 RVA 0x22783f0
// Linux XP2 RVA 0x2278420
AiEvent::~AiEvent() = default;

// Linux XP2 RVA 0x231aa80
void AiEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aab0
const char* AiEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x26e6190
const char* AiEvent::GetEventType() const {
    return m_EventType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23236f0
    [[nodiscard]] std::int32_t AiEvent::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22214c0
    void AiEvent::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2112150
    [[nodiscard]] std::uint32_t AiEvent::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22a8760
    void AiEvent::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22a8c80
    [[nodiscard]] std::uint32_t AiEvent::GetTypeHash() const { return m_EventTypeHash; }

}
