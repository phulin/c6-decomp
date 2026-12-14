#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICombatResultsInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/IRandomInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class CombatResults : public GameEffects::Objects::ModifierObject, public GameEffects::ICombatResultsInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2372c40
    virtual ~CombatResults();
    // XP2 declaration 0x2372c80
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x2372cc0
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x2372df0
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    const GameCore::Combat::Results * m_CombatResults;  // 0x110
    xp2::Type<"int[3]"> m_RandNumbers;  // 0x118
};

} // namespace xp2::GameEffects::Objects
