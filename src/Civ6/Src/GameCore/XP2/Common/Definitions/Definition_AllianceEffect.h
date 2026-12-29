#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class AllianceEffect final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_LevelRequirement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AllianceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ModifierID;
public:
    // XP2 declaration 0x2221a30
    AllianceEffect() = default;
    // XP2 declaration 0x2278600
    // XP2 declaration 0x2278630
    AllianceEffect(const GameCore::Definition::AllianceEffect &);
    AllianceEffect(GameCore::Definition::AllianceEffect &&);
    GameCore::Definition::AllianceEffect & operator=(const GameCore::Definition::AllianceEffect &);
    GameCore::Definition::AllianceEffect & operator=(GameCore::Definition::AllianceEffect &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221a90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aaa90
    void SetCollectionIndex(uint32 index);
    const char * GetAllianceType() const;
    // XP2 declaration 0x21e8fb0
    void SetAllianceType(const char * allianceType);
    int32 GetLevelRequirement() const;
    // XP2 declaration 0x2221aa0
    void SetLevelRequirement(int32 levelRequirement);
    const char * GetModifierID() const;
    // XP2 declaration 0x21e9010
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231ac20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AllianceEffect; }

namespace GameCore::Definition {

class AllianceEffectCollectionBuilder {
public:
    // XP2 declaration 0x21e9070
    static GameCore::Definition::AllianceEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9170
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9180
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AllianceEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AllianceEffect::SetLevelRequirement(int32 levelRequirement) {
    this->m_LevelRequirement = levelRequirement;
}
inline void GameCore::Definition::AllianceEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AllianceEffect::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * AllianceEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AllianceEffects";
}
}
namespace GameCore::Definition {
inline const char * AllianceEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, LevelRequirement, ModifierID FROM AllianceEffects ORDER BY rowid";
}
}
