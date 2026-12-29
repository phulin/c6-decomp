#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Happiness_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_HappinessTypeHash;
    int32 m_IdentityPerTurnChange;
    ::String::Basic m_HappinessType;
public:
    // XP2 declaration 0x22398c0
    Happiness_XP1() = default;
    // XP2 declaration 0x227d150
    // XP2 declaration 0x227d180
    Happiness_XP1(const GameCore::Definition::Happiness_XP1 &);
    Happiness_XP1(GameCore::Definition::Happiness_XP1 &&);
    GameCore::Definition::Happiness_XP1 & operator=(const GameCore::Definition::Happiness_XP1 &);
    GameCore::Definition::Happiness_XP1 & operator=(GameCore::Definition::Happiness_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239900
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dc770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c9d0
    const char * GetTypeName() const;
    const char * GetHappinessType() const;
    uint32 GetHappinessTypeHash() const;
    // XP2 declaration 0x21fe680
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x2be5940
    int32 GetIdentityPerTurnChange() const;
    // XP2 declaration 0x2239910
    void SetIdentityPerTurnChange(int32 identityPerTurnChange);
    // XP2 declaration 0x231c9a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Happiness_XP1; }

namespace GameCore::Definition {

class Happiness_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21fe6c0
    static GameCore::Definition::Happiness_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe760
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe770
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int32 identityPerTurnChange) {
    this->m_IdentityPerTurnChange = identityPerTurnChange;
}
inline void GameCore::Definition::Happiness_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Happiness_XP1::GetTypeHash() const {
    return m_HappinessTypeHash;
}
inline int32 GameCore::Definition::Happiness_XP1::GetIdentityPerTurnChange() const {
    return m_IdentityPerTurnChange;
}
namespace GameCore::Definition {
inline void Happiness_XP1::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Happiness_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
