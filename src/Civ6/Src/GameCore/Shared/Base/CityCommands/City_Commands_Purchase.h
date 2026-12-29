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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Commands {

class Purchase : public GameCore::City::Commands::BaseHandler {
public:
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        uint eDirective;
        union {
            GameCore::BuildingTypes eBuildingType;
            GameCore::UnitTypes eUnitType;
            GameCore::DistrictTypes eDistrictType;
        };
        GameCore::MilitaryFormationTypes eMilitaryFormationType;
        GameCore::YieldTypes eYieldType;
        // XP2 declaration 0x281dbc0
        ClassParameters();
        // XP2 declaration 0x281ca20
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x281c990
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x281cab0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x281cbd0
        virtual AutoVariableString toString() const;
    };
    // XP2 declaration 0x281c900
    static void Register();
    // XP2 declaration 0x281c930
    static GameCore::City::Commands::Purchase * Create();
    // XP2 declaration 0x281c970
    Purchase();
    // XP2 declaration 0x281cd00
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::City::Commands::ResultsType * pkResults);
    // XP2 declaration 0x281d010
    virtual void Start(GameCore::City::Instance * pkCity, GameCore::District::Instance * pkDistrict, const GameCore::City::Commands::Command & kRequest);
    // XP2 declaration 0x281d580
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2705d40
    virtual bool UpdatesEndTurnBlockingState() const;
    // XP2 declaration 0x281dca0
    virtual GameCore::City::Commands::Purchase::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281dcb0
    virtual const GameCore::City::Commands::Purchase::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d600
    virtual void SetParameters(GameCore::BuildingTypes eBuildingType, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d620
    virtual void SetParameters(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation, GameCore::YieldTypes yieldNeeded, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d660
    virtual void SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d690
    virtual void SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::PlotCoord & kLocation, GameCore::YieldTypes yieldNeeded, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d6e0
    virtual void SetParameters(const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x281d710
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d7c0
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation, GameCore::YieldTypes yieldNeeded, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d880
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d930
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, const GameCore::PlotCoord & kLocation, GameCore::YieldTypes yieldNeeded, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x281d9f0
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
};

// Linux XP2 RVA 0x281dbc0
inline Purchase::ClassParameters::ClassParameters()
    : eDirective(0), eUnitType(UnitTypes::NO_UNIT),
      eMilitaryFormationType(MilitaryFormationTypes::NO_MILITARY_FORMATION), eYieldType(YieldTypes::NO_YIELD) {}

} // namespace GameCore::City::Commands

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::City::Commands {
inline Purchase::ClassParameters* Purchase::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const Purchase::ClassParameters* Purchase::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
namespace GameCore::City::Commands {
inline bool Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eBuildingType, pkRequest->pkParameters.get());
    return true;
}
}
namespace GameCore::City::Commands {
inline bool Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eUnitType, eMilitaryFormation, pkRequest->pkParameters.get());
    return true;
}
}
