#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct Request; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class WMDStrike : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        GameCore::WMDTypes eWMDType;
        // XP2 declaration 0x2db94a0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2db9450
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2db94f0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2db9550
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2db93b0
    static void Register();
    // XP2 declaration 0x2db93e0
    static GameCore::Unit::Operations::WMDStrike * Create();
    // XP2 declaration 0x2db9e00
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db9420
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db95c0
    WMDStrike();
    // XP2 declaration 0x2db95f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2db96a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db9bc0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2db9f90
    virtual GameCore::Unit::Operations::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db9fa0
    virtual const GameCore::Unit::Operations::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db9ad0
    static bool MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest);
};

// Linux XP2 RVA 0x2db9e00
inline GameCore::Unit::Operations::Types::TypeHash WMDStrike::GetOperationHash() {
    return Types::TypeHash::WMD_STRIKE;
}

inline WMDStrike::ClassParameters * WMDStrike::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const WMDStrike::ClassParameters * WMDStrike::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
