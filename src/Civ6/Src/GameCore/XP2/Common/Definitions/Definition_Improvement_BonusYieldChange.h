#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_BonusYieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_BonusYieldChange;
    int32 m_Id;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_YieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x223b920
    Improvement_BonusYieldChange() = default;
    // XP2 declaration 0x227d670
    // XP2 declaration 0x227d6b0
    Improvement_BonusYieldChange(const GameCore::Definition::Improvement_BonusYieldChange &);
    Improvement_BonusYieldChange(GameCore::Definition::Improvement_BonusYieldChange &&);
    GameCore::Definition::Improvement_BonusYieldChange & operator=(const GameCore::Definition::Improvement_BonusYieldChange &);
    GameCore::Definition::Improvement_BonusYieldChange & operator=(GameCore::Definition::Improvement_BonusYieldChange &&);
    // XP2 declaration 0x22970b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223b9b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de390
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a41510
    int32 GetBonusYieldChange() const;
    // XP2 declaration 0x223b9c0
    void SetBonusYieldChange(int32 bonusYieldChange);
    int32 GetId() const;
    // XP2 declaration 0x223b9d0
    void SetId(int32 id);
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ffd70
    void SetImprovementType(const char * improvementType);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21ffd90
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ffdf0
    void SetPrereqTech(const char * prereqTech);
    const char * GetYieldType() const;
    // XP2 declaration 0x21ffe50
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298a70
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a41520
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298aa0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a41500
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298ad0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2a414f0
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2298b00
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231ca70
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_BonusYieldChange; }

namespace GameCore::Definition {

class Improvement_BonusYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ffe70
    static GameCore::Definition::Improvement_BonusYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fffd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fffe0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline void GameCore::Definition::Improvement_BonusYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetBonusYieldChange(int32 bonusYieldChange) {
    this->m_BonusYieldChange = bonusYieldChange;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetId(int32 id) {
    this->m_Id = id;
}
inline int32 GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Improvement_BonusYieldChange::GetBonusYieldChange() const {
    return m_BonusYieldChange;
}

namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Improvement_BonusYieldChange::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Improvement_BonusYieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Improvement_BonusYieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ffff0
void ResolveReferences_Improvement_BonusYieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChange, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2200000
void ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChange, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2200010
void ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChange, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2200020
void ResolveReferences_Improvement_BonusYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & improvement_BonusYieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
