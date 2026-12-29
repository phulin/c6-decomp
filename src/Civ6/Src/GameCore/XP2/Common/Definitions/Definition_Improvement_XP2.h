#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    ::String::Basic m_ImprovementType;
    bool m_AllowImpassableMovement : 1;
    bool m_BuildOnAdjacentPlot : 1;
    bool m_DisasterResistant : 1;
    bool m_PreventsDrought : 1;
public:
    // XP2 declaration 0x223d5a0
    Improvement_XP2() = default;
    // XP2 declaration 0x227d9d0
    // XP2 declaration 0x227da00
    Improvement_XP2(const GameCore::Definition::Improvement_XP2 &);
    Improvement_XP2(GameCore::Definition::Improvement_XP2 &&);
    GameCore::Definition::Improvement_XP2 & operator=(const GameCore::Definition::Improvement_XP2 &);
    GameCore::Definition::Improvement_XP2 & operator=(GameCore::Definition::Improvement_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d5e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e0c10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e1140
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cbe0
    const char * GetTypeName() const;
    // XP2 declaration 0x2dc5190
    bool IsAllowImpassableMovement() const;
    // XP2 declaration 0x223d5f0
    void SetIsAllowImpassableMovement(bool allowImpassableMovement);
    // XP2 declaration 0x2a3e000
    bool IsBuildOnAdjacentPlot() const;
    // XP2 declaration 0x223d600
    void SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot);
    // XP2 declaration 0x2a13850
    bool IsDisasterResistant() const;
    // XP2 declaration 0x223d610
    void SetIsDisasterResistant(bool disasterResistant);
    const char * GetImprovementType() const;
    // XP2 declaration 0x288c650
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200f00
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x288c640
    bool IsPreventsDrought() const;
    // XP2 declaration 0x223d620
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x231cbb0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_XP2; }

namespace GameCore::Definition {

class Improvement_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2200f40
    static GameCore::Definition::Improvement_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201030
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201040
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
