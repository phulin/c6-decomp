#pragma once

#include "Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IRandomInterface.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"

namespace GameEffects::Objects {

class CombatResults : public GameEffects::Objects::ModifierObject, public GameEffects::ICombatResultsInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
    enum RandNumber { size = 3, };
    const GameCore::Combat::Results * m_CombatResults;
    int m_RandNumbers[3];
public:
    // XP2 declaration 0x2372b80
    CombatResults(const GameCore::Combat::Results * results);
    // XP2 declaration 0x2372c40
    virtual ~CombatResults() = default;
    // XP2 declaration 0x2372c60
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x2372d00
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x2372df0
    virtual std::string ToString() const;
    // XP2 declaration 0x2373020
    virtual bool IsTemporary() const;
    // XP2 declaration 0x2372c80
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x2372cc0
    virtual std::string GetName() const;
    // XP2 declaration 0x2372f30
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2372fc0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2373030
    virtual const GameCore::Combat::Results * GetCombatResults() const;
    // XP2 declaration 0x2373050
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23730a0
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23730e0
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x2434eb0
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x2373120
    virtual int GetRandomValue(int iIndex) const;
};

} // namespace GameEffects::Objects
