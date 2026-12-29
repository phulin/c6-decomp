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

class BuildDistrict : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::DistrictTypes eDistrictType;
        // XP2 declaration 0x2d96980
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d96940
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d969c0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2d969f0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2d968a0
    static void Register();
    // XP2 declaration 0x2d968d0
    static GameCore::Unit::Operations::BuildDistrict * Create();
    // XP2 declaration 0x2d96f80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d96910
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d96a50
    BuildDistrict();
    // XP2 declaration 0x2d96a70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d96bd0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d97060
    virtual GameCore::Unit::Operations::BuildDistrict::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d97070
    virtual const GameCore::Unit::Operations::BuildDistrict::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d96ef0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d96ed0
    static GameCore::DistrictTypes GetRequestDistrictType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2d96ee0
    static void SetAsRequestDistrictType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::DistrictTypes eDistrictType);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d96f80
inline GameCore::Unit::Operations::Types::TypeHash BuildDistrict::GetOperationHash() {
    return Types::TypeHash::INVALID;
}

} // namespace GameCore::Unit::Operations
