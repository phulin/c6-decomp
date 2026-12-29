#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_SwapTileOwner.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281f010
SwapTileOwner::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x281eaa0
void SwapTileOwner::Register() {
    Manager::Edit().Register(Create());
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
        if (map && pkCity && parameters->eDirective == 6) {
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
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_SwapTileOwner.cpp"),
        146, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281f0f0
bool SwapTileOwner::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281eeb0
void SwapTileOwner::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
    parameters->eDirective = 6;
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

// Linux XP2 RVA 0x281ead0
GameCore::City::Commands::SwapTileOwner * SwapTileOwner::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_SwapTileOwner.cpp"),
        21, 51, 0) SwapTileOwner();
}

// Linux XP2 RVA 0x281eb10
SwapTileOwner::SwapTileOwner() {
    m_uiCommandTypeHash = Types::SWAP_TILE_OWNER;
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

} // namespace GameCore::City::Commands
