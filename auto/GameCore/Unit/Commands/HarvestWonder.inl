#pragma once
#include "GameCore/Unit/Commands/HarvestWonder.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline HarvestWonder* HarvestWonder::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_HarvestWonder.cpp",
        28, 51, 0) HarvestWonder();
}
}
namespace GameCore::Unit::Commands {
inline HarvestWonder::HarvestWonder() {
    m_uiCommandTypeHash = Types::HARVEST_WONDER;
}
}
namespace GameCore::Unit::Commands {
inline Request HarvestWonder::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::HARVEST_WONDER);
    return request;
}
}
