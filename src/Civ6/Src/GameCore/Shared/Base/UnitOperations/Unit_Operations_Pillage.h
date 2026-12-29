#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

namespace GameCore::Unit::Operations {

class Pillage : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::ImprovementTypes eImprovementType;
        // XP2 declaration 0x2da52c0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2da5280
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2da5320
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2da5360
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2da51e0
    static void Register();
    // XP2 declaration 0x2da5210
    static GameCore::Unit::Operations::Pillage * Create();
    // XP2 declaration 0x2da5c90
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da5250
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da53c0
    Pillage();
    // XP2 declaration 0x2da53f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da5820
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da5be0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2da5db0
    virtual GameCore::Unit::Operations::Pillage::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da5dc0
    virtual const GameCore::Unit::Operations::Pillage::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da5bb0
    static GameCore::ImprovementTypes GetRequestImprovementType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2da5bd0
    static void SetAsRequestImprovementType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2da5c70
    static GameCore::Unit::Operations::Request MakeRequest();
};

// Linux XP2 RVA 0x2da5c90
inline Types::TypeHash Pillage::GetOperationHash() {
    return Types::TypeHash::PILLAGE;
}

} // namespace GameCore::Unit::Operations

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Unit::Operations {
inline ImprovementTypes Pillage::GetRequestImprovementType(const SharedParameters::InstanceRef pkOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Unit::Operations {
inline void Pillage::SetAsRequestImprovementType(SharedParameters::InstanceRef pkOperationRequest, ImprovementTypes improvement) {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eImprovementType = improvement;
}
}
namespace GameCore::Unit::Operations {
inline Pillage::ClassParameters * Pillage::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const Pillage::ClassParameters * Pillage::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
