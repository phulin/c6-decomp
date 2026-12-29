#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace GameCore::Unit::Operations {

enum InsertMode { USE_REQUEST = 0, CLEAR = 1, APPEND = 2, PREPEND = 3, };

} // namespace GameCore::Unit::Operations

namespace Data { class TypedVariantMap; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { class BaseHandler; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Unit::Operations {

class Manager : public GameCore::Game::Component::IInstance {
    using HandlerArray = eastl::vector<GameCore::Unit::Operations::BaseHandler *, eastl::allocator>;
    using HandlerMap = eastl::map<unsigned int, GameCore::UnitOperationTypes, eastl::less<unsigned int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::Unit::Operations::Manager::HandlerArray m_aHandlers;
    GameCore::Unit::Operations::Manager::HandlerMap m_kHandlerMap;
public:
    // XP2 declaration 0x2da1260
    static const GameCore::Unit::Operations::Manager & Get();
    // XP2 declaration 0x2da1280
    static GameCore::Unit::Operations::Manager & Edit();
    // XP2 declaration 0x2da12a0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2da1320
    static GameCore::Unit::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2da13b0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2da1450
    virtual void Uninitialize();
    // XP2 declaration 0x2da14b0
    virtual void Reset();
    // XP2 declaration 0x2da20f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kOperation, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da18b0
    virtual void UpdateAutomation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da1960
    virtual void TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da1a20
    virtual void Add(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Request & kInputRequest, GameCore::Unit::Operations::InsertMode eInsertMode);
    // XP2 declaration 0x2da2710
    virtual void Clear(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da25d0
    virtual const GameCore::Unit::Operations::Node * GetNodeData(GameCore::Unit::Instance * pkUnit, int iNodeIndex) const;
    // XP2 declaration 0x2da15f0
    virtual GameCore::Unit::Operations::BaseHandler * GetHandler(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2da1650
    virtual const GameCore::Unit::Operations::BaseHandler * GetHandler(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da16c0
    virtual GameCore::Unit::Operations::BaseHandler * GetHandlerFromHash(GameCore::Unit::Operations::Types::TypeHash hOperation);
    // XP2 declaration 0x2da16f0
    virtual const GameCore::Unit::Operations::BaseHandler * GetHandlerFromHash(GameCore::Unit::Operations::Types::TypeHash hOperation) const;
    // XP2 declaration 0x2da1720
    virtual GameCore::UnitOperationTypes GetHandlerIDFromHash(GameCore::Unit::Operations::Types::TypeHash hOperation) const;
    // XP2 declaration 0x2da1780
    virtual GameCore::Unit::Operations::Types::TypeHash GetHandlerHash(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da16b0
    virtual const char * GetHandlerName(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da14c0
    virtual bool Register(GameCore::Unit::Operations::BaseHandler * pkHandler);
    // XP2 declaration 0x2da17e0
    virtual void SetAutomateType(GameCore::Unit::Instance * pkUnit, GameCore::UnitAutomateTypes eNewValue);
    // XP2 declaration 0x2da1840
    virtual void SetActivityType(GameCore::Unit::Instance * pkUnit, GameCore::UnitActivityTypes eNewValue);
    // XP2 declaration 0x2da2a20
    virtual void SetTimer(GameCore::Unit::Instance * pkUnit, int iValue);
    // XP2 declaration 0x2da2a60
    virtual bool CanCurrentOperationBeInterrupted(const GameCore::Unit::Instance * pkUnit, GameCore::UnitOperationTypes eInterruptingOperation) const;
    // XP2 declaration 0x2da2ae0
    virtual bool IsDoingPartialMove(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2440
    virtual const GameCore::Map::Plot::Instance * GetTargetPlot(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2a40
    virtual GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & GetQueue(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da2a50
    virtual const GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & GetQueue(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2af0
    virtual bool MakeRequest(GameCore::Unit::Operations::Types::TypeHash hOperation, const ::Data::TypedVariantMap & kParameters, GameCore::Unit::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2da2b50
    virtual GameCore::SharedParameters::InstanceRef MakeParameters(GameCore::UnitOperationTypes eOperation) const;
    // XP2 declaration 0x2da2b90
    virtual bool HoldCycling(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da2ce0
    virtual int GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2d40
    virtual Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da2da0
    virtual Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2da19e0
    virtual void GetPushNodeDefaults(GameCore::Unit::Operations::Node & kOperationNode, GameCore::Unit::Instance * pkUnit) const;
protected:
    // XP2 declaration 0x2da2340
    virtual void Start(GameCore::Unit::Instance * pkUnit, GameCore::Unit::Operations::StartData & kData);
    // XP2 declaration 0x2da1d70
    virtual void Continue(GameCore::Unit::Instance * pkUnit, GameCore::Unit::Operations::ProcessingData & kData);
    // XP2 declaration 0x2da24f0
    virtual int CalculateTimer(GameCore::Unit::Instance * pkUnit, int iSteps);
    // XP2 declaration 0x2da25a0
    virtual void UpdateTimer(GameCore::Unit::Instance * pkUnit, int iSteps);
    // XP2 declaration 0x2da1cc0
    virtual void PopFront(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da24d0
    virtual bool ShouldShowMoves(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2da25e0
    virtual void InsertAtEnd(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kOperation, bool bStart);
    // XP2 declaration 0x2da2680
    virtual void DeleteNode(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node * pkNode);
    // XP2 declaration 0x2da2790
    virtual void Activate(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2da29c0
    virtual void Deactivate(GameCore::Unit::Instance * pkUnit);
};

} // namespace GameCore::Unit::Operations
