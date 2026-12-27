#include "GameCore/City/Buildings.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/AI/CityKnowledgeOwner.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Enum.inl"
#include "Serialization/Sequence.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include <algorithm>
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariable/ToString.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "au/GameCore/AI/CityKnowledgeText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream & stream) const {
    const uint version = 7;
    stream << version;
    Serialization::EnumToStream(stream, m_id.GetOwner());
    stream << m_id.GetID();
    stream << m_turnsSinceObservation;
    stream << m_population;
    stream << m_location;
    stream << m_region;
    stream << m_isOriginalCapital;
    stream << m_isCapital;
    stream << m_isOccupied;
    stream << m_cityReligion;
    stream << m_currentLoyalty;
    stream << m_loyaltyChangePerTurn;
    stream << m_nextCivIdentity;
    stream << m_cityDefenses;
    Serialization::WriteIndexHashArray(stream, &m_expectedYield.front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_hasBuildings.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_buildingsInProgress.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_cityDistricts.front(),
                                       Definitions::GetDistrictDefinitions());
    stream << m_greatWorksInCity;
    stream << m_ownedResources;
}

// Linux XP2 RVA 0x1ffc990
void CityKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    GameCore::PlayerTypes owner;
    uint id;
    Serialization::EnumFromStream(stream, owner);
    stream >> id;
    m_id = GameCore::Player::CityID(owner, id);
    stream >> m_turnsSinceObservation;
    stream >> m_population;
    stream >> m_location;
    stream >> m_region;
    Serialization::ReadVersioned(stream, m_isOriginalCapital, version, 5, false);
    stream >> m_isCapital;
    Serialization::ReadVersioned(stream, m_isOccupied, version, 4, false);
    Serialization::ReadVersioned(stream, m_cityReligion, version, 2,
                                 GameCore::ReligionTypes(-1));
    Serialization::ReadVersioned(stream, m_currentLoyalty, version, 6,
                                 GameCore::FixedPoint(100));
    Serialization::ReadVersioned(stream, m_loyaltyChangePerTurn, version, 6,
                                 GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_nextCivIdentity, version, 6,
                                 GameCore::PlayerTypes(-1));
    stream >> m_cityDefenses;
    Serialization::ReadIndexHashArray(stream, &m_expectedYield.front(),
                                      Definitions::GetYieldDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_hasBuildings.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_buildingsInProgress.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArrayVersioned(stream, &m_cityDistricts.front(),
                                               Definitions::GetDistrictDefinitions(), version, 3, 0);
    Serialization::ReadVersioned(stream, m_greatWorksInCity, version, 7, m_greatWorksInCity);
    Serialization::ReadVersioned(stream, m_ownedResources, version, 7, m_ownedResources);
}

// Linux XP2 RVA 0x1ffd9d0
AutoVariableString CityKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("City %d %d at %d %d, Region %d, %s capital, Pop %d, last seen %d, religion %d, yields: ",
        m_id.GetOwner(), m_id.GetID(), m_location.x, m_location.y, m_region,
        (m_isCapital ? "Is" : "Is not"), m_population, m_turnsSinceObservation, m_cityReligion);
    text << m_expectedYield;
    text.append("Bldgs: ");
    text << m_hasBuildings;
    text << m_buildingsInProgress;
    text.append("Districts: ");
    text << m_cityDistricts;
    text.append_sprintf("Religion %d, Defenses: ", m_cityReligion);
    for (auto defense = m_cityDefenses.begin(), end = m_cityDefenses.end(); defense != end; ++defense) {
        text.append_sprintf("District %d %d type %d Garrison %3.1f, Outer Def %3.1f, Attack %3.1f ",
                defense->DistrictId.GetOwner(), defense->DistrictId.GetID(), defense->District,
                defense->GarrisonDefense.AsFloat(), defense->OuterDefense.AsFloat(), defense->AttackStrength.AsFloat());
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd980
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
