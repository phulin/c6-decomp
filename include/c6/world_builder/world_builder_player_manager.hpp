#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::BaseCommand
namespace GameCore::WorldBuilder::Player {
class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d6ea10
    virtual ~BaseCommand();  // virtual slot 0
    // XP2 declaration 0x2d6c8c0
    BaseCommand(GameCore::PlayerTypes ePlayer);
    // No separate body
    GameCore::PlayerTypes GetPlayerID() const;
    // XP2 declaration 0x2d6c8f0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d6c910
    bool IsValidPlayerID() const;
    // XP2 declaration 0x2d6c930
    GameCore::Player::Instance * GetPlayer();
protected:
    GameCore::PlayerTypes m_ePlayer;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitialize
namespace GameCore::WorldBuilder::Player {
class CommandInitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
public:
    // XP2 declaration 0x2d6e810
    virtual ~CommandInitialize();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -967690762, };
public:
    // XP2 declaration 0x2d6e830
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6cb60
    CommandInitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb80
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6cd90
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6cda0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6cb90
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6cba0
    virtual bool Redo();  // virtual slot 7
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitializeBase
namespace GameCore::WorldBuilder::Player {
class CommandInitializeBase : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e800
    // XP2 declaration 0x2d6e840
    virtual ~CommandInitializeBase();  // virtual slot 0
private:
    enum States { BEFORE = 0, AFTER = 1, };
public:
    // XP2 declaration 0x2d6c970
    CommandInitializeBase(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb50
    virtual void Close();  // virtual slot 9
private:
    struct State;
protected:
    // XP2 declaration 0x2d6ca30
    void CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    // XP2 declaration 0x2d6cac0
    void ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    GameCore::WorldBuilder::Player::CommandInitializeBase::State m_kStates[2];  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandInitializeBase::State
namespace GameCore::WorldBuilder::Player {
struct CommandInitializeBase::State {
public:
    // XP2 declaration 0x2d6e690
    State();
    // XP2 declaration 0x2d6e6d0
    ~State();
    GameCore::SlotStatus m_eSlotStatus;  // offset 0x0
    String::BasicU8 m_szLeaderTypeName;  // offset 0x8
    String::BasicU8 m_szCivilizationTypeName;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetCivic
namespace GameCore::WorldBuilder::Player {
class CommandSetCivic : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e950
    virtual ~CommandSetCivic();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -180095642, };
public:
    // XP2 declaration 0x2d6e970
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d5a0
    CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress);
    // XP2 declaration 0x2d6d620
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6d730
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6d740
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d630
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d640
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d6d780
    virtual bool IsValid() const;  // virtual slot 8
protected:
    GameCore::CivicTypes m_eCivic;  // offset 0xc
    int m_iProgress;  // offset 0x10
    int m_iPrevProgress;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetEra
namespace GameCore::WorldBuilder::Player {
class CommandSetEra : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e8f0
    virtual ~CommandSetEra();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 1984518311, };
public:
    // XP2 declaration 0x2d6e910
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d1f0
    CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType);
    // XP2 declaration 0x2d6d280
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6d310
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6d320
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d290
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d2a0
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::EraTypes m_eNewEra;  // offset 0xc
    GameCore::EraTypes m_ePrevEra;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetFaith
namespace GameCore::WorldBuilder::Player {
class CommandSetFaith : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e9b0
    virtual ~CommandSetFaith();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 12315806, };
public:
    // XP2 declaration 0x2d6e9d0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d920
    CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d9a0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6da20
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6da30
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d9b0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d9c0
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::FixedPoint m_xAmount;  // offset 0xc
    GameCore::FixedPoint m_xPrevAmount;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetGold
namespace GameCore::WorldBuilder::Player {
class CommandSetGold : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e980
    virtual ~CommandSetGold();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 1762537510, };
public:
    // XP2 declaration 0x2d6e9a0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d7b0
    CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d830
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6d8b0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6d8c0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d840
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d850
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::FixedPoint m_xAmount;  // offset 0xc
    GameCore::FixedPoint m_xPrevAmount;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetLeader
namespace GameCore::WorldBuilder::Player {
class CommandSetLeader : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e8c0
    virtual ~CommandSetLeader();  // virtual slot 0
    // XP2 declaration 0x2d6cfd0
    CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel);
    static const uint COMMAND_TYPE = 407464319;
    // XP2 declaration 0x2d6e8e0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d010
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6d1d0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6d1e0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d020
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d030
    virtual bool Redo();  // virtual slot 7
private:
    GameCore::LeaderTypes m_eLeader;  // offset 0xc
    GameCore::CivilizationTypes m_eCiv;  // offset 0x10
    GameCore::CivilizationLevelTypes m_eCivLevel;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetStartPos
namespace GameCore::WorldBuilder::Player {
class CommandSetStartPos : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d6e9e0
    virtual ~CommandSetStartPos();  // virtual slot 0
    // XP2 declaration 0x2d6da90
    CommandSetStartPos(int iPlot, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2d6dad0
    CommandSetStartPos(const GameCore::PlotCoord & rLoc, const GameCore::Map::StartPosInfo & kInfo);
    static const uint COMMAND_TYPE = 601006326;
    // XP2 declaration 0x2d6ea00
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6db00
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6dc80
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6dca0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6db10
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6db30
    virtual bool Redo();  // virtual slot 7
private:
    int m_iPlot;  // offset 0x8
    int m_iPrevStartPos;  // offset 0xc
    GameCore::Map::StartPosInfo m_StartPosInfo;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandSetTech
namespace GameCore::WorldBuilder::Player {
class CommandSetTech : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6e920
    virtual ~CommandSetTech();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -933793292, };
public:
    // XP2 declaration 0x2d6e940
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6d390
    CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress);
    // XP2 declaration 0x2d6d410
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6d520
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6d530
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6d420
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6d430
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d6d570
    virtual bool IsValid() const;  // virtual slot 8
protected:
    GameCore::TechTypes m_eTech;  // offset 0xc
    int m_iProgress;  // offset 0x10
    int m_iPrevProgress;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::CommandUninitialize
namespace GameCore::WorldBuilder::Player {
class CommandUninitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
public:
    // XP2 declaration 0x2d6e890
    virtual ~CommandUninitialize();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -443371441, };
public:
    // XP2 declaration 0x2d6e8b0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d6ceb0
    CommandUninitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ced0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d6cf80
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d6cf90
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d6cee0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d6cef0
    virtual bool Redo();  // virtual slot 7
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Manager
namespace GameCore::WorldBuilder::Player {
class Manager {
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
    // No separate body
    Manager(const GameCore::WorldBuilder::Player::Manager &);
    // No separate body
    GameCore::WorldBuilder::Player::Manager & operator=(const GameCore::WorldBuilder::Player::Manager &);
};
}
#endif // XP2 scaffold
