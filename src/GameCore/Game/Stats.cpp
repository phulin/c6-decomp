#include "GameCore/Definitions/Functions.hpp"
#include "c6elems.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x2a1c010
void GameCore::Game::Stats::DoTurn() {
}

namespace GameCore::Game {

uint Stats::ms_uiComponentIndex = ~0u;
uint Stats::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a1b7f0
Stats * Stats::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Stats.cpp",
        69, 51, 0) Stats();
}

// Linux XP2 RVA 0x2a1b860
Stats::Stats()
    : m_syncArchive(*this, AutoVariableString("GameStats"), AutoVariable::GetSyncManager()),
      m_aiNumUnitsConstructed(AutoVariableString("m_aiNumUnitsConstructed"), m_syncArchive),
      m_wondersBuilt(AutoVariableString("m_wondersBuilt"), m_syncArchive),
      m_TotalAlliancesFormed(AutoVariableString("m_TotalAlliancesFormed"), m_syncArchive),
      m_TotalEmergencyAlliancesFormed(AutoVariableString("m_TotalEmergencyAlliancesFormed"), m_syncArchive),
      m_TotalFreeCities(AutoVariableString("m_TotalFreeCities"), m_syncArchive),
      m_SmallestEmergencyAllianceSize(AutoVariableString("m_SmallestEmergencyAllianceSize"), m_syncArchive),
      m_LargestEmergencyAllianceSize(AutoVariableString("m_LargestEmergencyAllianceSize"), m_syncArchive),
      m_AverageEmergencyAllianceSize(AutoVariableString("m_AverageEmergencyAllianceSize"), m_syncArchive),
      m_NumUnitsKilled(AutoVariableString("m_NumUnitsKilled"), m_syncArchive) {}

// Linux XP2 RVA 0x2a1bc40
// Linux XP2 RVA 0x2a1bd80
Stats::~Stats() {
    Uninitialize();
}

// Linux XP2 RVA 0x2a1b730
const GameCore::Game::Stats & Stats::Get() {
    return *static_cast<const Stats*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b750
GameCore::Game::Stats & Stats::Edit() {
    return *static_cast<Stats*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b770
void Stats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a1c4d0
GameCore::Game::Instance & Stats::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2c88de0
int GameCore::Game::Stats::GetTotalAlliancesFormed() const { return m_TotalAlliancesFormed.get(); }

// Linux XP2 RVA 0x2c88df0
int GameCore::Game::Stats::GetTotalEmergencyAlliances() const { return m_TotalEmergencyAlliancesFormed.get(); }

// Linux XP2 RVA 0x2c88e00
int GameCore::Game::Stats::GetTotalFreeCities() const { return m_TotalFreeCities.get(); }

// Linux XP2 RVA 0x2c88e10
int GameCore::Game::Stats::GetSmallestEmergencyAllianceSize() const { return m_SmallestEmergencyAllianceSize.get(); }

// Linux XP2 RVA 0x2c88e20
int GameCore::Game::Stats::GetLargestEmergencyAllianceSize() const { return m_LargestEmergencyAllianceSize.get(); }

// Linux XP2 RVA 0x2c88e30
float GameCore::Game::Stats::GetAverageEmergencyAllianceSize() const {
    return m_AverageEmergencyAllianceSize.get();
}

// Linux XP2 RVA 0x241f0f0
int GameCore::Game::Stats::GetNumUnitsKilled() const { return m_NumUnitsKilled.get(); }

namespace GameCore::Game {

// Linux XP2 RVA 0x2a1bda0
void Stats::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_STATS).GetBits());
    m_buildingConstructedHandle = EditParent().GetSignals().OnBuildingConstructed.Subscribe(
        Message::Slot(this, &Stats::OnBuildingConstructed));
    Reset();
}

// Linux XP2 RVA 0x2a1bee0
void Stats::Reset() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_aiNumUnitsConstructed.edit().clear();
    m_aiNumUnitsConstructed.edit().resize(units.GetCount(), 0);
    m_wondersBuilt.edit().Reset(0);
    m_TotalAlliancesFormed = 0;
    m_TotalEmergencyAlliancesFormed = 0;
    m_TotalFreeCities = 0;
    m_SmallestEmergencyAllianceSize = 0;
    m_LargestEmergencyAllianceSize = 0;
    m_AverageEmergencyAllianceSize = 0.0f;
    m_NumUnitsKilled.edit() = 0;
}

// Linux XP2 RVA 0x2a1c020
void Stats::UnitConstructed(const Unit::Instance* unit) {
    if (unit) IncrementNumUnitsConstructed(unit->GetType());
}

// Linux XP2 RVA 0x2a1be80
void Stats::OnBuildingConstructed(City::Instance*, BuildingTypes building, int plotIndex, bool original) {
    if (original && building != BuildingTypes::NO_BUILDING && plotIndex >= 0) {
        ++m_wondersBuilt.edit()[static_cast<int>(building)];
    }
}

// Linux XP2 RVA 0x2a1beb0
void Stats::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_buildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2a1c040
void Stats::IncrementNumUnitsConstructed(UnitTypes unit) {
    const auto count = Definitions::GetUnitDefinitions().GetCount();
    const auto index = static_cast<uint>(unit);
    if (count > index) ++m_aiNumUnitsConstructed.edit()[index];
}

// Linux XP2 RVA 0x2a1c080
void Stats::OnCombatOccuredBeforeSignal(const Combat::Results& result) {
    if ((result.GetUnit(Combat::MEMBER_ATTACKER) && result.GetUnit(Combat::MEMBER_ATTACKER)->IsDelayedDeath()) ||
        (result.GetUnit(Combat::MEMBER_DEFENDER) && result.GetUnit(Combat::MEMBER_DEFENDER)->IsDelayedDeath())) {
        int& killed = m_NumUnitsKilled.edit();
        killed = static_cast<int>(killed + 1u);
    }
}

// Linux XP2 RVA 0x28bcd80
int Stats::GetNumBuildingsBuilt(GameCore::BuildingTypes building) const {
    return m_wondersBuilt.get()[static_cast<int>(building)];
}

// Linux XP2 RVA 0x29c7510
int Stats::GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const {
    return m_aiNumUnitsConstructed.get()[static_cast<uint>(eUnit)];
}

} // namespace GameCore::Game
