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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City::Commands {

class WMDStrike : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Location1, public GameCore::SharedParameters::Instance {
        GameCore::WMDTypes eWMDType;
        // XP2 declaration 0x281fce0
        ClassParameters();
        // XP2 declaration 0x281f270
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281f210
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281f2d0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281f340
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x281f180
    static void Register();
    // XP2 declaration 0x281f1b0
    static GameCore::City::Commands::WMDStrike * Create();
    // XP2 declaration 0x281f1f0
    WMDStrike();
    // XP2 declaration 0x281f3d0
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281f7b0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281f8c0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281fdd0
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281fde0
    virtual GameCore::City::Commands::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281fdf0
    virtual const GameCore::City::Commands::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281f940
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281f960
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};

inline WMDStrike::ClassParameters* WMDStrike::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const WMDStrike::ClassParameters* WMDStrike::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281fce0
inline WMDStrike::ClassParameters::ClassParameters() : eWMDType(WMDTypes::NO_WMD) {}

// Linux XP2 RVA 0x281fdd0
inline bool WMDStrike::UpdatesEndTurnBlockingState() const {
    return false;
}

} // namespace GameCore::City::Commands
