#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerDiplomacy1.hpp"
#include "GameCore/Interfaces/IPlayerDiplomacy2.hpp"

namespace GameCore::Exports {

class PlayerDiplomacy : public GameCore::Interfaces::IPlayerDiplomacy1, public GameCore::Interfaces::IPlayerDiplomacy2 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy);
    PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy);
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8edf0
    bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c8ee10
    bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c8ee30
    void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) override;
    // XP2 declaration 0x2c8ee40
    int GetMinAllianceLevel() const override;
    // XP2 declaration 0x2c8ef30
    int GetMaxAllianceLevel() const override;
    // XP2 declaration 0x2c8f020
    float GetAverageAllianceLevel() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Diplomacy * m_pkPlayerDiplomacy;  // 0x10
    const GameCore::Cache::Player::Diplomacy * m_pkCachePlayerDiplomacy;  // 0x18
    unsigned int m_uiRefCount;  // 0x20
};

} // namespace GameCore::Exports
