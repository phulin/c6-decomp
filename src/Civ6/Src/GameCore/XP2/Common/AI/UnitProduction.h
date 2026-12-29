#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

struct UnitEfficiencyInfo {
    GameCore::UnitTypes UnitType;
    int MaxDamage;
    bool IsObsolete;
    bool IsRanged;
    bool IsNaval;
    bool HasZoneOfControl;
    bool CivUnique;
    bool ExcludeFromEfficiencyCalculation;
    bool CanBuild;
    int Speed;
    int Range;
    int MainCombatStrength;
    int Defense;
    int NumInUse;
    GameCore::ResourceTypes MaintenainceResource;
    int NumResourceNeeded;
    GameCore::FixedPoint EfficiencyAgainstAllEnemies;
    GameCore::FixedPoint EfficiencyAgainstEveryone;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> > EfficiencyAgainstPlayer;
    GameCore::FixedPoint RawEfficiency;
    // XP2 declaration 0x1ffb550
    UnitEfficiencyInfo();
};

} // namespace GameCore::AI

namespace GameCore::AI { struct UnitEfficiencyInfo; }

namespace GameCore::AI {

using EfficiencyInfoList = ::Types::Vector<GameCore::AI::UnitEfficiencyInfo, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

class UnitEfficiencyManager : private ::Platform::Job {
    using UnitAiTypeTracker = ::Types::DynamicBitField<int>;
    static const int AI_UNIT_EFFICIENCIES = 2110226293;
    uint m_numUnitTypes;
    GameCore::FixedPoint * m_efficiencies;
    GameCore::AI::UnitEfficiencyManager::UnitAiTypeTracker * m_aiTypes;
    int32 * m_aiTypesMem;
public:
    // XP2 declaration 0x21bcda0
    UnitEfficiencyManager();
    // XP2 declaration 0x21bcdd0
    // XP2 declaration 0x21bce40
    virtual ~UnitEfficiencyManager();
    // XP2 declaration 0x21bce60
    void Initialize();
    // XP2 declaration 0x21bcdf0
    void Uninitialize();
    // XP2 declaration 0x21bcfe0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x21bde50
    GameCore::FixedPoint GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    // XP2 declaration 0x21bde70
    bool HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const;
private:
    // XP2 declaration 0x21bcff0
    void CalculateEfficiencies();
};

} // namespace GameCore::AI

namespace GameCore::AI { struct UnitEfficiencyInfo; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class UnitProduction; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::UnitProduction &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::UnitProduction &);
}

namespace GameCore::AI {

class UnitProduction {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::UnitProduction &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::UnitProduction &);
    using iterator = ::Types::Vector<GameCore::AI::UnitEfficiencyInfo, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::UnitEfficiencyInfo, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    GameCore::Player::Instance * m_player;
    GameCore::AI::EfficiencyInfoList m_offenseUnits;
    bool m_hasTargets;
public:
    // XP2 declaration 0x21bde90
    UnitProduction();
    // XP2 declaration 0x21bdec0
    ~UnitProduction();
    // XP2 declaration 0x21bdee0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21bdef0
    void Uninitialize();
    // XP2 declaration 0x21bdf00
    void CalculateBestUnits();
    // XP2 declaration 0x21bee70
    void Reset();
    // XP2 declaration 0x21bee80
    bool IsReady() const;
    bool HasTargets() const;
    // XP2 declaration 0x21bf5b0
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType) const;
    // XP2 declaration 0x21bfb80
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const;
    // XP2 declaration 0x21beea0
    GameCore::UnitTypes GetBestUnitWith(::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    // XP2 declaration 0x21bfd00
    bool HasUnitTagHashes(GameCore::UnitTypes unit, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash);
    // XP2 declaration 0x21bf500
    GameCore::UnitTypes GetBestUnitWith(uint unitTagHash) const;
    // XP2 declaration 0x21bf7b0
    bool IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const;
    // XP2 declaration 0x21bf840
    bool IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bf8c0
    GameCore::FixedPoint GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bf970
    GameCore::FixedPoint GetUnitEfficiency(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bfa20
    void CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const;
    GameCore::AI::UnitProduction::iterator begin();
    // XP2 declaration 0x20dfff0
    GameCore::AI::UnitProduction::const_iterator begin() const;
    GameCore::AI::UnitProduction::iterator end();
    // XP2 declaration 0x20e0000
    GameCore::AI::UnitProduction::const_iterator end() const;
    unsigned int size() const;
    // XP2 declaration 0x21bfc80
    static GameCore::UnitAITypes DefaultUnitAi(GameCore::UnitTypes unit);
    // XP2 declaration 0x21bf4a0
    static bool HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType);
protected:
    // XP2 declaration 0x21c0030
    virtual void Init(int numFlavors);
private:
    // XP2 declaration 0x21bedf0
    static bool OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
    // XP2 declaration 0x21c0040
    static bool OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x21c0120
    static bool DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
};

inline UnitEfficiencyInfo::UnitEfficiencyInfo()
    : UnitType(static_cast<UnitTypes>(-1)), IsObsolete(false), NumInUse(0),
      MaintenainceResource(static_cast<ResourceTypes>(-1)), NumResourceNeeded(0) {}
}

namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::begin() const {
    return m_offenseUnits.begin();
}
}
namespace GameCore::AI {
inline UnitProduction::const_iterator UnitProduction::end() const {
    return m_offenseUnits.end();
}
}
