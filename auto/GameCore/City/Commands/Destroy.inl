#pragma once
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::City::Commands {
inline GameCore::City::Commands::Destroy * Destroy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.cpp",
        25, 51, 0) Destroy();
}
}
namespace GameCore::City::Commands {
inline void Destroy::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::City::Commands {
inline Destroy::ClassParameters* Destroy::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const Destroy::ClassParameters* Destroy::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}
