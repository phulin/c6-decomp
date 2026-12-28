#pragma once
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Serialization/Enum.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
namespace GameCore::City::Commands {
inline GameCore::City::Commands::WMDStrike * WMDStrike::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.cpp",
        35, 51, 0) WMDStrike();
}
}
namespace GameCore::City::Commands {
inline WMDStrike::WMDStrike() {
    m_uiCommandTypeHash = Types::WMD_STRIKE;
}
}
namespace GameCore::City::Commands {
inline WMDStrike::ClassParameters* WMDStrike::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}
}
namespace GameCore::City::Commands {
inline const WMDStrike::ClassParameters* WMDStrike::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}
}
