#include "GameCore/City/Commands/WMDStrike.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281f1b0
GameCore::City::Commands::WMDStrike * WMDStrike::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.cpp",
        35, 51, 0) WMDStrike();
}

// Linux XP2 RVA 0x281fce0
WMDStrike::ClassParameters::ClassParameters() : eWMDType(WMDTypes::NO_WMD) {}

// Linux XP2 RVA 0x281f180
void WMDStrike::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281f1f0
WMDStrike::WMDStrike() {
    m_uiCommandTypeHash = Types::WMD_STRIKE;
}

// Linux XP2 RVA 0x281f8c0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.cpp",
        256, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281fdd0
bool WMDStrike::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281fde0
WMDStrike::ClassParameters* WMDStrike::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281fdf0
const WMDStrike::ClassParameters* WMDStrike::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281f940
void WMDStrike::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281f2d0
bool WMDStrike::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    const bool first = SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    const bool second = SharedParameters::SingleLocation::Read(parameters, 0x24704b93u, 0x3d6b7ad2u, &kLocation1);
    const bool success = first && second;
    if (const auto* type = parameters.FindVariant(0xa7c79e07u))
        eWMDType = static_cast<WMDTypes>(type->GetValue().m_iValue);
    return success;
}

} // namespace GameCore::City::Commands
