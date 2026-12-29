#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { class Manager; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Commands {

class BaseHandler {
    friend class Manager;
protected:
    GameCore::CityCommandTypes m_eCommandType;
    uint m_uiCommandTypeHash;
public:
    // XP2 declaration 0x28198c0
    BaseHandler() noexcept;
    BaseHandler(uint);
    // XP2 declaration 0x2705d00
    // XP2 declaration 0x2819470
    virtual ~BaseHandler() = default;
    // XP2 declaration 0x2819460
    GameCore::CityCommandTypes GetType() const;
    // XP2 declaration 0x2705d30
    virtual uint GetHash() const;
    virtual bool CanStart(const GameCore::City::Instance *, const GameCore::District::Instance *, const GameCore::City::Commands::Command &, bool, GameCore::City::Commands::ResultsType *) = 0;
    // XP2 declaration 0x28192a0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kCommand) = 0;
    // XP2 declaration 0x2819380
    virtual bool MakeRequest(const ::Data::TypedVariantMap & kParameters, GameCore::City::Commands::Request * pkRequest) const;
    // XP2 declaration 0x2819450
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    virtual bool UpdatesEndTurnBlockingState() const = 0;
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance *) const = 0;
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance *) const = 0;
protected:
    // XP2 declaration 0x2819290
    virtual void Register(GameCore::CityCommandTypes eRegistration);
};

inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::City::Commands {
inline GameCore::CityCommandTypes BaseHandler::GetType() const {
    return m_eCommandType;
}
}
namespace GameCore::City::Commands {
inline uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}
}
