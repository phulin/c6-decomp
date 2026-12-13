#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::BlockCommand
namespace GameCore::WorldBuilder::Command {
class BlockCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d5d6b0
    // XP2 declaration 0x2d5d6d0
    virtual ~BlockCommand();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 371476039, };
public:
    // XP2 declaration 0x2d5d6f0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d5cd40
    BlockCommand();
    // XP2 declaration 0x2d5cd70
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d5cd80
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d5cd90
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d5ce30
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d5ced0
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d5d600
    bool IsClosed() const;
    // XP2 declaration 0x2d5cf70
    void SetClosed(bool bState);
    // XP2 declaration 0x2d5cf80
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kChildInstances;  // offset 0x8
    bool m_bIsClosed;  // offset 0x20
    bool m_bCanUndo;  // offset 0x21
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::Manager
namespace GameCore::WorldBuilder::Command {
class Manager {
public:
    // XP2 declaration 0x2d5cfb0
    Manager();
    // XP2 declaration 0x2d5cff0
    ~Manager();
    // XP2 declaration 0x2d5d050
    void Initialize();
    // XP2 declaration 0x2d5d030
    void Uninitialize();
    // XP2 declaration 0x2d61550
    bool Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes &, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes & args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61680
    bool Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes &, GameCore::Map::Plot::Instance *&>(GameCore::TerrainTypes && args, GameCore::ContinentTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d617b0
    bool Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(GameCore::FeatureTypes & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d618f0
    bool Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes &, GameCore::PlayerTypes &, GameCore::Map::Plot::Instance *&>(GameCore::ImprovementTypes & args, GameCore::PlayerTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61a20
    bool Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes &, int &, GameCore::Map::Plot::Instance *&>(GameCore::ResourceTypes & args, int & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61b50
    bool Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes &, bool &, GameCore::Map::Plot::Instance *&>(GameCore::RouteTypes & args, bool & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61c80
    bool Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61db0
    bool Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool &, GameCore::DirectionTypes &, GameCore::Map::Plot::Instance *&>(bool & args, GameCore::DirectionTypes & args, GameCore::Map::Plot::Instance *& args);
    // XP2 declaration 0x2d61f00
    bool Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, const GameCore::PlotCoord &>(bool & args, GameCore::PlayerTypes & args, const GameCore::PlotCoord & args);
    // XP2 declaration 0x2d62030
    bool Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool &, GameCore::PlayerTypes &, GameCore::PlotCoord>(bool & args, GameCore::PlayerTypes & args, GameCore::PlotCoord && args);
    // XP2 declaration 0x2d6e6f0
    bool Do<GameCore::WorldBuilder::Player::CommandSetStartPos, const GameCore::PlotCoord &, GameCore::Map::StartPosInfo>(const GameCore::PlotCoord & args, GameCore::Map::StartPosInfo && args);
    // XP2 declaration 0x2d5d090
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    // XP2 declaration 0x2d5a660
    void Add(GameCore::WorldBuilder::Command::Instance * pkInstance);
    // XP2 declaration 0x2d5d150
    bool CanUndo();
    // XP2 declaration 0x2d5d160
    bool Undo();
    // XP2 declaration 0x2d5d210
    bool CanRedo();
    // XP2 declaration 0x2d5d230
    bool Redo();
    // XP2 declaration 0x2d5d070
    void ClearUndo();
    // XP2 declaration 0x2d5d060
    void ClearRedo();
    // XP2 declaration 0x2d5d2f0
    void StartBlock();
    // XP2 declaration 0x2d5d3c0
    void EndBlock();
    // XP2 declaration 0x2d5d430
    static GameCore::WorldBuilder::Command::Manager & GetInstance();
private:
    // No separate body
    Manager(const GameCore::WorldBuilder::Command::Manager &);
    // No separate body
    GameCore::WorldBuilder::Command::Manager & operator=(const GameCore::WorldBuilder::Command::Manager &);
    GameCore::WorldBuilder::Command::InstanceList m_kUndoList;  // offset 0x0
    GameCore::WorldBuilder::Command::InstanceList m_kRedoList;  // offset 0x18
    uint m_uiBlockReferenceCount;  // offset 0x30
};
}
#endif // XP2 scaffold
