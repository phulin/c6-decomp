#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Unit_RockbandResult_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResultTypeHash;
    int32 m_AlbumSales;
    int32 m_BaseProbability;
    int32 m_PerformanceStars;
    int32 m_TourismBomb;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_ResultType;
    bool m_Dies : 1;
    bool m_ExtraPromotion : 1;
    bool m_GainsLevel : 1;
public:
    // XP2 declaration 0x2277320
    Unit_RockbandResult_XP2() = default;
    // XP2 declaration 0x2281b80
    // XP2 declaration 0x2281bc0
    Unit_RockbandResult_XP2(const GameCore::Definition::Unit_RockbandResult_XP2 &);
    Unit_RockbandResult_XP2(GameCore::Definition::Unit_RockbandResult_XP2 &&);
    GameCore::Definition::Unit_RockbandResult_XP2 & operator=(const GameCore::Definition::Unit_RockbandResult_XP2 &);
    GameCore::Definition::Unit_RockbandResult_XP2 & operator=(GameCore::Definition::Unit_RockbandResult_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22773a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e1e0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2310d10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2311240
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ede0
    const char * GetTypeName() const;
    // XP2 declaration 0x2bf3c70
    int32 GetAlbumSales() const;
    // XP2 declaration 0x22773b0
    void SetAlbumSales(int32 albumSales);
    // XP2 declaration 0x2bf3d70
    int32 GetBaseProbability() const;
    // XP2 declaration 0x22773c0
    void SetBaseProbability(int32 baseProbability);
    const char * GetDescription() const;
    // XP2 declaration 0x221e730
    void SetDescription(const char * description);
    // XP2 declaration 0x2bf3d40
    bool IsDies() const;
    // XP2 declaration 0x22773d0
    void SetIsDies(bool dies);
    // XP2 declaration 0x2bf3c90
    bool IsExtraPromotion() const;
    // XP2 declaration 0x22773e0
    void SetIsExtraPromotion(bool extraPromotion);
    // XP2 declaration 0x2bf3ca0
    bool IsGainsLevel() const;
    // XP2 declaration 0x22773f0
    void SetIsGainsLevel(bool gainsLevel);
    // XP2 declaration 0x295e350
    const char * GetName() const;
    // XP2 declaration 0x221e750
    void SetName(const char * name);
    int32 GetPerformanceStars() const;
    // XP2 declaration 0x2277400
    void SetPerformanceStars(int32 performanceStars);
    const char * GetResultType() const;
    uint32 GetResultTypeHash() const;
    // XP2 declaration 0x221e770
    void SetResultType(const char * resultType);
    // XP2 declaration 0x2dca8e0
    int32 GetTourismBomb() const;
    // XP2 declaration 0x2277410
    void SetTourismBomb(int32 tourismBomb);
    // XP2 declaration 0x231edb0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_RockbandResult_XP2; }

namespace GameCore::Definition {

class Unit_RockbandResult_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221e7b0
    static GameCore::Definition::Unit_RockbandResult_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e950
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
