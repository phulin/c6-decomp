#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotionClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitPromotion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitPromotionTypeHash;
    uint32 m_PromotionClassHash;
    int32 m_Column;
    int32 m_Level;
    ::String::Basic m_UnitPromotionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PromotionClass;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Specialization;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    GameCore::Definition::UnitPromotionPrereqReferenceCollection m_PrereqUnitPromotionCollection;
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;
public:
    // XP2 declaration 0x22761c0
    UnitPromotion() = default;
    // XP2 declaration 0x22817f0
    // XP2 declaration 0x2281850
    UnitPromotion(const GameCore::Definition::UnitPromotion &);
    UnitPromotion(GameCore::Definition::UnitPromotion &&);
    GameCore::Definition::UnitPromotion & operator=(const GameCore::Definition::UnitPromotion &);
    GameCore::Definition::UnitPromotion & operator=(GameCore::Definition::UnitPromotion &&);
    // XP2 declaration 0x2324ef0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276280
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20b44c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2314f10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2315440
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f0f0
    const char * GetTypeName() const;
    int32 GetColumn() const;
    // XP2 declaration 0x2276290
    void SetColumn(int32 column);
    const char * GetDescription() const;
    // XP2 declaration 0x221d940
    void SetDescription(const char * description);
    // XP2 declaration 0x21d6360
    int32 GetLevel() const;
    // XP2 declaration 0x22762a0
    void SetLevel(int32 level);
    // XP2 declaration 0x295bde0
    const char * GetName() const;
    // XP2 declaration 0x221d960
    void SetName(const char * name);
    // XP2 declaration 0x2baa490
    const char * GetPromotionClass() const;
    // XP2 declaration 0x2bab250
    uint32 GetPromotionClassHash() const;
    // XP2 declaration 0x221d980
    void SetPromotionClass(const char * promotionClass);
    const char * GetSpecialization() const;
    // XP2 declaration 0x221da00
    void SetSpecialization(const char * specialization);
    // XP2 declaration 0x20b44d0
    const char * GetUnitPromotionType() const;
    uint32 GetUnitPromotionTypeHash() const;
    // XP2 declaration 0x221da60
    void SetUnitPromotionType(const char * unitPromotionType);
    // XP2 declaration 0x2c190b0
    const GameCore::Definition::UnitPromotionPrereqReferenceCollection & GetPrereqUnitPromotionCollection() const { return m_PrereqUnitPromotionCollection; }
    // XP2 declaration 0x23251d0
    void SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
    const GameCore::Definition::UnitPromotionClass * GetPromotionClassReference() const;
    // XP2 declaration 0x2325290
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x231f0c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotion; }

namespace GameCore::Definition {

class UnitPromotionCollectionBuilder {
public:
    // XP2 declaration 0x221daa0
    static GameCore::Definition::UnitPromotion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dc20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dc30
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20b44c0
inline uint32 UnitPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2bab250
inline uint32 UnitPromotion::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::UnitPromotion::GetLevel() const {
    return m_Level;
}
inline void GameCore::Definition::UnitPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}
inline void GameCore::Definition::UnitPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}
inline void GameCore::Definition::UnitPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitPromotion::GetTypeHash() const {
    return m_UnitPromotionTypeHash;
}
inline int32 GameCore::Definition::UnitPromotion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }
}

namespace GameCore::Definition {
inline void UnitPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetTypeName() const { return m_UnitPromotionType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitPromotion::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) { m_PromotionClassReference = promotionClassReference; }
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * UnitPromotion::GetPromotionClass() const { return m_PromotionClass.IsValid() ? m_PromotionClass.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline void UnitPromotion::SetPrereqUnitPromotionCollection(UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection) {
    m_PrereqUnitPromotionCollection = std::move(prereqUnitPromotionCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2212030
void ResolveReferences_UnitPromotionPrereqUnitPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & unitPromotion, const GameCore::Definition::UnitPromotionPrereqCollection & unitPromotionPrereqDefinitions);
// XP2 declaration 0x2212040
void ResolveReferences_UnitPromotionPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionCollection & unitPromotion, const GameCore::Definition::UnitPromotionClassCollection & unitPromotionClassDefinitions);

} // namespace GameCore::Definition
