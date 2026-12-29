#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class BuildRoute : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::RouteTypes eRouteType;
        // XP2 declaration 0x2d98d70
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d98d30
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d98db0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2d98de0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2d98c90
    static void Register();
    // XP2 declaration 0x2d98cc0
    static GameCore::Unit::Operations::BuildRoute * Create();
    // XP2 declaration 0x2d99280
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d98d00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d98e40
    BuildRoute();
    // XP2 declaration 0x2d98e70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d98fc0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d991f0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d991c0
    virtual GameCore::RouteTypes GetRequestRouteType(const GameCore::SharedParameters::InstanceRef pkOperationRequest) const;
    // XP2 declaration 0x2d991e0
    virtual void SetAsRequestRouteType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::RouteTypes eRouteType) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99280
inline Types::TypeHash BuildRoute::GetOperationHash() {
    return Types::TypeHash::BUILD_ROUTE;
}

} // namespace GameCore::Unit::Operations
