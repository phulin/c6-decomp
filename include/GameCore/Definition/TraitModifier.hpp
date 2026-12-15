#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class TraitModifier : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetModifierIdHash() const;

    void SetModifierId(const char * modifierId);
    void SetTraitType(const char * traitType);
    TraitModifier();
    virtual ~TraitModifier();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ModifierIdHash;  // 0x18
    std::string m_ModifierId;  // 0x20
    std::string m_TraitType;  // 0x28
};

} // namespace GameCore::Definition
