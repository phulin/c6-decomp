#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Defeat();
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
