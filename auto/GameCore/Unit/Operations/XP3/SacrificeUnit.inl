#pragma once
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/Location0.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP3 {
inline XP3::SacrificeUnit * SacrificeUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.cpp",
        43, 51, 0) SacrificeUnit();
}
}
namespace GameCore::Unit::Operations::XP3 {
inline SacrificeUnit::SacrificeUnit() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations::XP3 {
inline XP3::SacrificeUnit::ClassParameters * SacrificeUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP3 {
inline const XP3::SacrificeUnit::ClassParameters * SacrificeUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP3 {
inline bool SacrificeUnit::MakeRequest(GameCore::Player::UnitID kUnitID, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const SacrificeUnit *>(
        Manager::Get().GetHandlerFromHash(Types::TypeHash::SOOTHSAYER_SACRIFICE));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    return true;
}
}
