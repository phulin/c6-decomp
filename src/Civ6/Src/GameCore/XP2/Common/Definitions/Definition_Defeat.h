#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Defeat final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DefeatTypeHash;
    ::String::Basic m_Blurb;
    ::String::Basic m_DefeatType;
    ::String::Basic m_Name;
    ::String::Basic m_RequirementSetId;
    bool m_EnabledByDefault : 1;
    bool m_Global : 1;
    GameCore::Optional<bool> m_OneMoreTurn;
public:
    // XP2 declaration 0x222b5c0
    Defeat() = default;
    // XP2 declaration 0x227a4d0
    // XP2 declaration 0x227a510
    Defeat(const GameCore::Definition::Defeat &);
    Defeat(GameCore::Definition::Defeat &&);
    GameCore::Definition::Defeat & operator=(const GameCore::Definition::Defeat &);
    GameCore::Definition::Defeat & operator=(GameCore::Definition::Defeat &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b660
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295c750
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bbaf0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bc020
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b690
    const char * GetTypeName() const;
    const char * GetBlurb() const;
    // XP2 declaration 0x21f1cd0
    void SetBlurb(const char * blurb);
    const char * GetDefeatType() const;
    uint32 GetDefeatTypeHash() const;
    // XP2 declaration 0x21f1cf0
    void SetDefeatType(const char * defeatType);
    // XP2 declaration 0x2a349e0
    bool IsEnabledByDefault() const;
    // XP2 declaration 0x222b670
    void SetIsEnabledByDefault(bool enabledByDefault);
    // XP2 declaration 0x2a34a00
    bool IsGlobal() const;
    // XP2 declaration 0x222b680
    void SetIsGlobal(bool global);
    // XP2 declaration 0x295c8c0
    const char * GetName() const;
    // XP2 declaration 0x21f1d30
    void SetName(const char * name);
    GameCore::Optional<bool> IsOneMoreTurn() const;
    // XP2 declaration 0x222b690
    void SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn);
    // XP2 declaration 0x2a34a10
    const char * GetRequirementSetId() const;
    // XP2 declaration 0x21f1d50
    void SetRequirementSetId(const char * requirementSetId);
    // XP2 declaration 0x231b660
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Defeat; }

namespace GameCore::Definition {

class DefeatCollectionBuilder {
public:
    // XP2 declaration 0x21f1d70
    static GameCore::Definition::Defeat * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1f00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1f10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Defeat::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Defeat::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}
inline void GameCore::Definition::Defeat::SetIsGlobal(bool global) {
    this->m_Global = global;
}
inline void GameCore::Definition::Defeat::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Defeat::GetTypeHash() const {
    return m_DefeatTypeHash;
}
inline bool GameCore::Definition::Defeat::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}
namespace GameCore::Definition {
inline void Defeat::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::SetDefeatType(const char * defeatType) {
    if (defeatType) {
        m_DefeatType = defeatType;
        m_DefeatTypeHash = GameCore::Utilities::MakeHash(defeatType);
    } else {
        m_DefeatType.Empty();
        m_DefeatTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Defeat::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Defeat::GetTypeName() const { return m_DefeatType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Defeat::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Defeat::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void Defeat::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}
}

// Linux XP2 RVA 0x295c750
inline uint32 GameCore::Definition::Defeat::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a34a00
inline bool GameCore::Definition::Defeat::IsGlobal() const {
    return m_Global;
}
