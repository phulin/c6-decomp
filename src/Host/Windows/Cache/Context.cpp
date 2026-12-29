#include "GameCore/Cache/Unit/RockBand.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "GameCore/Cache/Game/Eras.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "auto/GameCore/Cache/Context/Functions.inl"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721e10
const Map::Player::Visibility::Manager& GetPlayerVisibility() {
    return GetInstance().GetPlayerVisibility();
}

// Linux XP2 RVA 0x2721e70
const Unit::Instance* GetUnit(const GameCore::Player::ComponentID& id) {
    if (!id.IsValid() || !IsInitialized()) return nullptr;
    const auto& player = GetInstance().GetPlayer(id.GetOwner());
    return player.GetUnits().Find(id.GetID());
}

} // namespace GameCore::Cache::Context

// The Windows Lua bindings call these accessors across translation units.

namespace GameCore::Cache::City {

int Growth::GetHousingFromGreatWorks() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatWorks;
}

int Growth::GetTurnsUntilGrowth() const {
    return m_kValues.m_kVariants.m_iTurnsUntilGrowth;
}

int Growth::GetTurnsUntilStarvation() const {
    return m_kValues.m_kVariants.m_iTurnsUntilStarvation;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

int Culture::GetTurnsUntilExpansion() const {
    return m_kValues.m_kVariants.m_iTurnsUntilExpansion;
}

int Culture::GetNextPlot() const {
    return m_kValues.m_kVariants.m_iNextPlotToAcquire;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::Player {

int Trade::GetNumOutgoingRoutes() const {
    return m_Variants.m_iNumOutgoingRoutes;
}

int Trade::GetOutgoingRouteCapacity() const {
    return m_Variants.m_iOutgoingRouteCapacity;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Game {

int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}

int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Unit {

GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}

GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

int RockBand::GetRockBandLevel() const {
    return m_Variants.m_iRockBandLevel;
}

int RockBand::GetAlbumSales() const {
    return m_Variants.m_iAlbumSales;
}

} // namespace GameCore::Cache::Unit
