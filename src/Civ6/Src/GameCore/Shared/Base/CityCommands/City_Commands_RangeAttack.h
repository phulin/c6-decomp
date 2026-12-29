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

namespace GameCore::City::Commands {

class RangeAttack : public GameCore::City::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        // XP2 declaration 0x281e720
        ClassParameters() = default;
        // XP2 declaration 0x281de70
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281de30
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281deb0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281ded0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x281dda0
    static void Register();
    // XP2 declaration 0x281ddd0
    static GameCore::City::Commands::RangeAttack * Create();
    // XP2 declaration 0x281de10
    RangeAttack() noexcept;
    // XP2 declaration 0x281df30
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281e3d0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281e470
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x281e800
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281e810
    virtual GameCore::City::Commands::RangeAttack::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281e820
    virtual const GameCore::City::Commands::RangeAttack::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281e4f0
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281e510
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};

inline RangeAttack::ClassParameters* RangeAttack::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const RangeAttack::ClassParameters* RangeAttack::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281e800
inline bool RangeAttack::UpdatesEndTurnBlockingState() const {
    return true;
}

} // namespace GameCore::City::Commands
