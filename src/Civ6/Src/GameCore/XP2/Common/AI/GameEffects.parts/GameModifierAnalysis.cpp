#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/GameModifierAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20e3660
OStream& operator<<(OStream& stream, const GameCore::AI::GameModifierAnalysis& value) {
    const int version = 17;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Belief),
                     GameCore::Definitions::GetBeliefDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Building),
                     GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Civic),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.District),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Feature),
                     GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Handicap),
                     GameCore::Definitions::GetDifficultyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Improvement),
                     GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.MinorCivType),
                     GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Technology),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Unit1),
                     GameCore::Definitions::GetUnitDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Unit2),
                     GameCore::Definitions::GetUnitDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Yield),
                     GameCore::Definitions::GetYieldDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Resource),
                     GameCore::Definitions::GetResourceDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GreatWorkObject),
                     GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Policy),
                     GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Government),
                     GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GovernmentSlot),
                     GameCore::Definitions::GetGovernmentSlotDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Project),
                     GameCore::Definitions::GetProjectDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GreatPersonClass),
                     GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitOperation),
                     GameCore::Definitions::GetUnitOperationDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitPromotionClass),
                     GameCore::Definitions::GetUnitPromotionClassDefinitions());
    EnumToStream(stream, value.Opponent);
    EnumToStream(stream, value.Religion);
    stream << value.Count;
    stream << value.CityId;
    stream << value.StartTurn;
    stream << value.TimeHorizon;
    stream << value.DiscountRate;
    stream << value.ExpectedBonusValue;
    stream << value.ExpectedTurnsToMeet;
    stream << value.AnalysisDepth;
    stream << value.UnitList;
    stream << value.BestImprovement;
    stream << value.CollectionIndex.FoundItem;
    stream << value.CollectionIndex.IteratorIndex;
    stream << (value.City != nullptr);
    if (value.City) {
        stream << value.City->GetComponentID();
    }
    stream << (value.DistrictInstance != nullptr);
    if (value.DistrictInstance) {
        stream << GameCore::Player::ComponentID(value.DistrictInstance->GetComponentID());
    }
    stream << (value.Player != nullptr);
    if (value.Player) {
        stream << value.Player->GetID();
    }
    stream << (value.Plot != nullptr);
    if (value.Plot) {
        stream << value.Plot->GetIndex();
    }
    stream << (value.Unit != nullptr);
    if (value.Unit) {
        stream << value.Unit->GetComponentID();
    }
    return stream;
}

// Linux XP2 RVA 0x20e3a50
IStream& operator>>(IStream& stream, GameCore::AI::GameModifierAnalysis& value) {
    int version;
    stream >> version;
    value.Belief = static_cast<GameCore::BeliefTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBeliefDefinitions()));
    value.Building = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    value.Civic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    value.District = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    value.Feature = static_cast<GameCore::FeatureTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetFeatureDefinitions(), version, 14, -1));
    value.Handicap = static_cast<GameCore::HandicapTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetDifficultyDefinitions(), version, 3, -1));
    value.Improvement = static_cast<GameCore::ImprovementTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    value.MinorCivType = static_cast<GameCore::MinorCivBonusTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 13, -1));
    value.Technology = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    value.Unit1 = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    value.Unit2 = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    value.Yield = static_cast<GameCore::YieldTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    value.Resource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetResourceDefinitions(), version, 6, -1));
    value.GreatWorkObject = static_cast<GameCore::GreatWorkObjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), version, 7, -1));
    if (version != 9) {
        value.Policy = static_cast<GameCore::PolicyTypes>(
            ReadHashToIndexVersioned(stream, GameCore::Definitions::GetPolicyDefinitions(), version, 8, -1));
    }
    value.Governor = static_cast<GameCore::GovernorTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernorDefinitions(), version, 17, -1));
    value.Government = static_cast<GameCore::GovernmentTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentDefinitions(), version, 9, -1));
    value.GovernmentSlot = static_cast<GameCore::GovernmentSlotTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 9, -1));
    value.Project = static_cast<GameCore::ProjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetProjectDefinitions(), version, 11, -1));
    value.GreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGreatPersonClassDefinitions(), version, 12, -1));
    value.UnitOperation = static_cast<GameCore::UnitOperationTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitOperationDefinitions(), version, 15, -1));
    value.UnitPromotionClass = static_cast<GameCore::UnitPromotionClassTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitPromotionClassDefinitions(), version, 16, -1));
    EnumFromStream(stream, value.Opponent);
    EnumFromStream(stream, value.Religion);
    stream >> value.Count;
    ReadVersioned(stream, value.CityId, version, 2, GameCore::Player::ComponentID());
    stream >> value.StartTurn;
    stream >> value.TimeHorizon;
    stream >> value.DiscountRate;
    stream >> value.ExpectedBonusValue;
    stream >> value.ExpectedTurnsToMeet;
    ReadVersioned(stream, value.AnalysisDepth, version, 5, 0);
    stream >> value.UnitList;
    ReadVersioned(stream, value.BestImprovement, version, 4, false);
    stream >> value.CollectionIndex.FoundItem;
    stream >> value.CollectionIndex.IteratorIndex;
    bool present;
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID city;
        stream >> city;
        if (GameCore::Player::Manager::GetInstance().IsValid(city.GetOwner()) &&
            GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner()).IsInitialized()) {
            value.City = GameCore::City::CManager::GetCity(city);
        }
    }
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID district;
        stream >> district;
        value.DistrictInstance = GameCore::City::CManager::GetDistrict(district);
    }
    stream >> present;
    if (present) {
        GameCore::PlayerTypes player;
        stream >> player;
        value.Player = &GameCore::Context::Globals::GetPlayer(player);
    }
    stream >> present;
    if (present) {
        int index;
        stream >> index;
        value.Plot = GameCore::Context::Globals::GetMap()->GetPlot(index);
    }
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID unit;
        stream >> unit;
        value.Unit = GameCore::Unit::CManager::GetUnit(unit);
    }
    return stream;
}

} // namespace Serialization
