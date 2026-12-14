#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BuildingReplace : public IProperties {
public:
    std::string m_CivUniqueBuildingType{};
    std::string m_ReplacesBuildingType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2285940
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2226ca0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b4850
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2287540
    void SetBaseBuildingReference(const Building* baseBuildingReference) { m_BaseBuildingReference = baseBuildingReference; }
    // Linux XP2 RVA 0x2287570
    void SetReplacementBuildingReference(const Building* replacementBuildingReference) { m_ReplacementBuildingReference = replacementBuildingReference; }

    const Building* m_BaseBuildingReference{};
    const Building* m_ReplacementBuildingReference{};

    // Linux XP2 RVA 0x26ac200
    [[nodiscard]] const Building* GetBaseBuildingReference() const { return m_BaseBuildingReference; }
    // Linux XP2 RVA 0x26ac1e0
    [[nodiscard]] const Building* GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueBuildingTypeHash{};

    // Linux XP2 RVA 0x2939400
    [[nodiscard]] std::uint32_t GetCivUniqueBuildingTypeHash() const { return m_CivUniqueBuildingTypeHash; }
    // Linux XP2 RVA 0x2a5be20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x2226c40
    static void Construct();
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    void Destruct();
    // XP2 declaration 0x231b170
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
