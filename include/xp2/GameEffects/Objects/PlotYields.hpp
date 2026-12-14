#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/ICityInterface.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlayerInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/IPlotYieldsInterface.hpp"
#include "xp2/GameEffects/ITeamInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class PlotYields : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::IPlotYieldsInterface, public GameEffects::ITeamInterface {
public:
    // XP2 declaration 0x23ede20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ede40
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ede80
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ee010
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23ee150
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2438c80
    // XP2 declaration 0x2438d00
    virtual ~PlotYields();
private:
    xp2::Type<"GameEffects::PlotYieldData"> m_PlotYields;  // 0x128
};

} // namespace xp2::GameEffects::Objects
