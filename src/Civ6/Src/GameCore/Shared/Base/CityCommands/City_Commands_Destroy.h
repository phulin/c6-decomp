#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Manager; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class Cities; }
namespace GameCore::Player { class TurnManager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Commands {

class Destroy : public GameCore::City::Commands::BaseHandler {
    friend class GameCore::Player::TurnManager;
    friend class GameCore::Player::Cities;
    friend class GameCore::Combat::Manager;
    struct ClassParameters;
    enum class DirectiveTypes : uint { LIBERATE_FOUNDER = 0, LIBERATE_PREVIOUS_OWNER = 1, KEEP = 2, RAZE = 3, HASH_LIBERATE_FOUNDER = 1686853129, HASH_LIBERATE_PREVIOUS_OWNER = 867017740, HASH_KEEP = 43670080, HASH_RAZE = static_cast<uint>(-2012937988), };
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        uint eDirective;
        // XP2 declaration 0x281a4a0
        ClassParameters();
        // XP2 declaration 0x2819bc0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2819b80
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2819c00
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2819c60
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2819af0
    static void Register();
    // XP2 declaration 0x2819b20
    static GameCore::City::Commands::Destroy * Create();
    // XP2 declaration 0x2819b60
    Destroy();
    // XP2 declaration 0x2819cc0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2819cd0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281a160
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281a570
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281a580
    virtual GameCore::City::Commands::Destroy::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281a590
    virtual const GameCore::City::Commands::Destroy::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281a1e0
    virtual void SetParameters(GameCore::City::Commands::Destroy::DirectiveTypes directive, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281a200
    static bool MakeRequest(GameCore::City::Commands::Destroy::DirectiveTypes directive, GameCore::City::Commands::Request * pkRequest);
};

inline Destroy::ClassParameters* Destroy::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const Destroy::ClassParameters* Destroy::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281a4a0
inline Destroy::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281a570
inline bool Destroy::UpdatesEndTurnBlockingState() const {
    return true;
}

} // namespace GameCore::City::Commands
