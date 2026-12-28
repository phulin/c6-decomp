#pragma once
#include "GameCore/City/Commands/SwapTileOwner.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::City::Commands {
inline GameCore::City::Commands::SwapTileOwner * SwapTileOwner::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_SwapTileOwner.cpp",
        21, 51, 0) SwapTileOwner();
}
}
namespace GameCore::City::Commands {
inline SwapTileOwner::SwapTileOwner() {
    m_uiCommandTypeHash = Types::SWAP_TILE_OWNER;
}
}
namespace GameCore::City::Commands {
inline SwapTileOwner::ClassParameters* SwapTileOwner::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const SwapTileOwner::ClassParameters* SwapTileOwner::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline bool SwapTileOwner::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const SwapTileOwner*>(Manager::Get().GetHandlerFromHash(Types::SWAP_TILE_OWNER));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(kLocation, pkRequest->pkParameters.get());
    return true;
}
}
