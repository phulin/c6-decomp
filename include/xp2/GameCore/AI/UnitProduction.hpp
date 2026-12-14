#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class UnitProduction {
public:
    // XP2 declaration 0x20dfff0
    // DWARF: GameCore::AI::UnitProduction::const_iterator begin() const;
    xp2::Type<"GameCore::AI::UnitProduction::const_iterator"> begin() const;
    // XP2 declaration 0x20e0000
    // DWARF: GameCore::AI::UnitProduction::const_iterator end() const;
    xp2::Type<"GameCore::AI::UnitProduction::const_iterator"> end() const;
    // XP2 declaration 0x2134550
    GameCore::AI::UnitProduction & operator=(const GameCore::AI::UnitProduction &);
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
private:
    // XP2 declaration 0x21bedf0
    static bool OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
public:
    // XP2 declaration 0x21bee70
    void Reset();
    // XP2 declaration 0x21bee80
    bool IsReady() const;
    // XP2 declaration 0x21beea0
    // DWARF: GameCore::UnitTypes GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    GameCore::UnitTypes GetBestUnitWith(xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> desiredUnitTagHash, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    // XP2 declaration 0x21bf4a0
    static bool HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType);
    // XP2 declaration 0x21bf500
    GameCore::UnitTypes GetBestUnitWith(unsigned int unitTagHash) const;
    // XP2 declaration 0x21bf5b0
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType) const;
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
    // XP2 declaration 0x21bfb80
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const;
    // XP2 declaration 0x21bfc80
    static GameCore::UnitAITypes DefaultUnitAi(GameCore::UnitTypes unit);
    // XP2 declaration 0x21bfd00
    // DWARF: bool HasUnitTagHashes(GameCore::UnitTypes unit, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash);
    bool HasUnitTagHashes(GameCore::UnitTypes unit, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> desiredUnitTagHash, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> forbiddenUnitTagHash);
protected:
    // XP2 declaration 0x21c0030
    virtual void Init(int numFlavors);
private:
    // XP2 declaration 0x21c0040
    static bool OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x21c0120
    static bool DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
    GameCore::Player::Instance * m_player;  // 0x8
    GameCore::AI::EfficiencyInfoList m_offenseUnits;  // 0x10
    bool m_hasTargets;  // 0x28
};

} // namespace xp2::GameCore::AI
