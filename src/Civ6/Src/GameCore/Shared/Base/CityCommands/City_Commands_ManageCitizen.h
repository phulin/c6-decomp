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

class ManageCitizen : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        uint eDirective;
        // XP2 declaration 0x281ac10
        ClassParameters();
        // XP2 declaration 0x281a870
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281a820
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281a8c0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281a930
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x281a790
    static void Register();
    // XP2 declaration 0x281a7c0
    static GameCore::City::Commands::ManageCitizen * Create();
    // XP2 declaration 0x281a800
    ManageCitizen();
    // XP2 declaration 0x281a990
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281a9d0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281aab0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281ad00
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281ad10
    virtual GameCore::City::Commands::ManageCitizen::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281ad20
    virtual const GameCore::City::Commands::ManageCitizen::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281ab30
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281ab60
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};

inline ManageCitizen::ClassParameters* ManageCitizen::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const ManageCitizen::ClassParameters* ManageCitizen::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281ac10
inline ManageCitizen::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281ad00
inline bool ManageCitizen::UpdatesEndTurnBlockingState() const {
    return false;
}

} // namespace GameCore::City::Commands
