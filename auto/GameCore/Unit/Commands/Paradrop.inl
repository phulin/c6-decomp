#pragma once
#include "GameCore/Unit/Commands/Paradrop.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline Paradrop* Paradrop::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.cpp",
        41, 51, 0) Paradrop();
}
}
namespace GameCore::Unit::Commands {
inline Paradrop::Paradrop() {
    m_uiCommandTypeHash = Types::PARADROP;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes Paradrop::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::PARADROP);
}
}
namespace GameCore::Unit::Commands {
inline Paradrop::ClassParameters* Paradrop::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const Paradrop::ClassParameters* Paradrop::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
