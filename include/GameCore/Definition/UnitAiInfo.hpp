#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class UnitAiInfo : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetAiTypeHash() const;
    [[nodiscard]] const UnitAiType* GetUnitAiTypeReference() const;
    void SetUnitAiTypeReference(const UnitAiType* unitAiTypeReference);

    void SetAiType(const char * aiType);
    void SetUnitType(const char * unitType);
    UnitAiInfo();
    virtual ~UnitAiInfo();
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetUnitType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AiTypeHash;  // 0x18
    std::string m_AiType;  // 0x20
    std::string m_UnitType;  // 0x28
    const UnitAiType* m_UnitAiTypeReference{};  // 0x30
};

} // namespace GameCore::Definition
