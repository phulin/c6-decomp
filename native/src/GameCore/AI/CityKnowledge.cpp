#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x206f300
bool GameCore::AI::CityKnowledge::IsOccupied() const {
    return m_isOccupied;
}

// Linux XP2 RVA 0x20def20
int GameCore::AI::CityKnowledge::TimeSinceSeen() const {
    return m_turnsSinceObservation;
}

// Linux XP2 RVA 0x21b6ec0
int GameCore::AI::CityKnowledge::GetPopulation() const {
    return m_population;
}

// Linux XP2 RVA 0x21d6670
bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    return m_isOriginalCapital;
}

// Linux XP2 RVA 0x21d6680
bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    return m_isCapital;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffe270
void CityKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x1ffe870
int CityKnowledge::GetNumDistricts() const {
    return int(std::count(m_cityDistricts.begin(), m_cityDistricts.end(), 1));
}

// Linux XP2 RVA 0x2002e00
int CityKnowledge::GetNumDefensiveDistricts() const {
    return int(m_cityDefenses.size());
}

// Linux XP2 RVA 0x2003a00
GameCore::Player::CityID CityKnowledge::GetId() const {
    return m_id;
}

// Linux XP2 RVA 0x2003a10
GameCore::PlayerTypes CityKnowledge::GetOwner() const {
    return PlayerTypes(m_id.GetOwner());
}

// Linux XP2 RVA 0x2004110
bool CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    return m_id.GetPlayer() == player;
}

// Linux XP2 RVA 0x20b3e40
GameCore::FixedPoint CityKnowledge::GetLoyaltyChange() const {
    return m_loyaltyChangePerTurn;
}

// Linux XP2 RVA 0x20b3e60
GameCore::PlayerTypes CityKnowledge::GetNextHighestIdentity() const {
    return m_nextCivIdentity;
}

// Linux XP2 RVA 0x20b3e70
GameCore::FixedPoint CityKnowledge::GetLoyalty() const {
    return m_currentLoyalty;
}

// Linux XP2 RVA 0x20def30
GameCore::ReligionTypes CityKnowledge::GetReligion() const {
    return m_cityReligion;
}

// Linux XP2 RVA 0x21d6690
int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    return m_expectedYield.at(int(yieldType));
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffdeb0
CityKnowledge::CityKnowledge()
    : m_currentLoyalty(0), m_loyaltyChangePerTurn(0), m_nextCivIdentity(PlayerTypes{-1}) {
    // Standalone observations can be constructed before a repository is bound.
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return;
    const auto buildings = Definitions::GetBuildingDefinitions().GetCount();
    const auto districts = Definitions::GetDistrictDefinitions().GetCount();
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    m_hasBuildings.assign(buildings, false);
    m_buildingsInProgress.assign(buildings, false);
    m_cityDistricts.assign(districts, 0);
    m_expectedYield.assign(yields, 0);
    m_greatWorksInCity.clear();
    m_ownedResources.Reset(0);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2004100
const GameCore::PlotCoord & GameCore::AI::CityKnowledge::GetLocation() const { return m_location; }

// Linux XP2 RVA 0x21d66c0
const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const { return m_greatWorksInCity; }

// Linux XP2 RVA 0x21d66d0
const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const { return m_ownedResources; }
