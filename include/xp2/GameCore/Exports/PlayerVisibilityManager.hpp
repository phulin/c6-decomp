#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerVisibilityManager1.hpp"

namespace xp2::GameCore::Exports {

class PlayerVisibilityManager : public GameCore::Interfaces::IPlayerVisibilityManager1 {
public:
    // XP2 declaration 0x2c91950
    static void operator delete(void * p);
    // XP2 declaration 0x2c91960
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c91970
    PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919b0
    PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919f0
    ~PlayerVisibilityManager();
    // XP2 declaration 0x2c91a00
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c91a60
    virtual void Destroy();
public:
    // XP2 declaration 0x2c91a70
    virtual bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91a90
    virtual bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91ae0
    virtual bool IsValid(unsigned int uiPlotIndex) const;
    // XP2 declaration 0x2c91b00
    virtual bool IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const;
    // XP2 declaration 0x2c91b50
    virtual bool IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const;
    // XP2 declaration 0x2c91ba0
    virtual bool IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91bf0
    virtual bool IsVisibleToAnyHuman(int iX, int iY) const;
    // XP2 declaration 0x2c91c10
    virtual bool IsVisibleToAnyPlayer(int iX, int iY) const;
    // XP2 declaration 0x2c91c30
    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c91cb0
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c91d30
    virtual unsigned int GetLayerCount() const;
    // XP2 declaration 0x2c91d50
    virtual unsigned int GetLayerIndexID(unsigned int uiIndex) const;
    // XP2 declaration 0x2c91d70
    virtual int GetLayerValue(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91dc0
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, int iDelta);
protected:
    // XP2 declaration 0x2c91e70
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91e80
    unsigned int DecrementReference();
private:
    GameCore::Map::Player::Visibility::Manager * m_pkPlayerVisibilityManager;  // 0x8
    const GameCore::Cache::Map::Player::Visibility::Manager * m_pkCachePlayerVisibilityManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
