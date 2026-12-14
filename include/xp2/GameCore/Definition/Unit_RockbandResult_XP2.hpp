#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit_RockbandResult_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221e730
    void SetDescription(const char * description);
    // XP2 declaration 0x221e750
    void SetName(const char * name);
    // XP2 declaration 0x221e770
    void SetResultType(const char * resultType);
    // XP2 declaration 0x2277320
    Unit_RockbandResult_XP2();
    // XP2 declaration 0x22773a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22773b0
    void SetAlbumSales(int32_t albumSales);
    // XP2 declaration 0x22773c0
    void SetBaseProbability(int32_t baseProbability);
    // XP2 declaration 0x22773d0
    void SetIsDies(bool dies);
    // XP2 declaration 0x22773e0
    void SetIsExtraPromotion(bool extraPromotion);
    // XP2 declaration 0x22773f0
    void SetIsGainsLevel(bool gainsLevel);
    // XP2 declaration 0x2277400
    void SetPerformanceStars(int32_t performanceStars);
    // XP2 declaration 0x2277410
    void SetTourismBomb(int32_t tourismBomb);
    // XP2 declaration 0x2281b80
    // XP2 declaration 0x2281bc0
    virtual ~Unit_RockbandResult_XP2();
    // XP2 declaration 0x2310d10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231edb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ede0
    const char * GetTypeName() const;
    // XP2 declaration 0x295e350
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResultTypeHash;  // 0x18
    int32_t m_AlbumSales;  // 0x1c
    int32_t m_BaseProbability;  // 0x20
    int32_t m_PerformanceStars;  // 0x24
    int32_t m_TourismBomb;  // 0x28
    String::Basic m_Description;  // 0x30
    String::Basic m_Name;  // 0x38
    String::Basic m_ResultType;  // 0x40
    bool m_Dies;  // 0x48
    bool m_ExtraPromotion;  // 0x48
    bool m_GainsLevel;  // 0x48
};

} // namespace xp2::GameCore::Definition
