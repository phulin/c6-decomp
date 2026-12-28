#pragma once
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Commands {
inline EnterFormation* EnterFormation::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
        25, 51, 0) EnterFormation();
}
}
namespace GameCore::Unit::Commands {
inline EnterFormation::EnterFormation() {
    m_uiCommandTypeHash = Types::ENTER_FORMATION;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes EnterFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
}
}
namespace GameCore::Unit::Commands {
inline EnterFormation::ClassParameters* EnterFormation::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const EnterFormation::ClassParameters* EnterFormation::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
