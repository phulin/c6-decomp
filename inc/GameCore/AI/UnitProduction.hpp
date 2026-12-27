#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct UnitEfficiencyInfo; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/EfficiencyInfoList.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    ~UnitProduction() = default;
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

} // namespace GameCore::AI
