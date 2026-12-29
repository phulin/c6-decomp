#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GreatPersonClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatPersonClassTypeHash;
    uint32 m_UnitTypeHash;
    GameCore::Optional<int> m_MaxPlayerInstances;
    ::String::Basic m_ActionIcon;
    ::String::Basic m_DistrictType;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PseudoYieldType;
    bool m_AvailableInTimeline : 1;
    bool m_GenerateDuplicateIndividuals : 1;
    const GameCore::Definition::District * m_DistrictReference;
    GameCore::Definition::ExcludedGreatPersonClassReferenceCollection m_ExclusionReference;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x22376a0
    GreatPersonClass() = default;
    // XP2 declaration 0x227cb90
    // XP2 declaration 0x227cc00
    GreatPersonClass(const GameCore::Definition::GreatPersonClass &);
    GreatPersonClass(GameCore::Definition::GreatPersonClass &&);
    GameCore::Definition::GreatPersonClass & operator=(const GameCore::Definition::GreatPersonClass &);
    GameCore::Definition::GreatPersonClass & operator=(GameCore::Definition::GreatPersonClass &&);
    // XP2 declaration 0x2287690
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22377b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20a1080
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d7810
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2d20
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c60
    const char * GetTypeName() const;
    const char * GetActionIcon() const;
    // XP2 declaration 0x21fc200
    void SetActionIcon(const char * actionIcon);
    // XP2 declaration 0x27581d0
    bool IsAvailableInTimeline() const;
    // XP2 declaration 0x22377c0
    void SetIsAvailableInTimeline(bool availableInTimeline);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21fc220
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x29d41b0
    bool IsGenerateDuplicateIndividuals() const;
    // XP2 declaration 0x22377d0
    void SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals);
    // XP2 declaration 0x26d76d0
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x29393b0
    uint32 GetGreatPersonClassTypeHash() const;
    // XP2 declaration 0x21fc240
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2c970d0
    const char * GetIconString() const;
    // XP2 declaration 0x21fc280
    void SetIconString(const char * iconString);
    // XP2 declaration 0x2127c60
    GameCore::Optional<int> GetMaxPlayerInstances() const;
    // XP2 declaration 0x22377e0
    void SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances);
    // XP2 declaration 0x28e11b0
    const char * GetName() const;
    // XP2 declaration 0x21fc2a0
    void SetName(const char * name);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21fc2c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    const char * GetUnitType() const;
    // XP2 declaration 0x2429d60
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21fc320
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x29d4110
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2295b80
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x29d3cc0
    const GameCore::Definition::ExcludedGreatPersonClassReferenceCollection & GetExclusionReference() const;
    // XP2 declaration 0x2295e60
    void SetExclusionReference(GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
    // XP2 declaration 0x20ddcd0
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2295f20
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x29d3d30
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2295f50
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231c6d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }

namespace GameCore::Definition {

class GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21fc360
    static GameCore::Definition::GreatPersonClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc580
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20a1080
inline uint32 GreatPersonClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29d3d30
inline const GameCore::Definition::Unit * GreatPersonClass::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x20ddcd0
inline const GameCore::Definition::PseudoYield * GreatPersonClass::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x28e11b0
inline const char * GreatPersonClass::GetName() const { return m_Name.c_str(); }

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::GreatPersonClass::GetTypeHash() const {
    return m_GreatPersonClassTypeHash;
}
inline void GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool availableInTimeline) {
    this->m_AvailableInTimeline = availableInTimeline;
}
inline void GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) {
    this->m_GenerateDuplicateIndividuals = generateDuplicateIndividuals;
}
inline int32 GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatPersonClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
inline bool GameCore::Definition::GreatPersonClass::IsAvailableInTimeline() const {
    return m_AvailableInTimeline;
}
inline uint32 GameCore::Definition::GreatPersonClass::GetGreatPersonClassTypeHash() const {
    return m_GreatPersonClassTypeHash;
}
inline bool GameCore::Definition::GreatPersonClass::IsGenerateDuplicateIndividuals() const {
    return m_GenerateDuplicateIndividuals;
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetTypeName() const { return m_GreatPersonClassType.c_str(); }
}

namespace GameCore::Definition {
inline void GreatPersonClass::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * GreatPersonClass::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonClass::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    m_MaxPlayerInstances = maxPlayerInstances;
}
}
namespace GameCore::Definition {
inline const ExcludedGreatPersonClassReferenceCollection & GreatPersonClass::GetExclusionReference() const {
    return m_ExclusionReference;
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetExclusionReference(ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    m_ExclusionReference = std::move(exclusionReference);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fc590
void ResolveReferences_GreatPersonClassDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & greatPersonClass, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21fc5a0
void ResolveReferences_GreatPersonClassExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & greatPersonClass, const GameCore::Definition::ExcludedGreatPersonClassCollection & excludedGreatPersonClassDefinitions);
// XP2 declaration 0x21fc5b0
void ResolveReferences_GreatPersonClassPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & greatPersonClass, const GameCore::Definition::PseudoYieldCollection & pseudoYieldDefinitions);
// XP2 declaration 0x21fc5c0
void ResolveReferences_GreatPersonClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & greatPersonClass, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
