#pragma once

#include "XP2/Types.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27f4610 (implicit destructor)
class GreatPerson {
public:
    GreatPerson(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2803110
    void Initialize(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bInitailizeChildObjects);
    // XP2 declaration 0x2803120
    void Update(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2803180
    static void Fill(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);
    void Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    GameCore::GreatPersonIndividualTypes GetIndividual() const;
    GameCore::GreatPersonClassTypes GetClass() const;
    int GetActionCharges() const;
    bool HasPassiveEffect() const;
    std::string GetPassiveNameText() const;
    std::string GetPassiveEffectText() const;
    // XP2 declaration 0x2803270
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x28032d0
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
    bool IsGreatPerson() const;
    // XP2 declaration 0x2803450
    GameCore::Definition::GreatPersonIndividualReference GetIndividualDefinition() const;
    // XP2 declaration 0x2803480
    GameCore::Definition::GreatPersonClassReference GetClassDefinition() const;
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // 0x0
    GameCore::UnitGreatPerson::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Unit
