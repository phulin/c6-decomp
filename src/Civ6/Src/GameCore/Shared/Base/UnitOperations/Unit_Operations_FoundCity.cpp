#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e0d0
void FoundCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e1a0
bool FoundCity::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
                         bool bIsExclusionTest, ResultsType * pkResults) const {
    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits().IsSettlingDisabled()) return false;
    const auto * pDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint32_t>(pkUnit->GetType()));
    if (!pDefinition || !pDefinition->IsFoundCity()) return false;
    if (!pkUnit->CanMove() || !pkPlot) return false;
    if (!bIsExclusionTest &&
        !City::Placement::IsValidFoundLocation(pkUnit->GetOwner(), pkPlot->GetLocation())) return false;
    const auto eFeature = pkPlot->GetFeatureType();
    if (eFeature != FeatureTypes::NO_FEATURE) {
        const auto * pFeature = Definitions::GetFeatureDefinitions().Find(static_cast<uint32_t>(eFeature));
        if (pFeature && pFeature->IsRemovable() && pkResults)
            pkResults->SetVariant(0x947248c1u, static_cast<int>(eFeature));
    }
    return true;
}

// Linux XP2 RVA 0x2d9e2b0
void FoundCity::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (pkUnit->GetPlot()->GetFeatureType() != FeatureTypes::NO_FEATURE && pkUnit->GetPlot()) {
        const auto * pFeature = Definitions::GetFeatureDefinitions().Find(
            static_cast<uint32_t>(pkUnit->GetPlot()->GetFeatureType()));
        if (pFeature && pFeature->IsRemovable()) {
            Reporting::Event::Send(0x878cd252u, pkUnit->GetLocation(), 0);
            Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
                Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), FeatureTypes::NO_FEATURE,
                DirectionTypes::NO_DIRECTION);
        }
    }
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner()))
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto eReligion = player.GetReligion().GetReligionInMajorityOfCities();
    City::InitializationParameters kCityParameters;
    City::Placement::Parameters kPlacement;
    kPlacement.m_kWhere = pkUnit->GetLocation();
    kCityParameters.m_eOriginalOwner = pkUnit->GetOwner();
    kCityParameters.m_bCapital = player.GetCities().GetCount() == 0;
    kCityParameters.m_bOriginalCapital = kCityParameters.m_bCapital &&
        Rules::Players::Get().CanSetOriginalCapital(&player, nullptr);
    kCityParameters.m_eTransferType = CityTransferTypes::BY_SETTLER;
    auto * pCity = player.EditCities().Create(kCityParameters, kPlacement, false);

    if (eReligion != ReligionTypes::NO_RELIGION) {
        const auto * pReligion = Game::Religion::Get().GetReligion(eReligion);
        if (pReligion) {
            const bool bAutoSpreads = pReligion->IsAutoSpreadsToNewCities();
            if (pCity) {
                if (bAutoSpreads) {
                    const FixedPoint xPressure =
                        pCity->GetReligion().PressureNeededForMajority(eReligion) * FixedPoint(2);
                    pCity->EditReligion().AddReligiousPressure(
                        City::FOLLOWER_CHANGE_CITY_FOUNDED, eReligion, xPressure, PlayerTypes::NO_PLAYER);
                }
            }
        }
    }

    Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x9308ffc2u),
        Reporting::Value(0xf0548bb7u, pkUnit->GetComponentID()),
        Reporting::Value(0x8c468e3cu, pkUnit->GetLocation()),
        Reporting::Value(0x6e3a8f43u,
            Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())));
    Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9e6f0
bool FoundCity::MakeRequest(const Player::UnitID kWho, Request * pkRequest) {
    const auto *handler = static_cast<const FoundCity *>(Manager::Get().GetHandlerFromHash(Types::FOUND_CITY));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d9e100
FoundCity * FoundCity::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_FoundCity.cpp"),
        38, 51, 0) FoundCity();
}

// Linux XP2 RVA 0x2d9e140
UnitOperationTypes FoundCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
