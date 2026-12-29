#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Associative.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/Units.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Units = 22;

// Linux XP2 RVA 0x2ba1a80
OStream& operator<<(OStream& stream, const GameCore::Player::Units& value) {
    stream << CurrentVersion_Player_Units;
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

    const auto& freePass = value.m_aUnitFreePass.get();
    const int freePassCount = static_cast<int>(freePass.size());
    stream << freePassCount;
    auto unit = freePass.begin();
    const auto end = freePass.end();
    for (; unit != end; ++unit) {
        WriteIndexToHash(stream, static_cast<uint>(*unit),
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

// Linux XP2 RVA 0x2ba18e0
OStream& operator<<(OStream& stream, const GameCore::Player::RandomPromotionSelection& value) {
    stream << CurrentVersion_Player_Units;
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
    stream << CurrentVersion_Player_Units;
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
    stream << CurrentVersion_Player_Units;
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

} // namespace Serialization
