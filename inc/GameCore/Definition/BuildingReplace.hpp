#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BuildingReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivUniqueBuildingTypeHash;
    ::String::Basic m_CivUniqueBuildingType;
    ::String::Basic m_ReplacesBuildingType;
    const GameCore::Definition::Building * m_BaseBuildingReference;
    const GameCore::Definition::Building * m_ReplacementBuildingReference;
public:
    // XP2 declaration 0x2226c40
    BuildingReplace() = default;
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    virtual ~BuildingReplace();
    BuildingReplace(const GameCore::Definition::BuildingReplace &);
    BuildingReplace(GameCore::Definition::BuildingReplace &&);
    GameCore::Definition::BuildingReplace & operator=(const GameCore::Definition::BuildingReplace &);
    GameCore::Definition::BuildingReplace & operator=(GameCore::Definition::BuildingReplace &&);
    // XP2 declaration 0x2285940
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2226ca0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a5be20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4850
    void SetCollectionIndex(uint32 index);
    const char * GetCivUniqueBuildingType() const;
    // XP2 declaration 0x2939400
    uint32 GetCivUniqueBuildingTypeHash() const;
    // XP2 declaration 0x21ed920
    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    const char * GetReplacesBuildingType() const;
    // XP2 declaration 0x21ed960
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x26ac200
    const GameCore::Definition::Building * GetBaseBuildingReference() const;
    // XP2 declaration 0x2287540
    void SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference);
    // XP2 declaration 0x26ac1e0
    const GameCore::Definition::Building * GetReplacementBuildingReference() const;
    // XP2 declaration 0x2287570
    void SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference);
    // XP2 declaration 0x231b170
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
