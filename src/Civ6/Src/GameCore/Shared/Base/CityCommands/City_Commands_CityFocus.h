#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Commands {

class SetFocus : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        uint eDirective;
        GameCore::YieldTypes eYield;
        bool bIsFavor;
        // XP2 declaration 0x2819920
        ClassParameters();
        // XP2 declaration 0x2819570
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2819510
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x28195d0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2819660
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2819480
    static void Register();
    // XP2 declaration 0x28194b0
    static GameCore::City::Commands::SetFocus * Create();
    // XP2 declaration 0x28194f0
    SetFocus();
    // XP2 declaration 0x28196c0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x28196d0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x2819840
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2819a10
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x2819a20
    virtual GameCore::City::Commands::SetFocus::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2819a30
    virtual const GameCore::City::Commands::SetFocus::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2819760
    virtual void SetParameters(GameCore::YieldTypes eYieldType, bool favor, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2819790
    static bool MakeRequest(GameCore::YieldTypes eYieldType, bool favor, GameCore::City::Commands::Request * pkRequest);
};

inline SetFocus::ClassParameters* SetFocus::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const SetFocus::ClassParameters* SetFocus::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x2819920
inline SetFocus::ClassParameters::ClassParameters() : eDirective(0), eYield(YieldTypes::NO_YIELD), bIsFavor(false) {}

// Linux XP2 RVA 0x2819a10
inline bool SetFocus::UpdatesEndTurnBlockingState() const {
    return false;
}

} // namespace GameCore::City::Commands
