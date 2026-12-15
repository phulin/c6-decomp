#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitReplace : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueUnitTypeHash{};
    std::string m_CivUniqueUnitType{};
    std::string m_ReplacesUnitType{};
    const Unit* m_BaseUnitReference{};
    const Unit* m_ReplacementUnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetBaseUnitReference(const Unit* baseUnitReference);
    void SetReplacementUnitReference(const Unit* replacementUnitReference);

    [[nodiscard]] const Unit* GetBaseUnitReference() const;
    [[nodiscard]] const Unit* GetReplacementUnitReference() const;

    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    void SetReplacesUnitType(const char * replacesUnitType);
    UnitReplace();
    ~UnitReplace() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
