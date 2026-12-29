#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

namespace GameCore::Unit::Operations {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::Unit::Operations

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

struct ProcessingData {
    int iSteps;
    int iETA;
    GameCore::PlotCoord kLastValidLocation;
    bool bDone;
    bool bSegmentDone;
    bool bAction;
    bool bTeleported;
    // XP2 declaration 0x2da3200
    ProcessingData();
};

struct StartData {
    bool bDelete;
    bool bAction;
    // XP2 declaration 0x2da30a0
    StartData();
};

} // namespace GameCore::Unit::Operations

namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { class Manager; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit::Operations {

class BaseHandler {
    friend class Manager;
protected:
    GameCore::UnitOperationTypes m_eOperationType;
    uint m_uiOperationTypeHash;
public:
    // XP2 declaration 0x2d95600
    BaseHandler() noexcept;
    BaseHandler(uint);
    // XP2 declaration 0x2d95620
    // XP2 declaration 0x2d96880
    virtual ~BaseHandler() {}
    // XP2 declaration 0x2d95610
    GameCore::UnitOperationTypes GetType() const;
    // XP2 declaration 0x2d95650
    virtual uint GetHash() const;
    // XP2 declaration 0x2d964a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const = 0;
    // XP2 declaration 0x2d95660
    virtual bool CanBeInterrupted() const;
    // XP2 declaration 0x2d96890
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d95670
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d95680
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d964b0
    virtual bool CheckAutoStart(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d95690
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d956a0
    virtual bool TimerComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d956b0
    virtual int CalculateTimer(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, int iBaseTime, int iSteps);
    // XP2 declaration 0x2d956c0
    virtual bool CheckInsert(GameCore::Unit::Instance * pkUnit, GameCore::Unit::Operations::Request & kRequest);
    // XP2 declaration 0x2d964c0
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
    // XP2 declaration 0x2d956d0
    virtual const GameCore::Map::Plot::Instance * GetTargetPlot(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode) const;
    // XP2 declaration 0x2d96720
    virtual bool MakeRequest(const ::Data::TypedVariantMap & kParameters, GameCore::Unit::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2d96820
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d95d10
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d95d20
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d96830
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d96840
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d96860
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2d965a0
    virtual bool Write(::Serialization::OStream & saveTo, const GameCore::Unit::Operations::Node & kOperation) const;
    // XP2 declaration 0x2d96630
    virtual bool Read(::Serialization::IStream & loadFrom, GameCore::Unit::Operations::Node & kOperation);
protected:
    // XP2 declaration 0x2d96490
    virtual void Register(GameCore::UnitOperationTypes eRegistration);
};

inline ProcessingData::ProcessingData()
    : iSteps(0), iETA(0), kLastValidLocation(), bDone(false), bSegmentDone(false), bAction(false),
      bTeleported(false) {}
}

namespace GameCore::Unit::Operations {
inline StartData::StartData() : bDelete(false), bAction(false) {}
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95610
inline UnitOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}

inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::Unit::Operations {
inline uint BaseHandler::GetHash() const {
    return m_uiOperationTypeHash;
}
}
namespace GameCore::Unit::Operations {
inline bool BaseHandler::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = true;
    return false;
}
}
namespace GameCore::Unit::Operations {
inline void BaseHandler::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {}
}
namespace GameCore::Unit::Operations {
inline int BaseHandler::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    return iBaseTime;
}
}
namespace GameCore::Unit::Operations {
inline SharedParameters::Instance * BaseHandler::EditParameters(SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}
}
namespace GameCore::Unit::Operations {
inline const SharedParameters::Instance * BaseHandler::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return pkParameters;
}
}

// Linux XP2 RVA 0x2d95660
inline bool GameCore::Unit::Operations::BaseHandler::CanBeInterrupted() const {
    return true;
}

// Linux XP2 RVA 0x2d95680
inline bool GameCore::Unit::Operations::BaseHandler::TurnStartCheck(GameCore::Unit::Instance *) { return false; }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d956a0
inline bool BaseHandler::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d956c0
inline bool BaseHandler::CheckInsert(Unit::Instance * pkUnit, Request & kRequest) {
    return true;
}

// Linux XP2 RVA 0x2d956d0
inline const Map::Plot::Instance * BaseHandler::GetTargetPlot(Unit::Instance * pkUnit, const Node & kNode) const {
    return nullptr;
}

// Linux XP2 RVA 0x2d96890
inline bool BaseHandler::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

} // namespace GameCore::Unit::Operations
