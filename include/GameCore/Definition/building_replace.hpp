#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BuildingReplace : public IProperties {
public:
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

public:
    // XP2 declaration 0x21ed920
    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    // XP2 declaration 0x21ed960
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x2226c40
    static void Construct();
    // XP2 declaration 0x2226ca0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    void Destruct();
    // XP2 declaration 0x2285940
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287540
    void SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference);
    // XP2 declaration 0x2287570
    void SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference);
    // XP2 declaration 0x22b4850
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b170
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
