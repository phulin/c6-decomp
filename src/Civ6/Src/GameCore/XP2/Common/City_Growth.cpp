#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include <climits>

#include <cstddef>

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace Serialization {

static const int CurrentVersion = 23;

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

#include <algorithm>

#include <functional>

namespace GameCore {

 extern YieldTypes YIELD_FOOD;

} // namespace GameCore

namespace Serialization {

// Linux XP2 RVA 0x2889970
OStream& operator<<(OStream& stream, const GameCore::City::Growth& value) {
    const auto& features = GameCore::Definitions::GetFeatureDefinitions();

    stream << CurrentVersion;
    stream << value.m_xFood;
    stream << value.m_xOtherGrowthModifier;
    stream << value.m_iHousingFromWaterModifier;
    stream << value.m_iHousingFromBuildingsModifier;
    stream << value.m_iHousingFromImprovementsModifier;
    stream << value.m_iHousingFromDistrictsModifier;
    stream << value.m_iHousingFromCivicsModifier;
    stream << value.m_iAmenitiesFromEntertainmentModifier;
    stream << value.m_iAmenitiesFromCivicsModifier;
    stream << value.m_iExtraAppeal;
    stream << value.m_bUniversalFreshWaterHousingBonus;
    stream << value.m_iHousingFromGreatPeopleModifier;
    stream << value.m_iHousingFromStartingEraModifier;
    stream << value.m_iHousingFromGreatWorksModifier;
    stream << value.m_iAmenitiesFromGreatPeopleModifier;
    stream << value.m_iAmenitiesFromReligionModifier;
    stream << value.m_iAmenitiesFromNationalParksModifier;
    stream << value.m_iAmenitiesFromStartingEraModifier;
    stream << value.m_iAmenitiesFromImprovementsModifier;
    stream << value.m_iTurnLastNotifiedStarvation;
    stream << value.m_iTurnLastNotifiedFoodFocus;
    stream << value.m_iTurnLastNotifiedNeedHousing;
    stream << value.m_iTurnLastNotifiedNeedAmenities;
    stream << value.m_iAmenitiesFromCityStatesModifier;
    stream << value.m_iAmenitiesFromGovernorsModifier;
    stream << value.m_iAmenitiesFromDistrictsModifier;
    stream << value.m_iAmenitiesFromNaturalWondersModifier;
    stream << value.m_iAmenitiesFromTraitsModifier;
    stream << value.m_iNoFreshWaterHousing;
    stream << value.m_iAddAmenityPerAdjacentLuxury;
    stream << value.m_iAmenitiesFromReligionFollowers;
    stream << value.m_iAmenitiesFromReligionMinimumFollowers;

    const unsigned int count = value.m_aFeatureAppealModifiers.size();
    stream << count;
    for (uint i = 0; i < count; ++i) {
        const GameCore::FeatureTypes eFeature = value.m_aFeatureAppealModifiers[i].m_eFeature;
        stream << static_cast<uint>(features.At(static_cast<unsigned int>(eFeature))->GetTypeHash());
        stream << value.m_aFeatureAppealModifiers[i].m_iModifier;
    }
    return stream;
}

// Linux XP2 RVA 0x2889bf0
IStream& operator>>(IStream& stream, GameCore::City::Growth& value) {
    const auto& features = GameCore::Definitions::GetFeatureDefinitions();

    int version;
    stream >> version;
    stream >> value.m_xFood;
    stream >> value.m_xOtherGrowthModifier;
    stream >> value.m_iHousingFromWaterModifier;
    stream >> value.m_iHousingFromBuildingsModifier;
    stream >> value.m_iHousingFromImprovementsModifier;
    stream >> value.m_iHousingFromDistrictsModifier;
    ReadVersioned(stream, value.m_iHousingFromCivicsModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromEntertainmentModifier, version, 8, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromCivicsModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraAppeal, version, 3, 0);
    ReadVersioned(stream, value.m_bUniversalFreshWaterHousingBonus, version, 4, 0);
    ReadVersioned(stream, value.m_iHousingFromGreatPeopleModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iHousingFromStartingEraModifier, version, 12, 0);
    ReadVersioned(stream, value.m_iHousingFromGreatWorksModifier, version, 23, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromGreatPeopleModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromNationalParksModifier, version, 10, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromStartingEraModifier, version, 12, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromImprovementsModifier, version, 15, 0);
    if (version >= 9 && version <= 16) {
        int unusedFollowers;
        int unusedMinimumFollowers;
        stream >> unusedFollowers;
        stream >> unusedMinimumFollowers;
    }
    ReadVersioned(stream, value.m_iTurnLastNotifiedStarvation, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedFoodFocus, version, 13, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedHousing, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedAmenities, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iAmenitiesFromCityStatesModifier, version, 14, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromGovernorsModifier, version, 16, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromDistrictsModifier, version, 18, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromNaturalWondersModifier, version, 19, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromTraitsModifier, version, 20, 0);
    ReadVersioned(stream, value.m_iNoFreshWaterHousing, version, 22, 0);
    ReadVersioned(stream, value.m_iAddAmenityPerAdjacentLuxury, version, 22, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionFollowers, version, 21, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionMinimumFollowers, version, 21, 0);

    if (version >= 7) {
        unsigned int count;
        stream >> count;
        value.m_aFeatureAppealModifiers.clear();
        for (unsigned int i = 0; i < count; ++i) {
            GameCore::City::FeatureAppealModifier modifier;
            unsigned int featureHash;
            stream >> featureHash;
            modifier.m_eFeature = static_cast<GameCore::FeatureTypes>(
                HashToIndex(featureHash, features));
            stream >> modifier.m_iModifier;
            value.m_aFeatureAppealModifiers.push_back(modifier);
        }
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x288a120
AutoVariableString FeatureAppealModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eFeature=%i, m_iModifier=%i", m_eFeature, m_iModifier);
    return text;
}

// Linux XP2 RVA 0x288a180
Growth::Growth()
    : m_pCity(),
      m_aFeatureAppealModifiers(),
      m_xFood(),
      m_xOtherGrowthModifier() {
    m_xFood = 0;
    m_xOtherGrowthModifier = 0;
    m_iHousingFromWaterModifier = 0;
    m_iHousingFromBuildingsModifier = 0;
    m_iHousingFromImprovementsModifier = 0;
    m_iHousingFromDistrictsModifier = 0;
    m_iHousingFromCivicsModifier = 0;
    m_iHousingFromGreatPeopleModifier = 0;
    m_iHousingFromStartingEraModifier = 0;
    m_iHousingFromGreatWorksModifier = 0;
    m_iAmenitiesFromEntertainmentModifier = 0;
    m_iAmenitiesFromCivicsModifier = 0;
    m_iAmenitiesFromGreatPeopleModifier = 0;
    m_iAmenitiesFromCityStatesModifier = 0;
    m_iAmenitiesFromReligionModifier = 0;
    m_iAmenitiesFromNationalParksModifier = 0;
    m_iAmenitiesFromStartingEraModifier = 0;
    m_iAmenitiesFromImprovementsModifier = 0;
    m_iAmenitiesFromGovernorsModifier = 0;
    m_iAmenitiesFromDistrictsModifier = 0;
    m_iAmenitiesFromNaturalWondersModifier = 0;
    m_iAmenitiesFromTraitsModifier = 0;
    m_iNoFreshWaterHousing = 0;
    m_iAddAmenityPerAdjacentLuxury = 0;
    m_iAmenitiesFromReligionFollowers = 0;
    m_iAmenitiesFromReligionMinimumFollowers = 0;
    m_iTurnLastNotifiedStarvation = -2147483647 - 1;
    m_iTurnLastNotifiedFoodFocus = -2147483647 - 1;
    m_iTurnLastNotifiedNeedHousing = -2147483647 - 1;
    m_iTurnLastNotifiedNeedAmenities = -2147483647 - 1;
    m_iExtraAppeal = 0;
    m_bUniversalFreshWaterHousingBonus = false;
    m_aFeatureAppealModifiers.clear();
}

// Linux XP2 RVA 0x288a270
void Growth::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x288a2a0
void GameCore::City::Growth::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x288a2b0
void Growth::DoCityGrowth() {
    GameCore::FixedPoint xTurnRate = GetFoodSurplus();
    if (xTurnRate > 0) {
        xTurnRate *= GetOverallGrowthModifier();
    }
    AddGrowth(xTurnRate);

    int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (xTurnRate < GameCore::FixedPoint(0)) {
        if (iCurrentTurn >= m_iTurnLastNotifiedStarvation + 10) {
            m_iTurnLastNotifiedStarvation = iCurrentTurn;
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_STARVING_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_STARVING_SUMMARY");
            szSummary << GetCity().GetName();
            GameCore::Reporting::Notification::Send(
                GetCity().GetOwner(), 0xba4af0fbu,
                GetCity().GetComponentID(), szMessage, szSummary);
        }
    } else if (xTurnRate == GameCore::FixedPoint(0) && !m_pCity->GetCitizens().IsYieldFavored(GameCore::YIELD_FOOD)) {
        if (iCurrentTurn >= m_iTurnLastNotifiedFoodFocus + 10) {
            m_iTurnLastNotifiedFoodFocus = iCurrentTurn;
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_FOOD_FOCUS_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_FOOD_FOCUS_SUMMARY");
            szSummary << GetCity().GetName();
            GameCore::Reporting::Notification::Send(
                GetCity().GetOwner(), 0x9b27fd19u,
                GetCity().GetComponentID(), szMessage, szSummary);
        }
    }

    if (GetHousingGrowthModifier() < GameCore::FixedPoint(1) &&
        iCurrentTurn >= m_iTurnLastNotifiedNeedHousing + 10) {
        m_iTurnLastNotifiedNeedHousing = iCurrentTurn;
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_HOUSING_PREVENTING_GROWTH_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_HOUSING_PREVENTING_GROWTH_SUMMARY");
        szSummary << GetCity().GetName();
        GameCore::Reporting::Notification::Send(
            GetCity().GetOwner(), 0x9efbc217u,
            GetCity().GetComponentID(), szMessage, szSummary);
    }

    if (GetAmenities() < GameCore::Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation()) &&
        iCurrentTurn >= m_iTurnLastNotifiedNeedAmenities + 10) {
        m_iTurnLastNotifiedNeedAmenities = iCurrentTurn;
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_LOW_AMENITIES_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_LOW_AMENITIES_SUMMARY");
        szSummary << GetCity().GetName();
        GameCore::Reporting::Notification::Send(
            GetCity().GetOwner(), 0xffad0d16u,
            GetCity().GetComponentID(), szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x288ac90
int Growth::GetTurnsUntilGrowth() const {
    const GameCore::FixedPoint xFoodSurplus = GetFoodSurplus();
    if (xFoodSurplus > 0) {
        const GameCore::FixedPoint xFoodGainPerTurn = xFoodSurplus * GetOverallGrowthModifier();
        if (xFoodGainPerTurn <= GameCore::FixedPoint(0)) return -1;
        const GameCore::FixedPoint xGrowthThreshold(
            GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
        const GameCore::FixedPoint xRemainingGrowthThreshold = xGrowthThreshold - GetFood();
        return (xRemainingGrowthThreshold / xFoodGainPerTurn).Ceil();
    }
    return -1;
}

// Linux XP2 RVA 0x288ada0
int Growth::GetTurnsUntilStarvation() const {
    const GameCore::FixedPoint xFoodSurplus = GetFoodSurplus();
    if (xFoodSurplus < 0 && GetCity().GetPopulation() > 1) {
        const GameCore::FixedPoint xFood = GetFood();
        const GameCore::FixedPoint xFoodLossPerTurn = -xFoodSurplus;
        return xFood != 0 ? (xFood / xFoodLossPerTurn).Ceil() : 1;
    }
    return -1;
}

// Linux XP2 RVA 0x288a790
GameCore::FixedPoint Growth::GetFoodSurplus() const {
    return GetCity().GetYield(GameCore::YIELD_FOOD) - GameCore::FixedPoint(
        GameCore::Rules::Economic::Get().GetFoodConsumption(GetCity().GetPopulation()));
}

// Linux XP2 RVA 0x288a810
GameCore::FixedPoint Growth::GetOverallGrowthModifier() const {
    GameCore::FixedPoint xGrowth(1);
    xGrowth += GetHappinessGrowthModifier() / GameCore::FixedPoint(100);
    xGrowth += GetOtherGrowthModifier();
    if (xGrowth < 0) {
        xGrowth = 0;
    } else {
        xGrowth *= GetHousingGrowthModifier();
        xGrowth *= GetLoyaltyGrowthModifier();
    }
    return xGrowth;
}

// Linux XP2 RVA 0x288ab20
GameCore::FixedPoint Growth::GetHousingGrowthModifier() const {
    return GameCore::Rules::Economic::Get().GetHousingSurplusReduction(GetHousing() - GetCity().GetPopulation());
}

// Linux XP2 RVA 0x288af10
GameCore::FixedPoint Growth::GetLoyaltyGrowthModifier() const {
    GameCore::FixedPoint xLoyaltyGrowthMod(1);
    const GameCore::LoyaltyLevels eLoyaltyLevel = m_pCity->GetCulturalIdentity().GetLoyaltyLevel();
    if (eLoyaltyLevel != GameCore::LoyaltyLevels(-1)) {
        const auto & kLoyaltyLevels = GameCore::Definitions::GetLoyaltyLevelDefinitions();
        xLoyaltyGrowthMod = kLoyaltyLevels.At(static_cast<uint32_t>(eLoyaltyLevel))->GetGrowthChange();
    }
    return xLoyaltyGrowthMod;
}

// Linux XP2 RVA 0x288ae70
GameCore::FixedPoint Growth::GetHappinessGrowthModifier() const {
    return Rules::Economic::Get().GetHappinessGrowthModifier(GetHappiness());
}

// Linux XP2 RVA 0x288aeb0
GameCore::FixedPoint Growth::GetOtherGrowthModifier() const {
    const auto * pconfig = GameCore::Context::Globals::GetConfiguration();
    const int iGrowthRate = GameCore::Player::Initializer::GetGrowthRate(*pconfig);
    const float fGrowthRate = static_cast<float>(iGrowthRate) * 0.01f;
    const GameCore::FixedPoint xGrowthRate(fGrowthRate);
    const GameCore::FixedPoint xGrowthReturn = m_xOtherGrowthModifier + xGrowthRate;
    return xGrowthReturn;
}

// Linux XP2 RVA 0x288b040
GameCore::FixedPoint Growth::GetOccupationGrowthModifier() const {
    return FixedPoint(Context::Globals::GetParameters()->CITY_GROWTH_OCCUPATION_MULTIPLIER());
}

// Linux XP2 RVA 0x288a900
void Growth::AddGrowth(GameCore::FixedPoint xGrowth) {
    m_xFood += xGrowth;
    if (GetFood() >= GameCore::FixedPoint(
            GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()))) {
        m_xFood -= GameCore::FixedPoint(
            GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
        EditCity().ChangePopulation(1);
        if (m_xFood > GameCore::FixedPoint(
                GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()))) {
            m_xFood = GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()) - 1;
        }
    } else if (GetFood() < GameCore::FixedPoint(0)) {
        if (GetCity().GetPopulation() > 1) {
            EditCity().ChangePopulation(-1);
            const GameCore::FixedPoint xGrowthThreshold = GameCore::FixedPoint(
                GameCore::Rules::Economic::Get().GetGrowthThreshold(GetCity().GetPopulation()));
            m_xFood = Platform::Max(xGrowthThreshold + xGrowth, GameCore::FixedPoint(0));
        } else {
            m_xFood = 0;
        }
    }
}

// Linux XP2 RVA 0x288b060
bool Growth::HasDroughtPrevention() const {
    const auto & kDistrictInfo = GameCore::Definitions::GetDistrictDefinitions();
    const auto & kDistrictXP2Info = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (auto * pkXPInfo : kDistrictXP2Info) {
        if (!pkXPInfo->IsPreventsDrought()) continue;
        const auto * pkDistrictDef = kDistrictInfo.Find(pkXPInfo->GetDistrictTypeHash());
        if (!pkDistrictDef) continue;
        const GameCore::DistrictTypes eDistrict =
            static_cast<GameCore::DistrictTypes>(pkDistrictDef->GetCollectionIndex());
        if (m_pCity->GetDistricts().HasDistrict(eDistrict, true, true)) return true;
    }

    const auto & kImprovementInfo = GameCore::Definitions::GetImprovementDefinitions();
    const auto & kImprovementXP2Info = GameCore::Definitions::GetImprovement_XP2Definitions();
    for (auto * pkXPInfo : kImprovementXP2Info) {
        if (!pkXPInfo->IsPreventsDrought()) continue;
        const auto * pkImprovementDef = kImprovementInfo.Find(pkXPInfo->GetImprovementTypeHash());
        if (!pkImprovementDef) continue;
        const GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovementDef->GetCollectionIndex());
        const int iNumPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
        for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
            const GameCore::Map::Plot::Instance * pPlot =
                GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), iI);
            if (!pPlot) continue;
            const auto & kOwningCityID = pPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * pOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
            if (!pOwningCity || pOwningCity->GetID() != GetCity().GetID()) continue;
            if (pPlot->GetImprovementType() != eImprovement || pPlot->IsImprovementPillaged()) continue;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x288af70
int Growth::GetHousing() const {
    int iReturnValue = GetHousingFromWater();
    iReturnValue += GetHousingFromBuildings();
    iReturnValue += GetHousingFromImprovements();
    iReturnValue += GetHousingFromDistricts();
    iReturnValue += GetHousingFromCivics();
    iReturnValue += GetHousingFromGreatPeople();
    iReturnValue += GetHousingFromStartingEra();
    iReturnValue += GetHousingFromGreatWorks();
    if (iReturnValue < 0) {
        iReturnValue = 0;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x288b250
int Growth::GetHousingFromWater() const {
    int iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_NO_WATER();
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const GameCore::Map::Plot::Instance * pkPlot = GetCity().GetPlot();
    if (!pkPlot) return 0;

    if (!GetNoFreshWaterHousing()) {
        if (kPlayer.GetCities().HasCitiesFreshWaterHousingBonus() || pkPlot->IsFreshWater()) {
            iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_RIVER_LAKE();
        } else if (pkPlot->IsCoastalLand(-1)) {
            iHousing = GameCore::Context::Globals::GetParameters()->CITY_POPULATION_COAST();
        }
    }
    if (HasAqueduct()) {
        iHousing = std::max(
            iHousing + GameCore::Context::Globals::GetParameters()->CITY_POPULATION_AQUEDUCT_BOOST(),
            GameCore::Context::Globals::GetParameters()->CITY_POPULATION_AQUEDUCT_MIN());
    }
    return iHousing + m_iHousingFromWaterModifier;
}

// Linux XP2 RVA 0x288b340
int Growth::GetHousingFromBuildings() const {
    int iTotalBuildingHousing = 0;
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(iI);
        if (GetCity().GetBuildings().HasBuilding(eBuilding) &&
            !GetCity().GetBuildings().IsPillaged(eBuilding)) {
            const auto * pkBuilding = kBuildings.At(static_cast<uint32_t>(eBuilding));
            const int iPopulation = pkBuilding->GetHousing();
            if (iPopulation > 0) iTotalBuildingHousing += iPopulation;
        }
    }
    return iTotalBuildingHousing + m_iHousingFromBuildingsModifier;
}

// Linux XP2 RVA 0x288b3f0
int Growth::GetHousingFromImprovements() const {
    int iTotalImprovementHousing = 0;
    int iDivisor = -1;
    const GameCore::Definition::ImprovementCollection & kImprovementInfo =
        GameCore::Definitions::GetImprovementDefinitions();
    int iNumPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance * pPlot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), iI);
        if (pPlot) {
            const GameCore::City::Instance * pWorkingCity =
                GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(pPlot->GetLocation());
            if (pWorkingCity && pWorkingCity->GetID() == GetCity().GetID() &&
                pWorkingCity->GetOwner() == GetCity().GetOwner()) {
                GameCore::ImprovementTypes eImprovement = pPlot->GetImprovementType();
                if (eImprovement != GameCore::ImprovementTypes(-1) && !pPlot->IsImprovementPillaged()) {
                    const int iImprovementHousing =
                        kImprovementInfo.At(static_cast<uint32_t>(eImprovement))->GetHousing();
                    if (iImprovementHousing > 0) {
                        iTotalImprovementHousing += iImprovementHousing;
                        int iTempDivisor =
                            kImprovementInfo.At(static_cast<uint32_t>(eImprovement))->GetTilesRequired();
                        iDivisor = iTempDivisor;
                    }
                }
            }
        }
    }
    if (iDivisor > 1) iTotalImprovementHousing /= iDivisor;
    return iTotalImprovementHousing + m_iHousingFromImprovementsModifier;
}

// Linux XP2 RVA 0x288b560
int Growth::GetHousingFromDistricts() const {
    const auto & kDistrictInfo = GameCore::Definitions::GetDistrictDefinitions();
    const auto & kPlayerDistricts =
        GameCore::Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts();
    const auto & kCityDistricts = GetCity().GetDistricts();
    const int housingPerDistrict = GetCity().GetHousingPerDistrict();
    int iTotalDistrictHousing =
        kCityDistricts.GetNumDistricts(true, true, false, true, true) * housingPerDistrict;
    for (const unsigned int * it = kCityDistricts.Begin(); it != kCityDistricts.End(); ++it) {
        GameCore::District::Instance * pkDistrict = kPlayerDistricts.Find(*it);
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        const auto * pkDistrictInfo = kDistrictInfo.Find(pkDistrict->GetTypeHash());
        const int iHousing = pkDistrictInfo->GetHousing();
        if (iHousing == 0) continue;
        iTotalDistrictHousing += AdjustHousingForAppeal(
            pkDistrict->GetLocation(), static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex()), iHousing);
    }
    return iTotalDistrictHousing + m_iHousingFromDistrictsModifier;
}

// Linux XP2 RVA 0x288b7a0
int Growth::AdjustHousingForAppeal(
    GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrict, int iOriginalHousing) const {
    int iNewHousing = iOriginalHousing;
    const int iAppeal = GameCore::Context::Globals::GetMap()->GetPlot(kLocation)->GetAppeal();
    const auto & kDistricts = GameCore::Definitions::GetDistrictDefinitions();
    const auto & distRef = kDistricts.At(static_cast<uint32_t>(eDistrict))->GetAppealHousingChangeReference();
    for (const auto & appeal : distRef) {
        if (iAppeal >= appeal->GetMinimumValue()) {
            iNewHousing += appeal->GetAppealChange();
            break;
        }
    }
    return iNewHousing;
}

// Linux XP2 RVA 0x288ab70
int Growth::GetAmenities() const {
    if (!GameCore::Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7762424u)) {
        return 0;
    }
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    int iReturnValue = 0;
    iReturnValue += GetAmenitiesFromLuxuries();
    iReturnValue += GetAmenitiesFromEntertainment();
    iReturnValue += GetAmenitiesFromEntertainmentModified();
    iReturnValue += GetAmenitiesFromCivics();
    iReturnValue += GetAmenitiesFromGreatPeople();
    iReturnValue += GetAmenitiesFromCityStates();
    iReturnValue += GetAmenitiesFromReligion();
    iReturnValue += GetAmenitiesFromNationalParks();
    iReturnValue += GetAmenitiesFromStartingEra();
    iReturnValue += GetAmenitiesFromImprovements();
    iReturnValue += GetAmenitiesFromGovernors();
    iReturnValue += GetAmenitiesFromDistricts();
    iReturnValue += GetAmenitiesFromNaturalWonders();
    iReturnValue += GetAmenitiesFromTraits();
    iReturnValue -= GetAmenitiesLostFromWarWeariness();
    iReturnValue -= kPlayer.GetTreasury().GetBankruptcyAmenities();
    return iReturnValue;
}

// Linux XP2 RVA 0x288b850
int Growth::GetAmenitiesFromLuxuries() const {
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    int iReturn = kPlayer.GetResources().GetLuxuries(m_pCity.get());
    if (GetAddAmenityPerAdjacentLuxury()) {
        int iLuxuryCount = 0;
        const auto * pMap = GameCore::Context::Globals::GetMap();
        const auto checkNeighbor = [&iLuxuryCount, &kResources](const GameCore::Map::Plot::Instance * pPlot) {
            if (!pPlot) return;
            if (pPlot->GetResourceType() == GameCore::ResourceTypes(-1)) return;
            const auto * pkResource =
                kResources.Find(static_cast<uint32_t>(pPlot->GetResourceType()));
            if (pkResource->GetResourceClassTypeHash() == 0xa9f06a65u) ++iLuxuryCount;
        };
        pMap->IterateRing(m_pCity.get()->GetPlot(), 1, checkNeighbor);
        iReturn += iLuxuryCount;
    }

    if (m_pCity.get()->GetResources().GetExtraAmenityModifier() > 0) {
        for (auto * kRes : kResources) {
            if (kRes->GetResourceClassTypeHash() != 0xa9f06a65u) continue;
            const GameCore::ResourceTypes eResource =
                static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
            if (m_pCity.get()->GetResources().CountLocalResourceTypes(eResource, true) > 0) {
                iReturn += m_pCity.get()->GetResources().GetExtraAmenityModifier();
            }
        }
    }
    return iReturn;
}

// Linux XP2 RVA 0x288b9e0
int Growth::GetAmenitiesFromEntertainment() const {
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    int iTotalEntertainment = 0;
    const Definition::BuildingCollection& kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        int iEntertainment = kBuildings.At(static_cast<uint32_t>(iI))->GetEntertainment();
        int iEntertainmentBonusWithPower = 0;
        const Definition::Building_XP2* const pkBuildingXP2Info = Definitions::GetBuilding_XP2Definitions().Find(
            kBuildings.At(static_cast<uint32_t>(iI))->GetBuildingTypeHash());
        if (pkBuildingXP2Info) {
            iEntertainmentBonusWithPower = pkBuildingXP2Info->GetEntertainmentBonusWithPower();
        }
        if (iEntertainment > 0 || iEntertainmentBonusWithPower > 0) {
            const int iRange = kBuildings.At(static_cast<uint32_t>(iI))->GetRegionalRange();
            if (iRange > 0) {
                // Only the best regional source of each building type counts.
                int iBestEntertainmentFromRegional = 0;
                for (auto city = kPlayer.GetCities().Begin(); city != kPlayer.GetCities().End(); ++city) {
                    if (city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(iI)) &&
                        !city->GetBuildings().IsPillaged(static_cast<BuildingTypes>(iI))) {
                        const int iPlotIndex = city->GetBuildings().GetBuildingLocation(static_cast<BuildingTypes>(iI));
                        const Map::Plot::Instance* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
                        const District::Instance* const pkPlotDistrict =
                            City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                        const int iExtraRegionalRange = pkPlotDistrict ? pkPlotDistrict->GetExtraRegionalRange() : 0;
                        if (Context::Globals::GetMap()->GetPlotDistance(pkPlot->GetLocation(), GetCity().GetLocation()) <=
                            iRange + iExtraRegionalRange) {
                            int iEntertainmentFromRegional = iEntertainment;
                            if (city->GetPower().IsFullyPowered()) {
                                iEntertainmentFromRegional += iEntertainmentBonusWithPower;
                            }
                            if (pkPlotDistrict) {
                                iEntertainmentFromRegional += pkPlotDistrict->GetExtraRegionalEntertainment();
                            }
                            if (iEntertainmentFromRegional > iBestEntertainmentFromRegional) {
                                iBestEntertainmentFromRegional = iEntertainmentFromRegional;
                            }
                        }
                    }
                }
                iTotalEntertainment += iBestEntertainmentFromRegional;
            } else if (GetCity().GetBuildings().HasBuilding(static_cast<BuildingTypes>(iI)) &&
                       !GetCity().GetBuildings().IsPillaged(static_cast<BuildingTypes>(iI))) {
                iTotalEntertainment += iEntertainment;
                if (GetCity().GetPower().IsFullyPowered()) {
                    iTotalEntertainment += iEntertainmentBonusWithPower;
                }
            }
        }
    }

    const Definition::DistrictCollection& kDistricts = Definitions::GetDistrictDefinitions();
    for (int iI = 0; iI < static_cast<int>(kDistricts.GetCount()); ++iI) {
        DistrictTypes eDistrict = static_cast<DistrictTypes>(kDistricts.At(iI)->GetCollectionIndex());
        if (GetCity().GetDistricts().HasDistrict(eDistrict, true, false) &&
            !GetCity().GetDistricts().AreAllPillaged(eDistrict)) {
            iTotalEntertainment += GetCity().GetDistricts().GetDistrict(eDistrict, false)->GetExtraEntertainment();

            int iEntertainment = kDistricts.At(iI)->GetEntertainment();
            if (iEntertainment > 0) {
                iTotalEntertainment += iEntertainment;
            }
        }
    }

    ProjectTypes eActiveProject = GetCity().GetBuildQueue().GetCurrentProductionProject();
    if (eActiveProject != ProjectTypes(-1)) {
        const Definition::Project* const pkProjectInfo =
            Definitions::GetProjectDefinitions().At(static_cast<uint32_t>(eActiveProject));
        if (pkProjectInfo && pkProjectInfo->GetAmenitiesWhileActive().IsValid()) {
            iTotalEntertainment += pkProjectInfo->GetAmenitiesWhileActive().Get();
        }
    }

    return iTotalEntertainment;
}

// Linux XP2 RVA 0x288bf80
int Growth::GetAmenitiesLostFromWarWeariness() const {
    const auto& city = GetCity();
    const auto owner = city.GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    return player.GetDiplomacy().GetCityWarWeariness(m_pCity.get());
}

// Linux XP2 RVA 0x288bfe0
int Growth::GetAmenitiesNeeded() const {
    return Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation());
}

// Linux XP2 RVA 0x288aff0
GameCore::HappinessTypes Growth::GetHappiness() const {
    const int surplus = GetAmenities() - Rules::Economic::Get().GetAmenitiesNeeded(GetCity().GetPopulation());
    return Rules::Economic::Get().GetHappinessFromSurplusAmenities(surplus);
}

// Linux XP2 RVA 0x288b6c0
bool Growth::HasAqueduct() const {
    for (int iDirection = 0; iDirection < 6; ++iDirection) {
        const GameCore::Map::Plot::Instance * pkAdjPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
            GetCity().GetLocation(), static_cast<GameCore::DirectionTypes>(iDirection));
        if (!pkAdjPlot) continue;
        const GameCore::DistrictTypes eDistrict = pkAdjPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict == GameCore::DistrictTypes(-1)) continue;
        const GameCore::District::Instance * pkDistrict =
            GameCore::City::CManager::GetDistrictAt(pkAdjPlot->GetLocation());
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(eDistrict))->IsAqueduct()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x288beb0
int Growth::GetAmenitiesFromReligion() const {
    int iReturn = m_iAmenitiesFromReligionModifier;
    if (GetAmenitiesFromReligionAmenitiesFollowers() > 0 && GetAmenitiesFromReligionMinimumFollowers() > 0) {
        int iNumReligions = 0;
        const auto & kCollection = GameCore::Definitions::GetReligionDefinitions();
        for (auto * const & pkReligion : kCollection) {
            const auto eReligion = static_cast<GameCore::ReligionTypes>(pkReligion->GetCollectionIndex());
            if (GetCity().GetReligion().GetNumFollowers(eReligion) >= GetAmenitiesFromReligionMinimumFollowers()) {
                ++iNumReligions;
            }
        }
        iReturn += GetAmenitiesFromReligionAmenitiesFollowers() * iNumReligions;
    }
    return iReturn;
}

// Linux XP2 RVA 0x288c010
int Growth::GetFeatureAppealModifier(GameCore::FeatureTypes eFeature) const {
    const auto it = FindFeatureAppealModifier(eFeature);
    if (it != m_aFeatureAppealModifiers.end()) return it->m_iModifier;
    return 0;
}

// Linux XP2 RVA 0x288c090
void Growth::ChangeFeatureAppealModifier(GameCore::FeatureTypes eFeature, int iChange) {
    GameCore::City::FeatureAppealModifierArray::iterator it = FindUpdateFeatureAppealModifier(eFeature);
    if (it != m_aFeatureAppealModifiers.end()) {
        if (it->m_iModifier == -iChange) {
            RemoveFeatureAppealModifier(eFeature);
        } else {
            it->m_iModifier += iChange;
        }
    } else {
        GameCore::City::FeatureAppealModifier kModifier{eFeature, iChange};
        m_aFeatureAppealModifiers.push_back(kModifier);
    }
}

// Linux XP2 RVA 0x288c160
void Growth::RemoveFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = FindUpdateFeatureAppealModifier(eFeature);
    if (m_aFeatureAppealModifiers.size() == 1) {
        m_aFeatureAppealModifiers.clear();
    } else {
        const auto kModifier = m_aFeatureAppealModifiers[m_aFeatureAppealModifiers.size() - 1];
        m_aFeatureAppealModifiers.pop_back();
        it->m_eFeature = kModifier.m_eFeature;
        it->m_iModifier = kModifier.m_iModifier;
    }
}

// Linux XP2 RVA 0x288c040
FeatureAppealModifierArray::const_iterator Growth::FindFeatureAppealModifier(GameCore::FeatureTypes eFeature) const {
    auto it = m_aFeatureAppealModifiers.end();
    it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}

// Linux XP2 RVA 0x288c110
FeatureAppealModifierArray::iterator Growth::FindUpdateFeatureAppealModifier(GameCore::FeatureTypes eFeature) {
    auto it = m_aFeatureAppealModifiers.end();
    it = m_aFeatureAppealModifiers.begin();
    while (it != m_aFeatureAppealModifiers.end() && it->m_eFeature != eFeature) ++it;
    return it;
}

// Linux XP2 RVA 0x288c1c0
void Growth::BroadcastPopulationChange() {
    GameCore::Reporting::Event::Send(
        0x10419f1fu, GetCity().GetComponentID(), GetCity().GetPopulation());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x288c220
void GameCore::City::Growth::RestoreVisualState() { BroadcastPopulationChange(); }

namespace GameCore::City {

// Linux XP2 RVA 0x288c230
AutoVariableString Growth::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_xFood=%i, m_iOtherGrowthModifier=%i",
        m_xFood.AsInt(), (m_xOtherGrowthModifier * 100).AsInt());
    text += ", m_aFeatureAppealModifiers=";
    text << m_aFeatureAppealModifiers;
    return text;
}

Growth::~Growth() = default;

} // namespace GameCore::City

// Linux XP2 RVA 0x288c2e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureAppealModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x288c330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Growth & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
