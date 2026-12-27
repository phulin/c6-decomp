#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class StartBiasRiver final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
public:
    // XP2 declaration 0x226ea10
    StartBiasRiver() = default;
    // XP2 declaration 0x22804f0
    // XP2 declaration 0x2280520
    virtual ~StartBiasRiver();
    StartBiasRiver(const GameCore::Definition::StartBiasRiver &);
    StartBiasRiver(GameCore::Definition::StartBiasRiver &&);
    GameCore::Definition::StartBiasRiver & operator=(const GameCore::Definition::StartBiasRiver &);
    GameCore::Definition::StartBiasRiver & operator=(GameCore::Definition::StartBiasRiver &&);
    // XP2 declaration 0x228a920
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ea50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2305ac0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2305ff0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e4e0
    const char * GetTypeName() const;
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217e80
    void SetCivilizationType(const char * civilizationType);
    int32 GetTier() const;
    // XP2 declaration 0x226ea60
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2321050
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x231e4b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
