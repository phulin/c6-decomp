#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_GreatWork final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkSlotTypeHash;
    int32 m_NonUniquePersonTourism;
    int32 m_NonUniquePersonYield;
    int32 m_NumSlots;
    int32 m_ThemingTourismMultiplier;
    int32 m_ThemingYieldMultiplier;
    ::String::Basic m_BuildingType;
    ::String::Basic m_GreatWorkSlotType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ThemingBonusDescription;
    bool m_ThemingSameEras : 1;
    bool m_ThemingSameObjectType : 1;
    bool m_ThemingUniqueCivs : 1;
    bool m_ThemingUniquePerson : 1;
    GameCore::Definition::GreatWorkObjectTypeReferenceCollection m_ValidObjectTypes;
public:
    // XP2 declaration 0x2227330
    Building_GreatWork() = default;
    // XP2 declaration 0x22795a0
    // XP2 declaration 0x22795e0
    Building_GreatWork(const GameCore::Definition::Building_GreatWork &);
    Building_GreatWork(GameCore::Definition::Building_GreatWork &&);
    GameCore::Definition::Building_GreatWork & operator=(const GameCore::Definition::Building_GreatWork &);
    GameCore::Definition::Building_GreatWork & operator=(GameCore::Definition::Building_GreatWork &&);
    // XP2 declaration 0x2285150
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22273c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b1ad0
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21ede30
    void SetBuildingType(const char * buildingType);
    const char * GetGreatWorkSlotType() const;
    // XP2 declaration 0x2058ff0
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21ede50
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x2059030
    int32 GetNonUniquePersonTourism() const;
    // XP2 declaration 0x22273d0
    void SetNonUniquePersonTourism(int32 nonUniquePersonTourism);
    // XP2 declaration 0x2059020
    int32 GetNonUniquePersonYield() const;
    // XP2 declaration 0x22273e0
    void SetNonUniquePersonYield(int32 nonUniquePersonYield);
    // XP2 declaration 0x2058fe0
    int32 GetNumSlots() const;
    // XP2 declaration 0x22273f0
    void SetNumSlots(int32 numSlots);
    const char * GetThemingBonusDescription() const;
    // XP2 declaration 0x21ede90
    void SetThemingBonusDescription(const char * themingBonusDescription);
    // XP2 declaration 0x2059010
    bool IsThemingSameEras() const;
    // XP2 declaration 0x2227400
    void SetIsThemingSameEras(bool themingSameEras);
    // XP2 declaration 0x2869cd0
    bool IsThemingSameObjectType() const;
    // XP2 declaration 0x2227410
    void SetIsThemingSameObjectType(bool themingSameObjectType);
    // XP2 declaration 0x2059050
    int32 GetThemingTourismMultiplier() const;
    // XP2 declaration 0x2227420
    void SetThemingTourismMultiplier(int32 themingTourismMultiplier);
    // XP2 declaration 0x2869cc0
    bool IsThemingUniqueCivs() const;
    // XP2 declaration 0x2227430
    void SetIsThemingUniqueCivs(bool themingUniqueCivs);
    // XP2 declaration 0x2059000
    bool IsThemingUniquePerson() const;
    // XP2 declaration 0x2227440
    void SetIsThemingUniquePerson(bool themingUniquePerson);
    // XP2 declaration 0x2059040
    int32 GetThemingYieldMultiplier() const;
    // XP2 declaration 0x2227450
    void SetThemingYieldMultiplier(int32 themingYieldMultiplier);
    // XP2 declaration 0x21d5300
    const GameCore::Definition::GreatWorkObjectTypeReferenceCollection & GetValidObjectTypes() const;
    // XP2 declaration 0x22879b0
    void SetValidObjectTypes(GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
    // XP2 declaration 0x231b020
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_GreatWork; }

namespace GameCore::Definition {

class Building_GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21edef0
    static GameCore::Definition::Building_GreatWork * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee0e0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2058fe0
inline int32 Building_GreatWork::GetNumSlots() const {
    return m_NumSlots;
}

// Linux XP2 RVA 0x2058ff0
inline uint32 Building_GreatWork::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

// Linux XP2 RVA 0x2059000
inline bool Building_GreatWork::IsThemingUniquePerson() const {
    return m_ThemingUniquePerson;
}

// Linux XP2 RVA 0x2059010
inline bool Building_GreatWork::IsThemingSameEras() const {
    return m_ThemingSameEras;
}

// Linux XP2 RVA 0x2059020
inline int32 Building_GreatWork::GetNonUniquePersonYield() const {
    return m_NonUniquePersonYield;
}

// Linux XP2 RVA 0x2059030
inline int32 Building_GreatWork::GetNonUniquePersonTourism() const {
    return m_NonUniquePersonTourism;
}

// Linux XP2 RVA 0x2059040
inline int32 Building_GreatWork::GetThemingYieldMultiplier() const {
    return m_ThemingYieldMultiplier;
}

// Linux XP2 RVA 0x2059050
inline int32 Building_GreatWork::GetThemingTourismMultiplier() const {
    return m_ThemingTourismMultiplier;
}

// Linux XP2 RVA 0x2869cc0
inline bool Building_GreatWork::IsThemingUniqueCivs() const {
    return m_ThemingUniqueCivs;
}

// Linux XP2 RVA 0x2869cd0
inline bool Building_GreatWork::IsThemingSameObjectType() const {
    return m_ThemingSameObjectType;
}

} // namespace GameCore::Definition

inline void GameCore::Definition::Building_GreatWork::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_GreatWork::SetNonUniquePersonTourism(int32 nonUniquePersonTourism) {
    this->m_NonUniquePersonTourism = nonUniquePersonTourism;
}
inline void GameCore::Definition::Building_GreatWork::SetNonUniquePersonYield(int32 nonUniquePersonYield) {
    this->m_NonUniquePersonYield = nonUniquePersonYield;
}
inline void GameCore::Definition::Building_GreatWork::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingSameEras(bool themingSameEras) {
    this->m_ThemingSameEras = themingSameEras;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingSameObjectType(bool themingSameObjectType) {
    this->m_ThemingSameObjectType = themingSameObjectType;
}
inline void GameCore::Definition::Building_GreatWork::SetThemingTourismMultiplier(int32 themingTourismMultiplier) {
    this->m_ThemingTourismMultiplier = themingTourismMultiplier;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingUniqueCivs(bool themingUniqueCivs) {
    this->m_ThemingUniqueCivs = themingUniqueCivs;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingUniquePerson(bool themingUniquePerson) {
    this->m_ThemingUniquePerson = themingUniquePerson;
}
inline void GameCore::Definition::Building_GreatWork::SetThemingYieldMultiplier(int32 themingYieldMultiplier) {
    this->m_ThemingYieldMultiplier = themingYieldMultiplier;
}
inline int32 GameCore::Definition::Building_GreatWork::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_GreatWork::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Building_GreatWork::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GreatWorkObjectTypeReferenceCollection & Building_GreatWork::GetValidObjectTypes() const {
    return m_ValidObjectTypes;
}
}
namespace GameCore::Definition {
inline void Building_GreatWork::SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    m_ValidObjectTypes = std::move(validObjectTypes);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21ee0f0
void ResolveReferences_Building_GreatWorkValidObjectTypes(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatWorkCollection & building_GreatWork, const GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectTypeDefinitions);

} // namespace GameCore::Definition
