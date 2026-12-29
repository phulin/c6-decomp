#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City::Commands { struct Command; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

namespace GameCore::City::Commands::XP1 {

class Purchase : public GameCore::City::Commands::Purchase {
    struct ClassParameters;
    struct ClassParameters : public GameCore::City::Commands::Purchase::ClassParameters {
        // XP2 declaration 0x28207c0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2820720
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2820860
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x28209d0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2820660
    static void Register();
    // XP2 declaration 0x2820690
    static GameCore::City::Commands::XP1::Purchase * Create();
    // XP2 declaration 0x2820700
    Purchase();
    // XP2 declaration 0x2820a60
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2820bd0
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x2821220
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x28212b0
    virtual void SetParameters(GameCore::DistrictTypes eDistrictType, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x28212d0
    virtual void SetParameters(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2821300
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x28213b0
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x2705d50
    virtual GameCore::City::Commands::XP1::Purchase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2705d60
    virtual const GameCore::City::Commands::XP1::Purchase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

} // namespace GameCore::City::Commands::XP1

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::City::Commands::XP1 {
inline bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}
}
namespace GameCore::City::Commands::XP1 {
inline bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}
}
namespace GameCore::City::Commands::XP1 {
inline Purchase::ClassParameters* Purchase::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands::XP1 {
inline const Purchase::ClassParameters* Purchase::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}
