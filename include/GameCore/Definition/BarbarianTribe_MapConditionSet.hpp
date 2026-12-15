#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSet : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetMapConditionSetTypeHash() const;
    [[nodiscard]] std::int32_t GetPriority() const;
    void SetPriority(std::int32_t priority);
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const;
    void SetTribeTypeReference(const BarbarianTribe* tribeTypeReference);

    void SetMapConditionSetType(const char * mapConditionSetType);
    void SetTest(const char * test);
    void SetTribeType(const char * tribeType);
    BarbarianTribe_MapConditionSet();
    virtual ~BarbarianTribe_MapConditionSet();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    [[nodiscard]] const BarbarianTribe* tribe_type_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MapConditionSetTypeHash;  // 0x18
    std::uint32_t m_TestHash;  // 0x1c
    std::uint32_t m_TribeTypeHash;  // 0x20
    std::int32_t m_Priority;  // 0x24
    std::string m_MapConditionSetType;  // 0x28
    std::string m_Test;  // 0x30
    std::string m_TribeType;  // 0x38
    const BarbarianTribe* m_TribeTypeReference;  // 0x40
};

} // namespace GameCore::Definition
