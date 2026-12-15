#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include <vector>

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::UnitProduction&);
IStream& operator>>(IStream&, GameCore::AI::UnitProduction&);
} // namespace Serialization

namespace GameCore::AI {

class UnitProduction {
    friend class GrandStrategic;
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const UnitProduction&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, UnitProduction&);
public:
    using const_iterator = const UnitEfficiencyInfo*;

    // DWARF: GameCore::AI::UnitProduction::const_iterator begin() const;
    const_iterator begin() const;
    // DWARF: GameCore::AI::UnitProduction::const_iterator end() const;
    const_iterator end() const;
    // XP2 declaration 0x2134550
    GameCore::AI::UnitProduction & operator=(const GameCore::AI::UnitProduction &);
    UnitProduction();
    ~UnitProduction();
    void Initialize(GameCore::Player::Instance * player);
    void Uninitialize();
    void CalculateBestUnits();
    bool calculationIncomplete() const;
private:
    static bool OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
public:
    void Reset();
    bool IsReady() const;
    // DWARF: GameCore::UnitTypes GetBestUnitWith(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    GameCore::UnitTypes GetBestUnitWith(std::vector<unsigned int> desiredUnitTagHash, std::vector<unsigned int> forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const;
    static bool HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType);
    // XP2 declaration 0x21bf500
    GameCore::UnitTypes GetBestUnitWith(unsigned int unitTagHash) const;
    // XP2 declaration 0x21bf5b0
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType) const;
    bool IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const;
    bool IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21bf8c0
    GameCore::FixedPoint GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const;
    GameCore::FixedPoint GetUnitEfficiency(GameCore::UnitTypes unit) const;
    void CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const;
    // XP2 declaration 0x21bfb80
    GameCore::UnitTypes GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const;
    static GameCore::UnitAITypes DefaultUnitAi(GameCore::UnitTypes unit);
    // DWARF: bool HasUnitTagHashes(GameCore::UnitTypes unit, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash);
    bool HasUnitTagHashes(GameCore::UnitTypes unit, std::vector<unsigned int> desiredUnitTagHash, std::vector<unsigned int> forbiddenUnitTagHash);
protected:
    // XP2 declaration 0x21c0030
    virtual void Init(int numFlavors);
private:
    static bool OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x21c0120
    static bool DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b);
    GameCore::Player::Instance * m_player;  // 0x8
public:
    std::vector<UnitEfficiencyInfo> m_offenseUnits;  // 0x10
private:
    bool m_hasTargets;  // 0x28
    bool incomplete{}; // A required host service or scratch combat result was unavailable.
};

} // namespace GameCore::AI
