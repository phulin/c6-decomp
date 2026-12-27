#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class ReBase : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2da7940
    static void Register();
    // XP2 declaration 0x2da7970
    static GameCore::Unit::Operations::ReBase * Create();
    // XP2 declaration 0x2da8250
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da79b0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da79e0
    ReBase();
    // XP2 declaration 0x2da7a10
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da7ae0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da81c0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2da8280
    virtual GameCore::Unit::Operations::ReBase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da8290
    virtual const GameCore::Unit::Operations::ReBase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da8100
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::Unit::Operations::Request * pkRequest);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8250
inline Types::TypeHash ReBase::GetOperationHash() {
    return Types::TypeHash::REBASE;
}

} // namespace GameCore::Unit::Operations
