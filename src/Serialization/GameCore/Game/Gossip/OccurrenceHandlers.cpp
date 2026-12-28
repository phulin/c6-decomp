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
#include "au/Serialization/GameCore/Game/Gossip/OccurrenceHandlers.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_OccurrenceHandlers = 6;

// Linux XP2 RVA 0x29b5e30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AnarchyData& value) {
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
    stream << CurrentVersion_Game_Gossip_OccurrenceHandlers;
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
