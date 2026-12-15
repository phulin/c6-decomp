#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitAbility : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitAbilityTypeHash{};
    std::string m_UnitAbilityType{};
    bool m_Inactive{};
    bool m_Permanent{};
    bool m_ShowFloatTextWhenEarned{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Name{};
    UnitAbilityModifierReferenceCollection m_UnitAbilityModifierCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsInactive(bool inactive);
    void SetIsPermanent(bool permanent);
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned);
    [[nodiscard]] const UnitAbilityModifierReferenceCollection& GetUnitAbilityModifierCollection() const;
    void SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection&& unitAbilityModifierCollection);

    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetUnitAbilityType() const;
    [[nodiscard]] bool IsInactive() const;
    [[nodiscard]] bool IsPermanent() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetUnitAbilityType(const char * unitAbilityType);
    UnitAbility();
    ~UnitAbility() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
