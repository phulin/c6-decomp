#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::City::Operations { class BaseHandler; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::City::Operations {

class Manager : public GameCore::Game::Component::IInstance {
    using HandlerArray = eastl::vector<GameCore::City::Operations::BaseHandler *, eastl::allocator>;
    using HandlerMap = eastl::map<unsigned int, GameCore::CityOperationTypes, eastl::less<unsigned int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::City::Operations::Manager::HandlerArray m_aHandlers;
    GameCore::City::Operations::Manager::HandlerMap m_kHandlerMap;
public:
    // XP2 declaration 0x2822b30
    static const GameCore::City::Operations::Manager & Get();
    // XP2 declaration 0x2822b50
    static GameCore::City::Operations::Manager & Edit();
    // XP2 declaration 0x2822b70
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2822bf0
    static GameCore::City::Operations::Manager * CreateComponent();
    // XP2 declaration 0x2822c80
    // XP2 declaration 0x2822cb0
    virtual ~Manager();
    // XP2 declaration 0x2822cd0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2822d10
    virtual void Uninitialize();
    // XP2 declaration 0x2822d80
    virtual void Reset();
    // XP2 declaration 0x2822f60
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::City::Operations::Operation & kOperation, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2822f10
    virtual void Add(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest, GameCore::City::Operations::Request::InsertMode eMode);
    // XP2 declaration 0x2822db0
    virtual GameCore::City::Operations::BaseHandler * GetHandler(GameCore::CityOperationTypes eOperation);
    // XP2 declaration 0x2822dc0
    virtual const GameCore::City::Operations::BaseHandler * GetHandler(GameCore::CityOperationTypes eOperation) const;
    // XP2 declaration 0x2822dd0
    virtual GameCore::City::Operations::BaseHandler * GetHandlerFromHash(GameCore::City::Operations::Types::TypeHash hOperation);
    // XP2 declaration 0x2822e00
    virtual const GameCore::City::Operations::BaseHandler * GetHandlerFromHash(GameCore::City::Operations::Types::TypeHash hOperation) const;
    // XP2 declaration 0x2822e30
    virtual GameCore::CityOperationTypes GetHandlerIDFromHash(GameCore::City::Operations::Types::TypeHash hOperation) const;
    // XP2 declaration 0x2822e90
    virtual GameCore::City::Operations::Types::TypeHash GetHash(GameCore::CityOperationTypes eOperation) const;
    // XP2 declaration 0x2823020
    virtual bool MakeRequest(GameCore::City::Operations::Types::TypeHash hOperation, const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2823070
    virtual bool MakeParameters(GameCore::City::Operations::Operation * pkOperation) const;
    // XP2 declaration 0x28230f0
    virtual bool MakeParameters(GameCore::CityOperationTypes hOperationType, GameCore::City::Operations::Operation * pkOperation) const;
    // XP2 declaration 0x2822d90
    virtual void RegisterOperations();
    // XP2 declaration 0x2822da0
    virtual void UnregisterOperations();
    // XP2 declaration 0x2823200
    virtual void RegisterParameters();
    // XP2 declaration 0x2823110
    virtual void Register(GameCore::City::Operations::BaseHandler * pkHandler);
};

} // namespace GameCore::City::Operations
