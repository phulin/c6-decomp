#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_ImprovementPlacement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    uint32 m_RandomEventTypeHash;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x2245e70
    RandomEvent_ImprovementPlacement() = default;
    // XP2 declaration 0x227f6d0
    // XP2 declaration 0x227f700
    virtual ~RandomEvent_ImprovementPlacement();
    RandomEvent_ImprovementPlacement(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    RandomEvent_ImprovementPlacement(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(const GameCore::Definition::RandomEvent_ImprovementPlacement &);
    GameCore::Definition::RandomEvent_ImprovementPlacement & operator=(GameCore::Definition::RandomEvent_ImprovementPlacement &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245ed0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9c40
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2974e50
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2209390
    void SetImprovementType(const char * improvementType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2974e40
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x22093d0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dae0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
