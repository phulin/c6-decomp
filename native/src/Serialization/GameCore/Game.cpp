#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/Fallout/Instance.hpp"
#include "GameCore/Game/Fallout/NuclearReactors.hpp"
#include "GameCore/Game/Gossip/AnarchyData.hpp"
#include "GameCore/Game/Gossip/ArtifactData.hpp"
#include "GameCore/Game/Gossip/CityBuildingData.hpp"
#include "GameCore/Game/Gossip/CityData.hpp"
#include "GameCore/Game/Gossip/CityDistrictData.hpp"
#include "GameCore/Game/Gossip/CityStateData.hpp"
#include "GameCore/Game/Gossip/ConquerCityData.hpp"
#include "GameCore/Game/Gossip/GovernmentData.hpp"
#include "GameCore/Game/Gossip/GreatPersonData.hpp"
#include "GameCore/Game/Gossip/OtherPlayerData.hpp"
#include "GameCore/Game/Gossip/PlayerBeliefData.hpp"
#include "GameCore/Game/Gossip/PlayerCivicData.hpp"
#include "GameCore/Game/Gossip/PlayerEraData.hpp"
#include "GameCore/Game/Gossip/PlayerFeatureData.hpp"
#include "GameCore/Game/Gossip/PlayerReligionData.hpp"
#include "GameCore/Game/Gossip/PlayerTechData.hpp"
#include "GameCore/Game/Gossip/PlotData.hpp"
#include "GameCore/Game/Gossip/PolicyData.hpp"
#include "GameCore/Game/Gossip/RandomEventData.hpp"
#include "GameCore/Game/Gossip/SpyData.hpp"
#include "GameCore/Game/Gossip/UnitData.hpp"
#include "GameCore/Game/Gossip/UnitImprovementData.hpp"
#include "GameCore/Game/Gossip/UnitPromotionData.hpp"
#include "GameCore/Game/Gossip/WMDData.hpp"
#include "GameCore/Game/Gossip/WMDStrikeData.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2646140
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::ResourceMonopolySummary& value) {
    const int version = 2;
    stream << version;
    stream << value.m_ePlayer;
    stream << value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x2646180
IStream& operator>>(IStream& stream, GameCore::Game::Economic::ResourceMonopolySummary& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x26461c0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerIndustry& value) {
    const int version = 2;
    stream << version;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    return stream;
}

// Linux XP2 RVA 0x29a7ff0
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Instance& value) {
    const int version = 4;
    stream << version;
    stream << value.iTurnsRemaining;
    stream << value.bPreventWork;
    return stream;
}

// Linux XP2 RVA 0x29a8070
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::NuclearReactors& value) {
    const int version = 4;
    stream << version;
    stream << value.iPlotIndex;
    stream << value.eBuildingOwner;
    stream << value.iBuildingAge;
    stream << value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29a80d0
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::NuclearReactors& value) {
    int version;
    stream >> version;
    stream >> value.iPlotIndex;
    stream >> value.eBuildingOwner;
    stream >> value.iBuildingAge;
    stream >> value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29b5e30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AnarchyData& value) {
    const int version = 6;
    stream << version;
    stream << value.eOldGov;
    stream << value.eNewGov;
    stream << value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5e80
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AnarchyData& value) {
    int version;
    stream >> version;
    stream >> value.eNewGov;
    stream >> value.eOldGov;
    stream >> value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5ed0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ArtifactData& value) {
    const int version = 6;
    stream << version;
    stream << value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f00
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ArtifactData& value) {
    int version;
    stream >> version;
    stream >> value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityData& value) {
    const int version = 6;
    stream << version;
    stream << value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f60
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f90
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityBuildingData& value) {
    const int version = 6;
    stream << version;
    stream << value.cityID;
    stream << value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b5fd0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b6010
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityDistrictData& value) {
    const int version = 6;
    stream << version;
    stream << value.cityID;
    stream << value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6050
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityDistrictData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6090
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityStateData& value) {
    const int version = 6;
    stream << version;
    stream << value.eCityState;
    stream << value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b60d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityStateData& value) {
    int version;
    stream >> version;
    stream >> value.eCityState;
    stream >> value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b6110
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ConquerCityData& value) {
    const int version = 6;
    stream << version;
    stream << value.eOldOwner;
    stream << value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6150
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ConquerCityData& value) {
    int version;
    stream >> version;
    stream >> value.eOldOwner;
    stream >> value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6190
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GovernmentData& value) {
    const int version = 6;
    stream << version;
    stream << value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GovernmentData& value) {
    int version;
    stream >> version;
    stream >> value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GreatPersonData& value) {
    const int version = 6;
    stream << version;
    stream << value.eUnitType;
    stream << value.eGreatPersonClassType;
    stream << value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6240
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GreatPersonData& value) {
    int version;
    stream >> version;
    stream >> value.eUnitType;
    stream >> value.eGreatPersonClassType;
    stream >> value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6290
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OtherPlayerData& value) {
    const int version = 6;
    stream << version;
    stream << value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OtherPlayerData& value) {
    int version;
    stream >> version;
    stream >> value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerBeliefData& value) {
    const int version = 6;
    stream << version;
    stream << value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6320
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerBeliefData& value) {
    int version;
    stream >> version;
    stream >> value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6350
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerCivicData& value) {
    const int version = 6;
    stream << version;
    stream << value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b6380
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerCivicData& value) {
    int version;
    stream >> version;
    stream >> value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b63b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerEraData& value) {
    const int version = 6;
    stream << version;
    stream << value.eOldEra;
    stream << value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b63f0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerEraData& value) {
    int version;
    stream >> version;
    stream >> value.eOldEra;
    stream >> value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b6430
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerFeatureData& value) {
    const int version = 6;
    stream << version;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6460
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerFeatureData& value) {
    int version;
    stream >> version;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6490
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerReligionData& value) {
    const int version = 6;
    stream << version;
    stream << value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerReligionData& value) {
    int version;
    stream >> version;
    stream >> value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerTechData& value) {
    const int version = 6;
    stream << version;
    stream << value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6520
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerTechData& value) {
    int version;
    stream >> version;
    stream >> value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6550
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlotData& value) {
    const int version = 6;
    stream << version;
    stream << value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b6580
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlotData& value) {
    int version;
    stream >> version;
    stream >> value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b65b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PolicyData& value) {
    const int version = 6;
    stream << version;
    stream << value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b65e0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PolicyData& value) {
    int version;
    stream >> version;
    stream >> value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b6690
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RandomEventData& value) {
    const int version = 6;
    stream << version;
    stream << value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b66c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RandomEventData& value) {
    int version;
    stream >> version;
    stream >> value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b67b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::SpyData& value) {
    const int version = 6;
    stream << version;
    stream << value.eSpyPlayer;
    stream << value.cityID;
    stream << value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b6800
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::SpyData& value) {
    int version;
    stream >> version;
    stream >> value.eSpyPlayer;
    stream >> value.cityID;
    stream >> value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b68e0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDData& value) {
    const int version = 6;
    stream << version;
    stream << value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6910
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDData& value) {
    int version;
    stream >> version;
    stream >> value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6940
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDStrikeData& value) {
    const int version = 6;
    stream << version;
    stream << value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b6970
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDStrikeData& value) {
    int version;
    stream >> version;
    stream >> value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b69a0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitData& value) {
    const int version = 6;
    stream << version;
    stream << value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b69d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b6a00
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementData& value) {
    const int version = 6;
    stream << version;
    stream << value.eUnit;
    stream << value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6a40
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6be0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitPromotionData& value) {
    const int version = 6;
    stream << version;
    stream << value.eUnit;
    stream << value.ePromotion;
    return stream;
}

// Linux XP2 RVA 0x29b6c20
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitPromotionData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.ePromotion;
    return stream;
}

} // namespace Serialization
