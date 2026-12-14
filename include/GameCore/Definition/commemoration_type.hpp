#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CommemorationType : public IProperties {
public:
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

    // XP2 declaration 0x21f0590
    void SetCategoryDescription(const char * categoryDescription);
    // XP2 declaration 0x21f05f0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x21f0630
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    // XP2 declaration 0x21f0690
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    // XP2 declaration 0x21f06f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x21f0750
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x21f07b0
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    // XP2 declaration 0x222a990
    static void Construct();
    // XP2 declaration 0x227a220
    // XP2 declaration 0x227a2a0
    void Destruct();
    // XP2 declaration 0x231b4d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b500
    const char * GetTypeName() const;
};
}
