#include "GameCore/City/Commands/SwapTileOwner.hpp"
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
#include "au/GameCore/City/Commands/SwapTileOwner.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281ead0
GameCore::City::Commands::SwapTileOwner * SwapTileOwner::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_SwapTileOwner.cpp",
        21, 51, 0) SwapTileOwner();
}

// Linux XP2 RVA 0x281f010
SwapTileOwner::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281eaa0
void SwapTileOwner::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281eb10
SwapTileOwner::SwapTileOwner() {
    m_uiCommandTypeHash = Types::SWAP_TILE_OWNER;
}

// Linux XP2 RVA 0x281eb30
bool SwapTileOwner::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x281eb80
bool SwapTileOwner::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDirective;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x281ec80
bool SwapTileOwner::CanStart(const GameCore::City::Instance* pkCity,
                             const GameCore::District::Instance*,
                             const Command& kRequest, bool bIsExclusionTest,
                             ResultsType* pkResults) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (parameters) {
        const auto* map = Context::Globals::GetMap();
        if (pkCity && map && parameters->eDirective == 6) {
            ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> plotIndices;
            const int plotCount = static_cast<int>(CityHexspace::GetNumPlots());
            for (int i = 0; i < plotCount; ++i) {
                const auto* plot = CityHexspace::GetPlotFromCityIndex(pkCity, i);
                if (plot && pkCity->GetCulture().CanSwapPlotFromCity(plot->GetLocation())) {
                    if (bIsExclusionTest) return true;
                    plotIndices.push_back(plot->GetIndex());
                }
            }

            if (!plotIndices.empty()) {
                if (pkResults)
                    pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x281edf0
void SwapTileOwner::Start(GameCore::City::Instance* pkCity,
                          GameCore::District::Instance* pkDistrict,
                          const Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !parameters) return;

    const auto location = parameters->AsLocation();
    if (pkCity->GetCulture().CanSwapPlotFromCity(location)) {
        pkCity->EditCulture().SwapPlotFromCity(location);
        BaseHandler::Start(pkCity, pkDistrict, kRequest);
    }
}

// Linux XP2 RVA 0x281eee0
SharedParameters::InstanceRef SwapTileOwner::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_SwapTileOwner.cpp",
        146, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281f0f0
bool SwapTileOwner::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281f100
SwapTileOwner::ClassParameters* SwapTileOwner::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281f110
const SwapTileOwner::ClassParameters* SwapTileOwner::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281eeb0
void SwapTileOwner::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
    parameters->eDirective = 6;
}

// Linux XP2 RVA 0x281ef60
bool SwapTileOwner::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const SwapTileOwner*>(Manager::Get().GetHandlerFromHash(Types::SWAP_TILE_OWNER));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(kLocation, pkRequest->pkParameters.get());
    return true;
}

// Linux XP2 RVA 0x281ebd0
bool SwapTileOwner::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (parameters.FindVariant(0xe40e23e4u)) eDirective = 6;
    return SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
}

// Linux XP2 RVA 0x281ec20
AutoVariableString SwapTileOwner::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, eDirective: %u, x: %d, y: %d",
        uiModifiers, eDirective, kLocation0.x, kLocation0.y);
    return result;
}

} // namespace GameCore::City::Commands
