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
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

namespace GameCore::Unit::Operations {

class MakeTradeRoute : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Location1, public GameCore::SharedParameters::Instance {
        GameCore::ResourceTypes eResource;
        // XP2 declaration 0x2da10d0
        ClassParameters();
        // XP2 declaration 0x2da10c0
        void SetResource(GameCore::ResourceTypes eRes);
        // XP2 declaration 0x2da1090
        GameCore::ResourceTypes GetResource() const;
        // XP2 declaration 0x2da0520
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2da04c0
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2da0580
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2da05f0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2da0420
    static void Register();
    // XP2 declaration 0x2da0450
    static GameCore::Unit::Operations::MakeTradeRoute * Create();
    // XP2 declaration 0x2da1040
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da0490
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da0670
    MakeTradeRoute();
    // XP2 declaration 0x2da06a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da0920
    virtual bool CanBeInterrupted() const;
    // XP2 declaration 0x2da0930
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da0ae0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da0c30
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da0da0
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
    // XP2 declaration 0x2da11c0
    virtual GameCore::Unit::Operations::MakeTradeRoute::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da11d0
    virtual const GameCore::Unit::Operations::MakeTradeRoute::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da0fc0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2da0ec0
    static bool MakeRequest(const GameCore::PlotCoord & kStartLocation, const GameCore::PlotCoord & kGoalLocation, GameCore::ResourceTypes eResource, GameCore::Unit::Operations::Request * pkRequest);
};

// Linux XP2 RVA 0x2da1040
inline Types::TypeHash MakeTradeRoute::GetOperationHash() {
    return Types::TypeHash::MAKE_TRADE_ROUTE;
}

// Linux XP2 RVA 0x2da1090
inline ResourceTypes MakeTradeRoute::ClassParameters::GetResource() const {
    return eResource;
}

inline MakeTradeRoute::ClassParameters * MakeTradeRoute::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const MakeTradeRoute::ClassParameters * MakeTradeRoute::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da10c0
inline void MakeTradeRoute::ClassParameters::SetResource(ResourceTypes eRes) {
    eResource = eRes;
}

// Linux XP2 RVA 0x2da10d0
inline MakeTradeRoute::ClassParameters::ClassParameters() : eResource(ResourceTypes::NO_RESOURCE) {}

} // namespace GameCore::Unit::Operations
