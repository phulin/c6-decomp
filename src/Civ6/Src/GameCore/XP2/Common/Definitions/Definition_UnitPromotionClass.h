#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitPromotionClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PromotionClassTypeHash;
    ::String::Basic m_PromotionClassType;
    ::String::Basic m_Name;
    GameCore::Definition::UnitPromotionReferenceCollection m_PromotionCollection;
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;
public:
    // XP2 declaration 0x22764e0
    UnitPromotionClass() = default;
    // XP2 declaration 0x22818b0
    // XP2 declaration 0x22818f0
    UnitPromotionClass(const GameCore::Definition::UnitPromotionClass &);
    UnitPromotionClass(GameCore::Definition::UnitPromotionClass &&);
    GameCore::Definition::UnitPromotionClass & operator=(const GameCore::Definition::UnitPromotionClass &);
    GameCore::Definition::UnitPromotionClass & operator=(GameCore::Definition::UnitPromotionClass &&);
    // XP2 declaration 0x2110820
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2276550
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20a1160
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2315740
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9c50
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3200
    const char * GetTypeName() const;
    // XP2 declaration 0x295e360
    const char * GetName() const;
    // XP2 declaration 0x221dc40
    void SetName(const char * name);
    // XP2 declaration 0x2c5fc20
    const char * GetPromotionClassType() const;
    // XP2 declaration 0x2c5fcb0
    uint32 GetPromotionClassTypeHash() const;
    // XP2 declaration 0x221dc60
    void SetPromotionClassType(const char * promotionClassType);
    const GameCore::Definition::UnitPromotionReferenceCollection & GetPromotionCollection() const;
    // XP2 declaration 0x2325570
    void SetPromotionCollection(GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x2325630
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231f120
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitPromotionClass; }

namespace GameCore::Definition {

class UnitPromotionClassCollectionBuilder {
public:
    // XP2 declaration 0x221dca0
    static GameCore::Definition::UnitPromotionClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dd50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dd60
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20a1160
inline uint32 UnitPromotionClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::UnitPromotionClass::GetTypeHash() const {
    return m_PromotionClassTypeHash;
}
inline int32 GameCore::Definition::UnitPromotionClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::UnitPromotionClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitPromotionClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitPromotionClass::GetPromotionClassTypeHash() const {
    return m_PromotionClassTypeHash;
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetTypeName() const { return m_PromotionClassType.c_str(); }
}

namespace GameCore::Definition {
inline void UnitPromotionClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * UnitPromotionClass::GetPromotionClassType() const { return m_PromotionClassType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetPromotionCollection(UnitPromotionReferenceCollection && promotionCollection) {
    m_PromotionCollection = std::move(promotionCollection);
}
}
namespace GameCore::Definition {
inline void UnitPromotionClass::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2212050
void ResolveReferences_UnitPromotionClassPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & unitPromotionClass, const GameCore::Definition::UnitPromotionCollection & unitPromotionDefinitions);
// XP2 declaration 0x2212060
void ResolveReferences_UnitPromotionClassUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitPromotionClassCollection & unitPromotionClass, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
