#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacency_YieldChange; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Improvement_Adjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;
public:
    // XP2 declaration 0x223b7b0
    Improvement_Adjacency() = default;
    // XP2 declaration 0x227d620
    // XP2 declaration 0x227d650
    virtual ~Improvement_Adjacency();
    Improvement_Adjacency(const GameCore::Definition::Improvement_Adjacency &);
    Improvement_Adjacency(GameCore::Definition::Improvement_Adjacency &&);
    GameCore::Definition::Improvement_Adjacency & operator=(const GameCore::Definition::Improvement_Adjacency &);
    GameCore::Definition::Improvement_Adjacency & operator=(GameCore::Definition::Improvement_Adjacency &&);
    // XP2 declaration 0x2296d30
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223b810
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de090
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ffc60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a41300
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21ffc80
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x21d5df0
    const GameCore::Definition::Adjacency_YieldChange * GetYieldChangeReference() const;
    // XP2 declaration 0x2298a20
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ca60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
