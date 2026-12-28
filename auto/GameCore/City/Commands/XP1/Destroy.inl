#pragma once
#include "GameCore/City/Commands/XP1/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
namespace GameCore::City::Commands::XP1 {
inline GameCore::City::Commands::XP1::Destroy * Destroy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Destroy.cpp",
        27, 51, 0) Destroy();
}
}
namespace GameCore::City::Commands::XP1 {
inline Destroy::Destroy() = default;
}
