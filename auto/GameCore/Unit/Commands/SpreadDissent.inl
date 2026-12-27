#pragma once
#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityCollection.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}
}
namespace GameCore::Unit::Commands {
inline SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
