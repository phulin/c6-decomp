#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class ReligiousHeal : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da82a0
    static void Register();
    // XP2 declaration 0x2da82d0
    static GameCore::Unit::Operations::ReligiousHeal * Create();
    // XP2 declaration 0x2da8a80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da8310
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da8340
    ReligiousHeal();
    // XP2 declaration 0x2da8370
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da8400
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da8790
    static GameCore::Unit::Operations::Request MakeRequest();
private:
    // XP2 declaration 0x2da87b0
    virtual eastl::vector<GameCore::Player::UnitID, eastl::allocator> GetHealTargets(const GameCore::Unit::Instance * pHealingUnit) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8a80
inline Types::TypeHash ReligiousHeal::GetOperationHash() {
    return Types::TypeHash::RELIGIOUS_HEAL;
}

} // namespace GameCore::Unit::Operations
