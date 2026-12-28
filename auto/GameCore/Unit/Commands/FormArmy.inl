#pragma once
#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/UnitAbilityPermanent.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/ExperienceVeteranName.inl"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
namespace GameCore::Unit::Commands {
inline FormArmy* FormArmy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.cpp",
        33, 51, 0) FormArmy();
}
}
namespace GameCore::Unit::Commands {
inline FormArmy::FormArmy() {
    m_uiCommandTypeHash = Types::FORM_ARMY;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes FormArmy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
}
}
namespace GameCore::Unit::Commands {
inline FormArmy::ClassParameters* FormArmy::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const FormArmy::ClassParameters* FormArmy::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline bool FormArmy::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}
}
