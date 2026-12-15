#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char* mapConditionSetType) {
    m_MapConditionSetType = mapConditionSetType ? mapConditionSetType : "";
    m_MapConditionSetTypeHash = mapConditionSetType ? GameCore::Utilities::MakeHash(mapConditionSetType) : 0;
}

// Linux XP2 RVA 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char* test) {
    m_Test = test ? test : "";
    m_TestHash = test ? GameCore::Utilities::MakeHash(test) : 0;
}

// Linux XP2 RVA 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? GameCore::Utilities::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x2222b50
BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x2278a70
// Linux XP2 RVA 0x2278ab0
BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x231ad80
void BarbarianTribe_MapConditionSet::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231adb0
const char* BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2283c90
    [[nodiscard]] std::int32_t BarbarianTribe_MapConditionSet::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222bd0
    void BarbarianTribe_MapConditionSet::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22acf20
    void BarbarianTribe_MapConditionSet::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22ad450
    [[nodiscard]] std::uint32_t BarbarianTribe_MapConditionSet::GetTypeHash() const { return m_MapConditionSetTypeHash; }

    // Linux XP2 RVA 0x263d020
    [[nodiscard]] std::uint32_t BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const { return m_MapConditionSetTypeHash; }

    // Linux XP2 RVA 0x263cfe0
    [[nodiscard]] std::int32_t BarbarianTribe_MapConditionSet::GetPriority() const { return m_Priority; }

    // Linux XP2 RVA 0x2222be0
    void BarbarianTribe_MapConditionSet::SetPriority(std::int32_t priority) { m_Priority = priority; }

    // Linux XP2 RVA 0x263cfd0
    [[nodiscard]] std::uint32_t BarbarianTribe_MapConditionSet::GetTribeTypeHash() const { return m_TribeTypeHash; }

    // Linux XP2 RVA 0x2283cf0
    void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const BarbarianTribe* tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

    [[nodiscard]] const BarbarianTribe* BarbarianTribe_MapConditionSet::tribe_type_reference() const { return m_TribeTypeReference; }

}
