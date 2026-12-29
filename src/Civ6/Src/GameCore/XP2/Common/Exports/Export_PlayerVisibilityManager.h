#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Player::Visibility { class Manager; }
namespace GameCore::Interfaces { class IPlayerVisibility1; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerVisibilityManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerVisibilityManager : public GameCore::Interfaces::IPlayerVisibilityManager1 {
protected:
    GameCore::Map::Player::Visibility::Manager * m_pkPlayerVisibilityManager;
    const GameCore::Cache::Map::Player::Visibility::Manager * m_pkCachePlayerVisibilityManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c91970
    PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919b0
    PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager);
    // XP2 declaration 0x2c919f0
    ~PlayerVisibilityManager();
    // XP2 declaration 0x2c91a00
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c91c30
    virtual GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c91cb0
    virtual const GameCore::Interfaces::IPlayerVisibility1 * GetVisibility(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c91a70
    virtual bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91a90
    virtual bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91ae0
    virtual bool IsValid(uint uiPlotIndex) const;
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
    // XP2 declaration 0x2c91d30
    virtual uint GetLayerCount() const;
    // XP2 declaration 0x2c91d50
    virtual uint GetLayerIndexID(uint uiIndex) const;
    // XP2 declaration 0x2c91d70
    virtual int GetLayerValue(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const;
    // XP2 declaration 0x2c91dc0
    virtual int ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, uint uiPlotIndex, int iDelta);
protected:
    // XP2 declaration 0x2c91a60
    virtual void Destroy();
    // XP2 declaration 0x2c91e70
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91e80
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c91950
    static void operator delete(void * p);
    // XP2 declaration 0x2c91960
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerVisibilityManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerVisibilityManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerVisibilityManager::~PlayerVisibilityManager() = default;
}
