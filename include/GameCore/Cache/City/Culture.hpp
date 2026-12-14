#pragma once

#include "XP2/Types.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"

namespace Simulation { struct BorderExpansion; class Economic; }

namespace GameCore::Cache::City {

class Culture {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x2715580
    class Values {
    public:
        Values();
        GameCore::CityCulture::Reflection::Variants1 m_kVariants;  // 0x0
    };
    Culture(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Culture * pkCityCulture, bool bInitailizeChildObjects,
        const Simulation::BorderExpansion& border, const Simulation::Economic& economic);
    // DWARF: static void Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues);
    static void Fill(const GameCore::City::Culture * pkCityCulture, Values & kValues,
        const Simulation::BorderExpansion& border, const Simulation::Economic& economic);
    void Update(const GameCore::City::Culture * pkCityCulture, bool bUpdateChildObjects, bool bSyncCheck,
        const Simulation::BorderExpansion& border, const Simulation::Economic& economic);
    // DWARF: static void Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues);
    static void Check(const GameCore::City::Culture * pkCityCulture, const Values & kValues,
        const Simulation::BorderExpansion& border, const Simulation::Economic& economic);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    int GetTurnsUntilExpansion() const;
    int GetNextPlotCultureCost() const;
    int GetNextPlot() const;
    FixedPointT<8> GetCurrentCulture() const;
    FixedPointT<8> GetCultureYield() const;
    int GetTourism() const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
