#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CommemorationType : public IProperties {
public:
    std::optional<std::string> m_CategoryDescription{};
    std::optional<std::string> m_DarkAgeBonusDescription{};
    std::optional<std::string> m_GoldenAgeBonusDescription{};
    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    std::optional<std::string> m_NormalAgeBonusDescription{};

    std::int32_t m_DatabaseRowId{};
    CommemorationModifiersReferenceCollection m_CommemorationCollection{};
    ComplimentModifiersReferenceCollection m_ComplimentCollection{};

    // Linux XP2 RVA 0x2112860
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222aaa0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b9970
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x228b660
    void SetCommemorationCollection(CommemorationModifiersReferenceCollection&& commemorationCollection) { m_CommemorationCollection = std::move(commemorationCollection); }
    // Linux XP2 RVA 0x228b9e0
    void SetComplimentCollection(ComplimentModifiersReferenceCollection&& complimentCollection) { m_ComplimentCollection = std::move(complimentCollection); }
    // Linux XP2 RVA 0x228baa0
    void SetMaximumGameEraReference(const Era* maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
    // Linux XP2 RVA 0x228bad0
    void SetMinimumGameEraReference(const Era* minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

    std::string m_CommemorationType{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    // Linux XP2 RVA 0x2104300
    [[nodiscard]] const char* GetCommemorationType() const { return m_CommemorationType.c_str(); }
    // Linux XP2 RVA 0x299de90
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x299de80
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CommemorationTypeHash{};

    // Linux XP2 RVA 0x2112850
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22b9e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommemorationTypeHash; }

    void SetCategoryDescription(const char * categoryDescription);
    void SetCommemorationType(const char * commemorationType);
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    void SetMaximumGameEra(const char * maximumGameEra);
    void SetMinimumGameEra(const char * minimumGameEra);
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    // XP2 declaration 0x222a990
    static void Construct();
    // XP2 declaration 0x227a220
    // XP2 declaration 0x227a2a0
    void Destruct();
    // XP2 declaration 0x231b4d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
