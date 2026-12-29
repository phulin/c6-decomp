#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"

namespace GameCore::WorldBuilder::Player {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    GameCore::PlayerTypes m_ePlayer;
public:
    // XP2 declaration 0x2d6c8c0
    BaseCommand(GameCore::PlayerTypes ePlayer);
    GameCore::PlayerTypes GetPlayerID() const;
    // XP2 declaration 0x2d6c8f0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d6c910
    bool IsValidPlayerID() const;
    // XP2 declaration 0x2d6c930
    GameCore::Player::Instance * GetPlayer();
};

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player { class CommandUninitialize; }
namespace GameCore::WorldBuilder::Player { class CommandInitialize; }

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::WorldBuilder::Player {

class CommandInitializeBase : public GameCore::WorldBuilder::Player::BaseCommand {
    friend class ::GameCore::WorldBuilder::Player::CommandUninitialize;
    friend class ::GameCore::WorldBuilder::Player::CommandInitialize;
    struct State;
    enum States { BEFORE = 0, AFTER = 1, };
    struct State {
        GameCore::SlotStatus m_eSlotStatus;
        ::String::BasicU8 m_szLeaderTypeName;
        ::String::BasicU8 m_szCivilizationTypeName;
    };
protected:
    GameCore::WorldBuilder::Player::CommandInitializeBase::State m_kStates[2];
public:
    // XP2 declaration 0x2d6c970
    CommandInitializeBase(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb50
    virtual void Close();
protected:
    // XP2 declaration 0x2d6ca30
    void CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    // XP2 declaration 0x2d6cac0
    void ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
};

} // namespace GameCore::WorldBuilder::Player

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::Player {

class CommandInitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-967690762), };
public:
    // XP2 declaration 0x2d6e830
    virtual uint GetType() const;
    // XP2 declaration 0x2d6cb60
    CommandInitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb80
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cd90
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cda0
    virtual bool Undo();
    // XP2 declaration 0x2d6cb90
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cba0
    virtual bool Redo();
};

class CommandUninitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-443371441), };
public:
    // XP2 declaration 0x2d6e8b0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6ceb0
    CommandUninitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ced0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cf80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cf90
    virtual bool Undo();
    // XP2 declaration 0x2d6cee0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cef0
    virtual bool Redo();
};

class CommandSetLeader : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    static const uint COMMAND_TYPE = 407464319;
private:
    GameCore::LeaderTypes m_eLeader;
    GameCore::CivilizationTypes m_eCiv;
    GameCore::CivilizationLevelTypes m_eCivLevel;
public:
    // XP2 declaration 0x2d6cfd0
    CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel);
    // XP2 declaration 0x2d6e8e0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d010
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d1d0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d1e0
    virtual bool Undo();
    // XP2 declaration 0x2d6d020
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d030
    virtual bool Redo();
};

class CommandSetEra : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1984518311, };
protected:
    GameCore::EraTypes m_eNewEra;
    GameCore::EraTypes m_ePrevEra;
public:
    // XP2 declaration 0x2d6e910
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d1f0
    CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType);
    // XP2 declaration 0x2d6d280
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d320
    virtual bool Undo();
    // XP2 declaration 0x2d6d290
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d2a0
    virtual bool Redo();
};

class CommandSetTech : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-933793292), };
protected:
    GameCore::TechTypes m_eTech;
    int m_iProgress;
    int m_iPrevProgress;
public:
    // XP2 declaration 0x2d6e940
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d390
    CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress);
    // XP2 declaration 0x2d6d410
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d520
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d530
    virtual bool Undo();
    // XP2 declaration 0x2d6d420
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d430
    virtual bool Redo();
    // XP2 declaration 0x2d6d570
    virtual bool IsValid() const;
};

class CommandSetCivic : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-180095642), };
protected:
    GameCore::CivicTypes m_eCivic;
    int m_iProgress;
    int m_iPrevProgress;
public:
    // XP2 declaration 0x2d6e970
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d5a0
    CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress);
    // XP2 declaration 0x2d6d620
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d730
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d740
    virtual bool Undo();
    // XP2 declaration 0x2d6d630
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d640
    virtual bool Redo();
    // XP2 declaration 0x2d6d780
    virtual bool IsValid() const;
};

} // namespace GameCore::WorldBuilder::Player

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::WorldBuilder::Player {

class CommandSetGold : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1762537510, };
protected:
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xPrevAmount;
public:
    // XP2 declaration 0x2d6e9a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d7b0
    CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d830
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d8b0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d8c0
    virtual bool Undo();
    // XP2 declaration 0x2d6d840
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d850
    virtual bool Redo();
};

class CommandSetFaith : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 12315806, };
protected:
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xPrevAmount;
public:
    // XP2 declaration 0x2d6e9d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d920
    CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d9a0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6da20
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6da30
    virtual bool Undo();
    // XP2 declaration 0x2d6d9b0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d9c0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player

namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

namespace GameCore::WorldBuilder::Player {

class CommandSetStartPos : public GameCore::WorldBuilder::Command::Instance {
public:
    static const uint COMMAND_TYPE = 601006326;
private:
    int m_iPlot;
    int m_iPrevStartPos;
    GameCore::Map::StartPosInfo m_StartPosInfo;
public:
    // XP2 declaration 0x2d6da90
    CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6dad0
    CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6ea00
    virtual uint GetType() const;
    // XP2 declaration 0x2d6db00
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6dc80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6dca0
    virtual bool Undo();
    // XP2 declaration 0x2d6db10
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6db30
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player { class CommandUninitialize; }
namespace GameCore::WorldBuilder::Player { class CommandSetLeader; }
namespace GameCore::WorldBuilder::Player { class CommandInitialize; }

namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Player {

class Manager {
    friend class ::GameCore::WorldBuilder::Player::CommandUninitialize;
    friend class ::GameCore::WorldBuilder::Player::CommandSetLeader;
    friend class ::GameCore::WorldBuilder::Player::CommandInitialize;
public:
    // XP2 declaration 0x2d6dcb0
    Manager();
    // XP2 declaration 0x2d6dcc0
    ~Manager();
    // XP2 declaration 0x2d6dcd0
    void Initialize();
    // XP2 declaration 0x2d6dce0
    void Uninitialize();
    // XP2 declaration 0x2d6dcf0
    bool InitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ddc0
    void UninitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6df20
    bool IsPlayerInitialized(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d6df80
    bool SetPlayerLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCivilization, GameCore::CivilizationLevelTypes eCivLevel);
    // XP2 declaration 0x2d6e060
    bool SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus);
    // XP2 declaration 0x2d6e090
    bool SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e0d0
    bool SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e110
    bool SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e150
    bool SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e180
    bool SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e1b0
    bool ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6e210
    bool ClearStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e240
    bool SetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eEra);
    // XP2 declaration 0x2d6e310
    bool SetHasTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress);
    // XP2 declaration 0x2d6e3d0
    bool SetHasCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress);
    // XP2 declaration 0x2d6e490
    bool SetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6e550
    bool SetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6e610
    GameCore::PlayerTypes AddPlayer(bool bAI);
    // XP2 declaration 0x2d6cbf0
    static GameCore::WorldBuilder::Player::Manager & GetInstance();
    // XP2 declaration 0x2d6cd60
    static void OnPlayerAdded();
    // XP2 declaration 0x2d6ce30
    static void OnPlayerRemoved(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6d150
    static void OnPlayerEdited(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6d470
    static void OnPlayerTechEdited(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress);
    // XP2 declaration 0x2d6d680
    static void OnPlayerCivicEdited(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress);
    // XP2 declaration 0x2d6dc00
    static void OnStartPosChanged(int iPlot);
private:
    // XP2 declaration 0x2d6cc00
    bool DoInitializePlayer(GameCore::PlayerTypes ePlayer);
    Manager(const GameCore::WorldBuilder::Player::Manager &);
    GameCore::WorldBuilder::Player::Manager & operator=(const GameCore::WorldBuilder::Player::Manager &);
};

inline uint CommandInitialize::GetType() const {
    return 0xc65235f6;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandUninitialize::GetType() const {
    return 0xe592b04f;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetLeader::GetType() const {
    return 0x1849697f;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetEra::GetType() const {
    return 0x764958a7;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetTech::GetType() const {
    return 0xc85771f4;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetCivic::GetType() const {
    return 0xf543f566;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetGold::GetType() const {
    return 0x690e3026;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetFaith::GetType() const {
    return 0xbbec9e;
}
}

namespace GameCore::WorldBuilder::Player {
inline uint CommandSetStartPos::GetType() const {
    return 0x23d2a0f6;
}
}

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::Player {

// XP2 declaration 0x2d6c820
const char * GetConfigCivilizationLevelTypeName(GameCore::CivilizationLevelTypes eCivLevel);
// XP2 declaration 0x2d6c7d0
const char * GetConfigCivilizationTypeName(GameCore::CivilizationTypes eCiv);
// XP2 declaration 0x2d6c870
const char * GetConfigEraTypeName(GameCore::EraTypes eEra);
// XP2 declaration 0x2d6c780
const char * GetConfigLeaderTypeName(GameCore::LeaderTypes eLeader);

} // namespace GameCore::WorldBuilder::Player
