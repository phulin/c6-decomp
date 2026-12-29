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

class SettlementPreference final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PreferenceTypeHash;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PreferenceType;
public:
    // XP2 declaration 0x226e4c0
    SettlementPreference() = default;
    // XP2 declaration 0x2280400
    // XP2 declaration 0x2280430
    SettlementPreference(const GameCore::Definition::SettlementPreference &);
    SettlementPreference(GameCore::Definition::SettlementPreference &&);
    GameCore::Definition::SettlementPreference & operator=(const GameCore::Definition::SettlementPreference &);
    GameCore::Definition::SettlementPreference & operator=(GameCore::Definition::SettlementPreference &&);
    // XP2 declaration 0x210a4a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e500
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210a490
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2304ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23051c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e400
    const char * GetTypeName() const;
    const char * GetPreferenceType() const;
    uint32 GetPreferenceTypeHash() const;
    // XP2 declaration 0x2217ac0
    void SetPreferenceType(const char * preferenceType);
    // XP2 declaration 0x231e3d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class SettlementPreference; }

namespace GameCore::Definition {

class SettlementPreferenceCollectionBuilder {
public:
    // XP2 declaration 0x2217b40
    static GameCore::Definition::SettlementPreference * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217bf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::SettlementPreference::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SettlementPreference::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SettlementPreference::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SettlementPreference::GetTypeHash() const {
    return m_PreferenceTypeHash;
}
namespace GameCore::Definition {
inline void SettlementPreference::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * SettlementPreference::GetTypeName() const {
    return m_PreferenceType ? m_PreferenceType.Get().c_str() : nullptr;
}
}

// Linux XP2 RVA 0x210a4a0
inline int32 GameCore::Definition::SettlementPreference::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
