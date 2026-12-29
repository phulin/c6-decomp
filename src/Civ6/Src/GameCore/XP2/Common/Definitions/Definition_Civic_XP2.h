#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Civic_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivicTypeHash;
    ::String::Basic m_CivicType;
    bool m_HiddenUntilPrereqComplete : 1;
    bool m_RandomPrereqs : 1;
public:
    // XP2 declaration 0x22298e0
    Civic_XP2() = default;
    // XP2 declaration 0x2279cd0
    // XP2 declaration 0x2279d00
    Civic_XP2(const GameCore::Definition::Civic_XP2 &);
    Civic_XP2(GameCore::Definition::Civic_XP2 &&);
    GameCore::Definition::Civic_XP2 & operator=(const GameCore::Definition::Civic_XP2 &);
    GameCore::Definition::Civic_XP2 & operator=(GameCore::Definition::Civic_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2229920
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b66d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b6c00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b300
    const char * GetTypeName() const;
    const char * GetCivicType() const;
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x21ef810
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x2a81130
    bool IsHiddenUntilPrereqComplete() const;
    // XP2 declaration 0x2229930
    void SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete);
    // XP2 declaration 0x297af70
    bool IsRandomPrereqs() const;
    // XP2 declaration 0x2229940
    void SetIsRandomPrereqs(bool randomPrereqs);
    // XP2 declaration 0x231b2d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic_XP2; }

namespace GameCore::Definition {

class Civic_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ef850
    static GameCore::Definition::Civic_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef910
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef920
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x297af70
inline bool Civic_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Civic_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Civic_XP2::SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete) {
    this->m_HiddenUntilPrereqComplete = hiddenUntilPrereqComplete;
}
inline void GameCore::Definition::Civic_XP2::SetIsRandomPrereqs(bool randomPrereqs) {
    this->m_RandomPrereqs = randomPrereqs;
}
inline void GameCore::Definition::Civic_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Civic_XP2::GetTypeHash() const {
    return m_CivicTypeHash;
}
inline bool GameCore::Definition::Civic_XP2::IsHiddenUntilPrereqComplete() const {
    return m_HiddenUntilPrereqComplete;
}

namespace GameCore::Definition {
inline void Civic_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b300
inline const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition
