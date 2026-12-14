#pragma once

#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/Gossip/PlotData.hpp"
#include "GameCore/Game/Gossip/RockConcertData.hpp"

namespace GameCore::Game::Gossip {

struct AgendaData {
    LeaderTypes eAgendaLeader;
    LeaderTypes eOtherLeader;
    PlayerTypes eOtherPlayer;
    std::uint32_t uiModifierHash;

    // Linux XP2 RVA 0x29b5d30 0x29b5da0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eAgendaLeader);
        stream(data.eOtherLeader);
        stream(data.eOtherPlayer);
        stream(data.uiModifierHash);
    }
};

struct AnarchyData {
    GovernmentTypes eNewGov;
    GovernmentTypes eOldGov;
    int iTurns;

    // XP2 writes the old government first and reads into the new government first.
    // Linux XP2 RVA 0x29b5e30
    static void Serialize(Output& stream, const AnarchyData& data) {
        stream.Version();
        stream(data.eOldGov, stream.rules.governments);
        stream(data.eNewGov, stream.rules.governments);
        stream(data.iTurns);
    }

    // Linux XP2 RVA 0x29b5e80
    static void Serialize(Input& stream, AnarchyData& data) {
        stream.Version();
        stream(data.eNewGov, stream.rules.governments);
        stream(data.eOldGov, stream.rules.governments);
        stream(data.iTurns);
    }
};

struct ArtifactData {
    GreatWorkTypes eGreatWork;

    // Linux XP2 RVA 0x29b5ed0 0x29b5f00
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eGreatWork, stream.rules.greatWorks);
    }
};

struct CityData {
    std::uint32_t cityID;

    // Linux XP2 RVA 0x29b5f30 0x29b5f60
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.cityID);
    }
};

struct CityBuildingData {
    std::uint32_t cityID;
    BuildingTypes eBuilding;

    // Linux XP2 RVA 0x29b5f90 0x29b5fd0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.cityID);
        stream(data.eBuilding, stream.rules.buildings);
    }
};

struct CityDistrictData {
    std::uint32_t cityID;
    DistrictTypes eDistrict;

    // Linux XP2 RVA 0x29b6010 0x29b6050
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.cityID);
        stream(data.eDistrict, stream.rules.districts);
    }
};

struct CityStateData {
    PlayerTypes eCityState;
    int iInfluenceAdded;

    // Linux XP2 RVA 0x29b6090 0x29b60d0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eCityState);
        stream(data.iInfluenceAdded);
    }
};

struct ConquerCityData {
    PlayerTypes eOldOwner;
    std::uint32_t newCityID;

    // Linux XP2 RVA 0x29b6110 0x29b6150
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eOldOwner);
        stream(data.newCityID);
    }
};

struct GovernmentData {
    GovernmentTypes eGovernment;

    // Linux XP2 RVA 0x29b6190 0x29b61c0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eGovernment, stream.rules.governments);
    }
};

struct GreatPersonData {
    UnitTypes eUnitType;
    GreatPersonClassTypes eGreatPersonClassType;
    GreatPersonIndividualTypes eGreatPersonIndividualType;

    // Linux XP2 RVA 0x29b61f0 0x29b6240
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eUnitType, stream.rules.units);
        stream(data.eGreatPersonClassType, stream.rules.greatPersonClasses);
        stream(data.eGreatPersonIndividualType, stream.rules.greatPeople);
    }
};

struct OtherPlayerData {
    PlayerTypes eOtherPlayer;

    // Linux XP2 RVA 0x29b6290 0x29b62c0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eOtherPlayer);
    }
};

struct PlayerBeliefData {
    BeliefTypes eBelief;

    // Linux XP2 RVA 0x29b62f0 0x29b6320
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eBelief, stream.rules.beliefs);
    }
};

struct PlayerCivicData {
    CivicTypes eCivic;

    // Linux XP2 RVA 0x29b6350 0x29b6380
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eCivic, stream.rules.civics);
    }
};

struct PlayerEraData {
    EraTypes eOldEra;
    EraTypes eNewEra;

    // Linux XP2 RVA 0x29b63b0 0x29b63f0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eOldEra, stream.rules.eras);
        stream(data.eNewEra, stream.rules.eras);
    }
};

struct PlayerFeatureData {
    FeatureTypes eFeature;

    // Linux XP2 RVA 0x29b6430 0x29b6460
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eFeature, stream.rules.features);
    }
};

struct PlayerReligionData {
    ReligionTypes eReligion;

    // Linux XP2 RVA 0x29b6490 0x29b64c0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eReligion, stream.rules.religions);
    }
};

struct PlayerTechData {
    TechTypes eTech;

    // Linux XP2 RVA 0x29b64f0 0x29b6520
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eTech, stream.rules.technologies);
    }
};

struct PolicyData {
    PolicyTypes ePolicy;

    // Linux XP2 RVA 0x29b65b0 0x29b65e0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.ePolicy, stream.rules.policies);
    }
};

struct ProjectData {
    ProjectTypes eProject;

    // Linux XP2 RVA 0x29b6610 0x29b6650
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eProject, stream.rules.projects);
    }
};

struct RandomEventData {
    RandomEventTypes eEvent;

    // Linux XP2 RVA 0x29b6690 0x29b66c0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eEvent, stream.rules.events);
    }
};

struct SpyData {
    PlayerTypes eSpyPlayer;
    std::uint32_t cityID;
    bool bDetected;

    // Linux XP2 RVA 0x29b67b0 0x29b6800
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eSpyPlayer);
        stream(data.cityID);
        stream(data.bDetected);
    }
};

struct StrategyData {
    int iStrategy;
    bool bStarted;

    // Linux XP2 RVA 0x29b6850 0x29b68a0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.iStrategy, stream.rules.strategies);
        stream(data.bStarted);
    }
};

struct WMDData {
    int count;

    // Linux XP2 RVA 0x29b68e0 0x29b6910
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.count);
    }
};

struct WMDStrikeData {
    int eWMD;

    // Linux XP2 RVA 0x29b6940 0x29b6970
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eWMD);
    }
};

struct UnitData {
    UnitTypes eUnit;

    // Linux XP2 RVA 0x29b69a0 0x29b69d0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eUnit, stream.rules.units);
    }
};

struct UnitImprovementData {
    UnitTypes eUnit;
    ImprovementTypes eImprovement;

    // Linux XP2 RVA 0x29b6a00 0x29b6a40
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eUnit, stream.rules.units);
        stream(data.eImprovement, stream.rules.improvements);
    }
};

struct UnitImprovementBuildingData {
    UnitTypes eUnit;
    ImprovementTypes eImprovement;
    BuildingTypes eBuilding;
    DistrictTypes eDistrict;

    // Linux XP2 RVA 0x29b6a80 0x29b6af0
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eUnit, stream.rules.units);
        stream(data.eImprovement, stream.rules.improvements);
        stream(data.eBuilding, stream.rules.buildings);
        stream(data.eDistrict, stream.rules.districts);
    }
};

struct UnitPromotionData {
    UnitTypes eUnit;
    UnitPromotionTypes ePromotion;

    // Linux XP2 RVA 0x29b6be0 0x29b6c20
    static void Serialize(auto& stream, auto& data) {
        stream.Version();
        stream(data.eUnit, stream.rules.units);
        stream(data.ePromotion, stream.rules.promotions);
    }
};

} // namespace GameCore::Game::Gossip
