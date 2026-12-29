#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Visibility final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilityTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_VisibilityType;
    bool m_RevealAgendas : 1;
public:
    // XP2 declaration 0x2277750
    Visibility() = default;
    // XP2 declaration 0x2281cb0
    // XP2 declaration 0x2281ce0
    Visibility(const GameCore::Definition::Visibility &);
    Visibility(GameCore::Definition::Visibility &&);
    GameCore::Definition::Visibility & operator=(const GameCore::Definition::Visibility &);
    GameCore::Definition::Visibility & operator=(GameCore::Definition::Visibility &&);
    // XP2 declaration 0x229c650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22777b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x29fba50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23178b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2317de0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f2f0
    const char * GetTypeName() const;
    const char * GetName() const;
    // XP2 declaration 0x221efb0
    void SetName(const char * name);
    bool IsRevealAgendas() const;
    // XP2 declaration 0x22777c0
    void SetIsRevealAgendas(bool revealAgendas);
    const char * GetVisibilityType() const;
    uint32 GetVisibilityTypeHash() const;
    // XP2 declaration 0x221efd0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x231f2c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Visibility; }

namespace GameCore::Definition {

class VisibilityCollectionBuilder {
public:
    // XP2 declaration 0x221f010
    static GameCore::Definition::Visibility * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f0e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Visibility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Visibility::SetIsRevealAgendas(bool revealAgendas) {
    this->m_RevealAgendas = revealAgendas;
}
inline int32 GameCore::Definition::Visibility::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Visibility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Visibility::GetTypeHash() const {
    return m_VisibilityTypeHash;
}
inline uint32 GameCore::Definition::Visibility::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void Visibility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f2f0
inline const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
