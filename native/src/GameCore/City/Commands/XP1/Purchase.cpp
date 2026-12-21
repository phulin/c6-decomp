#include "GameCore/City/Commands/XP1/Purchase.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands::XP1 {

// Linux XP2 RVA 0x2820690
GameCore::City::Commands::XP1::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.cpp",
        38, 51, 0) Purchase();
}

// Linux XP2 RVA 0x2820700
Purchase::Purchase() = default;

// Linux XP2 RVA 0x2820660
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2821220
SharedParameters::InstanceRef Purchase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Purchase.cpp",
        371, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x28212b0
void Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 2;
    parameters->eDistrictType = eDistrictType;
}

// Linux XP2 RVA 0x28212d0
void Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = 2;
    parameters->eDistrictType = eDistrictType;
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x2821300
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x28213b0
bool Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord& kLocation, GameCore::City::Commands::Request* pkRequest) {
    const auto* handler = static_cast<const Purchase*>(Manager::Get().GetHandlerFromHash(Types::PURCHASE));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(eDistrictType, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x2705d50
Purchase::ClassParameters* Purchase::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x2705d60
const Purchase::ClassParameters* Purchase::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

} // namespace GameCore::City::Commands::XP1
