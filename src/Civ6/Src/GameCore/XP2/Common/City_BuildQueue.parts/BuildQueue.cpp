#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "au/Serialization/GameCore/City/BuildQueue.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_BuildQueue = 16;

// Linux XP2 RVA 0x284c120
OStream& operator<<(OStream& stream, const GameCore::City::FeatureOverride& value) {
    stream << CurrentVersion_City_BuildQueue;
    stream << value.eDistrict;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c160
IStream& operator>>(IStream& stream, GameCore::City::FeatureOverride& value) {
    int version;
    stream >> version;
    stream >> value.eDistrict;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c1a0
OStream& operator<<(OStream& stream, const GameCore::City::DistrictBuildingProductionModifier& value) {
    stream << CurrentVersion_City_BuildQueue;
    stream << value.m_eDistrict;
    stream << value.m_iModifier;
    return stream;
}

// Linux XP2 RVA 0x284c1e0
IStream& operator>>(IStream& stream, GameCore::City::DistrictBuildingProductionModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_iModifier;
    return stream;
}

// Linux XP2 RVA 0x284c220
OStream& operator<<(OStream& stream, const GameCore::City::BuildQueue& value) {
    (void)GameCore::Definitions::GetUnitDefinitions();
    stream << CurrentVersion_City_BuildQueue;

    const uint count = value.GetSize();
    stream << count;
    for (uint i = 0; i < value.GetSize(); ++i) {
        const GameCore::City::BuildQueueNode* node = value.GetAt(i);
        const GameCore::City::Operations::Types::TypeHash typeHash =
            static_cast<GameCore::City::Operations::Types::TypeHash>(0x2c0f4a46u);
        stream << typeHash;
        value.Write(stream, *node);
    }

    stream << value.m_eYield;
    stream << value.m_xWonderProductionMultiplier;
    stream << value.m_xRiverDistrictProductionMultiplier;
    stream << value.m_xRiverWonderProductionMultiplier;
    stream << value.m_xBuildingProductionModifier;
    stream << value.m_xBuildingNonWonderProductionModifier;
    stream << value.m_xCityUnitProductionModifier;
    stream << value.m_xDistrictProductionModifier;
    stream << value.m_xAdjacentCityRiverBuildingProductionMultiplier;
    stream << value.m_xAdjacentCityRiverDistrictProductionMultiplier;

    WriteIndexHashArray(stream, &value.m_axDistrictAdjacentNaturalWonderProductionModifier.front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_axWonderAdjacentNaturalWonderProductionModifier.front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_axBuildingProgress.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_aiConstructionPlot.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_axUnitProgress.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axDistrictProgress.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_axProjectProgress.front(),
                        GameCore::Definitions::GetProjectDefinitions());
    WriteIndexHashArray(stream, &value.m_aiZoningPlot.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_axBuildingProductionMultiplier.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_axUnitProductionMultiplier.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axDistrictProductionMultiplier.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiExtraUnitCopy.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_abFeaturesValidWonders.front(),
                        GameCore::Definitions::GetFeatureDefinitions());

    stream << value.m_xProductionOverflow;
    stream << value.m_xProductionSalvage;
    stream << value.m_aFeatureOverrides;
    WriteIndexHashArray(stream, &value.m_axCorpsArmyDiscount.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axProjectProductionMultiplier.front(),
                        GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_uiPreviousProductionTypeHash;
    stream << value.m_bIgnoreStrategicResourceRequirements;
    stream << value.m_xStrategicResourceRequirementModifier;
    stream << value.m_aDistrictBuildingProductionModifiers;
    return stream;
}

// Linux XP2 RVA 0x284c6e0
IStream& operator>>(IStream& stream, GameCore::City::BuildQueue& value) {
    value.Reset();

    (void)GameCore::Definitions::GetUnitDefinitions();
    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    (void)GameCore::Definitions::GetFeatureDefinitions();

    int version;
    stream >> version;
    uint count;
    stream >> count;
    for (uint i = 0; i < count; ++i) {
        uint typeHash;
        stream >> typeHash;
        GameCore::City::BuildQueueNode node;
        value.Read(stream, node);
        value.PushBack(node);
    }

    stream >> value.m_eYield;
    ReadVersioned(stream, value.m_xWonderProductionMultiplier, version, 2, 0);
    stream >> value.m_xRiverDistrictProductionMultiplier;
    stream >> value.m_xRiverWonderProductionMultiplier;
    if (version > 9) {
        stream >> value.m_xBuildingProductionModifier;
        ReadVersioned(stream, value.m_xBuildingNonWonderProductionModifier, version, 15, 1);
        stream >> value.m_xCityUnitProductionModifier;
        stream >> value.m_xDistrictProductionModifier;
    }
    ReadVersioned(stream, value.m_xAdjacentCityRiverBuildingProductionMultiplier, version, 12, 1);
    ReadVersioned(stream, value.m_xAdjacentCityRiverDistrictProductionMultiplier, version, 12, 1);

    if (version >= 11) {
        ReadIndexHashArray(stream, &value.m_axDistrictAdjacentNaturalWonderProductionModifier.front(),
                           GameCore::Definitions::GetFeatureDefinitions());
        ReadIndexHashArray(stream, &value.m_axWonderAdjacentNaturalWonderProductionModifier.front(),
                           GameCore::Definitions::GetFeatureDefinitions());
    }
    ReadIndexHashArray(stream, &value.m_axBuildingProgress.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_aiConstructionPlot.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_axUnitProgress.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, &value.m_axDistrictProgress.front(),
                       GameCore::Definitions::GetDistrictDefinitions());
    ReadIndexHashArray(stream, &value.m_axProjectProgress.front(),
                       GameCore::Definitions::GetProjectDefinitions());
    ReadIndexHashArray(stream, &value.m_aiZoningPlot.front(),
                       GameCore::Definitions::GetDistrictDefinitions());
    ReadIndexHashArray(stream, &value.m_axBuildingProductionMultiplier.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_axUnitProductionMultiplier.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    if (version >= 6) {
        ReadIndexHashArray(stream, &value.m_axDistrictProductionMultiplier.front(),
                           GameCore::Definitions::GetDistrictDefinitions());
    } else {
        value.m_axDistrictProductionMultiplier.clear();
        const int count = districtDefinitions.GetCount();
        FixedPointT<8> one(1);
        value.m_axDistrictProductionMultiplier.resize(count, one);
    }
    ReadIndexHashArray(stream, &value.m_aiExtraUnitCopy.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, &value.m_abFeaturesValidWonders.front(),
                       GameCore::Definitions::GetFeatureDefinitions());

    stream >> value.m_xProductionOverflow;
    if (version >= 16) {
        stream >> value.m_xProductionSalvage;
    } else {
        value.m_xProductionSalvage = 0;
    }
    stream >> value.m_aFeatureOverrides;

    if (version >= 4) {
        ReadIndexHashArray(stream, &value.m_axCorpsArmyDiscount.front(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else {
        FixedPointT<8> discarded;
        stream >> discarded;
    }

    if (version >= 7) {
        ReadIndexHashArray(stream, &value.m_axProjectProductionMultiplier.front(),
                           GameCore::Definitions::GetProjectDefinitions());
    } else if (version >= 5) {
        FixedPointT<8> projectMultiplier;
        stream >> projectMultiplier;
        const auto& projectDefinitions = GameCore::Definitions::GetProjectDefinitions();
        auto project = projectDefinitions.begin();
        const auto end = projectDefinitions.end();
        for (; project != end; ++project) {
            const auto* definition = *project;
            if (definition) {
                const GameCore::ProjectTypes eProject =
                    static_cast<GameCore::ProjectTypes>(definition->GetCollectionIndex());
                value.m_axProjectProductionMultiplier[static_cast<int>(eProject)] = projectMultiplier;
            }
        }
    }

    ReadVersioned(stream, value.m_uiPreviousProductionTypeHash, version, 8, 0);
    ReadVersioned(stream, value.m_bIgnoreStrategicResourceRequirements, version, 9, false);
    ReadVersioned(stream, value.m_xStrategicResourceRequirementModifier, version, 13, 0);
    ReadVersioned(stream, value.m_aDistrictBuildingProductionModifiers, version, 14,
                  value.m_aDistrictBuildingProductionModifiers);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

static const int CurrentVersion_City_BuildQueue = 2;

// Linux XP2 RVA 0x284c5d0
bool BuildQueue::Write(::Serialization::OStream & saveTo,
                       const GameCore::City::BuildQueueNode & kNode) const {
    saveTo << CurrentVersion_City_BuildQueue;
    saveTo << static_cast<Operations::Types::TypeHash>(0x2c0f4a46u);
    ::Serialization::operator<<(saveTo, kNode.eDirective);
    saveTo << kNode.iFlags;
    switch (kNode.eDirective) {
    case GameCore::OrderTypes::ORDER_TRAIN: {
        ::Serialization::operator<<(saveTo, kNode.GetUnitType());
        ::Serialization::operator<<(saveTo, kNode.GetMilitaryFormationType());
        break;
    }
    case GameCore::OrderTypes::ORDER_CONSTRUCT: {
        ::Serialization::operator<<(saveTo, kNode.GetBuildingType());
        break;
    }
    case GameCore::OrderTypes::ORDER_ZONE: {
        ::Serialization::operator<<(saveTo, kNode.GetDistrictType());
        break;
    }
    case GameCore::OrderTypes::ORDER_ADVANCE: {
        ::Serialization::operator<<(saveTo, kNode.GetProjectType());
        break;
    }
    default:
        break;
    }
    saveTo << kNode.uiModifiers;
    ::Serialization::operator<<(saveTo, kNode.kLocation);
    return true;
}

// Linux XP2 RVA 0x284d070
bool BuildQueue::Read(::Serialization::IStream & loadFrom,
                      GameCore::City::BuildQueueNode & kNode) {
    int version;
    uint typeHash;
    loadFrom >> version;
    loadFrom >> typeHash;
    ::Serialization::operator>>(loadFrom, kNode.eDirective);
    loadFrom >> kNode.iFlags;
    switch (kNode.eDirective) {
    case GameCore::OrderTypes::ORDER_TRAIN: {
        GameCore::UnitTypes unit;
        ::Serialization::operator>>(loadFrom, unit);
        kNode.SetUnitType(unit);
        if (version > 1) {
            GameCore::MilitaryFormationTypes formation;
            ::Serialization::operator>>(loadFrom, formation);
            kNode.SetMilitaryFormationType(formation);
        }
        break;
    }
    case GameCore::OrderTypes::ORDER_ZONE: {
        GameCore::DistrictTypes district;
        ::Serialization::operator>>(loadFrom, district);
        kNode.SetDistrictType(district);
        break;
    }
    case GameCore::OrderTypes::ORDER_ADVANCE: {
        GameCore::ProjectTypes project;
        ::Serialization::operator>>(loadFrom, project);
        kNode.SetProjectType(project);
        break;
    }
    case GameCore::OrderTypes::ORDER_CONSTRUCT: {
        GameCore::BuildingTypes building;
        ::Serialization::operator>>(loadFrom, building);
        kNode.SetBuildingType(building);
        break;
    }
    default:
        break;
    }
    loadFrom >> kNode.uiModifiers;
    ::Serialization::operator>>(loadFrom, kNode.kLocation);
    return true;
}

} // namespace GameCore::City
