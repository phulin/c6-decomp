#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerVisibilityManager
namespace GameCore::Exports {
class PlayerVisibilityManager : public GameCore::Interfaces::IPlayerVisibilityManager1 {
public:
    // XP2 declaration 0x2c91970
    PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919b0
    PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919f0
    ~PlayerVisibilityManager();
    // XP2 declaration 0x2c91a00
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c91c30
    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer);  // virtual slot 2
    // XP2 declaration 0x2c91cb0
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) const;  // virtual slot 3
    // XP2 declaration 0x2c91a70
    virtual bool IsValid(int iX, int iY) const;  // virtual slot 4
    // XP2 declaration 0x2c91a90
    virtual bool IsValid(GameCore::PlotCoord kLocation) const;  // virtual slot 5
    // XP2 declaration 0x2c91ae0
    virtual bool IsValid(uint uiPlotIndex) const;  // virtual slot 6
    // XP2 declaration 0x2c91b00
    virtual bool IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const;  // virtual slot 7
    // XP2 declaration 0x2c91b50
    virtual bool IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const;  // virtual slot 8
    // XP2 declaration 0x2c91ba0
    virtual bool IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const;  // virtual slot 9
    // XP2 declaration 0x2c91bf0
    virtual bool IsVisibleToAnyHuman(int iX, int iY) const;  // virtual slot 10
    // XP2 declaration 0x2c91c10
    virtual bool IsVisibleToAnyPlayer(int iX, int iY) const;  // virtual slot 11
    // XP2 declaration 0x2c91d30
    virtual uint GetLayerCount() const;  // virtual slot 12
    // XP2 declaration 0x2c91d50
    virtual uint GetLayerIndexID(uint uiIndex) const;  // virtual slot 13
    // XP2 declaration 0x2c91d70
    virtual int GetLayerValue(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;  // virtual slot 14
    // XP2 declaration 0x2c91dc0
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, int iDelta);  // virtual slot 15
protected:
    GameCore::Map::Player::Visibility::Manager * m_pkPlayerVisibilityManager;  // offset 0x8
    const GameCore::Cache::Map::Player::Visibility::Manager * m_pkCachePlayerVisibilityManager;  // offset 0x10
    // XP2 declaration 0x2c91a60
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c91e70
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91e80
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c91950
    static void operator delete(void * p);
    // XP2 declaration 0x2c91960
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
