#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/Purchase.hpp"

namespace xp2::GameCore::City::Commands::XP1 {

class Purchase : public GameCore::City::Commands::Purchase {
public:
    class ClassParameters;
    // XP2 declaration 0x2820660
    static void Register();
    // XP2 declaration 0x2820690
    static GameCore::City::Commands::XP1::Purchase * Create();
    // XP2 declaration 0x2820700
    Purchase();
    // XP2 declaration 0x2821300
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x28213b0
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest);
    // XP2 declaration 0x2821540
    virtual ~Purchase();
};

class Purchase::ClassParameters : public GameCore::City::Commands::Purchase::ClassParameters {
public:
    // XP2 declaration 0x28209d0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28214b0
    ClassParameters();
    // XP2 declaration 0x2821560
    virtual ~ClassParameters();
};

} // namespace xp2::GameCore::City::Commands::XP1
