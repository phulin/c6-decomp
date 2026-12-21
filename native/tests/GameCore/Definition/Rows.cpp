#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/FeatureAdjacentFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "String/BasicT.inl"

#include <cassert>
#include <cstring>
#include <utility>

int main() {
    using namespace GameCore::Definition;
    Repository repository;
    assert(repository.GetFeatureDefinitions().size() == 0);
    assert(repository.GetBuildingDefinitions().At(0) == nullptr);
    assert(Utility::NameToDomainType(static_cast<int>(0xb6e1baacu)) == GameCore::DomainTypes::DOMAIN_LAND);
    assert(Utility::NameToDomainType(0) == GameCore::DomainTypes::NO_DOMAIN);

    Feature feature;
    feature.SetDatabaseRowId(-17);
    feature.SetCollectionIndex(23);
    assert(feature.GetDatabaseRowId() == -17);
    assert(feature.GetCollectionIndex() == 23);

    feature.SetFeatureType("FEATURE_FOREST");
    assert(std::strcmp(feature.GetTypeName(), "FEATURE_FOREST") == 0);
    assert(feature.GetTypeHash() == GameCore::Utilities::MakeHash("FEATURE_FOREST"));
    feature.SetFeatureType(nullptr);
    assert(feature.GetFeatureType()[0] == 0);
    assert(feature.GetFeatureTypeHash() == 0);

    feature.SetCustomPlacement("");
    assert(feature.GetCustomPlacement() && !*feature.GetCustomPlacement());
    feature.SetCustomPlacement(nullptr);
    assert(!feature.GetCustomPlacement());
    feature.SetIsForest(true);
    feature.SetIsImpassable(true);
    feature.SetIsForest(false);
    assert(!feature.IsForest() && feature.IsImpassable());

    Feature adjacent;
    FeatureReferenceCollection neighbors;
    neighbors.push_back(&adjacent);
    FeatureAdjacentFeaturesPropertyBuilder::AssignProperty(&feature, std::move(neighbors));
    assert(feature.GetAdjacentFeatures().GetCount() == 1);
    assert(feature.GetAdjacentFeatures().At(0) == &adjacent);

    Boost boost;
    assert(!boost.GetRequirementSetId() && !boost.GetGovernmentSlotType());
    assert(!boost.GetCivicType() && !boost.GetTechnologyType());
    boost.SetRequirementSetId("");
    boost.SetGovernmentSlotType("SLOT_MILITARY");
    boost.SetTechnologyType("TECH_WRITING");
    boost.SetCivicType("CIVIC_CRAFTSMANSHIP");
    assert(boost.GetRequirementSetId() && !*boost.GetRequirementSetId());
    assert(std::strcmp(boost.GetGovernmentSlotType(), "SLOT_MILITARY") == 0);
    assert(std::strcmp(boost.GetTechnologyType(), "TECH_WRITING") == 0);
    assert(std::strcmp(boost.GetCivicType(), "CIVIC_CRAFTSMANSHIP") == 0);
    boost.SetRequirementSetId(nullptr);
    assert(!boost.GetRequirementSetId());

    Building building;
    building.SetCitizenSlots(0);
    assert(building.GetCitizenSlots() && building.GetCitizenSlots().Get() == 0);
    building.SetCitizenSlots(nullptr);
    assert(!building.GetCitizenSlots());
}
