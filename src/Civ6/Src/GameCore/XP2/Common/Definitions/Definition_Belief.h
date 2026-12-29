#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BeliefClass; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Belief final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BeliefClassTypeHash;
    uint32 m_BeliefTypeHash;
    ::String::Basic m_BeliefClassType;
    ::String::Basic m_BeliefType;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    const GameCore::Definition::BeliefClass * m_BeliefClassTypeReference;
public:
    // XP2 declaration 0x2222f20
    Belief() = default;
    // XP2 declaration 0x2278bc0
    // XP2 declaration 0x2278c00
    Belief(const GameCore::Definition::Belief &);
    Belief(GameCore::Definition::Belief &&);
    GameCore::Definition::Belief & operator=(const GameCore::Definition::Belief &);
    GameCore::Definition::Belief & operator=(GameCore::Definition::Belief &&);
    // XP2 declaration 0x2284080
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222fb0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9e70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ae880
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e90f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231aea0
    const char * GetTypeName() const;
    const char * GetBeliefClassType() const;
    // XP2 declaration 0x29d4180
    uint32 GetBeliefClassTypeHash() const;
    // XP2 declaration 0x21eafe0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x2179690
    const char * GetBeliefType() const;
    uint32 GetBeliefTypeHash() const;
    // XP2 declaration 0x21eb020
    void SetBeliefType(const char * beliefType);
    const char * GetDescription() const;
    // XP2 declaration 0x21eb060
    void SetDescription(const char * description);
    // XP2 declaration 0x242fbe0
    const char * GetName() const;
    // XP2 declaration 0x21eb080
    void SetName(const char * name);
    // XP2 declaration 0x2179670
    const GameCore::Definition::BeliefClass * GetBeliefClassTypeReference() const;
    // XP2 declaration 0x2284100
    void SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference);
    // XP2 declaration 0x231ae70
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Belief; }

namespace GameCore::Definition {

class BeliefCollectionBuilder {
public:
    // XP2 declaration 0x21eb0a0
    static GameCore::Definition::Belief * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb190
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
