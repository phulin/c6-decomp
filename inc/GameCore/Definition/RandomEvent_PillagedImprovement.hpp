#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_PillagedImprovement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x22460b0
    RandomEvent_PillagedImprovement() = default;
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    virtual ~RandomEvent_PillagedImprovement();
    RandomEvent_PillagedImprovement(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    RandomEvent_PillagedImprovement(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(const GameCore::Definition::RandomEvent_PillagedImprovement &);
    GameCore::Definition::RandomEvent_PillagedImprovement & operator=(GameCore::Definition::RandomEvent_PillagedImprovement &&);
    // XP2 declaration 0x229cfc0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2246110
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29740b0
    const char * GetImprovementType() const;
    // XP2 declaration 0x2209a40
    void SetImprovementType(const char * improvementType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2209a60
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231dba0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
