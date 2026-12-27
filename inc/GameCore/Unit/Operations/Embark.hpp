#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class Embark : public GameCore::Unit::Operations::MoveTo {
public:
    // XP2 declaration 0x2d9cb80
    static void Register();
    // XP2 declaration 0x2d9cbb0
    static GameCore::Unit::Operations::Embark * Create();
    // XP2 declaration 0x2d9cca0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9cc20
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9cc50
    Embark();
    // XP2 declaration 0x2d9cc80
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9cc90
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9cca0
inline Types::TypeHash Embark::GetOperationHash() {
    return Types::TypeHash::EMBARK;
}

} // namespace GameCore::Unit::Operations
