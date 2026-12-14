#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BuildingReplace : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ed920
    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    // XP2 declaration 0x21ed960
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x2226c40
    BuildingReplace();
    // XP2 declaration 0x2226ca0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    virtual ~BuildingReplace();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivUniqueBuildingTypeHash;  // 0x18
    String::Basic m_CivUniqueBuildingType;  // 0x20
    String::Basic m_ReplacesBuildingType;  // 0x28
    const GameCore::Definition::Building * m_BaseBuildingReference;  // 0x30
    const GameCore::Definition::Building * m_ReplacementBuildingReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
