#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Units {
public:
    // XP2 declaration 0x278a440
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator begin() const;
    xp2::Type<"ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator"> begin() const;
    // XP2 declaration 0x278a450
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator end() const;
    xp2::Type<"ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator"> end() const;
    // XP2 declaration 0x278b050
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Begin() const;
    xp2::Type<"ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator"> Begin() const;
    // XP2 declaration 0x278b090
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator End() const;
    xp2::Type<"ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator"> End() const;
    // XP2 declaration 0x27a9e80
    // DWARF: const GameCore::Cache::Player::Units::UnitList & GetList() const;
    const xp2::Type<"GameCore::Cache::Player::Units::UnitList"> & GetList() const;
    // XP2 declaration 0x27a9f10
    const GameCore::Cache::Player::Instance * GetParent() const;
    // XP2 declaration 0x27f31e0
    Units(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x27f31f0
    ~Units();
    // XP2 declaration 0x27f3200
    void Initialize(const GameCore::Player::Units * pkPlayerUnits, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f32a0
    void Uninitialize();
    // XP2 declaration 0x27f32b0
    void Update(const GameCore::Player::Units * pkPlayerUnits, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f3500
    void Update(const GameCore::Cache::Unit::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3740
    void Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3780
    void Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f37c0
    void Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3800
    void Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3840
    void Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3880
    void Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f38c0
    void Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27f3960
    GameCore::Cache::Unit::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x27f3970
    // DWARF: uint GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const;
    unsigned int GetUnitIDs(xp2::Type<"GameCore::Cache::Player::Units::UnitIDArray"> & kIDs) const;
    // XP2 declaration 0x27f3a30
    GameCore::Cache::Unit::Instance * GetFirstReadyUnit() const;
    // XP2 declaration 0x27f3ad0
    GameCore::Cache::Unit::Instance * GetNextExtractingArchaeologist() const;
protected:
    // XP2 declaration 0x27f3b00
    void Remove(unsigned int uiID);
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Units::UnitList"> m_kUnits;  // 0x8
};

} // namespace xp2::GameCore::Cache::Player
