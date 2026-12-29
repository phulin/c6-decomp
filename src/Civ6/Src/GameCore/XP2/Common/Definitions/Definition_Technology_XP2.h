#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Technology_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TechnologyTypeHash;
    ::String::Basic m_TechnologyType;
    bool m_HiddenUntilPrereqComplete : 1;
    bool m_RandomPrereqs : 1;
public:
    // XP2 declaration 0x2271e70
    Technology_XP2() = default;
    // XP2 declaration 0x2280c80
    // XP2 declaration 0x2280cb0
    Technology_XP2(const GameCore::Definition::Technology_XP2 &);
    Technology_XP2(GameCore::Definition::Technology_XP2 &&);
    GameCore::Definition::Technology_XP2 & operator=(const GameCore::Definition::Technology_XP2 &);
    GameCore::Definition::Technology_XP2 & operator=(GameCore::Definition::Technology_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2271eb0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230a680
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230abb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e8f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2b8e690
    bool IsHiddenUntilPrereqComplete() const;
    // XP2 declaration 0x2271ec0
    void SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete);
    // XP2 declaration 0x2a2e730
    bool IsRandomPrereqs() const;
    // XP2 declaration 0x2271ed0
    void SetIsRandomPrereqs(bool randomPrereqs);
    const char * GetTechnologyType() const;
    uint32 GetTechnologyTypeHash() const;
    // XP2 declaration 0x2219ac0
    void SetTechnologyType(const char * technologyType);
    // XP2 declaration 0x231e8c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology_XP2; }

namespace GameCore::Definition {

class Technology_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2219b00
    static GameCore::Definition::Technology_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219bd0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2a2e730
inline bool Technology_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Technology_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Technology_XP2::SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete) {
    this->m_HiddenUntilPrereqComplete = hiddenUntilPrereqComplete;
}
inline void GameCore::Definition::Technology_XP2::SetIsRandomPrereqs(bool randomPrereqs) {
    this->m_RandomPrereqs = randomPrereqs;
}
inline void GameCore::Definition::Technology_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Technology_XP2::GetTypeHash() const {
    return m_TechnologyTypeHash;
}
inline bool GameCore::Definition::Technology_XP2::IsHiddenUntilPrereqComplete() const {
    return m_HiddenUntilPrereqComplete;
}

namespace GameCore::Definition {
inline void Technology_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e8f0
inline const char * Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}

} // namespace GameCore::Definition
