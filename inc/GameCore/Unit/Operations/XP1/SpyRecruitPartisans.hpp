#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations::XP1 {

class SpyRecruitPartisans : public GameCore::Unit::Operations::SpyRecruitPartisans {
public:
    // XP2 declaration 0x2dbf9e0
    static void Register();
    // XP2 declaration 0x2dbfa10
    static GameCore::Unit::Operations::XP1::SpyRecruitPartisans * Create();
    // XP2 declaration 0x2dc08a0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbfa80
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbfab0
    SpyRecruitPartisans();
    // XP2 declaration 0x2dbfae0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
protected:
    // XP2 declaration 0x2dbfda0
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dc0830
    virtual void PillageAllBuildingsInTile(GameCore::Unit::Instance * pkUnit);
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08a0
inline Types::TypeHash SpyRecruitPartisans::GetOperationHash() {
    return Types::TypeHash::SPY_RECRUIT_PARTISANS;
}

} // namespace GameCore::Unit::Operations::XP1
