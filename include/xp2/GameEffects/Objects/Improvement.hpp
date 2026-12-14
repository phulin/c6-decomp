#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IImprovementInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class Improvement : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IImprovementInterface, public GameEffects::IPlotInterface, public GameEffects::IPlayerInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
public:
    // XP2 declaration 0x23ec980
    virtual ~Improvement();
    // XP2 declaration 0x23ec9c0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23eca00
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ecc60
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23ece00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
private:
    xp2::Type<"GameEffects::ImprovementReference"> m_Improvement;  // 0x128
};

} // namespace xp2::GameEffects::Objects
