#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ResolutionEffect final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_ResolutionEffectId;
    int32 m_WhichEffect;
    ::String::Basic m_ModifierId;
    ::String::Basic m_ResolutionType;
public:
    // XP2 declaration 0x226b470
    ResolutionEffect() = default;
    // XP2 declaration 0x227fad0
    // XP2 declaration 0x227fb00
    ResolutionEffect(const GameCore::Definition::ResolutionEffect &);
    ResolutionEffect(GameCore::Definition::ResolutionEffect &&);
    GameCore::Definition::ResolutionEffect & operator=(const GameCore::Definition::ResolutionEffect &);
    GameCore::Definition::ResolutionEffect & operator=(GameCore::Definition::ResolutionEffect &&);
    // XP2 declaration 0x231f590
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226b4d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fc990
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2907880
    const char * GetModifierId() const;
    // XP2 declaration 0x2215020
    void SetModifierId(const char * modifierId);
    int32 GetResolutionEffectId() const;
    // XP2 declaration 0x226b4e0
    void SetResolutionEffectId(int32 resolutionEffectId);
    const char * GetResolutionType() const;
    // XP2 declaration 0x2215040
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x242c490
    int32 GetWhichEffect() const;
    // XP2 declaration 0x226b4f0
    void SetWhichEffect(int32 whichEffect);
    // XP2 declaration 0x231dd50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResolutionEffect; }

namespace GameCore::Definition {

class ResolutionEffectCollectionBuilder {
public:
    // XP2 declaration 0x2215060
    static GameCore::Definition::ResolutionEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215150
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x242c490
inline int32 ResolutionEffect::GetWhichEffect() const {
    return m_WhichEffect;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ResolutionEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ResolutionEffect::SetResolutionEffectId(int32 resolutionEffectId) {
    this->m_ResolutionEffectId = resolutionEffectId;
}
inline void GameCore::Definition::ResolutionEffect::SetWhichEffect(int32 whichEffect) {
    this->m_WhichEffect = whichEffect;
}
inline void GameCore::Definition::ResolutionEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void ResolutionEffect::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * ResolutionEffect::GetModifierId() const { return m_ModifierId.c_str(); }
}
