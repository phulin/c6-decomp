#pragma once
#include "GameCore/Unit/Commands/Airlift.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Improvement/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Districts.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
namespace GameCore::Unit::Commands {
inline Airlift::ClassParameters* Airlift::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline Airlift* Airlift::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp",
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
