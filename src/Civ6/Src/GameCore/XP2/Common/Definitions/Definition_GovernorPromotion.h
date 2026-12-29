#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GovernorPromotion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorPromotionTypeHash;
    int32 m_Column;
    int32 m_Level;
    ::String::Basic m_Description;
    ::String::Basic m_GovernorPromotionType;
    ::String::Basic m_Name;
    bool m_BaseAbility : 1;
    GameCore::Definition::GovernorReferenceCollection m_GovernorCollection;
    GameCore::Definition::GovernorPromotionReferenceCollection m_PrereqGovernorPromotions;
public:
    // XP2 declaration 0x2236cd0
    GovernorPromotion() = default;
    // XP2 declaration 0x227c900
    // XP2 declaration 0x227c950
    GovernorPromotion(const GameCore::Definition::GovernorPromotion &);
    GovernorPromotion(GameCore::Definition::GovernorPromotion &&);
    GameCore::Definition::GovernorPromotion & operator=(const GameCore::Definition::GovernorPromotion &);
    GameCore::Definition::GovernorPromotion & operator=(GameCore::Definition::GovernorPromotion &&);
    // XP2 declaration 0x2294fd0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2236d60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2119360
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d5bd0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21195c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c600
    const char * GetTypeName() const;
    // XP2 declaration 0x2b0d850
    bool IsBaseAbility() const;
    // XP2 declaration 0x2236d70
    void SetIsBaseAbility(bool baseAbility);
    int32 GetColumn() const;
    // XP2 declaration 0x2236d80
    void SetColumn(int32 column);
    const char * GetDescription() const;
    // XP2 declaration 0x21fb940
    void SetDescription(const char * description);
    // XP2 declaration 0x2104380
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x2dcec20
    uint32 GetGovernorPromotionTypeHash() const;
    // XP2 declaration 0x21fb960
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21d5d10
    int32 GetLevel() const;
    // XP2 declaration 0x2236d90
    void SetLevel(int32 level);
    // XP2 declaration 0x295d3e0
    const char * GetName() const;
    // XP2 declaration 0x21fb9a0
    void SetName(const char * name);
    // XP2 declaration 0x21d5cd0
    const GameCore::Definition::GovernorReferenceCollection & GetGovernorCollection() const;
    // XP2 declaration 0x2295920
    void SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection);
    // XP2 declaration 0x2b0d910
    const GameCore::Definition::GovernorPromotionReferenceCollection & GetPrereqGovernorPromotions() const;
    // XP2 declaration 0x22959e0
    void SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
    // XP2 declaration 0x231c5d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotion; }

namespace GameCore::Definition {

class GovernorPromotionCollectionBuilder {
public:
    // XP2 declaration 0x21fb9c0
    static GameCore::Definition::GovernorPromotion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbae0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbaf0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2119360
inline uint32 GovernorPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::GovernorPromotion::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
inline int32 GameCore::Definition::GovernorPromotion::GetLevel() const {
    return m_Level;
}
inline void GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool baseAbility) {
    this->m_BaseAbility = baseAbility;
}
inline void GameCore::Definition::GovernorPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}
inline void GameCore::Definition::GovernorPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}
inline int32 GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::GovernorPromotion::IsBaseAbility() const {
    return m_BaseAbility;
}
inline uint32 GameCore::Definition::GovernorPromotion::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetGovernorPromotionType() const {
    return m_GovernorPromotionType.c_str();
}
}

namespace GameCore::Definition {
inline void GovernorPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetTypeName() const { return m_GovernorPromotionType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GovernorPromotion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const GovernorReferenceCollection & GovernorPromotion::GetGovernorCollection() const {
    return m_GovernorCollection;
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetGovernorCollection(GovernorReferenceCollection && governorCollection) {
    m_GovernorCollection = std::move(governorCollection);
}
}
namespace GameCore::Definition {
inline const GovernorPromotionReferenceCollection & GovernorPromotion::GetPrereqGovernorPromotions() const {
    return m_PrereqGovernorPromotions;
}
}
namespace GameCore::Definition {
inline void GovernorPromotion::SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    m_PrereqGovernorPromotions = std::move(prereqGovernorPromotions);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fbb00
void ResolveReferences_GovernorPromotionGovernorCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & governorPromotion, const GameCore::Definition::GovernorCollection & governorDefinitions);
// XP2 declaration 0x21fbb10
void ResolveReferences_GovernorPromotionPrereqGovernorPromotions(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & governorPromotion, const GameCore::Definition::GovernorPromotionCollection & governorPromotionDefinitions);

} // namespace GameCore::Definition
