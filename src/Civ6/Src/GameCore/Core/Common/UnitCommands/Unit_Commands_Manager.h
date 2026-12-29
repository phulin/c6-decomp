#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace Data { class TypedVariantMap; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Unit::Commands { class BaseHandler; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Unit::Commands {

class Manager : public GameCore::Game::Component::IInstance {
    using HandlerArray = eastl::vector<GameCore::Unit::Commands::BaseHandler *, eastl::allocator>;
    using HandlerMap = eastl::map<unsigned int, GameCore::UnitCommandTypes, eastl::less<unsigned int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::Unit::Commands::Manager::HandlerArray m_aHandlers;
    GameCore::Unit::Commands::Manager::HandlerMap m_kHandlerMap;
public:
    // XP2 declaration 0x2d8b3c0
    static const GameCore::Unit::Commands::Manager & Get();
    // XP2 declaration 0x2d8b3e0
    static GameCore::Unit::Commands::Manager & Edit();
    // XP2 declaration 0x2d8b400
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d8b480
    static GameCore::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d8b510
    // XP2 declaration 0x2d8b570
    virtual ~Manager();
    // XP2 declaration 0x2d8b590
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2d8b5c0
    virtual void Uninitialize();
    // XP2 declaration 0x2d8b5d0
    virtual void Reset();
    // XP2 declaration 0x2d8b7b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8b8d0
    virtual bool GetResults(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8b770
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Request & kInputRequest);
    // XP2 declaration 0x2d8b9f0
    virtual void Execute(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Request & kCommandRequest);
    // XP2 declaration 0x2d8b650
    virtual GameCore::Unit::Commands::BaseHandler * GetHandler(GameCore::UnitCommandTypes eCommand);
    // XP2 declaration 0x2d8b680
    virtual const GameCore::Unit::Commands::BaseHandler * GetHandler(GameCore::UnitCommandTypes eCommand) const;
    // XP2 declaration 0x2d8b6b0
    virtual GameCore::Unit::Commands::BaseHandler * GetHandlerFromHash(GameCore::Unit::Commands::Types::TypeHash hCommand);
    // XP2 declaration 0x2d8b6e0
    virtual const GameCore::Unit::Commands::BaseHandler * GetHandlerFromHash(GameCore::Unit::Commands::Types::TypeHash hCommand) const;
    // XP2 declaration 0x2d8b710
    virtual GameCore::UnitCommandTypes GetHandlerIDFromHash(GameCore::Unit::Commands::Types::TypeHash hCommand) const;
    // XP2 declaration 0x2d8ba30
    virtual bool MakeRequest(GameCore::Unit::Commands::Types::TypeHash hCommand, const ::Data::TypedVariantMap & kParameters, GameCore::Unit::Commands::Request * pkRequest) const;
    // XP2 declaration 0x2d8ba80
    virtual bool MakeParameters(GameCore::Unit::Commands::Request * pkRequest) const;
    // XP2 declaration 0x2d8bb00
    virtual bool HoldCycling(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d8b5e0
    virtual void RegisterCommands();
    // XP2 declaration 0x2d8b5f0
    virtual void UnregisterCommands();
    // XP2 declaration 0x2d8bc30
    virtual void Register(GameCore::Unit::Commands::BaseHandler * pkHandler);
};

} // namespace GameCore::Unit::Commands
