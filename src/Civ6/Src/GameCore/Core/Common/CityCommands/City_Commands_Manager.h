#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { class BaseHandler; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::City::Commands {

class Manager : public GameCore::Game::Component::IInstance {
    using HandlerArray = eastl::vector<GameCore::City::Commands::BaseHandler *, eastl::allocator>;
    using HandlerMap = eastl::map<unsigned int, GameCore::CityCommandTypes, eastl::less<unsigned int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
    GameCore::City::Commands::Manager::HandlerArray m_aHandlers;
    GameCore::City::Commands::Manager::HandlerMap m_kHandlerMap;
public:
    // XP2 declaration 0x281ada0
    static const GameCore::City::Commands::Manager & Get();
    // XP2 declaration 0x281adc0
    static GameCore::City::Commands::Manager & Edit();
    // XP2 declaration 0x281ade0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x281ae60
    static GameCore::City::Commands::Manager * CreateComponent();
    // XP2 declaration 0x281aef0
    // XP2 declaration 0x281af50
    virtual ~Manager();
    // XP2 declaration 0x281af70
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x281afa0
    virtual void Uninitialize();
    // XP2 declaration 0x281afb0
    virtual void Reset();
    // XP2 declaration 0x281b230
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kCommand, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281b1b0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Request & kInputRequest);
    // XP2 declaration 0x281b030
    virtual GameCore::City::Commands::BaseHandler * GetHandler(GameCore::CityCommandTypes eCommand);
    // XP2 declaration 0x281b050
    virtual const GameCore::City::Commands::BaseHandler * GetHandler(GameCore::CityCommandTypes eCommand) const;
    // XP2 declaration 0x281b070
    virtual GameCore::City::Commands::BaseHandler * GetHandlerFromHash(GameCore::City::Commands::Types::TypeHash hCommand);
    // XP2 declaration 0x281b0a0
    virtual const GameCore::City::Commands::BaseHandler * GetHandlerFromHash(GameCore::City::Commands::Types::TypeHash hCommand) const;
    // XP2 declaration 0x281b0d0
    virtual GameCore::CityCommandTypes GetHandlerIDFromHash(GameCore::City::Commands::Types::TypeHash hCommand) const;
    // XP2 declaration 0x281b130
    virtual GameCore::City::Commands::Types::TypeHash GetHash(GameCore::CityCommandTypes eCommand) const;
    // XP2 declaration 0x281b310
    virtual bool MakeRequest(GameCore::City::Commands::Types::TypeHash hCommand, const ::Data::TypedVariantMap & kParameters, GameCore::City::Commands::Request * pkRequest) const;
    // XP2 declaration 0x281b360
    virtual bool MakeParameters(GameCore::CityCommandTypes eCommandType, GameCore::City::Commands::Request * pkRequest) const;
    // XP2 declaration 0x281afc0
    virtual void RegisterCommands();
    // XP2 declaration 0x281afd0
    virtual void UnregisterCommands();
    // XP2 declaration 0x281b3e0
    virtual void Register(GameCore::City::Commands::BaseHandler * pkHandler);
};

} // namespace GameCore::City::Commands
