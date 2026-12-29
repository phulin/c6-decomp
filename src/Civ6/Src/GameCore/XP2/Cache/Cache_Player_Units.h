#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::Unit::EventStream { class Entry; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitAbility::EventStream { class Entry; }
namespace GameCore::Cache::UnitArchaeology::EventStream { class Entry; }
namespace GameCore::Cache::UnitExperience::EventStream { class Entry; }
namespace GameCore::Cache::UnitGreatPerson::EventStream { class Entry; }
namespace GameCore::Cache::UnitRockBand::EventStream { class Entry; }
namespace GameCore::Cache::UnitTrade::EventStream { class Entry; }
namespace GameCore::Player { class Units; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Units {
    using UnitList = ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>;
    using UnitIDArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::Player::Units::UnitList m_kUnits;
public:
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
    // XP2 declaration 0x27a9f10
    const GameCore::Cache::Player::Instance * GetParent() const;
    GameCore::Cache::Player::Instance * EditParent();
    // XP2 declaration 0x27f3960
    GameCore::Cache::Unit::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x278b050
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x278b090
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x278a440
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x278a450
    ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator end() const;
    uint GetSize() const;
    // XP2 declaration 0x27a9e80
    const GameCore::Cache::Player::Units::UnitList & GetList() const;
    // XP2 declaration 0x27f3970
    uint GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const;
    // XP2 declaration 0x27f3a30
    GameCore::Cache::Unit::Instance * GetFirstReadyUnit() const;
    // XP2 declaration 0x27f3ad0
    GameCore::Cache::Unit::Instance * GetNextExtractingArchaeologist() const;
protected:
    // XP2 declaration 0x27f3b00
    void Remove(uint uiID);
};

inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Instance * Units::GetParent() const {
    return m_pkParent;
}
}

namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}
}
