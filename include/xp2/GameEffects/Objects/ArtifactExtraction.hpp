#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IGameInterface.hpp"
#include "xp2/GameEffects/IPlotInterface.hpp"
#include "xp2/GameEffects/IRandomInterface.hpp"
#include "xp2/GameEffects/Objects/ModifierObject.hpp"

namespace xp2::GameEffects::Objects {

class ArtifactExtraction : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x23724a0
    virtual ~ArtifactExtraction();
    // XP2 declaration 0x23724e0
    // DWARF: virtual std::__1::string GetTypeName() const;
    virtual xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x2372520
    // DWARF: virtual std::__1::string GetName() const;
    virtual xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x2372650
    // DWARF: virtual std::__1::string ToString() const;
    virtual xp2::Type<"std::__1::string"> ToString() const;
private:
    GameCore::PlotCoord m_PlotID;  // 0x110
    int m_Turn;  // 0x118
    xp2::Type<"int[1]"> m_RandNumbers;  // 0x11c
};

} // namespace xp2::GameEffects::Objects
