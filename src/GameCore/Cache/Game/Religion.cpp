#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Game/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "au/GameCore/Cache/Game/Religion.cpp.h"

namespace GameCore::Cache::Game {



// Linux XP2 RVA 0x2766d00
void Religion::Initialize(const GameCore::Game::Religion* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x2766d10
void Religion::Fill(const GameCore::Game::Religion* pkGame, Values& kValues, bool) {
    const auto& vReligions = pkGame->m_kReligions.get();
    const uint uiCount = vReligions.size();
    kValues.m_Religions.resize(uiCount);
    auto* pkEntry = kValues.m_Religions.data();
    for (uint i = 0; i < uiCount; ++i, ++pkEntry) {
        const auto& kSource = vReligions[i];
        const auto eReligion = kSource.m_eReligion;
        pkEntry->m_eReligion = eReligion;
        pkEntry->m_eFounder = kSource.m_eFounder;
        pkEntry->m_iTurnFounded = kSource.m_iTurnFounded;
        pkEntry->m_szCustomName = pkGame->GetReligion(eReligion)->GetName();
        pkEntry->m_Beliefs = kSource.m_Beliefs;
    }
}

// Linux XP2 RVA 0x2766df0
void Religion::Uninitialize() {}

// Linux XP2 RVA 0x2766e00
void Religion::Update(const GameCore::Game::Religion* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x2766e30
void Religion::Check(const GameCore::Game::Religion* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x2766e80
void Religion::Update(const ReligionList& kReligions) { m_kValues.m_Religions = kReligions; }

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
Religion::Religion() = default;
}

namespace GameCore::Cache::Game {
Religion::~Religion() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2767090
int Religion::GetMinimumFaithNextPantheon() const {
    return GameCore::Game::Religion::Get().GetMinimumFaithNextPantheon();
}

// Linux XP2 RVA 0x2766e90
void Religion::GetReligions(GameCore::Cache::Game::Religion::ReligionList & kReligions) const {
    kReligions = m_kValues.m_Religions;
}

// Linux XP2 RVA 0x2766f60
bool Religion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().HasBeenFounded(eReligion);
}

// Linux XP2 RVA 0x2766f80
bool Religion::HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    return GameCore::Game::Religion::Get().HasBeliefEachType(eReligion, ePlayer);
}

// Linux XP2 RVA 0x2766fa0
bool Religion::IsInSomePantheon(GameCore::BeliefTypes eBelief) const {
    return GameCore::Game::Religion::Get().IsInSomePantheon(eBelief);
}

// Linux XP2 RVA 0x2767050
bool Religion::IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().IsNewTypeForReligion(eBelief, eReligion);
}

// Linux XP2 RVA 0x2767070
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    return GameCore::Game::Religion::Get().IsTooManyForReligion(eBelief, eReligion);
}

} // namespace GameCore::Cache::Game
