#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace GameCore::Game {

enum class ArtifactType : int { NO_TYPE = 0, GOODY_HUT_TRIGGERED = 1, BARBARIAN_CAMP_DESTROYED = 2, BATTLE_FOUGHT = 3, SHIP_SUNK = 4, HERO_DIED = 5, };

} // namespace GameCore::Game

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

class ArchaeologicalRecord {
public:
    GameCore::Game::ArtifactType m_eType;
    GameCore::PlotCoord m_kActionPlot;
    GameCore::PlayerTypes m_eActingPlayerID;
    GameCore::EraTypes m_eActingPlayerEra;
    GameCore::PlayerTypes m_eTargetPlayerID;
    GameCore::EraTypes m_eTargetPlayerEra;
    // XP2 declaration 0x295ebd0
    ArchaeologicalRecord();
    // XP2 declaration 0x295ebf0
    ArchaeologicalRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra);
    // XP2 declaration 0x295ec30
    AutoVariableString toString() const;
};

class TempArchaeologicalRecord {
public:
    int m_iPriority;
    int m_iMomentIndex;
    // XP2 declaration 0x2963860
    TempArchaeologicalRecord();
    // XP2 declaration 0x29611a0
    TempArchaeologicalRecord(int iPriority, int iMomentIndex);
};

} // namespace GameCore::Game

namespace GameCore::Game { class TempArchaeologicalRecord; }

namespace GameCore::Game {

using TempArchaeologicalMap = eastl::map<int, GameCore::Game::TempArchaeologicalRecord, eastl::less<int>, eastl::allocator>;

class TempVectorRecord {
public:
    int m_iMapIndex;
    int m_iPriority;
    int m_iMomentIndex;
    TempVectorRecord();
    // XP2 declaration 0x2961340
    TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex);
};

} // namespace GameCore::Game

namespace GameCore::Game { class TempVectorRecord; }

namespace GameCore::Game {

using ArchaeologySiteList = eastl::vector<GameCore::Game::TempVectorRecord, eastl::allocator>;

} // namespace GameCore::Game

namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Game { class TempVectorRecord; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Game { class Archaeology; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Archaeology &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Archaeology &);
}

namespace GameCore::Game {

class Archaeology : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Archaeology &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Archaeology &);
    using ArchaeologyList = eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Archaeology> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>, GameCore::Game::Archaeology> m_vkArchaeologyList;
    FAutoVariable<bool, GameCore::Game::Archaeology> m_bLandSitesGenerated;
    FAutoVariable<bool, GameCore::Game::Archaeology> m_bSeaSitesGenerated;
    GameCore::Game::TempArchaeologicalMap m_kTempMap;
    eastl::vector<int, eastl::allocator> m_aPlayerCounts;
public:
    // XP2 declaration 0x295ecb0
    static const GameCore::Game::Archaeology & Get();
    // XP2 declaration 0x295ecd0
    static GameCore::Game::Archaeology & Edit();
    // XP2 declaration 0x295ecf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x295ed70
    static GameCore::Game::Archaeology * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x295ede0
    Archaeology();
    Archaeology(const GameCore::Game::Archaeology &);
    GameCore::Game::Archaeology & operator=(const GameCore::Game::Archaeology &);
    // XP2 declaration 0x295ef90
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x295f000
    virtual void Uninitialize();
    // XP2 declaration 0x295efa0
    virtual void Reset();
    // XP2 declaration 0x295f010
    virtual void DoTurn();
    GameCore::Game::Instance & EditGame();
    const GameCore::Game::Instance & GetGame() const;
    // XP2 declaration 0x295f020
    void GenerateLandSites();
    // XP2 declaration 0x295f640
    void GenerateNavalSites();
    // XP2 declaration 0x295f680
    bool CreateCustomAntiquitySite(GameCore::Game::ArtifactType eArtifactType, GameCore::PlayerTypes eActingPlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x295f7d0
    int GetObjectAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x295f870
    GameCore::GreatWorkTypes AssignArtifactType(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x295fc80
    const GameCore::Game::Archaeology::ArchaeologyList & GetArchaeologyList() const;
private:
    // XP2 declaration 0x295fc90
    bool CanHaveAntiquitySite(int iPlotIndex, bool bLandOnly, bool bWaterOnly) const;
    // XP2 declaration 0x295fd40
    int GetAntiquitySitePriority(int iPlotIndex) const;
    // XP2 declaration 0x295f060
    void GenerateAntiquitySites(bool bWater, int iTargetNumber);
    // XP2 declaration 0x295fed0
    void TrackPlayerUsage(GameCore::Game::ArchaeologySiteList & kList, int iTargetNumber);
    // XP2 declaration 0x295ffd0
    void RecordSite(GameCore::Game::TempVectorRecord & kRec, GameCore::ResourceTypes eAntiquitySite, GameCore::ResourceTypes eShipwreck);
    // XP2 declaration 0x295f770
    void WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra);
    // XP2 declaration 0x2960470
    void WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra);
    // XP2 declaration 0x295fe40
    bool ClearWithinOneHex(int iPlotIndex) const;
    // XP2 declaration 0x295fe70
    bool HavePlot(int iPlotIndex) const;
    // XP2 declaration 0x29604f0
    bool HaveAdjacentPlot(int iPlotIndex) const;
    // XP2 declaration 0x29614a0
    int GetPlayerCount(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2960280
    GameCore::PlayerTypes GetBestFakePlayer(int iPlotIndex, GameCore::PlayerTypes eExcludePlayer);
    // XP2 declaration 0x2960390
    GameCore::EraTypes GetRandomEra(GameCore::EraTypes eCurrentEra) const;
};

inline ArchaeologicalRecord::ArchaeologicalRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra) : m_eType(eType),
      m_kActionPlot(kActionPlot),
      m_eActingPlayerID(eActingPlayerID),
      m_eActingPlayerEra(eActingPlayerEra),
      m_eTargetPlayerID(eTargetPlayerID),
      m_eTargetPlayerEra(eTargetPlayerEra) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game {
inline ArchaeologicalRecord::ArchaeologicalRecord() : m_eType(ArtifactType::NO_TYPE),
      m_kActionPlot(),
      m_eActingPlayerID(PlayerTypes::NO_PLAYER),
      m_eActingPlayerEra(EraTypes::NO_ERA),
      m_eTargetPlayerID(PlayerTypes::NO_PLAYER),
      m_eTargetPlayerEra(EraTypes::NO_ERA) {}
}

namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord(int iPriority, int iMomentIndex)
    : m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}
namespace GameCore::Game {
inline TempArchaeologicalRecord::TempArchaeologicalRecord()
    : m_iPriority(0), m_iMomentIndex(-1) {}
}

namespace GameCore::Game {
inline TempVectorRecord::TempVectorRecord(int iMapIndex, int iPriority, int iMomentIndex)
    : m_iMapIndex(iMapIndex), m_iPriority(iPriority), m_iMomentIndex(iMomentIndex) {}
}

namespace GameCore::Game {
inline int Archaeology::GetPlayerCount(GameCore::PlayerTypes ePlayer) {
    return m_aPlayerCounts[static_cast<uint>(ePlayer)];
}
}
