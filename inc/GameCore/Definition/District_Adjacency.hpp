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

class District_Adjacency final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_DistrictType;
    ::String::Basic m_YieldChangeId;
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;
public:
    // XP2 declaration 0x2230220
    District_Adjacency() = default;
    // XP2 declaration 0x227b0f0
    // XP2 declaration 0x227b120
    virtual ~District_Adjacency();
    District_Adjacency(const GameCore::Definition::District_Adjacency &);
    District_Adjacency(GameCore::Definition::District_Adjacency &&);
    GameCore::Definition::District_Adjacency & operator=(const GameCore::Definition::District_Adjacency &);
    GameCore::Definition::District_Adjacency & operator=(GameCore::Definition::District_Adjacency &&);
    // XP2 declaration 0x228d610
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230280
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3350
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5460
    void SetDistrictType(const char * districtType);
    const char * GetYieldChangeId() const;
    // XP2 declaration 0x21f5480
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x21d5820
    const GameCore::Definition::Adjacency_YieldChange * GetYieldChangeReference() const;
    // XP2 declaration 0x228faa0
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x231ba60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
