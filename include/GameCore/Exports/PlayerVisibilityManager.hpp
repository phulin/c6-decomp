#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerVisibilityManager1.hpp"

namespace GameCore::Exports {

class PlayerVisibilityManager : public GameCore::Interfaces::IPlayerVisibilityManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    ~PlayerVisibilityManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c91a70
    bool IsValid(int iX, int iY) const override;
    // XP2 declaration 0x2c91a90
    bool IsValid(GameCore::PlotCoord kLocation) const override;
    // XP2 declaration 0x2c91ae0
    bool IsValid(unsigned int uiPlotIndex) const override;
    // XP2 declaration 0x2c91b00
    bool IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const override;
    // XP2 declaration 0x2c91b50
    bool IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const override;
    // XP2 declaration 0x2c91ba0
    bool IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const override;
    // XP2 declaration 0x2c91bf0
    bool IsVisibleToAnyHuman(int iX, int iY) const override;
    // XP2 declaration 0x2c91c10
    bool IsVisibleToAnyPlayer(int iX, int iY) const override;
    // XP2 declaration 0x2c91c30
    GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) override;
    // XP2 declaration 0x2c91cb0
    const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c91d30
    unsigned int GetLayerCount() const override;
    // XP2 declaration 0x2c91d50
    unsigned int GetLayerIndexID(unsigned int uiIndex) const override;
    // XP2 declaration 0x2c91d70
    int GetLayerValue(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const override;
    // XP2 declaration 0x2c91dc0
    int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, int iDelta) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::Player::Visibility::Manager * m_pkPlayerVisibilityManager;  // 0x8
    const GameCore::Cache::Map::Player::Visibility::Manager * m_pkCachePlayerVisibilityManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
