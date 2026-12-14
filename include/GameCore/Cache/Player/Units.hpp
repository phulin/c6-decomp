#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/ReflectedIDContainer.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Player {

class Units {
public:
    using UnitIDArray = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0>>;
    using UnitList = ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>;

    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator begin() const;
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator begin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator end() const;
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator end() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Begin() const;
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Begin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator End() const;
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator End() const;
    // DWARF: const GameCore::Cache::Player::Units::UnitList & GetList() const;
    const UnitList & GetList() const;
    const GameCore::Cache::Player::Instance * GetParent() const;
    Units(GameCore::Cache::Player::Instance * pkParent);
    ~Units();
    // XP2 declaration 0x27f3200
    void Initialize(const GameCore::Player::Units * pkPlayerUnits, bool bInitailizeChildObjects);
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
    GameCore::Cache::Unit::Instance * Find(unsigned int id) const;
    // XP2 declaration 0x27f3970
    // DWARF: uint GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const;
    unsigned int GetUnitIDs(UnitIDArray & kIDs) const;
    // XP2 declaration 0x27f3a30
    GameCore::Cache::Unit::Instance * GetFirstReadyUnit() const;
    // XP2 declaration 0x27f3ad0
    GameCore::Cache::Unit::Instance * GetNextExtractingArchaeologist() const;
protected:
    // XP2 declaration 0x27f3b00
    void Remove(unsigned int uiID);
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    UnitList m_kUnits;  // 0x8
};

} // namespace GameCore::Cache::Player
