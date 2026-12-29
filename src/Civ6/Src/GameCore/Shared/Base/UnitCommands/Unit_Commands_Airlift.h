#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct SingleLocation; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class Airlift : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d7d290
    static void Register();
    // XP2 declaration 0x2d7d310
    static GameCore::Unit::Commands::Airlift * Create();
    // XP2 declaration 0x2d7d370
    Airlift();
    // XP2 declaration 0x2d7d390
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d7dbc0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d7dea0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d7d350
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d7de10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d7e570
    static GameCore::Unit::Commands::Airlift::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d7e4c0
    static const GameCore::Unit::Commands::Airlift::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
private:
    // XP2 declaration 0x2d7dac0
    bool IsValidAirliftLocation(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kLocation, GameCore::BuildingTypes eRequiredBuilding);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
namespace GameCore::Unit::Commands {
inline Airlift::ClassParameters* Airlift::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline Airlift* Airlift::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Airlift.cpp"),
        38, 51, 0) Airlift();
}
}
namespace GameCore::Unit::Commands {
inline Airlift::Airlift() {
    m_uiCommandTypeHash = Types::AIRLIFT;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes Airlift::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
}
}
namespace GameCore::Unit::Commands {
inline bool Airlift::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}
}
namespace GameCore::Unit::Commands {
inline const Airlift::ClassParameters* Airlift::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
