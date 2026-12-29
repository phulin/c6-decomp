#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Commands {

class SwapTileOwner : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        uint eDirective;
        // XP2 declaration 0x281f010
        ClassParameters();
        // XP2 declaration 0x281eb80
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281eb30
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281ebd0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281ec20
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x281eaa0
    static void Register();
    // XP2 declaration 0x281ead0
    static GameCore::City::Commands::SwapTileOwner * Create();
    // XP2 declaration 0x281eb10
    SwapTileOwner();
    // XP2 declaration 0x281ec80
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281edf0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281eee0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281f0f0
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281f100
    virtual GameCore::City::Commands::SwapTileOwner::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281f110
    virtual const GameCore::City::Commands::SwapTileOwner::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281eeb0
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281ef60
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};

inline SwapTileOwner::ClassParameters* SwapTileOwner::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const SwapTileOwner::ClassParameters* SwapTileOwner::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281f010
inline SwapTileOwner::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281f0f0
inline bool SwapTileOwner::UpdatesEndTurnBlockingState() const {
    return false;
}

} // namespace GameCore::City::Commands
