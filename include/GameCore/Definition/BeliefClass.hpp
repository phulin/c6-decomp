#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {
class BeliefClass : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetAdoptionOrder(std::int32_t adoptionOrder);
    [[nodiscard]] std::int32_t GetMaxInReligion() const;
    void SetMaxInReligion(std::int32_t maxInReligion);

    void SetBeliefClassType(const char * beliefClassType);
    void SetName(const char * name);
    BeliefClass();
    virtual ~BeliefClass();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_BeliefClassTypeHash;  // 0x18
    std::int32_t m_AdoptionOrder;  // 0x1c
    std::int32_t m_MaxInReligion;  // 0x20
    std::string m_BeliefClassType;  // 0x28
    std::string m_Name;  // 0x30
};
}
