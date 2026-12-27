#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class DiplomaticTrigger final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TriggerTypeHash;
    ::String::Basic m_TriggerType;
    GameCore::Definition::DiplomaticStateReferenceCollection m_RequiredStateCollection;
public:
    // XP2 declaration 0x222d3f0
    DiplomaticTrigger() = default;
    // XP2 declaration 0x227a9e0
    // XP2 declaration 0x227aa10
    virtual ~DiplomaticTrigger();
    DiplomaticTrigger(const GameCore::Definition::DiplomaticTrigger &);
    DiplomaticTrigger(GameCore::Definition::DiplomaticTrigger &&);
    GameCore::Definition::DiplomaticTrigger & operator=(const GameCore::Definition::DiplomaticTrigger &);
    GameCore::Definition::DiplomaticTrigger & operator=(GameCore::Definition::DiplomaticTrigger &&);
    // XP2 declaration 0x228ca70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222d440
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2096d50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c04f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c0a10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b940
    const char * GetTypeName() const;
    const char * GetTriggerType() const;
    uint32 GetTriggerTypeHash() const;
    // XP2 declaration 0x21f3c00
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2097240
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetRequiredStateCollection() const;
    // XP2 declaration 0x228ca90
    void SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
    // XP2 declaration 0x231b910
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
