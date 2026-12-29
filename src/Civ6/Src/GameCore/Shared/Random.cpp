#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d48a00
OStream& operator<<(OStream& stream, const GameCore::Random& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2d48a90
IStream& operator>>(IStream& stream, GameCore::Random& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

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

// Linux XP2 RVA 0x2d48b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Random & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

GameCore::Random::SeedType GameCore::Random::GetSeed() const {
    return m_ulRandomSeed;
}

namespace GameCore {

// Linux XP2 RVA 0x2d48bb0
AutoVariableString Random::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ulRandomSeed=%u, m_ulCallCount=%u, m_ulResetCount=%u, m_bSynchronous=%i",
        m_ulRandomSeed, m_ulCallCount, m_ulResetCount, m_bSynchronous);
    return text;
}

} // namespace GameCore

// Linux XP2 RVA 0x2d48cc0
void GameCore::Random::Uninitialize() {
}

// Linux XP2 RVA 0x2d48d50
void GameCore::Random::RecordCallStack() {
}

// Linux XP2 RVA 0x2d48e80
uint32 GameCore::Random::GetCallCount() const {
    return m_ulCallCount;
}

// Linux XP2 RVA 0x2d48e90
uint32 GameCore::Random::GetResetCount() const {
    return m_ulResetCount;
}

// Linux XP2 RVA 0x2d48ea0
void GameCore::Random::Lock() {
    ++m_uiLockCount;
}

// Linux XP2 RVA 0x2d48eb0
void GameCore::Random::Unlock() {
    if (m_uiLockCount != 0) {
        --m_uiLockCount;
    }
}

// Linux XP2 RVA 0x2d48ec0
const GameCore::Random::SeedHistory& GameCore::Random::GetSeedHistory() const {
    static const SeedHistory empty{};
    return empty;
}

// Linux XP2 RVA 0x2d48f30
bool GameCore::Random::GetCallStackDebuggingEnabled() const {
    return false;
}

// Linux XP2 RVA 0x2d48f40
void GameCore::Random::SetCallStackDebuggingEnabled(bool enabled) {
}

// Linux XP2 RVA 0x2d48f50
void GameCore::Random::ClearCallstacks() {
}
