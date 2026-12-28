#include "GameCore/Random.hpp"
#include "GameCore/RandomAccess.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/ContainerStreams.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Random.cpp.h"

// Linux XP2 RVA 0x2d48a20
void GameCore::Random::Write(Serialization::OStream& kStream) const {
    const uint32 uiVersion = 1;
    kStream << uiVersion;
    kStream << m_ulRandomSeed;
    kStream << m_ulCallCount;
    kStream << m_ulResetCount;
    kStream << m_bSynchronous;
    const bool bHasSeedHistory = false;
    kStream << bHasSeedHistory;
}

// Linux XP2 RVA 0x2d48ab0
void GameCore::Random::Read(Serialization::IStream& kStream) {
    Reset(0);
    uint32 uiVersion;
    kStream >> uiVersion;
    kStream >> m_ulRandomSeed;
    kStream >> m_ulCallCount;
    kStream >> m_ulResetCount;
    kStream >> m_bSynchronous;
    bool bHasSeedHistory;
    kStream >> bHasSeedHistory;
    if (bHasSeedHistory) {
        SeedHistory kSeedHistory;
        kStream >> kSeedHistory;
    }
}



// Linux XP2 RVA 0x2d48c10
GameCore::Random::Random() : m_ulRandomSeed(0), m_ulCallCount(0), m_ulResetCount(0),
                             m_uiLockCount(0), m_bSynchronous(false) {
    Reset(0);
}



// Linux XP2 RVA 0x2d48c30
void GameCore::Random::Reset(SeedType ulSeed) {
    m_ulRandomSeed = ulSeed;
    ++m_ulResetCount;
}



// Linux XP2 RVA 0x2d48cb0
// Linux XP2 RVA 0x2d48cd0
GameCore::Random::~Random() { Uninitialize(); }

// Linux XP2 RVA 0x2d48cf0
void GameCore::Random::Initialize(SeedType ulSeed) {
    Reset(ulSeed);
    m_ulCallCount = 0;
    m_ulResetCount = 0;
    m_uiLockCount = 0;

    auto* pkLogging = Context::Globals::GetLogging();
    pkLogging->SetLogFileName(0xfcf144abu, L"RandCalls.csv", 0,
                              "Game Turn, Range, Value, Seed, Type, Location");
    Context::Globals::GetLogging()->SetTypeEnabled(0xfcf144abu, true);
}

// Linux XP2 RVA 0x2d48d60
GameCore::Random::IntRange GameCore::Random::Get(IntRange usNum, const char* pszLog) {
    ++m_ulCallCount;
    const SeedType ulNextSeed = m_ulRandomSeed * 0x41c64e6du + 0x3039u;
    const IntRange usValue = static_cast<IntRange>(((ulNextSeed >> 16) * usNum) >> 16);

    auto* pkLogFile = Context::Globals::GetLogging()->GetLogFile(0xfcf144abu);
    if (pkLogFile && pkLogFile->IsEnabled() && m_bSynchronous) {
        auto* pkGame = Context::Globals::GetGame();
        pkLogFile->Message("%d, %u, %u, %u, %s, %s\n",
                           pkGame->GetCurrentGameTurn(), usNum, usValue, GetSeed(),
                           m_bSynchronous ? "sync" : "async",
                           pszLog ? pszLog : "Unknown");
    }

    m_ulRandomSeed = ulNextSeed;
    return usValue;
}



// Linux XP2 RVA 0x2d48e70
void GameCore::Random::Reseed(SeedType ulNewValue) {
    ++m_ulResetCount;
    m_ulRandomSeed = ulNewValue;
}





















namespace GameCore {





} // namespace GameCore

// Linux XP2 RVA 0x2d48b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Random & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

GameCore::Random::SeedType GameCore::Random::GetSeed() const {
    return m_ulRandomSeed;
}
