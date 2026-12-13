#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace c6::civics { struct Civic; }
namespace c6::plot_yield { struct Feature; }
namespace c6::influence { struct Government; }
namespace c6::governors { struct Definition; }
namespace c6 { struct ProjectAmenities; }
namespace c6::plot_yield { struct Resource; }
namespace c6::builder { struct Route; }
namespace c6::victory { struct TieBreaker; }
namespace c6::research { struct Technology; }
namespace c6::plot_yield { struct Terrain; }

namespace GameCore::Definition {

class Adjacency_YieldChange;
class Adjacent_AppealYieldChange;
class Agenda;
class AgendaPreferredLeader;
class AgendaTag;
class Alliance;
class AppealHousingChange;
class BarbarianTribe;
class BarbarianTribeName;
class BonusMinorStartingUnit;
class Building;
class BuildingReplace;
class Building_CitizenYieldChange;
class Building_GreatWork;
class Building_YieldChange;
class Building_YieldDistrictCopy;
using Civic = c6::civics::Civic;
class Civilization;
class CivilizationCitizenName;
class CommemorationType;
class Difficulty;
class DiplomaticAction;
class DiplomaticStateAction;
class District;
class DistrictReplace;
class District_Adjacency;
class District_CitizenYieldChange;
class EmergencyBuff;
class EmergencyReward;
class Era;
class ExcludedDistrict;
class ExcludedGreatPersonClass;
using Feature = c6::plot_yield::Feature;
class GameSpeed_Duration;
class GoodyHutSubType;
using Government = c6::influence::Government;
class GovernmentSlot;
using Governor = c6::governors::Definition;
class GovernorPromotion;
class GreatPersonClass;
class GreatPersonIndividual;
class GreatWork;
class GreatWorkObjectType;
class GreatWork_YieldChange;
class Improvement;
class Improvement_Adjacency;
class Improvement_BonusYieldChange;
class Improvement_InvalidAdjacentFeature;
class Improvement_ValidAdjacentResource;
class Improvement_ValidAdjacentTerrain;
class Improvement_ValidBuildUnit;
class Improvement_ValidResource;
class Improvement_YieldChange;
class Leader;
class MajorStartingUnit;
class MutuallyExclusiveBuilding;
class MutuallyExclusiveDistrict;
class NamedDesert;
class NamedLake;
class NamedMountain;
class NamedOcean;
class NamedRiver;
class NamedSea;
class NamedVolcano;
class Policy;
using Project = c6::ProjectAmenities;
class PseudoYield;
class RandomAgenda;
class RandomEvent;
class RandomEvent_Damage;
class RandomEvent_Frequency;
class RandomEvent_PillagedImprovement;
class RandomEvent_Terrain;
class RandomEvent_Yield;
using Resource = c6::plot_yield::Resource;
using Route = c6::builder::Route;
using ScoringLineItem = c6::victory::TieBreaker;
class StartingBoostedCivic;
class StartingBoostedTechnology;
class StartingBuilding;
class StartingCivic;
class StartingGovernment;
using Technology = c6::research::Technology;
using Terrain = c6::plot_yield::Terrain;
class Trait;
class Unit;
class UnitCapture;
class UnitPromotion;
class UnitPromotionClass;
class UnitPromotionPrereq;
class UnitReplace;
class UnitUpgrade;
class Visibility;
class Yield;

template<class T>
struct DefinitionReferenceCollection {
    std::vector<const T*> m_Items;
};

} // namespace GameCore::Definition
