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
