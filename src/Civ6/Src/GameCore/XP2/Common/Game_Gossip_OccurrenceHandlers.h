#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Gossip {

struct AgendaData {
    GameCore::LeaderTypes eAgendaLeader;
    GameCore::LeaderTypes eOtherLeader;
    GameCore::PlayerTypes eOtherPlayer;
    uint uiModifierHash;
};

struct AnarchyData {
    GameCore::GovernmentTypes eNewGov;
    GameCore::GovernmentTypes eOldGov;
    int iTurns;
};

struct ArtifactData {
    GameCore::GreatWorkTypes eGreatWork;
};

} // namespace GameCore::Game::Gossip

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

namespace GameCore::Game::Gossip {

struct CityData {
    GameCore::IDType cityID;
};

struct CityBuildingData {
    GameCore::IDType cityID;
    GameCore::BuildingTypes eBuilding;
};

struct CityDistrictData {
    GameCore::IDType cityID;
    GameCore::DistrictTypes eDistrict;
};

struct CityStateData {
    GameCore::PlayerTypes eCityState;
    int iInfluenceAdded;
};

struct ConquerCityData {
    GameCore::PlayerTypes eOldOwner;
    GameCore::IDType newCityID;
};

struct GovernmentData {
    GameCore::GovernmentTypes eGovernment;
};

struct GreatPersonData {
    GameCore::UnitTypes eUnitType;
    GameCore::GreatPersonClassTypes eGreatPersonClassType;
    GameCore::GreatPersonIndividualTypes eGreatPersonIndividualType;
};

struct OtherPlayerData {
    GameCore::PlayerTypes eOtherPlayer;
};

struct PlayerBeliefData {
    GameCore::BeliefTypes eBelief;
};

struct PlayerCivicData {
    GameCore::CivicTypes eCivic;
};

struct PlayerEraData {
    GameCore::EraTypes eOldEra;
    GameCore::EraTypes eNewEra;
};

struct PlayerFeatureData {
    GameCore::FeatureTypes eFeature;
};

struct PlayerReligionData {
    GameCore::ReligionTypes eReligion;
};

struct PlayerTechData {
    GameCore::TechTypes eTech;
};

struct PlotData {
    GameCore::PlotCoord kCoord;
};

struct PolicyData {
    GameCore::PolicyTypes ePolicy;
};

struct ProjectData {
    GameCore::ProjectTypes eProject;
};

struct RandomEventData {
    GameCore::RandomEventTypes eEvent;
};

} // namespace GameCore::Game::Gossip

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game::Gossip {

struct RockConcertData {
    GameCore::PlayerTypes eBandPlayer;
    GameCore::IDType cityID;
    ::String::Basic szBandName;
    GameCore::RockBandResultTypes eResult;
};

struct SpyData {
    GameCore::PlayerTypes eSpyPlayer;
    GameCore::IDType cityID;
    bool bDetected;
};

struct StrategyData {
    int iStrategy;
    bool bStarted;
};

struct WMDData {
    int count;
};

struct WMDStrikeData {
    int eWMD;
};

struct UnitData {
    GameCore::UnitTypes eUnit;
};

struct UnitImprovementData {
    GameCore::UnitTypes eUnit;
    GameCore::ImprovementTypes eImprovement;
};

struct UnitImprovementBuildingData {
    GameCore::UnitTypes eUnit;
    GameCore::ImprovementTypes eImprovement;
    GameCore::BuildingTypes eBuilding;
    GameCore::DistrictTypes eDistrict;
};

struct UnitPromotionData {
    GameCore::UnitTypes eUnit;
    GameCore::UnitPromotionTypes ePromotion;
};

} // namespace GameCore::Game::Gossip

namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

namespace GameCore::Game::Gossip {

template<class T, GameCore::GossipTypes idTypeT>
struct OccurrenceInstance : public GameCore::Game::Gossip::Occurrence {
    using DataType = T;
    DataType data;
    GameCore::PlayerTypes m_eOtherPlayer;
    // XP2 declaration 0x29c8010
    // XP2 declaration 0x29c80e0
    // XP2 declaration 0x29c8260
    // XP2 declaration 0x29c84a0
    // XP2 declaration 0x29c8630
    // XP2 declaration 0x29c8870
    // XP2 declaration 0x29c8930
    // XP2 declaration 0x29c8ad0
    // XP2 declaration 0x29c8c70
    // XP2 declaration 0x29c8e00
    // XP2 declaration 0x29c8f90
    // XP2 declaration 0x29c9120
    // XP2 declaration 0x29c92b0
    // XP2 declaration 0x29c9430
    // XP2 declaration 0x29c95d0
    // XP2 declaration 0x29c9690
    // XP2 declaration 0x29c9820
    // XP2 declaration 0x29c99a0
    // XP2 declaration 0x29c9b20
    // XP2 declaration 0x29c9bd0
    // XP2 declaration 0x29c9d60
    // XP2 declaration 0x29c9ef0
    // XP2 declaration 0x29c9fa0
    // XP2 declaration 0x29ca050
    // XP2 declaration 0x29ca1e0
    // XP2 declaration 0x29ca370
    // XP2 declaration 0x29ca500
    // XP2 declaration 0x29ca690
    // XP2 declaration 0x29ca8d0
    // XP2 declaration 0x29caa60
    // XP2 declaration 0x29cac10
    // XP2 declaration 0x29cade0
    // XP2 declaration 0x29caea0
    // XP2 declaration 0x29cb030
    // XP2 declaration 0x29cb1c0
    // XP2 declaration 0x29cb360
    // XP2 declaration 0x29cb4f0
    // XP2 declaration 0x29cb680
    // XP2 declaration 0x29cb8c0
    // XP2 declaration 0x29cbb00
    // XP2 declaration 0x29cbbc0
    // XP2 declaration 0x29cbc70
    // XP2 declaration 0x29cbe00
    // XP2 declaration 0x29cbfa0
    // XP2 declaration 0x29cc1c0
    // XP2 declaration 0x29cc360
    // XP2 declaration 0x29cc4f0
    // XP2 declaration 0x29cc5b0
    // XP2 declaration 0x29cc670
    // XP2 declaration 0x29cc730
    // XP2 declaration 0x29cc7f0
    // XP2 declaration 0x29cc8b0
    // XP2 declaration 0x29cc970
    // XP2 declaration 0x29cca30
    // XP2 declaration 0x29ccaf0
    // XP2 declaration 0x29ccbb0
    // XP2 declaration 0x29ccd30
    // XP2 declaration 0x29ccec0
    // XP2 declaration 0x29cd050
    // XP2 declaration 0x29cd110
    // XP2 declaration 0x29cd350
    // XP2 declaration 0x29cd590
    // XP2 declaration 0x29cd7d0
    // XP2 declaration 0x29cd960
    // XP2 declaration 0x29cdba0
    // XP2 declaration 0x29cdd30
    OccurrenceInstance();
    // XP2 declaration 0x29c7df0
    // XP2 declaration 0x29c8050
    // XP2 declaration 0x29c8100
    // XP2 declaration 0x29c8280
    // XP2 declaration 0x29c84c0
    // XP2 declaration 0x29c8650
    // XP2 declaration 0x29c8890
    // XP2 declaration 0x29c8950
    // XP2 declaration 0x29c8b00
    // XP2 declaration 0x29c8c90
    // XP2 declaration 0x29c8e20
    // XP2 declaration 0x29c8fb0
    // XP2 declaration 0x29c9140
    // XP2 declaration 0x29c92d0
    // XP2 declaration 0x29c9450
    // XP2 declaration 0x29c95f0
    // XP2 declaration 0x29c96b0
    // XP2 declaration 0x29c9840
    // XP2 declaration 0x29c99c0
    // XP2 declaration 0x29c9b40
    // XP2 declaration 0x29c9bf0
    // XP2 declaration 0x29c9d80
    // XP2 declaration 0x29c9f10
    // XP2 declaration 0x29c9fc0
    // XP2 declaration 0x29ca070
    // XP2 declaration 0x29ca200
    // XP2 declaration 0x29ca390
    // XP2 declaration 0x29ca520
    // XP2 declaration 0x29ca6b0
    // XP2 declaration 0x29ca8f0
    // XP2 declaration 0x29caa80
    // XP2 declaration 0x29cac40
    // XP2 declaration 0x29cae00
    // XP2 declaration 0x29caec0
    // XP2 declaration 0x29cb050
    // XP2 declaration 0x29cb1e0
    // XP2 declaration 0x29cb380
    // XP2 declaration 0x29cb510
    // XP2 declaration 0x29cb6a0
    // XP2 declaration 0x29cb8e0
    // XP2 declaration 0x29cbb20
    // XP2 declaration 0x29cbbe0
    // XP2 declaration 0x29cbc90
    // XP2 declaration 0x29cbe20
    // XP2 declaration 0x29cbfc0
    // XP2 declaration 0x29cc1f0
    // XP2 declaration 0x29cc380
    // XP2 declaration 0x29cc510
    // XP2 declaration 0x29cc5d0
    // XP2 declaration 0x29cc690
    // XP2 declaration 0x29cc750
    // XP2 declaration 0x29cc810
    // XP2 declaration 0x29cc8d0
    // XP2 declaration 0x29cc990
    // XP2 declaration 0x29cca50
    // XP2 declaration 0x29ccb10
    // XP2 declaration 0x29ccbd0
    // XP2 declaration 0x29ccd50
    // XP2 declaration 0x29ccee0
    // XP2 declaration 0x29cd070
    // XP2 declaration 0x29cd130
    // XP2 declaration 0x29cd370
    // XP2 declaration 0x29cd5b0
    // XP2 declaration 0x29cd7f0
    // XP2 declaration 0x29cd980
    // XP2 declaration 0x29cdbc0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c3c20
    // XP2 declaration 0x29c3d10
    // XP2 declaration 0x29c3e10
    // XP2 declaration 0x29c3f50
    // XP2 declaration 0x29c4050
    // XP2 declaration 0x29c4190
    // XP2 declaration 0x29c4260
    // XP2 declaration 0x29c4370
    // XP2 declaration 0x29c44a0
    // XP2 declaration 0x29c45a0
    // XP2 declaration 0x29c46a0
    // XP2 declaration 0x29c47a0
    // XP2 declaration 0x29c48a0
    // XP2 declaration 0x29c49a0
    // XP2 declaration 0x29c4aa0
    // XP2 declaration 0x29c4b70
    // XP2 declaration 0x29c4c70
    // XP2 declaration 0x29c4d70
    // XP2 declaration 0x29c4e70
    // XP2 declaration 0x29c4f40
    // XP2 declaration 0x29c5040
    // XP2 declaration 0x29c5140
    // XP2 declaration 0x29c5210
    // XP2 declaration 0x29c52e0
    // XP2 declaration 0x29c53e0
    // XP2 declaration 0x29c54e0
    // XP2 declaration 0x29c55e0
    // XP2 declaration 0x29c56f0
    // XP2 declaration 0x29c5830
    // XP2 declaration 0x29c5930
    // XP2 declaration 0x29c5a40
    // XP2 declaration 0x29c5b60
    // XP2 declaration 0x29c5c30
    // XP2 declaration 0x29c5d30
    // XP2 declaration 0x29c5e30
    // XP2 declaration 0x29c5f30
    // XP2 declaration 0x29c6040
    // XP2 declaration 0x29c6140
    // XP2 declaration 0x29c6280
    // XP2 declaration 0x29c63c0
    // XP2 declaration 0x29c6490
    // XP2 declaration 0x29c6560
    // XP2 declaration 0x29c6660
    // XP2 declaration 0x29c6760
    // XP2 declaration 0x29c6870
    // XP2 declaration 0x29c6990
    // XP2 declaration 0x29c6a90
    // XP2 declaration 0x29c6b60
    // XP2 declaration 0x29c6c30
    // XP2 declaration 0x29c6d00
    // XP2 declaration 0x29c6dd0
    // XP2 declaration 0x29c6ea0
    // XP2 declaration 0x29c6f70
    // XP2 declaration 0x29c7040
    // XP2 declaration 0x29c7110
    // XP2 declaration 0x29c71e0
    // XP2 declaration 0x29c72e0
    // XP2 declaration 0x29c73e0
    // XP2 declaration 0x29c74e0
    // XP2 declaration 0x29c7600
    // XP2 declaration 0x29c7740
    // XP2 declaration 0x29c7880
    // XP2 declaration 0x29c79c0
    // XP2 declaration 0x29c7ac0
    // XP2 declaration 0x29c7c00
    // XP2 declaration 0x29c7d00
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c3c30
    // XP2 declaration 0x29c3d20
    // XP2 declaration 0x29c3e20
    // XP2 declaration 0x29c3f60
    // XP2 declaration 0x29c4060
    // XP2 declaration 0x29c41a0
    // XP2 declaration 0x29c4270
    // XP2 declaration 0x29c4380
    // XP2 declaration 0x29c44b0
    // XP2 declaration 0x29c45b0
    // XP2 declaration 0x29c46b0
    // XP2 declaration 0x29c47b0
    // XP2 declaration 0x29c48b0
    // XP2 declaration 0x29c49b0
    // XP2 declaration 0x29c4ab0
    // XP2 declaration 0x29c4b80
    // XP2 declaration 0x29c4c80
    // XP2 declaration 0x29c4d80
    // XP2 declaration 0x29c4e80
    // XP2 declaration 0x29c4f50
    // XP2 declaration 0x29c5050
    // XP2 declaration 0x29c5150
    // XP2 declaration 0x29c5220
    // XP2 declaration 0x29c52f0
    // XP2 declaration 0x29c53f0
    // XP2 declaration 0x29c54f0
    // XP2 declaration 0x29c55f0
    // XP2 declaration 0x29c5700
    // XP2 declaration 0x29c5840
    // XP2 declaration 0x29c5940
    // XP2 declaration 0x29c5a50
    // XP2 declaration 0x29c5b70
    // XP2 declaration 0x29c5c40
    // XP2 declaration 0x29c5d40
    // XP2 declaration 0x29c5e40
    // XP2 declaration 0x29c5f40
    // XP2 declaration 0x29c6050
    // XP2 declaration 0x29c6150
    // XP2 declaration 0x29c6290
    // XP2 declaration 0x29c63d0
    // XP2 declaration 0x29c64a0
    // XP2 declaration 0x29c6570
    // XP2 declaration 0x29c6670
    // XP2 declaration 0x29c6770
    // XP2 declaration 0x29c6880
    // XP2 declaration 0x29c69a0
    // XP2 declaration 0x29c6aa0
    // XP2 declaration 0x29c6b70
    // XP2 declaration 0x29c6c40
    // XP2 declaration 0x29c6d10
    // XP2 declaration 0x29c6de0
    // XP2 declaration 0x29c6eb0
    // XP2 declaration 0x29c6f80
    // XP2 declaration 0x29c7050
    // XP2 declaration 0x29c7120
    // XP2 declaration 0x29c71f0
    // XP2 declaration 0x29c72f0
    // XP2 declaration 0x29c73f0
    // XP2 declaration 0x29c74f0
    // XP2 declaration 0x29c7610
    // XP2 declaration 0x29c7750
    // XP2 declaration 0x29c7890
    // XP2 declaration 0x29c79d0
    // XP2 declaration 0x29c7ad0
    // XP2 declaration 0x29c7c10
    // XP2 declaration 0x29c7d10
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    static OccurrenceInstance * Create();
    // XP2 declaration 0x29c3b00
    // XP2 declaration 0x29c3c70
    // XP2 declaration 0x29c3d40
    // XP2 declaration 0x29c3e40
    // XP2 declaration 0x29c3f80
    // XP2 declaration 0x29c4080
    // XP2 declaration 0x29c41c0
    // XP2 declaration 0x29c4290
    // XP2 declaration 0x29c43d0
    // XP2 declaration 0x29c44d0
    // XP2 declaration 0x29c45d0
    // XP2 declaration 0x29c46d0
    // XP2 declaration 0x29c47d0
    // XP2 declaration 0x29c48d0
    // XP2 declaration 0x29c49d0
    // XP2 declaration 0x29c4ad0
    // XP2 declaration 0x29c4ba0
    // XP2 declaration 0x29c4ca0
    // XP2 declaration 0x29c4da0
    // XP2 declaration 0x29c4ea0
    // XP2 declaration 0x29c4f70
    // XP2 declaration 0x29c5070
    // XP2 declaration 0x29c5170
    // XP2 declaration 0x29c5240
    // XP2 declaration 0x29c5310
    // XP2 declaration 0x29c5410
    // XP2 declaration 0x29c5510
    // XP2 declaration 0x29c5620
    // XP2 declaration 0x29c5720
    // XP2 declaration 0x29c5860
    // XP2 declaration 0x29c5960
    // XP2 declaration 0x29c5a90
    // XP2 declaration 0x29c5b90
    // XP2 declaration 0x29c5c60
    // XP2 declaration 0x29c5d60
    // XP2 declaration 0x29c5e60
    // XP2 declaration 0x29c5f60
    // XP2 declaration 0x29c6070
    // XP2 declaration 0x29c6170
    // XP2 declaration 0x29c62b0
    // XP2 declaration 0x29c63f0
    // XP2 declaration 0x29c64c0
    // XP2 declaration 0x29c6590
    // XP2 declaration 0x29c6690
    // XP2 declaration 0x29c6790
    // XP2 declaration 0x29c68c0
    // XP2 declaration 0x29c69c0
    // XP2 declaration 0x29c6ac0
    // XP2 declaration 0x29c6b90
    // XP2 declaration 0x29c6c60
    // XP2 declaration 0x29c6d30
    // XP2 declaration 0x29c6e00
    // XP2 declaration 0x29c6ed0
    // XP2 declaration 0x29c6fa0
    // XP2 declaration 0x29c7070
    // XP2 declaration 0x29c7140
    // XP2 declaration 0x29c7210
    // XP2 declaration 0x29c7310
    // XP2 declaration 0x29c7410
    // XP2 declaration 0x29c7530
    // XP2 declaration 0x29c7630
    // XP2 declaration 0x29c7770
    // XP2 declaration 0x29c78b0
    // XP2 declaration 0x29c79f0
    // XP2 declaration 0x29c7af0
    // XP2 declaration 0x29c7c30
    static OccurrenceInstance * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29b6f40
    // XP2 declaration 0x29b7280
    // XP2 declaration 0x29b7560
    // XP2 declaration 0x29b7820
    // XP2 declaration 0x29b7ae0
    // XP2 declaration 0x29b7da0
    // XP2 declaration 0x29b8080
    // XP2 declaration 0x29b8390
    // XP2 declaration 0x29b8740
    // XP2 declaration 0x29b8a50
    // XP2 declaration 0x29b8d10
    // XP2 declaration 0x29b8fa0
    // XP2 declaration 0x29b9270
    // XP2 declaration 0x29b9550
    // XP2 declaration 0x29b9850
    // XP2 declaration 0x29b9b60
    // XP2 declaration 0x29b9f40
    // XP2 declaration 0x29ba1e0
    // XP2 declaration 0x29ba4b0
    // XP2 declaration 0x29ba770
    // XP2 declaration 0x29bab30
    // XP2 declaration 0x29bae00
    // XP2 declaration 0x29bb0d0
    // XP2 declaration 0x29bb3a0
    // XP2 declaration 0x29bb660
    // XP2 declaration 0x29bb920
    // XP2 declaration 0x29bbbd0
    // XP2 declaration 0x29bbed0
    // XP2 declaration 0x29bc190
    // XP2 declaration 0x29bc460
    // XP2 declaration 0x29bc710
    // XP2 declaration 0x29bca30
    // XP2 declaration 0x29bcd30
    // XP2 declaration 0x29bd050
    // XP2 declaration 0x29bd340
    // XP2 declaration 0x29bd600
    // XP2 declaration 0x29bd9f0
    // XP2 declaration 0x29bdcf0
    // XP2 declaration 0x29bdff0
    // XP2 declaration 0x29be2b0
    // XP2 declaration 0x29be540
    // XP2 declaration 0x29be830
    // XP2 declaration 0x29beb90
    // XP2 declaration 0x29bee80
    // XP2 declaration 0x29bf1b0
    // XP2 declaration 0x29bf4b0
    // XP2 declaration 0x29bf7a0
    // XP2 declaration 0x29bfb40
    // XP2 declaration 0x29bfe70
    // XP2 declaration 0x29c0210
    // XP2 declaration 0x29c05b0
    // XP2 declaration 0x29c0950
    // XP2 declaration 0x29c0cf0
    // XP2 declaration 0x29c1090
    // XP2 declaration 0x29c1430
    // XP2 declaration 0x29c17d0
    // XP2 declaration 0x29c1b40
    // XP2 declaration 0x29c1ea0
    // XP2 declaration 0x29c21f0
    // XP2 declaration 0x29c2530
    // XP2 declaration 0x29c28b0
    // XP2 declaration 0x29c2bf0
    // XP2 declaration 0x29c2ed0
    // XP2 declaration 0x29c31a0
    // XP2 declaration 0x29c3460
    // XP2 declaration 0x29c3760
    virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    // XP2 declaration 0x29b7030
    // XP2 declaration 0x29b7370
    // XP2 declaration 0x29b7630
    // XP2 declaration 0x29b9620
    // XP2 declaration 0x29ba2b0
    // XP2 declaration 0x29ba580
    // XP2 declaration 0x29ba840
    // XP2 declaration 0x29baed0
    // XP2 declaration 0x29bb1a0
    // XP2 declaration 0x29bb470
    // XP2 declaration 0x29be900
    // XP2 declaration 0x29c1cb0
    // XP2 declaration 0x29c82b0
    // XP2 declaration 0x29c84f0
    // XP2 declaration 0x29c8680
    // XP2 declaration 0x29c88c0
    // XP2 declaration 0x29c8990
    // XP2 declaration 0x29c8b30
    // XP2 declaration 0x29c8cc0
    // XP2 declaration 0x29c8e50
    // XP2 declaration 0x29c8fe0
    // XP2 declaration 0x29c9170
    // XP2 declaration 0x29c9480
    // XP2 declaration 0x29c9620
    // XP2 declaration 0x29c96e0
    // XP2 declaration 0x29c9c20
    // XP2 declaration 0x29ca0a0
    // XP2 declaration 0x29ca230
    // XP2 declaration 0x29ca3c0
    // XP2 declaration 0x29ca550
    // XP2 declaration 0x29ca6e0
    // XP2 declaration 0x29ca920
    // XP2 declaration 0x29caab0
    // XP2 declaration 0x29cac70
    // XP2 declaration 0x29cae30
    // XP2 declaration 0x29caef0
    // XP2 declaration 0x29cb080
    // XP2 declaration 0x29cb210
    // XP2 declaration 0x29cb3b0
    // XP2 declaration 0x29cb540
    // XP2 declaration 0x29cb6d0
    // XP2 declaration 0x29cb910
    // XP2 declaration 0x29cbb50
    // XP2 declaration 0x29cbcc0
    // XP2 declaration 0x29cbe50
    // XP2 declaration 0x29cc000
    // XP2 declaration 0x29cc220
    // XP2 declaration 0x29cc3b0
    // XP2 declaration 0x29cc540
    // XP2 declaration 0x29cc600
    // XP2 declaration 0x29cc6c0
    // XP2 declaration 0x29cc780
    // XP2 declaration 0x29cc840
    // XP2 declaration 0x29cc900
    // XP2 declaration 0x29cc9c0
    // XP2 declaration 0x29cca80
    // XP2 declaration 0x29ccb40
    // XP2 declaration 0x29ccd80
    // XP2 declaration 0x29ccf10
    // XP2 declaration 0x29cd0a0
    // XP2 declaration 0x29cd160
    // XP2 declaration 0x29cd3a0
    // XP2 declaration 0x29cd5e0
    // XP2 declaration 0x29cd820
    // XP2 declaration 0x29cd9b0
    // XP2 declaration 0x29cdbf0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29b7040
    // XP2 declaration 0x29b7380
    // XP2 declaration 0x29b7640
    // XP2 declaration 0x29b78e0
    // XP2 declaration 0x29b7ba0
    // XP2 declaration 0x29b7e80
    // XP2 declaration 0x29b8160
    // XP2 declaration 0x29b84a0
    // XP2 declaration 0x29b8830
    // XP2 declaration 0x29b8b30
    // XP2 declaration 0x29b8db0
    // XP2 declaration 0x29b9080
    // XP2 declaration 0x29b9370
    // XP2 declaration 0x29b9630
    // XP2 declaration 0x29b9920
    // XP2 declaration 0x29b9b10
    // XP2 declaration 0x29ba000
    // XP2 declaration 0x29ba2c0
    // XP2 declaration 0x29ba590
    // XP2 declaration 0x29ba850
    // XP2 declaration 0x29bac20
    // XP2 declaration 0x29baee0
    // XP2 declaration 0x29bb1b0
    // XP2 declaration 0x29bb480
    // XP2 declaration 0x29bb730
    // XP2 declaration 0x29bb9f0
    // XP2 declaration 0x29bbc90
    // XP2 declaration 0x29bbfa0
    // XP2 declaration 0x29bc290
    // XP2 declaration 0x29bc520
    // XP2 declaration 0x29bc840
    // XP2 declaration 0x29bcaf0
    // XP2 declaration 0x29bce00
    // XP2 declaration 0x29bd170
    // XP2 declaration 0x29bd400
    // XP2 declaration 0x29bd7b0
    // XP2 declaration 0x29bdb00
    // XP2 declaration 0x29bddd0
    // XP2 declaration 0x29be0c0
    // XP2 declaration 0x29be370
    // XP2 declaration 0x29be650
    // XP2 declaration 0x29be910
    // XP2 declaration 0x29bec50
    // XP2 declaration 0x29bef50
    // XP2 declaration 0x29bf2a0
    // XP2 declaration 0x29bf580
    // XP2 declaration 0x29bf920
    // XP2 declaration 0x29bfc40
    // XP2 declaration 0x29bfff0
    // XP2 declaration 0x29c0390
    // XP2 declaration 0x29c0730
    // XP2 declaration 0x29c0ad0
    // XP2 declaration 0x29c0e70
    // XP2 declaration 0x29c1210
    // XP2 declaration 0x29c15b0
    // XP2 declaration 0x29c1950
    // XP2 declaration 0x29c1c10
    // XP2 declaration 0x29c1f70
    // XP2 declaration 0x29c22b0
    // XP2 declaration 0x29c2670
    // XP2 declaration 0x29c2a00
    // XP2 declaration 0x29c2ca0
    // XP2 declaration 0x29c2fa0
    // XP2 declaration 0x29c3270
    // XP2 declaration 0x29c3560
    // XP2 declaration 0x29c3850
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7120
    // XP2 declaration 0x29b7460
    // XP2 declaration 0x29b7720
    // XP2 declaration 0x29b79c0
    // XP2 declaration 0x29b7c80
    // XP2 declaration 0x29b7f60
    // XP2 declaration 0x29b8240
    // XP2 declaration 0x29b8580
    // XP2 declaration 0x29b8910
    // XP2 declaration 0x29b8c10
    // XP2 declaration 0x29b8e90
    // XP2 declaration 0x29b9160
    // XP2 declaration 0x29b9450
    // XP2 declaration 0x29b9710
    // XP2 declaration 0x29b9a00
    // XP2 declaration 0x29b9da0
    // XP2 declaration 0x29ba0e0
    // XP2 declaration 0x29ba3a0
    // XP2 declaration 0x29ba670
    // XP2 declaration 0x29ba930
    // XP2 declaration 0x29bad00
    // XP2 declaration 0x29bafc0
    // XP2 declaration 0x29bb290
    // XP2 declaration 0x29bb560
    // XP2 declaration 0x29bb810
    // XP2 declaration 0x29bbad0
    // XP2 declaration 0x29bbd70
    // XP2 declaration 0x29bc080
    // XP2 declaration 0x29bc370
    // XP2 declaration 0x29bc600
    // XP2 declaration 0x29bc920
    // XP2 declaration 0x29bcbd0
    // XP2 declaration 0x29bcee0
    // XP2 declaration 0x29bd250
    // XP2 declaration 0x29bd4e0
    // XP2 declaration 0x29bd890
    // XP2 declaration 0x29bdbe0
    // XP2 declaration 0x29bdeb0
    // XP2 declaration 0x29be1a0
    // XP2 declaration 0x29be450
    // XP2 declaration 0x29be730
    // XP2 declaration 0x29be9f0
    // XP2 declaration 0x29bed30
    // XP2 declaration 0x29bf030
    // XP2 declaration 0x29bf380
    // XP2 declaration 0x29bf660
    // XP2 declaration 0x29bfa00
    // XP2 declaration 0x29bfd30
    // XP2 declaration 0x29c00d0
    // XP2 declaration 0x29c0470
    // XP2 declaration 0x29c0810
    // XP2 declaration 0x29c0bb0
    // XP2 declaration 0x29c0f50
    // XP2 declaration 0x29c12f0
    // XP2 declaration 0x29c1690
    // XP2 declaration 0x29c1a30
    // XP2 declaration 0x29c1d90
    // XP2 declaration 0x29c20b0
    // XP2 declaration 0x29c2390
    // XP2 declaration 0x29c2750
    // XP2 declaration 0x29c2ae0
    // XP2 declaration 0x29c2db0
    // XP2 declaration 0x29c3080
    // XP2 declaration 0x29c3350
    // XP2 declaration 0x29c3640
    // XP2 declaration 0x29c3930
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7150
    // XP2 declaration 0x29b7490
    // XP2 declaration 0x29b7750
    // XP2 declaration 0x29b79f0
    // XP2 declaration 0x29b7cb0
    // XP2 declaration 0x29b7f90
    // XP2 declaration 0x29b8270
    // XP2 declaration 0x29b85b0
    // XP2 declaration 0x29b8940
    // XP2 declaration 0x29b8c40
    // XP2 declaration 0x29b8ec0
    // XP2 declaration 0x29b9190
    // XP2 declaration 0x29b9480
    // XP2 declaration 0x29b9740
    // XP2 declaration 0x29b9a30
    // XP2 declaration 0x29b9dd0
    // XP2 declaration 0x29ba110
    // XP2 declaration 0x29ba3d0
    // XP2 declaration 0x29ba6a0
    // XP2 declaration 0x29ba960
    // XP2 declaration 0x29bad30
    // XP2 declaration 0x29baff0
    // XP2 declaration 0x29bb2c0
    // XP2 declaration 0x29bb590
    // XP2 declaration 0x29bb840
    // XP2 declaration 0x29bbb00
    // XP2 declaration 0x29bbda0
    // XP2 declaration 0x29bc0b0
    // XP2 declaration 0x29bc3a0
    // XP2 declaration 0x29bc630
    // XP2 declaration 0x29bc950
    // XP2 declaration 0x29bcc00
    // XP2 declaration 0x29bcf10
    // XP2 declaration 0x29bd280
    // XP2 declaration 0x29bd510
    // XP2 declaration 0x29bd8c0
    // XP2 declaration 0x29bdc10
    // XP2 declaration 0x29bdee0
    // XP2 declaration 0x29be1d0
    // XP2 declaration 0x29be480
    // XP2 declaration 0x29be760
    // XP2 declaration 0x29bea20
    // XP2 declaration 0x29bed60
    // XP2 declaration 0x29bf060
    // XP2 declaration 0x29bf3b0
    // XP2 declaration 0x29bf690
    // XP2 declaration 0x29bfa30
    // XP2 declaration 0x29bfd60
    // XP2 declaration 0x29c0100
    // XP2 declaration 0x29c04a0
    // XP2 declaration 0x29c0840
    // XP2 declaration 0x29c0be0
    // XP2 declaration 0x29c0f80
    // XP2 declaration 0x29c1320
    // XP2 declaration 0x29c16c0
    // XP2 declaration 0x29c1a60
    // XP2 declaration 0x29c1dc0
    // XP2 declaration 0x29c20e0
    // XP2 declaration 0x29c23c0
    // XP2 declaration 0x29c2780
    // XP2 declaration 0x29c2b10
    // XP2 declaration 0x29c2de0
    // XP2 declaration 0x29c30b0
    // XP2 declaration 0x29c3380
    // XP2 declaration 0x29c3670
    // XP2 declaration 0x29c3960
    virtual void Write(::Serialization::OStream & kSaveTo) const;
};

} // namespace GameCore::Game::Gossip

#include <type_traits>

// Free functions are absent from the generated class declarations.
// The XP2 Read and Write tail calls select these nonmember overloads.
namespace Serialization {
IStream& operator>>(IStream&, GameCore::Game::Gossip::AgendaData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::AgendaData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::AnarchyData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::AnarchyData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::ArtifactData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::ArtifactData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::CityBuildingData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::CityBuildingData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::CityData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::CityData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::CityDistrictData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::CityDistrictData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::CityStateData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::CityStateData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::ConquerCityData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::ConquerCityData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::GovernmentData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::GovernmentData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::GreatPersonData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::GreatPersonData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::OtherPlayerData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::OtherPlayerData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerBeliefData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerBeliefData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerCivicData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerCivicData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerEraData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerEraData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerFeatureData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerFeatureData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerReligionData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerReligionData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlayerTechData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlayerTechData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PlotData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PlotData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::PolicyData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::PolicyData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::ProjectData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::ProjectData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::RandomEventData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::RandomEventData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::RockConcertData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::RockConcertData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::SpyData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::SpyData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::StrategyData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::StrategyData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::UnitData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::UnitData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::UnitImprovementBuildingData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::UnitImprovementBuildingData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::UnitImprovementData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::UnitImprovementData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::UnitPromotionData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::UnitPromotionData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::WMDData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::WMDData&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::WMDStrikeData&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::WMDStrikeData&);

} // namespace Serialization

namespace GameCore::Game::Gossip {

// Linux XP2 template Gossip.Default
// Linux XP2 RVA 0x29c8010
// Linux XP2 RVA 0x29c80e0
// Linux XP2 RVA 0x29c84a0
// Linux XP2 RVA 0x29c8630
// Linux XP2 RVA 0x29cbb00
// Linux XP2 RVA 0x29c8c70
// Linux XP2 RVA 0x29cdd30
// Linux XP2 RVA 0x29c8870
// Linux XP2 RVA 0x29c8930
// Linux XP2 RVA 0x29c8f90
// Linux XP2 RVA 0x29c9120
// Linux XP2 RVA 0x29cb680
// Linux XP2 RVA 0x29c9d60
// Linux XP2 RVA 0x29c95d0
// Linux XP2 RVA 0x29c92b0
// Linux XP2 RVA 0x29c9690
// Linux XP2 RVA 0x29ca500
// Linux XP2 RVA 0x29ca370
// Linux XP2 RVA 0x29c8260
// Linux XP2 RVA 0x29ca8d0
// Linux XP2 RVA 0x29c9430
// Linux XP2 RVA 0x29c99a0
// Linux XP2 RVA 0x29c9b20
// Linux XP2 RVA 0x29c9bd0
// Linux XP2 RVA 0x29ca050
// Linux XP2 RVA 0x29c9ef0
// Linux XP2 RVA 0x29c9fa0
// Linux XP2 RVA 0x29cbc70
// Linux XP2 RVA 0x29ccd30
// Linux XP2 RVA 0x29ccec0
// Linux XP2 RVA 0x29cdba0
// Linux XP2 RVA 0x29cb1c0
// Linux XP2 RVA 0x29c9820
// Linux XP2 RVA 0x29ca1e0
// Linux XP2 RVA 0x29cade0
// Linux XP2 RVA 0x29cbbc0
// Linux XP2 RVA 0x29caa60
// Linux XP2 RVA 0x29cb030
// Linux XP2 RVA 0x29cbe00
// Linux XP2 RVA 0x29cb4f0
// Linux XP2 RVA 0x29cb8c0
// Linux XP2 RVA 0x29cc360
// Linux XP2 RVA 0x29cbfa0
// Linux XP2 RVA 0x29cc4f0
// Linux XP2 RVA 0x29cc5b0
// Linux XP2 RVA 0x29cc670
// Linux XP2 RVA 0x29cc730
// Linux XP2 RVA 0x29cc7f0
// Linux XP2 RVA 0x29cc8b0
// Linux XP2 RVA 0x29cc970
// Linux XP2 RVA 0x29cca30
// Linux XP2 RVA 0x29ccaf0
// Linux XP2 RVA 0x29ccbb0
// Linux XP2 RVA 0x29cd350
// Linux XP2 RVA 0x29cd050
// Linux XP2 RVA 0x29cd110
// Linux XP2 RVA 0x29cd960
// Linux XP2 RVA 0x29cb360
// Linux XP2 RVA 0x29c8e00
// Linux XP2 RVA 0x29ca690
// Linux XP2 RVA 0x29caea0
// Linux XP2 RVA 0x29cd590
// Linux XP2 RVA 0x29cd7d0
// Linux XP2 RVA 0x29c8ad0
// Linux XP2 RVA 0x29cac10
// Linux XP2 RVA 0x29cc1c0
template<class T, GossipTypes idTypeT>
OccurrenceInstance<T, idTypeT>::OccurrenceInstance() : Occurrence(idTypeT) {}

// Linux XP2 template Gossip.Player
// Linux XP2 RVA 0x29c7df0
// Linux XP2 RVA 0x29c8050
// Linux XP2 RVA 0x29c8280
// Linux XP2 RVA 0x29c84c0
// Linux XP2 RVA 0x29cb8e0
// Linux XP2 RVA 0x29c8b00
// Linux XP2 RVA 0x29cdbc0
// Linux XP2 RVA 0x29c8650
// Linux XP2 RVA 0x29c8890
// Linux XP2 RVA 0x29c8e20
// Linux XP2 RVA 0x29c8fb0
// Linux XP2 RVA 0x29cb510
// Linux XP2 RVA 0x29c9bf0
// Linux XP2 RVA 0x29c9450
// Linux XP2 RVA 0x29c9140
// Linux XP2 RVA 0x29c95f0
// Linux XP2 RVA 0x29ca390
// Linux XP2 RVA 0x29ca200
// Linux XP2 RVA 0x29c8100
// Linux XP2 RVA 0x29ca6b0
// Linux XP2 RVA 0x29c92d0
// Linux XP2 RVA 0x29c9840
// Linux XP2 RVA 0x29c99c0
// Linux XP2 RVA 0x29c9b40
// Linux XP2 RVA 0x29c9fc0
// Linux XP2 RVA 0x29c9d80
// Linux XP2 RVA 0x29c9f10
// Linux XP2 RVA 0x29cbbe0
// Linux XP2 RVA 0x29ccbd0
// Linux XP2 RVA 0x29ccd50
// Linux XP2 RVA 0x29cd980
// Linux XP2 RVA 0x29cb050
// Linux XP2 RVA 0x29c96b0
// Linux XP2 RVA 0x29ca070
// Linux XP2 RVA 0x29cac40
// Linux XP2 RVA 0x29cbb20
// Linux XP2 RVA 0x29ca8f0
// Linux XP2 RVA 0x29caec0
// Linux XP2 RVA 0x29cbc90
// Linux XP2 RVA 0x29cb380
// Linux XP2 RVA 0x29cb6a0
// Linux XP2 RVA 0x29cc1f0
// Linux XP2 RVA 0x29cbe20
// Linux XP2 RVA 0x29cc380
// Linux XP2 RVA 0x29cc510
// Linux XP2 RVA 0x29cc5d0
// Linux XP2 RVA 0x29cc690
// Linux XP2 RVA 0x29cc750
// Linux XP2 RVA 0x29cc810
// Linux XP2 RVA 0x29cc8d0
// Linux XP2 RVA 0x29cc990
// Linux XP2 RVA 0x29cca50
// Linux XP2 RVA 0x29ccb10
// Linux XP2 RVA 0x29cd130
// Linux XP2 RVA 0x29ccee0
// Linux XP2 RVA 0x29cd070
// Linux XP2 RVA 0x29cd7f0
// Linux XP2 RVA 0x29cb1e0
// Linux XP2 RVA 0x29c8c90
// Linux XP2 RVA 0x29ca520
// Linux XP2 RVA 0x29cae00
// Linux XP2 RVA 0x29cd370
// Linux XP2 RVA 0x29cd5b0
// Linux XP2 RVA 0x29c8950
// Linux XP2 RVA 0x29caa80
// Linux XP2 RVA 0x29cbfc0
template<class T, GossipTypes idTypeT>
OccurrenceInstance<T, idTypeT>::OccurrenceInstance(PlayerTypes player)
    : Occurrence(idTypeT, player) {}

// Linux XP2 template Gossip.~OccurrenceInstance
// Linux XP2 RVA 0x29cc080
// RockConcert::Handler gives the concrete instance to shared_ptr<Occurrence>.
// Its deleter emits the implicit destructor and releases the payload string.

// Linux XP2 template Gossip.GetInstanceType
// Linux XP2 RVA 0x29c3c20
// Linux XP2 RVA 0x29c3d10
// Linux XP2 RVA 0x29c3f50
// Linux XP2 RVA 0x29c4050
// Linux XP2 RVA 0x29c63c0
// Linux XP2 RVA 0x29c44a0
// Linux XP2 RVA 0x29c7d00
// Linux XP2 RVA 0x29c4190
// Linux XP2 RVA 0x29c4260
// Linux XP2 RVA 0x29c46a0
// Linux XP2 RVA 0x29c47a0
// Linux XP2 RVA 0x29c6140
// Linux XP2 RVA 0x29c5040
// Linux XP2 RVA 0x29c4aa0
// Linux XP2 RVA 0x29c48a0
// Linux XP2 RVA 0x29c4b70
// Linux XP2 RVA 0x29c55e0
// Linux XP2 RVA 0x29c54e0
// Linux XP2 RVA 0x29c3e10
// Linux XP2 RVA 0x29c5830
// Linux XP2 RVA 0x29c49a0
// Linux XP2 RVA 0x29c4d70
// Linux XP2 RVA 0x29c4e70
// Linux XP2 RVA 0x29c4f40
// Linux XP2 RVA 0x29c52e0
// Linux XP2 RVA 0x29c5140
// Linux XP2 RVA 0x29c5210
// Linux XP2 RVA 0x29c6560
// Linux XP2 RVA 0x29c72e0
// Linux XP2 RVA 0x29c73e0
// Linux XP2 RVA 0x29c7c00
// Linux XP2 RVA 0x29c5e30
// Linux XP2 RVA 0x29c4c70
// Linux XP2 RVA 0x29c53e0
// Linux XP2 RVA 0x29c5b60
// Linux XP2 RVA 0x29c6490
// Linux XP2 RVA 0x29c5930
// Linux XP2 RVA 0x29c5d30
// Linux XP2 RVA 0x29c6660
// Linux XP2 RVA 0x29c4370
// Linux XP2 RVA 0x29c5a40
// Linux XP2 RVA 0x29c6040
// Linux XP2 RVA 0x29c6280
// Linux XP2 RVA 0x29c6990
// Linux XP2 RVA 0x29c6760
// Linux XP2 RVA 0x29c6870
// Linux XP2 RVA 0x29c6a90
// Linux XP2 RVA 0x29c6b60
// Linux XP2 RVA 0x29c6c30
// Linux XP2 RVA 0x29c6d00
// Linux XP2 RVA 0x29c6dd0
// Linux XP2 RVA 0x29c6ea0
// Linux XP2 RVA 0x29c6f70
// Linux XP2 RVA 0x29c7040
// Linux XP2 RVA 0x29c7110
// Linux XP2 RVA 0x29c71e0
// Linux XP2 RVA 0x29c7740
// Linux XP2 RVA 0x29c74e0
// Linux XP2 RVA 0x29c7600
// Linux XP2 RVA 0x29c7ac0
// Linux XP2 RVA 0x29c5f30
// Linux XP2 RVA 0x29c45a0
// Linux XP2 RVA 0x29c56f0
// Linux XP2 RVA 0x29c5c30
// Linux XP2 RVA 0x29c7880
// Linux XP2 RVA 0x29c79c0
template<class T, GossipTypes idTypeT>
GossipTypes OccurrenceInstance<T, idTypeT>::GetInstanceType() {
    return idTypeT;
}

// Linux XP2 template Gossip.CreateBase
// Linux XP2 RVA 0x29c4060
// Linux XP2 RVA 0x29c63d0
// Linux XP2 RVA 0x29c44b0
// Linux XP2 RVA 0x29c7d10
// Linux XP2 RVA 0x29c41a0
// Linux XP2 RVA 0x29c4270
// Linux XP2 RVA 0x29c46b0
// Linux XP2 RVA 0x29c47b0
// Linux XP2 RVA 0x29c6150
// Linux XP2 RVA 0x29c5050
// Linux XP2 RVA 0x29c4ab0
// Linux XP2 RVA 0x29c48b0
// Linux XP2 RVA 0x29c4b80
// Linux XP2 RVA 0x29c55f0
// Linux XP2 RVA 0x29c3e20
// Linux XP2 RVA 0x29c5840
// Linux XP2 RVA 0x29c49b0
// Linux XP2 RVA 0x29c4d80
// Linux XP2 RVA 0x29c4e80
// Linux XP2 RVA 0x29c4f50
// Linux XP2 RVA 0x29c52f0
// Linux XP2 RVA 0x29c5150
// Linux XP2 RVA 0x29c5220
// Linux XP2 RVA 0x29c6570
// Linux XP2 RVA 0x29c72f0
// Linux XP2 RVA 0x29c73f0
// Linux XP2 RVA 0x29c7c10
// Linux XP2 RVA 0x29c5e40
// Linux XP2 RVA 0x29c4c80
// Linux XP2 RVA 0x29c53f0
// Linux XP2 RVA 0x29c5b70
// Linux XP2 RVA 0x29c64a0
// Linux XP2 RVA 0x29c5940
// Linux XP2 RVA 0x29c5d40
// Linux XP2 RVA 0x29c6670
// Linux XP2 RVA 0x29c6050
// Linux XP2 RVA 0x29c6290
// Linux XP2 RVA 0x29c69a0
// Linux XP2 RVA 0x29c6770
// Linux XP2 RVA 0x29c7750
// Linux XP2 RVA 0x29c74f0
// Linux XP2 RVA 0x29c7610
// Linux XP2 RVA 0x29c7ad0
// Linux XP2 RVA 0x29c45b0
// Linux XP2 RVA 0x29c5700
// Linux XP2 RVA 0x29c5c40
// Linux XP2 RVA 0x29c7890
// Linux XP2 RVA 0x29c79d0
// Linux XP2 RVA 0x29c4380
// Linux XP2 RVA 0x29c5a50
// Linux XP2 RVA 0x29c3d20
// Linux XP2 RVA 0x29c3f60
// Linux XP2 RVA 0x29c54f0
// Linux XP2 RVA 0x29c6aa0
// Linux XP2 RVA 0x29c6b70
// Linux XP2 RVA 0x29c6c40
// Linux XP2 RVA 0x29c6d10
// Linux XP2 RVA 0x29c6de0
// Linux XP2 RVA 0x29c6eb0
// Linux XP2 RVA 0x29c6f80
// Linux XP2 RVA 0x29c7050
// Linux XP2 RVA 0x29c7120
// Linux XP2 RVA 0x29c71f0
// Linux XP2 RVA 0x29c5f40
// Linux XP2 RVA 0x29c3c30
// Linux XP2 RVA 0x29c6880
template<class T, GossipTypes idTypeT>
Occurrence* OccurrenceInstance<T, idTypeT>::CreateBase() {
    return new OccurrenceInstance();
}

// Linux XP2 template Gossip.Create
// Linux XP2 RVA 0x29c3f80
// Linux XP2 RVA 0x29c62b0
// Linux XP2 RVA 0x29c43d0
// Linux XP2 RVA 0x29c7c30
// Linux XP2 RVA 0x29c4080
// Linux XP2 RVA 0x29c41c0
// Linux XP2 RVA 0x29c45d0
// Linux XP2 RVA 0x29c46d0
// Linux XP2 RVA 0x29c6070
// Linux XP2 RVA 0x29c4f70
// Linux XP2 RVA 0x29c49d0
// Linux XP2 RVA 0x29c47d0
// Linux XP2 RVA 0x29c4ad0
// Linux XP2 RVA 0x29c5510
// Linux XP2 RVA 0x29c3d40
// Linux XP2 RVA 0x29c5720
// Linux XP2 RVA 0x29c48d0
// Linux XP2 RVA 0x29c4ca0
// Linux XP2 RVA 0x29c4da0
// Linux XP2 RVA 0x29c4ea0
// Linux XP2 RVA 0x29c5240
// Linux XP2 RVA 0x29c5070
// Linux XP2 RVA 0x29c5170
// Linux XP2 RVA 0x29c64c0
// Linux XP2 RVA 0x29c7210
// Linux XP2 RVA 0x29c7310
// Linux XP2 RVA 0x29c7af0
// Linux XP2 RVA 0x29c5d60
// Linux XP2 RVA 0x29c4ba0
// Linux XP2 RVA 0x29c5310
// Linux XP2 RVA 0x29c5a90
// Linux XP2 RVA 0x29c63f0
// Linux XP2 RVA 0x29c5860
// Linux XP2 RVA 0x29c5c60
// Linux XP2 RVA 0x29c6590
// Linux XP2 RVA 0x29c5f60
// Linux XP2 RVA 0x29c6170
// Linux XP2 RVA 0x29c68c0
// Linux XP2 RVA 0x29c6690
// Linux XP2 RVA 0x29c7630
// Linux XP2 RVA 0x29c7410
// Linux XP2 RVA 0x29c7530
// Linux XP2 RVA 0x29c79f0
// Linux XP2 RVA 0x29c44d0
// Linux XP2 RVA 0x29c5620
// Linux XP2 RVA 0x29c5b90
// Linux XP2 RVA 0x29c7770
// Linux XP2 RVA 0x29c78b0
// Linux XP2 RVA 0x29c4290
// Linux XP2 RVA 0x29c5960
// Linux XP2 RVA 0x29c3c70
// Linux XP2 RVA 0x29c3e40
// Linux XP2 RVA 0x29c5410
// Linux XP2 RVA 0x29c69c0
// Linux XP2 RVA 0x29c6ac0
// Linux XP2 RVA 0x29c6b90
// Linux XP2 RVA 0x29c6c60
// Linux XP2 RVA 0x29c6d30
// Linux XP2 RVA 0x29c6e00
// Linux XP2 RVA 0x29c6ed0
// Linux XP2 RVA 0x29c6fa0
// Linux XP2 RVA 0x29c7070
// Linux XP2 RVA 0x29c7140
// Linux XP2 RVA 0x29c5e60
// Linux XP2 RVA 0x29c3b00
// Linux XP2 RVA 0x29c6790
template<class T, GossipTypes idTypeT>
OccurrenceInstance<T, idTypeT>* OccurrenceInstance<T, idTypeT>::Create(PlayerTypes player) {
    return new OccurrenceInstance(player);
}

// Linux XP2 template Gossip.GetOtherPlayer
// Linux XP2 RVA 0x29c82b0
// Linux XP2 RVA 0x29c84f0
// Linux XP2 RVA 0x29cb910
// Linux XP2 RVA 0x29c8b30
// Linux XP2 RVA 0x29cdbf0
// Linux XP2 RVA 0x29c8680
// Linux XP2 RVA 0x29c88c0
// Linux XP2 RVA 0x29c8e50
// Linux XP2 RVA 0x29c8fe0
// Linux XP2 RVA 0x29cb540
// Linux XP2 RVA 0x29c9c20
// Linux XP2 RVA 0x29c9480
// Linux XP2 RVA 0x29c9170
// Linux XP2 RVA 0x29c9620
// Linux XP2 RVA 0x29ca3c0
// Linux XP2 RVA 0x29ca230
// Linux XP2 RVA 0x29ca6e0
// Linux XP2 RVA 0x29ccd80
// Linux XP2 RVA 0x29cd9b0
// Linux XP2 RVA 0x29cb080
// Linux XP2 RVA 0x29c96e0
// Linux XP2 RVA 0x29ca0a0
// Linux XP2 RVA 0x29cac70
// Linux XP2 RVA 0x29cbb50
// Linux XP2 RVA 0x29ca920
// Linux XP2 RVA 0x29caef0
// Linux XP2 RVA 0x29cbcc0
// Linux XP2 RVA 0x29c8990
// Linux XP2 RVA 0x29caab0
// Linux XP2 RVA 0x29cb3b0
// Linux XP2 RVA 0x29cb6d0
// Linux XP2 RVA 0x29cc220
// Linux XP2 RVA 0x29cbe50
// Linux XP2 RVA 0x29cc000
// Linux XP2 RVA 0x29cc3b0
// Linux XP2 RVA 0x29cc540
// Linux XP2 RVA 0x29cc600
// Linux XP2 RVA 0x29cc6c0
// Linux XP2 RVA 0x29cc780
// Linux XP2 RVA 0x29cc840
// Linux XP2 RVA 0x29cc900
// Linux XP2 RVA 0x29cc9c0
// Linux XP2 RVA 0x29cca80
// Linux XP2 RVA 0x29ccb40
// Linux XP2 RVA 0x29cd160
// Linux XP2 RVA 0x29ccf10
// Linux XP2 RVA 0x29cd0a0
// Linux XP2 RVA 0x29cd820
// Linux XP2 RVA 0x29cb210
// Linux XP2 RVA 0x29c8cc0
// Linux XP2 RVA 0x29ca550
// Linux XP2 RVA 0x29cae30
// Linux XP2 RVA 0x29cd3a0
// Linux XP2 RVA 0x29cd5e0
template<class T, GossipTypes idTypeT>
PlayerTypes OccurrenceInstance<T, idTypeT>::GetOtherPlayer() const {
    return PlayerTypes::NO_PLAYER;
}

template<>
PlayerTypes OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ALLIED>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT>::GetOtherPlayer() const;
template<>
PlayerTypes OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>::GetOtherPlayer() const;

} // namespace GameCore::Game::Gossip
