#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Technology_XP2();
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
