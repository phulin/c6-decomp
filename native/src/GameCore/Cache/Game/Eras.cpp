#include "GameCore/Cache/Game/Eras.hpp"
#include "GameCore/Cache/GameEras/EventStream/Entry.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"

// Linux XP2 RVA 0x274aad0
void GameCore::Cache::Game::Eras::Uninitialize() {
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x274a220
void Eras::Initialize(const GameCore::Game::Eras * pkEras, bool bInitializeChildObjects) {
    Fill(pkEras, m_kValues, false);
}

// Linux XP2 RVA 0x274aae0
void Eras::Update(const GameCore::Game::Eras * pkEras, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkEras, m_kValues);
    Fill(pkEras, m_kValues, false);
}

// Linux XP2 RVA 0x274ab10
void Eras::Check(const GameCore::Game::Eras * pkEras, const GameCore::Cache::Game::Eras::Values & kValues) {
    Values scratch;
    Fill(pkEras, scratch, false);
}

// Linux XP2 RVA 0x274ab70
void Eras::Update(const GameCore::Cache::GameEras::EventStream::Entry & kEventEntry) {
    m_kValues = kEventEntry.m_kValues;
}

// Linux XP2 RVA 0x274ab80
GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_kValues.m_kVariants.m_eCurrentEra;
}

// Linux XP2 RVA 0x274ab90
int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}

// Linux XP2 RVA 0x274aba0
int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}

// Linux XP2 RVA 0x274abb0
int Eras::GetCurrentEraMaximumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMaximumEndTurn;
}

// Linux XP2 RVA 0x274abc0
int Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersMoreAdvanced;
}

// Linux XP2 RVA 0x274abd0
int Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    return m_kValues.m_kVariants.m_iCurrentEraNumPlayersAsOrLessAdvanced;
}

// Linux XP2 RVA 0x274abe0
int Eras::GetNextEraCountdown() const {
    return m_kValues.m_kVariants.m_iNextEraCountdown;
}

// Linux XP2 RVA 0x274bc80
GameCore::EraTypes Eras::GetFinalEra() const {
    return m_kValues.m_kVariants.m_eFinalEra;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x274a200
Eras::Eras() = default;

// Linux XP2 RVA 0x274a210
Eras::~Eras() = default;

} // namespace GameCore::Cache::Game
