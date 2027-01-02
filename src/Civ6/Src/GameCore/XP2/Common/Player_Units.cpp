#include <EASTL/vector.h>
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include <algorithm>
#include <cstring>
#include <utility>
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace Serialization {

static const int CurrentVersion = 22;

// Linux XP2 RVA 0x2ba18e0
OStream& operator<<(OStream& stream, const GameCore::Player::RandomPromotionSelection& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1920
IStream& operator>>(IStream& stream, GameCore::Player::RandomPromotionSelection& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1960
OStream& operator<<(OStream& stream, const GameCore::Player::ProposedPromotion& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19a0
IStream& operator>>(IStream& stream, GameCore::Player::ProposedPromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19e0
OStream& operator<<(OStream& stream, const GameCore::Player::BasePromotion& value) {
    stream << CurrentVersion;
    stream << value.m_eUnit;
    stream << value.m_ePromotion;
    stream << value.m_iCount;
    return stream;
}

// Linux XP2 RVA 0x2ba1a30
IStream& operator>>(IStream& stream, GameCore::Player::BasePromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnit;
    stream >> value.m_ePromotion;
    stream >> value.m_iCount;
    return stream;
}

// Linux XP2 RVA 0x2ba1a80
OStream& operator<<(OStream& stream, const GameCore::Player::Units& value) {
    stream << CurrentVersion;
    stream << value.m_kUnits;
    WriteIndexHashArray(stream, value.m_aCurrentUnitCost.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_axUnitProductionMultiplier.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraUnitCopy.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiEnableWallAttackWholeGamePromotionClass.get().data(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    WriteIndexHashArray(stream, value.m_bUnitBuildDisabled.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_bNoSettlingCities;
    stream << value.m_bNoForeignHeal;
    stream << value.m_bNoNeutralHeal;
    Serialization::operator<<(stream, value.m_aiAddOnDistrictFounding.get());

    const int iFreePassSize = static_cast<int>(value.m_aUnitFreePass.get().size());
    stream << iFreePassSize;
    for (const GameCore::UnitTypes& unitType : value.m_aUnitFreePass.get()) {
        WriteIndexToHash(stream, static_cast<uint>(unitType),
                         GameCore::Definitions::GetUnitDefinitions());
    }

    stream << value.m_aUnitEmbarkationPass;
    stream << value.m_iExtraBuildCharges;
    WriteIndexHashArray(stream, value.m_aiExtraBuildCharges.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_iExtraSpreadCharges;
    stream << value.m_iEmbarkedMovementModifier;
    stream << value.m_iUpgradeMilitaryFormationOnCityConquestCount;
    stream << value.m_PromotionSelections;
    stream << value.m_ProposedPromotions;
    stream << value.m_BasePromotions;
    stream << value.m_kUnlimitedPromotionChoiceUnitTypes;

    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandCorpsUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandArmyUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalCorpsUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalArmyUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandCorpsUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandArmyUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalCorpsUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalArmyUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());

    stream << value.m_uiPeakUnits;
    stream << value.m_iLandCorpsModifiedStrength;
    stream << value.m_iLandArmyModifiedStrength;
    stream << value.m_iNavalCorpsModifiedStrength;
    stream << value.m_iNavalArmyModifiedStrength;
    stream << value.m_iEnableWallAttackWholeGame;
    stream << value.m_iRockBandAlbumSalesModifier;
    stream << value.m_eBannedProductionYield;
    stream << value.m_eFavoredProductionYield;
    stream << value.m_xFavoredProductionModifier;
    stream << value.m_xUpgradeCostModifier;
    WriteIndexHashArray(stream, &value.m_aiCurrentUnitResourceCost.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_aiUnitFuelDemands.get().front(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2ba1e60
IStream& operator>>(IStream& stream, GameCore::Player::Units& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_kUnits;

    ReadIndexHashArray(stream, value.m_aCurrentUnitCost.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, value.m_axUnitProductionMultiplier.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, value.m_aiExtraUnitCopy.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());

    if (iVersion <= 18) {
        ReadVersioned(stream, value.m_aiEnableWallAttackWholeGamePromotionClass,
                      iVersion, 16, value.m_aiEnableWallAttackWholeGamePromotionClass);
    } else {
        ReadIndexHashArrayVersioned(stream,
                                    value.m_aiEnableWallAttackWholeGamePromotionClass.edit().data(),
                                    GameCore::Definitions::GetUnitPromotionClassDefinitions(),
                                    iVersion, 19, 0);
    }
    ReadIndexHashArrayVersioned(stream, value.m_bUnitBuildDisabled.edit().data(),
                                GameCore::Definitions::GetUnitDefinitions(), iVersion, 10, false);
    ReadVersioned(stream, value.m_bNoSettlingCities, iVersion, 10, false);
    ReadVersioned(stream, value.m_bNoForeignHeal, iVersion, 11, false);
    ReadVersioned(stream, value.m_bNoNeutralHeal, iVersion, 11, false);

    if (iVersion >= 7) {
        stream >> value.m_aiAddOnDistrictFounding;
    } else {
        const auto& units = GameCore::Definitions::GetUnitDefinitions();
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > dummyVector;
        dummyVector.resize(units.GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, dummyVector.data(),
                                    GameCore::Definitions::GetUnitDefinitions(),
                                    iVersion, 5, 0);
    }

    if (iVersion == 3) {
        int iFreePassSize;
        stream >> iFreePassSize;
        value.m_aUnitFreePass.edit().resize(iFreePassSize);
        ReadArray(stream, &value.m_aUnitFreePass.edit().front(), iFreePassSize);
    } else if (iVersion >= 4) {
        int iFreePassSize;
        stream >> iFreePassSize;
        value.m_aUnitFreePass.edit().resize(iFreePassSize);
        for (int i = 0; i < iFreePassSize; ++i) {
            value.m_aUnitFreePass.edit()[i] = static_cast<GameCore::UnitTypes>(
                ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
        }
    }

    ReadVersioned(stream, value.m_aUnitEmbarkationPass.edit(), iVersion, 22,
                  value.m_aUnitEmbarkationPass.get());
    stream >> value.m_iExtraBuildCharges;
    if (iVersion >= 21) {
        ReadIndexHashArray(stream, value.m_aiExtraBuildCharges.edit().data(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else if (value.m_iExtraBuildCharges.get() > 0) {
        const uint UNIT_BUILDER_HASH = 0x11d57532;
        const GameCore::UnitTypes eBuilderTypeIndex = GameCore::Types::GetIndex(
            static_cast<GameCore::UnitTypes>(UNIT_BUILDER_HASH));
        if (eBuilderTypeIndex != static_cast<GameCore::UnitTypes>(-1)) {
            value.ChangeExtraBuildCharges(eBuilderTypeIndex, value.m_iExtraBuildCharges.get());
        }
    }

    stream >> value.m_iExtraSpreadCharges;
    ReadVersioned(stream, value.m_iEmbarkedMovementModifier, iVersion, 6, 0);
    ReadVersioned(stream, value.m_iUpgradeMilitaryFormationOnCityConquestCount,
                  iVersion, 12, 0);
    stream >> value.m_PromotionSelections;
    stream >> value.m_ProposedPromotions;
    ReadVersioned(stream, value.m_BasePromotions, iVersion, 20, value.m_BasePromotions);

    if (iVersion >= 2) {
        stream >> value.m_kUnlimitedPromotionChoiceUnitTypes;
    }
    if (iVersion <= 3) {
        ReadVersioned(stream, value.m_eLandCorpsUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eLandArmyUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eNavalCorpsUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eNavalArmyUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eLandCorpsUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eLandArmyUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eNavalCorpsUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eNavalArmyUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
    }

    value.m_eLandCorpsUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandArmyUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalCorpsUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalArmyUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandCorpsUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandArmyUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalCorpsUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalArmyUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));

    ReadVersioned(stream, value.m_uiPeakUnits, iVersion, 9, value.m_kUnits.Size());
    if (iVersion >= 8) {
        stream >> value.m_iLandCorpsModifiedStrength;
        stream >> value.m_iLandArmyModifiedStrength;
        stream >> value.m_iNavalCorpsModifiedStrength;
        stream >> value.m_iNavalArmyModifiedStrength;
    }
    ReadVersioned(stream, value.m_iEnableWallAttackWholeGame, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iRockBandAlbumSalesModifier, iVersion, 18, 0);
    ReadVersioned(stream, value.m_eBannedProductionYield, iVersion, 15,
                  static_cast<GameCore::YieldTypes>(-1));
    ReadVersioned(stream, value.m_eFavoredProductionYield, iVersion, 15,
                  static_cast<GameCore::YieldTypes>(-1));
    ReadVersioned(stream, value.m_xFavoredProductionModifier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_xUpgradeCostModifier, iVersion, 17, 0);

    if (iVersion >= 14) {
        ReadIndexHashArray(stream, value.m_aiCurrentUnitResourceCost.edit().data(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else {
        const auto& definitions = GameCore::Definitions::GetUnitDefinitions();
        for (const auto& unitDef : definitions) {
            if (unitDef->GetStrategicResource()) {
                const auto* pUnitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(
                    unitDef->GetTypeHash());
                if (pUnitXP2) {
                    const int iBaseCost = pUnitXP2->GetResourceCost();
                    const int iResourceCost =
                        GameCore::Rules::Economic::Get().AdjustForGameSpeed(iBaseCost);
                    value.m_aiCurrentUnitResourceCost.edit()[unitDef->GetCollectionIndex()] =
                        iResourceCost;
                }
            }
        }
    }
    ReadIndexHashArrayVersioned(stream, value.m_aiUnitFuelDemands.edit().data(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 18, 0);
    value.SetCanEverTrain();

    auto it = value.m_kUnits.begin();
    while (it != value.m_kUnits.end()) {
        const auto* definition = it->GetDefinition();
        if (definition) {
            it++;
        } else {
            it = value.m_kUnits.Remove(it);
        }
    }
    return stream;
}

} // namespace Serialization

namespace Platform { int strcmp(const char*, const char*); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba2f90
Units::Units()
    : m_syncArchive(*this, AutoVariableString("Player::Units"), AutoVariable::GetSyncManager()),
      m_pkParent(),
      m_kUnits(),
      m_uiPeakUnits(0),
      m_kUnlimitedPromotionChoiceUnitTypes(AutoVariableString("m_kUnlimitedPromotionChoiceUnitTypes"), m_syncArchive),
      m_unitBuildMap(AutoVariableString("m_unitBuildMap"), m_syncArchive),
      m_bNoSettlingCities(AutoVariableString("m_bNoSettlingCities"), m_syncArchive),
      m_bNoForeignHeal(AutoVariableString("m_bNoForeignHeal"), m_syncArchive),
      m_bNoNeutralHeal(AutoVariableString("m_bNoNeutralHeal"), m_syncArchive),
      m_bUnitBuildDisabled(AutoVariableString("m_bUnitBuildDisabled"), m_syncArchive),
      m_aCurrentUnitCost(AutoVariableString("m_aCurrentUnitCost"), m_syncArchive),
      m_aiCurrentUnitResourceCost(AutoVariableString("m_aiCurrentUnitResourceCost"), m_syncArchive),
      m_axUnitProductionMultiplier(AutoVariableString("m_axUnitProductionMultiplier"), m_syncArchive),
      m_aiExtraUnitCopy(AutoVariableString("m_aiExtraUnitCopy"), m_syncArchive),
      m_aiEnableWallAttackWholeGamePromotionClass(
          AutoVariableString("m_aiEnableWallAttackWholeGamePromotionClass"), m_syncArchive),
      m_aUnitFreePass(AutoVariableString("m_aUnitFreePass"), m_syncArchive),
      m_aUnitEmbarkationPass(AutoVariableString("m_aUnitEmbarkationPass"), m_syncArchive),
      m_aiAddOnDistrictFounding(AutoVariableString("m_aiAddOnDistrictFounding"), m_syncArchive),
      m_iExtraBuildCharges(AutoVariableString("m_iExtraBuildCharges"), m_syncArchive, 0, false),
      m_aiExtraBuildCharges(AutoVariableString("m_aiExtraBuildCharges"), m_syncArchive),
      m_iExtraSpreadCharges(AutoVariableString("m_iExtraSpreadCharges"), m_syncArchive, 0, false),
      m_iEmbarkedMovementModifier(AutoVariableString("m_iEmbarkedMovementModifier"), m_syncArchive, 0, false),
      m_iUpgradeMilitaryFormationOnCityConquestCount(
          AutoVariableString("m_iUpgradeMilitaryFormationOnCityConquestCount"), m_syncArchive, 0, false),
      m_PromotionSelections(AutoVariableString("m_PromotionSelections"), m_syncArchive),
      m_ProposedPromotions(AutoVariableString("m_ProposedPromotions"), m_syncArchive),
      m_BasePromotions(AutoVariableString("m_BasePromotions"), m_syncArchive),
      m_eLandCorpsUnlockCivic(AutoVariableString("m_eLandCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandArmyUnlockCivic(AutoVariableString("m_eLandArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalCorpsUnlockCivic(AutoVariableString("m_eNavalCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalArmyUnlockCivic(AutoVariableString("m_eNavalArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandCorpsUnlockTech(AutoVariableString("m_eLandCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eLandArmyUnlockTech(AutoVariableString("m_eLandArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalCorpsUnlockTech(AutoVariableString("m_eNavalCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalArmyUnlockTech(AutoVariableString("m_eNavalArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_iLandCorpsModifiedStrength(AutoVariableString("m_iLandCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iLandArmyModifiedStrength(AutoVariableString("m_iLandArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalCorpsModifiedStrength(AutoVariableString("m_iNavalCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalArmyModifiedStrength(AutoVariableString("m_iNavalArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iEnableWallAttackWholeGame(AutoVariableString("m_iEnableWallAttackWholeGame"), m_syncArchive, 0, false),
      m_iRockBandAlbumSalesModifier(AutoVariableString("m_iRockBandAlbumSalesModifier"), m_syncArchive, 0, false),
      m_eBannedProductionYield(AutoVariableString("m_eBannedProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_eFavoredProductionYield(AutoVariableString("m_eFavoredProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_xFavoredProductionModifier(AutoVariableString("m_xFavoredProductionModifier"), m_syncArchive, FixedPoint(0), false),
      m_xUpgradeCostModifier(AutoVariableString("m_xUpgradeCostModifier"), m_syncArchive, FixedPoint(0), false),
      m_aiUnitFuelDemands(AutoVariableString("m_aiUnitFuelDemands"), m_syncArchive) {}

// Linux XP2 RVA 0x2ba40d0
Units::~Units() {
    Uninitialize();
}

// Linux XP2 RVA 0x2ba4620
void Units::Reset() {
    m_kUnits.Clear();
    SetCanEverTrain();

    const auto& units = Definitions::GetUnitDefinitions();
    const auto& unitPromotions = Definitions::GetUnitPromotionDefinitions();
    const auto& unitCommands = Definitions::GetUnitCommandDefinitions();
    const auto& promotionClasses = Definitions::GetUnitPromotionClassDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_bUnitBuildDisabled.edit().clear();
    m_bUnitBuildDisabled.edit().resize(units.GetCount(), false);
    m_bNoSettlingCities = false;
    m_bNoForeignHeal = false;
    m_bNoNeutralHeal = false;
    m_kUnlimitedPromotionChoiceUnitTypes.edit().clear();

    m_aCurrentUnitCost.edit().clear();
    m_aCurrentUnitCost.edit().resize(units.GetCount(), 0);
    m_aiCurrentUnitResourceCost.edit().clear();
    m_aiCurrentUnitResourceCost.edit().resize(units.GetCount(), 0);
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);
    m_axUnitProductionMultiplier.edit().resize(units.GetCount(), FixedPoint(1));
    m_aiExtraUnitCopy.edit().resize(units.GetCount(), 0);
    m_aiExtraBuildCharges.edit().resize(units.GetCount(), 0);

    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().resize(promotionClasses.GetCount(), 0);
    m_aUnitFreePass.edit().clear();
    m_aiAddOnDistrictFounding.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_BasePromotions.edit().clear();

    m_iExtraBuildCharges = 0;
    m_iExtraSpreadCharges = 0;
    m_iEmbarkedMovementModifier = 0;
    m_iUpgradeMilitaryFormationOnCityConquestCount = 0;
    m_uiPeakUnits = 0;

    const auto* corpsCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_CORPS"));
    if (corpsCommand) {
        if (const auto* civic = corpsCommand->GetPrereqCivicReference()) {
            m_eLandCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = corpsCommand->GetPrereqTechReference()) {
            m_eLandCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }
    const auto* armyCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_ARMY"));
    if (armyCommand) {
        if (const auto* civic = armyCommand->GetPrereqCivicReference()) {
            m_eLandArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = armyCommand->GetPrereqTechReference()) {
            m_eLandArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }

    m_iLandCorpsModifiedStrength = 0;
    m_iNavalCorpsModifiedStrength = 0;
    m_iLandArmyModifiedStrength = 0;
    m_iNavalArmyModifiedStrength = 0;
    m_iEnableWallAttackWholeGame = 0;
    m_eBannedProductionYield = YieldTypes(-1);
    m_eFavoredProductionYield = YieldTypes(-1);
    m_xFavoredProductionModifier = FixedPoint(0);
    m_xUpgradeCostModifier = FixedPoint(0);

    for (auto* const& unit : units) {
        UnitTypes index = static_cast<UnitTypes>(unit->GetCollectionIndex());

        FixedPoint startingCostMultiplier(1);
        const auto* configuration = Context::Globals::GetConfiguration();
        const EraTypes startEra = Types::GetIndex(configuration->GetStartEra());
        if (startEra != EraTypes::NO_ERA) {
            FixedPoint productionRate(
                GameCore::Player::Initializer::GetProductionRate(*configuration));
            startingCostMultiplier = (FixedPoint(100) - productionRate) / FixedPoint(100);
        }
        int cost = Rules::Economic::Get().AdjustForGameSpeed(unit->GetCost());
        m_aCurrentUnitCost.edit()[static_cast<int>(index)] = (FixedPoint(cost) * startingCostMultiplier).AsInt();

        if (unit->GetNumRandomChoices() > 0) {
            for (auto* const& it : unitPromotions) {
                if (std::strcmp(it->GetPromotionClass(), unit->GetPromotionClass()) == 0) {
                    RandomPromotionSelection selection;
                    selection.m_ePromotion = UnitPromotionTypes(it->GetCollectionIndex());
                    selection.m_iTimesSelected = 0;
                    m_PromotionSelections.edit().push_back(selection);
                }
            }
        }
    }
    InitializeResourceCosts();
}

// Linux XP2 RVA 0x2ba4e90
void Units::Initialize(GameCore::Player::Instance* pkParent) {
    m_pkParent = pkParent;
    if (pkParent->IsParticipant()) {
        ComponentID componentID(m_pkParent->GetID(), 0, ComponentID::PLAYER_UNITS);
        m_syncArchive.SetID(componentID.GetBits());
    } else {
        m_syncArchive.SetID(static_cast<uint>(-1));
    }
    Reset();
}

// Linux XP2 RVA 0x2ba4510
void Units::Uninitialize() {
    m_syncArchive.SetID(static_cast<uint>(-1));
    m_kUnits.Clear();
    m_aCurrentUnitCost.edit().clear();
    m_axUnitProductionMultiplier.edit().clear();
    m_aiExtraUnitCopy.edit().clear();
    m_aiExtraBuildCharges.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().clear();
    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiCurrentUnitResourceCost.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_aiUnitFuelDemands.edit().clear();
    m_BasePromotions.edit().clear();
}

// Linux XP2 RVA 0x2ba4f30
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters) {
    const auto* const unitReference =
        Definitions::GetUnitDefinitions().Find(parameters.m_eUnitTypeHash);
    if (!unitReference) return nullptr;

    Unit::Instance* unit = nullptr;
    IDType id = IDType(-1);
    if (parameters.m_uiID == IDType(-1)) {
        id = m_kUnits.Add(&unit);
    } else {
        if (!m_kUnits.Find(parameters.m_uiID)) {
            unit = m_kUnits.AddAt(parameters.m_uiID);
            id = parameters.m_uiID;
        }
    }

    if (unit) {
        PlayerTypes owner = m_pkParent->GetID();
        unit->m_id = id;
        unit->m_eOwner = owner;
        unit->m_eOriginalOwner = owner;
        unit->m_syncArchive.SetID(unit->GetComponentID().GetBits());

        if (!unit->Initialize(parameters, m_pkParent->IsScratch())) {
            m_kUnits.Remove(id);
            unit = nullptr;
        }
        if (unit) {
            m_uiPeakUnits = Platform::Max(m_uiPeakUnits, m_kUnits.Size());

            if (parameters.m_uiFormationID != static_cast<uint>(-1)) {
                auto* formation = m_pkParent->GetFormations().Find(parameters.m_uiFormationID);
                if (formation) formation->AddUnit(unit->GetID());
            }
            if (!unit->m_pkFormation) m_pkParent->EditFormations().Create(unit->GetID());
            if (unit->EditFormation()) unit->EditFormation()->RestoreMovement();

            if (!parameters.m_bDoNotName) {
                const auto& units = Definitions::GetUnitDefinitions();
                if ((units.At(static_cast<uint>(unit->GetType()))->IsSpy() ||
                     units.At(static_cast<uint>(unit->GetType()))->IsExtractsArtifacts()) &&
                    !m_pkParent->IsScratch()) {
                    auto random = fastdelegate::MakeDelegate(
                        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                    unit->EditExperience().SetVeteranName(Unit::Experience::NameString(
                        m_pkParent->EditNameManager().GetNextCitizenName(
                            &random, static_cast<DiplomaticSourceTypes>(0))));
                }
            }
        }
    }

    auto* game = Context::Globals::GetGame();
    auto& createdSignal = game->GetSignals().OnUnitCreated;
    const auto* city = City::CManager::GetCity(parameters.m_CityID);
    createdSignal.Dispatch(unit, city);
    m_pkParent->GetSignals().OnUnitCreated.Dispatch(unit);
    return unit;
}

// Linux XP2 RVA 0x2ba52c0
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              const Unit::Placement::Parameters& placement) {
    auto* unit = Create(parameters);
    if (!unit) return nullptr;
    if (Unit::Placement::Set(unit, placement.m_kWhere, 1, 0)) return unit;
    Destroy(unit);
    return nullptr;
}

// Linux XP2 RVA 0x2ba5450
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              int iX, int iY, const Unit::Placement::Parameters*) {
    auto* unit = Create(parameters);
    if (unit && !Unit::Placement::Set(unit, iX, iY, 1, 0)) {
        Destroy(unit);
        unit = nullptr;
    }
    return unit;
}

// Linux XP2 RVA 0x2ba54a0
Unit::Instance * Units::CreateAt(IDType listID) {
    return m_kUnits.AddAt(listID);
}

// Linux XP2 RVA 0x2ba5310
void Units::Destroy(Unit::Instance* unit) {
    if (!unit) return;

    if (!unit->IsDelayedDeath()) {
        unit->m_bDelayedDeath = true;
        Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);
    }

    const IDType unitID = unit->GetID();
    Unit::Placement::Remove(unit);
    auto* formation = unit->EditFormation();
    if (formation) {
        formation->RemoveUnit(unitID);
        if (formation->GetUnitCount() == 0) {
            m_pkParent->EditFormations().Destroy(formation);
        }
    }

    if (m_pkParent->IsHuman()) {
        auto* notification = static_cast<Reporting::Notification::PromoteUnit*>(
            Reporting::Notification::Manager::Edit().FindType(
                Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE, unit->GetOwner()));
        if (notification) {
            UnitID componentID = unit->GetComponentID();
            notification->RemovePromotableUnit(componentID);
        }
    }
    m_kUnits.Remove(unitID);
}

// Linux XP2 RVA 0x2ba54b0
void Units::DelayedDestroy(Unit::Instance* unit) {
    if (!unit || unit->m_bDelayedDeath.get()) return;

    unit->m_bDelayedDeath = true;
    Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);

    auto* formation = unit->EditFormation();
    if (formation && formation->GetUnitCount() > 1) {
        formation->RemoveUnit(unit->GetID());
        m_pkParent->EditFormations().Create(unit->GetID());
    }
    (void)unit->GetID();
    Unit::Placement::Remove(unit);
}

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

// Linux XP2 RVA 0x2ba5590
Unit::Instance* Units::Find(UnitTypes type) const {
    auto it = std::find_if(m_kUnits.Begin(), m_kUnits.End(), [&type](const Unit::Instance& unit) {
        return unit.GetType() == type;
    });
    if (it != m_kUnits.End()) return const_cast<Unit::Instance*>(&*it);
    return nullptr;
}

// Linux XP2 RVA 0x2ba5680
int Units::GetNumUnitsOfType(UnitTypes eUnit) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnit) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba5720
int Units::GetNumUnitsOfPromotionClass(const char* promotionClass) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const char* unitPromotionClass = it->GetDefinition()->GetPromotionClass();
        if (!it->IsDelayedDeath() && unitPromotionClass &&
            Platform::strcmp(unitPromotionClass, promotionClass) == 0) {
            const MilitaryFormationTypes formationType = it->GetMilitaryFormation();
            if (formationType == MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                count += 3;
            else if (formationType == MilitaryFormationTypes::CORPS_MILITARY_FORMATION)
                count += 2;
            else
                ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2ba5830
bool Units::FindFreePass(UnitTypes eUnit) const {
    for (auto it = m_aUnitFreePass.get().begin(); it != m_aUnitFreePass.get().end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5890
void Units::RemoveFreePass(UnitTypes eUnit) {
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0> > remaining;
    auto it = m_aUnitFreePass.get().begin();
    for (; it != m_aUnitFreePass.get().end(); ++it) {
        const UnitTypes currentUnit = *it;
        if (currentUnit != eUnit) remaining.push_back(currentUnit);
    }
    m_aUnitFreePass.edit() = remaining;
    SetCanEverTrain();
}

// Linux XP2 RVA 0x2ba5960
int Units::GetCost(UnitTypes eUnit) const {
#ifdef _MSC_VER
    // The 2024 build rejects units outside the cost table.
    const auto& costs = m_aCurrentUnitCost.get();
    if (static_cast<uint>(eUnit) < costs.size()) return costs[static_cast<int>(eUnit)];
    return 0;
#else
    return m_aCurrentUnitCost.get()[static_cast<int>(eUnit)];
#endif
}

// Linux XP2 RVA 0x2ba5980
int Units::RecomputeCost(UnitTypes eUnit) {
    const auto& units = Definitions::GetUnitDefinitions();
    const Definition::UnitReference kUnitInfo = units.At(static_cast<uint>(eUnit));
#ifdef _MSC_VER
    // The 2024 game checks for a missing unit first.
    if (!kUnitInfo) return 0;
#endif
    CostProgressionModels eModel = Definition::Utility::NameToCostProgressionModel(
        kUnitInfo->GetCostProgressionModelHash());
#ifdef _MSC_VER
    int iBaseCost = kUnitInfo->GetCost();
#else
    int iBaseCost = units.At(static_cast<uint>(eUnit))->GetCost();
#endif
    int iUpdatedCost = iBaseCost;
    int iParam1 = kUnitInfo->GetCostProgressionParam1();

    if (eModel != CostProgressionModels::NO_COST_PROGRESSION) {
        switch (eModel) {
        case CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
        case CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
            int iData1 = m_pkParent->GetStats().GetNumUnitsConstructed(eUnit);
            iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
                eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
            break;
        }
        case CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES: {
            int iData1 = m_pkParent->GetStats().GetNumUnitsOfType(
                eUnit, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
            iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
                eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
            break;
        }
        case CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
            int iData1 = std::max(m_pkParent->GetTechs().GetPercentCompleteAllTechs(),
                                  m_pkParent->GetCulture().GetPercentCompleteAllCivics());
            iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
                eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
            break;
        }
        }
    }

    iUpdatedCost = Rules::Economic::Get().AdjustForGameSpeed(iUpdatedCost);
    m_aCurrentUnitCost.edit()[static_cast<std::uint64_t>(eUnit)] = iUpdatedCost;
    return iUpdatedCost;
}

// Linux XP2 RVA 0x2ba5b10
int Units::GetResourceCost(UnitTypes eUnit, MilitaryFormationTypes eMilitaryFormation) const {
    const int index = static_cast<int>(eUnit);
#ifdef _MSC_VER
    // The 2024 game checks the unit index first.
    if (static_cast<uint>(index) < m_aiCurrentUnitResourceCost.get().size())
#endif
    {
        int cost = m_aiCurrentUnitResourceCost.get()[index];
        if (Definitions::GetUnitDefinitions().At(index)) {
            if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) cost *= 2;
            else if (eMilitaryFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) cost *= 3;
        }
        return cost;
    }
#ifdef _MSC_VER
    return 0;
#endif
}

// Linux XP2 RVA 0x2ba5b60
int Units::RecomputeResourceCost(UnitTypes eUnit) {
    const int index = static_cast<int>(eUnit);
    int resourceCost = 0;
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(index));
#ifdef _MSC_VER
    if (!unit) return 0;
#endif
    if (unit->GetStrategicResource()) {
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
        if (xp2) {
            const int baseCost = xp2->GetResourceCost();
            resourceCost = Rules::Economic::Get().AdjustForGameSpeed(baseCost);
            if (baseCost > 0 && resourceCost < 1) resourceCost = 1;
        }
    }
    m_aiCurrentUnitResourceCost.edit()[static_cast<std::uint64_t>(index)] = resourceCost;
    return resourceCost;
}

// Linux XP2 RVA 0x2ba5c00
void Units::RecomputeAllCosts() {
    for (const auto& unit : Definitions::GetUnitDefinitions()) {
        RecomputeCost(UnitTypes(unit->GetCollectionIndex()));
        RecomputeResourceCost(UnitTypes(unit->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2ba5c70
bool Units::CanEmbark(UnitTypes eUnit) const {
    if (m_pkParent->IsBarbarian()) return false;
    if (Context::Globals::GetParameters()->UNLOCK_EMBARKATION()) return true;
    if (HasEmbarkUnitPass(eUnit)) return true;

    const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    if (pkUnitDefinition) {
        const auto & kTechs = Definitions::GetTechnologyDefinitions();
        for (auto it = kTechs.begin(); it != kTechs.end(); ++it) {
            if (m_pkParent->GetTechs().HasTech(TechTypes((*it)->GetCollectionIndex()))) {
                if ((*it)->IsEmbarkAll()) {
                    return true;
                }
                if ((*it)->GetEmbarkUnitType() && std::strcmp((*it)->GetEmbarkUnitType(), pkUnitDefinition->GetUnitType()) == 0) {
                    return true;
                }
            }
        }

        const auto & kCivics = Definitions::GetCivicDefinitions();
        for (auto it = kCivics.begin(); it != kCivics.end(); ++it) {
            if (m_pkParent->GetCulture().HasCivic(CivicTypes((*it)->GetCollectionIndex()))) {
                if ((*it)->IsEmbarkAll()) {
                    return true;
                }
                if ((*it)->GetEmbarkUnitType() && std::strcmp((*it)->GetEmbarkUnitType(), pkUnitDefinition->GetUnitType()) == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2ba5e90
void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}

// Linux XP2 RVA 0x2ba5ec0
void Units::RemoveEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return;
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto unit : m_aUnitEmbarkationPass.get()) {
        if (!removed && unit == eUnit) removed = true;
        else kept.push_back(unit);
    }
    m_aUnitEmbarkationPass.edit() = kept;
}

// Linux XP2 RVA 0x2ba5e40
bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5fa0
void Units::SetBannedProductionYield(YieldTypes eNewYield) {
    m_eBannedProductionYield = eNewYield;
    if (m_eBannedProductionYield == YieldTypes::OLD_YIELD_PRODUCTION) {
        auto& cities = m_pkParent->EditCities();
        auto it = cities.begin();
        auto end = cities.end();
        for (; it != end; ++it) {
            auto& city = *it;
            const UnitTypes unit = city.GetBuildQueue().GetCurrentProductionUnit();
            if (unit != UnitTypes(-1)) {
                const auto* definition = Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(unit));
                if (Definition::Utility::NameToFormationClassType(
                        definition->GetFormationClassHash()) != FormationClassTypes(2)) {
                    city.EditBuildQueue().PopFront();
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba60b0
void Units::ChangeExtraUnitCopyTag(std::string sTag, int iChange) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (auto it = units.begin(); it != units.end(); ++it) {
        const uint unitHash = (*it)->GetTypeHash();
        const int unitIndex = static_cast<int>((*it)->GetCollectionIndex());
        if (Context::Globals::GetTags()->HasTag(unitHash, sTag)) {
            m_aiExtraUnitCopy.edit()[unitIndex] += iChange;
        }
    }
}

// Linux XP2 RVA 0x2ba6160
int Units::GetNumUnitsFromCity(UnitTypes eUnitType, IDType cityID) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnitType && cityID == it->GetArchaeology().GetHomeCityID()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba6230
void Units::AddUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (!UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        m_kUnlimitedPromotionChoiceUnitTypes.edit().push_back(eUnit);
    }
}

// Linux XP2 RVA 0x2ba62e0
void Units::RemoveUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
        types.edit().erase(eastl::remove(types.edit().begin(), types.edit().end(), eUnit),
                           types.edit().end());
    }
}

// Linux XP2 RVA 0x2ba6270
bool Units::UnitTypeReceievesUnlimitedPromotionChoices(UnitTypes eUnit) {
    auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
    auto found = eastl::find(types.edit().begin(), types.edit().end(), eUnit);
    return found != types.edit().end();
}

// Linux XP2 RVA 0x2ba6370
void Units::GenerateRandomPromotions(UnitTypes eUnit, IDType iUnitID) {
    const Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(Context::Globals::GetGame(),
                                             &Game::Instance::GetRandNum);
#ifdef _MSC_VER // 2024 Windows ignores unknown unit types
    const auto* const pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    if (!pUnitInfo) return;
#else
    const auto* const pUnitInfo = units.At(static_cast<uint>(eUnit));
#endif
    const int numChoices = pUnitInfo->GetNumRandomChoices();
    eastl::vector<UnitPromotionTypes, eastl::allocator> promotions;

    if (UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                promotions.push_back(selection.m_ePromotion);
            }
        }
    } else {
        Utilities::WeightedVector<RandomPromotionSelection, 20> weighted;
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                weighted.push_back(selection, 1);
            }
        }

        eastl::vector<RandomPromotionSelection, eastl::allocator> selected;
        while (weighted.size() != 0) {
            selected.push_back(weighted.RemoveAtRandom(&rndFcn, "Random Promotion"));
        }
        eastl::sort(selected.begin(), selected.end(),
                    [](RandomPromotionSelection a, RandomPromotionSelection b) {
                        return a.m_iTimesSelected < b.m_iTimesSelected;
                    });

        uint i = 0;
        while (promotions.size() < static_cast<uint>(numChoices) && i < selected.size()) {
            promotions.push_back(static_cast<UnitPromotionTypes>(selected[i].m_ePromotion));
            ++i;
        }
    }

    for (auto& promotion : promotions) {
        ProposedPromotion proposed;
        proposed.m_ePromotion = promotion;
        proposed.m_iUnitID = iUnitID;
        m_ProposedPromotions.edit().push_back(proposed);
    }
}

// Linux XP2 RVA 0x2ba6680
bool Units::IsProposedPromotion(IDType iUnitID, UnitPromotionTypes ePromotion) const {
    const auto& promotions = m_ProposedPromotions.get();
    const auto found = eastl::find_if(promotions.begin(), promotions.end(),
        [&ePromotion, &iUnitID](const ProposedPromotion& row) {
            return row.m_ePromotion == ePromotion && row.m_iUnitID == iUnitID;
        });
    return found != promotions.end();
}

// Linux XP2 RVA 0x2ba6730
void Units::SetPromotionSelected(IDType iUnitID, UnitPromotionTypes ePromotion,
                                 bool bClearProposals) {
    auto found = eastl::find_if(m_PromotionSelections.edit().begin(),
                                m_PromotionSelections.edit().end(),
                                [&ePromotion](const RandomPromotionSelection& selection) {
                                    return selection.m_ePromotion == ePromotion;
                                });
    if (found != m_PromotionSelections.edit().end()) ++found->m_iTimesSelected;

    if (bClearProposals) {
        eastl::vector<ProposedPromotion, eastl::allocator> proposals = m_ProposedPromotions.get();
        m_ProposedPromotions.edit().clear();
        for (const auto& proposal : proposals) {
            if (proposal.m_iUnitID != iUnitID) m_ProposedPromotions.edit().push_back(proposal);
        }
    }
}

// Linux XP2 RVA 0x2ba68a0
void Units::SwapProposedPromotionUnitID(IDType iOldID, IDType iNewID) {
    for (auto& row : m_ProposedPromotions.edit()) {
        if (row.m_iUnitID == iOldID) row.m_iUnitID = iNewID;
    }
}

// Linux XP2 RVA 0x2ba6900
bool Units::HasProposedPromotions(IDType iID) const {
    for (const auto& row : m_ProposedPromotions.get()) {
        if (row.m_iUnitID == iID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6950
CivicTypes Units::GetCorpsArmyUnlockCivic(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockCivic.get();
        return m_eLandArmyUnlockCivic.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockCivic.get();
    return m_eNavalArmyUnlockCivic.get();
}

// Linux XP2 RVA 0x2ba6990
void Units::SetCorpsArmyUnlockCivic(bool bLand, bool bCorps, CivicTypes eCivic) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockCivic = eCivic;
        else m_eLandArmyUnlockCivic = eCivic;
    } else if (bCorps) {
        m_eNavalCorpsUnlockCivic = eCivic;
    } else {
        m_eNavalArmyUnlockCivic = eCivic;
    }
}

// Linux XP2 RVA 0x2ba69d0
TechTypes Units::GetCorpsArmyUnlockTech(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockTech.get();
        return m_eLandArmyUnlockTech.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockTech.get();
    return m_eNavalArmyUnlockTech.get();
}

// Linux XP2 RVA 0x2ba6a10
void Units::SetCorpsArmyUnlockTech(bool bLand, bool bCorps, TechTypes eTech) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockTech = eTech;
        else m_eLandArmyUnlockTech = eTech;
    } else if (bCorps) {
        m_eNavalCorpsUnlockTech = eTech;
    } else {
        m_eNavalArmyUnlockTech = eTech;
    }
}

// Linux XP2 RVA 0x2ba6a50
void Units::SetModifiedArmyCorpsStrength(bool bLand, bool bCorps, int iAmount) {
    if (bLand) {
        if (bCorps) {
            m_iLandCorpsModifiedStrength += iAmount;
        } else {
            m_iLandArmyModifiedStrength += iAmount;
        }
    } else if (bCorps) {
        m_iNavalCorpsModifiedStrength += iAmount;
    } else {
        m_iNavalArmyModifiedStrength += iAmount;
    }
}

// Linux XP2 RVA 0x2ba6ab0
int Units::GetModifiedArmyCorpsStrength(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_iLandCorpsModifiedStrength.get();
        return m_iLandArmyModifiedStrength.get();
    }
    if (bCorps) return m_iNavalCorpsModifiedStrength.get();
    return m_iNavalArmyModifiedStrength.get();
}

// Linux XP2 RVA 0x2ba6af0
const UnitHashCountHashMap* Units::GetAddOnDistrictFounding(
    uint32 districtHash, uint32* foundDistrictHash) const {
    auto found = m_aiAddOnDistrictFounding.get().find(districtHash);
    if (found != m_aiAddOnDistrictFounding.get().end()) {
        if (foundDistrictHash) *foundDistrictHash = districtHash;
        return &found->second;
    }
    const auto& districtReplacements = Definitions::GetDistrictReplaceDefinitions();
    const auto* districtReplace = districtReplacements.Find(districtHash);
    if (districtReplace) {
        const uint baseDistrictHash = Utilities::MakeHash(districtReplace->GetReplacesDistrictType());
        found = m_aiAddOnDistrictFounding.get().find(baseDistrictHash);
        if (found != m_aiAddOnDistrictFounding.get().end()) {
            if (foundDistrictHash) *foundDistrictHash = baseDistrictHash;
            return &found->second;
        }
    }
    if (foundDistrictHash) *foundDistrictHash = static_cast<uint32>(-1);
    return nullptr;
}

// Linux XP2 RVA 0x2ba6bf0
void Units::ChangeAddOnDistrictFounding(uint32 districtHash, uint32 unitHash, int iDelta) {
    m_aiAddOnDistrictFounding.edit()[districtHash][unitHash] += iDelta;
}

// Linux XP2 RVA 0x2ba6c30
uint Units::GetNextExtractingArchaeologistID() const {
    RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator it;
    it = Begin();
    const Unit::Instance* unit = nullptr;
    for (; it != End(); it++) {
        const Unit::Instance& currentUnit = *it;
        if (currentUnit.GetArchaeology().IsChoosingArtifact()) {
            unit = &currentUnit;
            break;
        }
    }
    return unit ? unit->GetID() : static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2ba6d00
bool Units::ChangeBasePromotionCount(UnitTypes eUnit, UnitPromotionTypes ePromotion, int iDelta) {
    if (eUnit != UnitTypes(-1) && ePromotion != UnitPromotionTypes(-1)) {
        bool bPromotionFound = false;
        for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
            BasePromotion promotion = m_BasePromotions.edit()[i];
            if (promotion.m_eUnit == eUnit && promotion.m_ePromotion == ePromotion) {
                promotion.m_iCount += iDelta;
                bPromotionFound = true;
                if (promotion.m_iCount <= 0) {
                    m_BasePromotions.edit().erase(&promotion);
                    break;
                }
            }
        }
        if (!bPromotionFound && iDelta > 0) {
            BasePromotion promotionEntry;
            promotionEntry.m_eUnit = eUnit;
            promotionEntry.m_ePromotion = ePromotion;
            promotionEntry.m_iCount = iDelta;
            m_BasePromotions.edit().push_back(promotionEntry);
            bPromotionFound = true;
        }
        return bPromotionFound;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6e10
bool Units::AddRandomBasePromotion(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return false;
    const Definition::Unit* unitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(eUnit));
#ifdef _MSC_VER
    if (!unitDefinition) return false;
#endif
    const uint promotionClass = unitDefinition->GetPromotionClassHash();
    eastl::vector<UnitPromotionTypes, eastl::allocator> candidates;
    for (const auto* promotion : Definitions::GetUnitPromotionDefinitions()) {
        if (promotionClass == promotion->GetPromotionClassHash()) {
            if (!HasBasePromotion(eUnit, static_cast<UnitPromotionTypes>(
                    promotion->GetCollectionIndex()))) {
                candidates.push_back(static_cast<UnitPromotionTypes>(promotion->GetCollectionIndex()));
            }
        }
    }
    UnitPromotionTypes promotion = UnitPromotionTypes(-1);
    const int iNumPromotionsInClass = static_cast<int>(candidates.size());
    if (iNumPromotionsInClass > 0) {
        promotion = candidates[GameCore::Context::Globals::GetGame()->GetRandNum(
            static_cast<unsigned short>(iNumPromotionsInClass), "Random Base Promotion")];
    }
    const bool added = ChangeBasePromotionCount(eUnit, promotion, 1);
    if (added) AssignBasePromotionsToUnits();
    return added;
}

// Linux XP2 RVA 0x2ba6f70
bool Units::HasBasePromotion(UnitTypes eUnit, UnitPromotionTypes ePromotion) {
    for (auto row : m_BasePromotions.get()) {
        if (row.m_eUnit == eUnit && row.m_ePromotion == ePromotion) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba7120
eastl::vector<UnitPromotionTypes, eastl::allocator> Units::GetUnitBasePromotions(UnitTypes eUnit) {
    eastl::vector<UnitPromotionTypes, eastl::allocator> result;
    if (eUnit != UnitTypes(-1) &&
        Definitions::GetUnitDefinitions().GetCount() > static_cast<uint>(eUnit)) {
        for (const auto promotion : m_BasePromotions.get()) {
            if (promotion.m_eUnit == eUnit) result.push_back(promotion.m_ePromotion);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2ba6fd0
void Units::AssignBasePromotionsToUnits() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const auto type = it->GetType();
        for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
            const auto entry = m_BasePromotions.edit()[i];
            if (entry.m_eUnit == type && entry.m_iCount > 0 &&
                !it->GetExperience().HasPromotion(entry.m_ePromotion)) {
                it->EditExperience().SetPromotion(entry.m_ePromotion);
            }
        }
    }
}

// Linux XP2 RVA 0x2ba71d0
void Units::AssignBasePromotions(Unit::Instance* pkUnit) {
    if (!pkUnit) return;
    const auto type = pkUnit->GetType();
    for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
        const auto entry = m_BasePromotions.edit()[i];
        if (entry.m_eUnit == type && entry.m_iCount > 0 &&
            !pkUnit->GetExperience().HasPromotion(entry.m_ePromotion)) {
            pkUnit->EditExperience().SetPromotion(entry.m_ePromotion);
        }
    }
}

// Linux XP2 RVA 0x2ba7290
uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x2ba7360
void Units::DoTurnActivate() {
    Definitions::GetUnitDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);

    for (auto& unit : m_kUnits) {
        unit.m_bHiddenVisibilityForfeited = false;
        if (unit.GetIgnoreResourceMaintenance()) continue;

        const auto eUnit = unit.GetType();
        const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (!pUnitInfo) continue;
        const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
        if (!pUnitXP2Info) continue;
        const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
        if (!fuel) continue;

        const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
        if (strategic) {
            m_aiUnitFuelDemands.edit()[strategic->GetCollectionIndex()] +=
                pUnitXP2Info->GetResourceMaintenanceAmount();
        }
    }

    Reporting::Event::BeginBlock(0x1153df52);
    if (m_pkParent->IsMajor()) {
        auto& kPlayerResources = Context::Globals::EditPlayer(m_pkParent->GetID()).EditResources();
        for (uint i = 0; i < m_aiUnitFuelDemands.get().size(); ++i) {
            const int iFuelDemand = m_aiUnitFuelDemands.get()[i];
            if (iFuelDemand <= 0) continue;

            const ResourceTypes eFuelType = static_cast<ResourceTypes>(i);
            const int availableFuel = kPlayerResources.GetResourceAmount(
                eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (availableFuel < iFuelDemand) {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -availableFuel);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, availableFuel, ResourceUsageType::RESOURCE_USAGE_UNIT);

                const int iDeficit = iFuelDemand - availableFuel;
                const int iPercentDeficit = iDeficit * 100 / iFuelDemand;
                const FixedPoint xMaxReduction(
                    Context::Globals::GetParameters()->UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES());
                const FixedPoint xPercentDeficit(static_cast<float>(iPercentDeficit) * 0.01f);
                const FixedPoint xReduction = xPercentDeficit * xMaxReduction;

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(xReduction.AsInt());
                    if (Context::Globals::ObserverCanSeePlayer(unit.GetOwner())) {
                        const auto* resource = pUnitXP2Info->GetResourceReference();
                        if (resource) {
                            Localization::String szMessage = Localization::Lookup(
                                "LOC_WORLD_UNIT_LOW_FUEL_WARNING_FLOATER");
                            szMessage << Localization::Lookup(resource->GetName());
                            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6),
                                                   unit.GetComponentID(), unit.GetLocation(), szMessage);
                        }
                    }
                }
            } else {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iFuelDemand);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, iFuelDemand, ResourceUsageType::RESOURCE_USAGE_UNIT);

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(0);
                }
            }
        }
    }
    Reporting::Event::EndBlock(0x1153df52);
}

// Linux XP2 RVA 0x2ba79e0
void Units::DoEndTurn() {
    if (!m_kUnits.Size()) return;

    int waterDamageBase = Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE();
    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> destroyUnits;
    for (auto itr = m_kUnits.Begin(); itr != m_kUnits.End(); ++itr) {
        if ((*itr).IsDelayedDeath()) {
            destroyUnits.push_back(&*itr);
            continue;
        }
        if (m_pkParent->IsBarbarian()) continue;

        Unit::Instance* pUnit = Find(itr->GetID());
        const PlayerTypes eOwner = pUnit->GetOwner();
        const PlotCoord& kLocation = pUnit->GetLocation();
        const Map::Plot::Instance* pkPlot = Context::Globals::GetMap()->GetPlot(kLocation);
        if (pkPlot) {
            if (Game::Fallout::Manager::GetInstance().GetFalloutTurnsRemaining(pkPlot->GetIndex()) > 0) {
                const auto* delayedDamageVariant = pkPlot->GetDynamicProperties().FindVariant(0x170a779fu);
                if (!delayedDamageVariant || static_cast<int>(*delayedDamageVariant) <
                        Context::Globals::GetGame()->GetCurrentGameTurn()) {
                    int iContaminationDamage = Game::Fallout::Manager::GetInstance().GetFalloutDamage();
                    int iFalloutResistPercent = pUnit->GetCombatModifiers().GetWMDFalloutResistance();
                    if (iFalloutResistPercent > 0) {
                        const int reduction = (FixedPoint(static_cast<float>(iFalloutResistPercent) * 0.01f) *
                            FixedPoint(iContaminationDamage)).AsInt();
                        iContaminationDamage -= reduction;
                    }

                    Unit::Manager::Edit().ChangeDamage(pUnit, iContaminationDamage, PlayerTypes(-1));
                    if (pUnit->IsDead()) {
                        Reporting::Event::Send(0x705fc8ec,
                                               pUnit->GetComponentID(), static_cast<int>(pUnit->GetType()));
                        Reporting::Event::Send(0x754cbd1b, pUnit->GetComponentID());
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                        Localization::String szSummary =
                            Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_RADIATION_POISONING");
                        szSummary << Unit::CManager::GetTypeName(pUnit);
                        Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                      kLocation, szMessage, szSummary);
                    }
                    pUnit->SetEligibleToHeal(false);
                }
            }

            if (waterDamageBase != 0 && pkPlot->IsWater()) {
                int curWaterDamage = waterDamageBase;
                int waterDamageResistPercent = pUnit->GetCombatModifiers().GetWaterDamageResistance();
                if (waterDamageResistPercent > 0) {
                    const int reduction = (FixedPoint(static_cast<float>(waterDamageResistPercent) * 0.01f) *
                        FixedPoint(curWaterDamage)).AsInt();
                    curWaterDamage -= reduction;
                }

                Unit::Manager::Edit().ChangeDamage(pUnit, curWaterDamage, PlayerTypes(-1));
                if (pUnit->IsDead()) {
                    Reporting::Event::Send(0x754cbd1b, pUnit->GetComponentID());
                    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                    Localization::String szSummary =
                        Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_WATER_DAMAGE");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
            }
        }

        const Data::TypedVariant *const pkLifespanProp =
            pUnit->GetDynamicProperties().FindVariant(0xb16c65f9u);
        if (pkLifespanProp) {
            int iLifespanRemaining = static_cast<int>(*pkLifespanProp);
            if (iLifespanRemaining > 0) {
                --iLifespanRemaining;
                pUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iLifespanRemaining);
                Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pUnit, 0xb16c65f9u);
            }

            if (iLifespanRemaining <= 0) {
                Reporting::Event::Send(0x35c46e9e, pUnit->GetComponentID());
                Localization::String szMessage("");
                Localization::String szSummary("");
                if (pUnit->IsHero()) {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);

                    Data::TypedVariantVectorMap kVarMap;
                    kVarMap.SetVariant(0x53777b05u, kLocation.x);
                    kVarMap.SetVariant(0x4a6c4a44u, kLocation.y);
                    kVarMap.SetVariant(0x79677747u, static_cast<int>(pUnit->GetHero().GetClass()));
                    Reporting::Notification::Send(eOwner, 0xd1b78a2b,
                                                  szMessage, szSummary, kVarMap);
                } else {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
                Unit::Manager::Edit().Kill(pUnit, true, PlayerTypes(-1));
            }
        }

        {
            const auto* pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pUnit->GetPlot() &&
                (!pLastTile || static_cast<int>(*pLastTile) != pUnit->GetPlot()->GetIndex())) {
                Rules::Improvements::Get().UnitTakeMovementDamage(
                    pUnit, pUnit->GetPlot()->GetLocation());
            }
            pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pLastTile && pUnit->GetPlot() &&
                static_cast<int>(*pLastTile) == pUnit->GetPlot()->GetIndex()) {
                pUnit->SetEligibleToHeal(false);
            }
            pUnit->EditDynamicProperties().SetVariant(0xa281ca07u, -1);
        }

        if (pUnit->IsHero()) pUnit->EditHero().DoEndTurn();
        Unit::Manager::Edit().Heal(pUnit);

        UnitActivityTypes eActivityType = pUnit->GetActivityType();
        if (eActivityType == UnitActivityTypes::ACTIVITY_HOLD) {
            if (!pUnit->IsHuman() && pUnit->GetFortifyTurns()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        } else if (eActivityType == UnitActivityTypes::ACTIVITY_HEAL) {
            if (pUnit->IsHuman() && !pUnit->IsAutomated() && pUnit->GetDamage()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        }
    }

    for (auto unit : destroyUnits) Destroy(unit);
}

// Linux XP2 RVA 0x2ba8410
void Units::DoTechUpdates() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if ((*it).IsDelayedDeath()) continue;
        auto* unit = Find(it->GetID());
        if (!unit) continue;
        auto* formation = unit->EditFormation();
        if (formation) formation->UpdateTechUnlocks();
    }
}

// Linux XP2 RVA 0x2ba84f0
AutoVariableString Units::toString() const {
    AutoVariableString text;
    text += "m_unitBuildMap=";
    text << m_unitBuildMap;
    text += "m_bUnitBuildDisabled=";
    text << m_bUnitBuildDisabled;
    text += "m_bNoSettlingCities=";
    text << m_bNoSettlingCities;
    text += "m_bNoForeignHeal=";
    text << m_bNoForeignHeal;
    text += "m_bNoNeutralHeal=";
    text << m_bNoNeutralHeal;
    text += "m_aCurrentUnitCost=";
    text << m_aCurrentUnitCost;
    text += "m_axUnitProductionMultiplier=";
    text << m_axUnitProductionMultiplier;
    text += "m_aiExtraUnitCopy=";
    text << m_aiExtraUnitCopy;
    text += "m_aiEnableWallAttackWholeGamePromotionClass=";
    text << m_aiEnableWallAttackWholeGamePromotionClass;
    text += "m_aUnitFreePass=";
    text << m_aUnitFreePass;
    text += "m_aUnitEmbarkationPass=";
    text << m_aUnitEmbarkationPass;
    text += "m_aiAddOnDistrictFounding=";
    text << m_aiAddOnDistrictFounding;
    text += "m_aiExtraBuildCharges=";
    text << m_aiExtraBuildCharges;
    text += "m_aiExtraSpreadCharges=";
    text << m_iExtraSpreadCharges;
    return text;
}

// Linux XP2 RVA 0x2ba2a30
void Units::SetCanEverTrain() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_unitBuildMap.edit().clear();
    m_unitBuildMap.edit().resize(units.GetCount(), UnitTypes::NO_UNIT);

    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const CivilizationTypes eCivilization =
        configuration.GetPlayerConfiguration(static_cast<uint>(m_pkParent->GetID())).GetCivilizationTypeID();
    const auto& kCivs = Definitions::GetCivilizationDefinitions();
    const auto* civilization = kCivs.Find(static_cast<uint>(eCivilization));
    const CivilizationLevelTypes civilizationLevelType = m_pkParent->GetLevel();
    const auto& kCivLevels = Definitions::GetCivilizationLevelDefinitions();
    const auto* civilizationLevel = kCivLevels.Find(static_cast<uint>(civilizationLevelType));
    const LeaderTypes eLeader =
        configuration.GetPlayerConfiguration(static_cast<uint>(m_pkParent->GetID())).GetLeaderTypeID();
    const auto& kLeaders = Definitions::GetLeaderDefinitions();
    const auto* leader = kLeaders.Find(static_cast<uint>(eLeader));

    for (auto* const& unit : units) {
        if (FindFreePass(static_cast<UnitTypes>(unit->GetCollectionIndex()))) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = static_cast<UnitTypes>(unit->GetCollectionIndex());
            continue;
        }
        if (m_unitBuildMap.get()[unit->GetCollectionIndex()] != UnitTypes::NO_UNIT) continue;

        m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
            static_cast<UnitTypes>(unit->GetCollectionIndex());
        if (civilizationLevelType == CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE) {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x36816838u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
            }
        } else if (civilizationLevelType == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xcfccbbbeu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
            }
        } else if (civilizationLevelType == CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES) {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xa536e7ceu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
            }
        } else if (civilizationLevelType == CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV) {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x29fc499u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
            }
        }
        if (!unit->IsCanTrain()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
        } else if (unit->IsFoundCity() && civilizationLevel &&
            !civilizationLevel->IsCanFoundCities()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
        } else if (unit->GetTraitReference()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = UnitTypes::NO_UNIT;
            bool canBuild = m_pkParent->IsBarbarian() && unit->IsAllowBarbarians();
            if (!canBuild && civilization) {
                for (const auto& trait : civilization->GetTraitCollection()) {
                    if (trait == unit->GetTraitReference()) {
                        canBuild = true;
                        break;
                    }
                }
            }
            const auto* currentLeader = leader;
            while (!canBuild && currentLeader) {
                for (const auto& trait : currentLeader->GetTraitCollection()) {
                    if (trait == unit->GetTraitReference()) {
                        canBuild = true;
                        break;
                    }
                }
                currentLeader = currentLeader->GetInheritLeaderReference();
            }
            if (canBuild) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
                    static_cast<UnitTypes>(unit->GetCollectionIndex());

                const auto& replaces = unit->GetReplacesCollection();
                for (const auto& replacement : replaces) {
                    if (replacement) {
                        const auto* baseUnit = replacement->GetBaseUnitReference();
                        if (baseUnit) {
                            const uint baseUnitIndex = baseUnit->GetCollectionIndex();
                            const auto replacementType = static_cast<UnitTypes>(unit->GetCollectionIndex());
                            m_unitBuildMap.edit()[baseUnitIndex] = replacementType;
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba4dd0
void Units::InitializeResourceCosts() {
    const auto& units = Definitions::GetUnitDefinitions();
    auto it = units.begin();
    auto end = units.end();
    for (; it != end; ++it) {
        const int index = static_cast<int>((*it)->GetCollectionIndex());
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find((*it)->GetTypeHash());
        int resourceCost = 0;
        if (xp2) {
            resourceCost = xp2->GetResourceCost();
            resourceCost = Rules::Economic::Get().AdjustForGameSpeed(resourceCost);
        }
        m_aiCurrentUnitResourceCost.edit()[index] = resourceCost;
    }
}

// Linux XP2 RVA 0x2ba86d0
AutoVariableString RandomPromotionSelection::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iTimesSelected = %i", m_ePromotion, m_iTimesSelected);
    return text;
}

// Linux XP2 RVA 0x2ba8730
AutoVariableString ProposedPromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iUnitID = %i", m_ePromotion, m_iUnitID);
    return text;
}

// Linux XP2 RVA 0x2ba8790
AutoVariableString BasePromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eUnit = %i, m_ePromotion = %i, m_iCount = %i", m_eUnit, m_ePromotion, m_iCount);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba87f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ba8840
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ProposedPromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ba8890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BasePromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
