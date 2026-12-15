#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class PseudoYield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PseudoYieldTypeHash{};
    float m_DefaultValue{};
    std::string m_PseudoYieldType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] float GetDefaultValue() const;
    void SetDefaultValue(float defaultValue);

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetPseudoYieldType(const char * pseudoYieldType);
    PseudoYield();
    ~PseudoYield() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
