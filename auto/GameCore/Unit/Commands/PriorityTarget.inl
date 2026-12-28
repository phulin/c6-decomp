#pragma once
#include "GameCore/Unit/Commands/PriorityTarget.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline PriorityTarget* PriorityTarget::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp",
        31, 51, 0) PriorityTarget();
}
}
namespace GameCore::Unit::Commands {
inline PriorityTarget::PriorityTarget() {
    m_uiCommandTypeHash = Types::PRIORITY_TARGET;
}
}
namespace GameCore::Unit::Commands {
inline Request PriorityTarget::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    return request;
}
}
namespace GameCore::Unit::Commands {
inline const PriorityTarget::ClassParameters* PriorityTarget::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
