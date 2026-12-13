#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::GreatPerson
namespace GameCore::Cache::Unit {
class GreatPerson {
public:
    // XP2 declaration 0x27f4610
    ~GreatPerson();
    // XP2 declaration 0x2803100
    GreatPerson(GameCore::Cache::Unit::Instance * pkParent);
    // XP2 declaration 0x2803110
    void Initialize(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bInitailizeChildObjects);
    // XP2 declaration 0x2803120
    void Update(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x28031e0
    void Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2803430
    bool IsGreatPerson() const;
    // XP2 declaration 0x28031f0
    GameCore::GreatPersonIndividualTypes GetIndividual() const;
    // XP2 declaration 0x2803200
    GameCore::GreatPersonClassTypes GetClass() const;
    // XP2 declaration 0x2803210
    int GetActionCharges() const;
    // XP2 declaration 0x2803450
    GameCore::Definition::GreatPersonIndividualReference GetIndividualDefinition() const;
    // XP2 declaration 0x2803480
    GameCore::Definition::GreatPersonClassReference GetClassDefinition() const;
    // XP2 declaration 0x2803220
    bool HasPassiveEffect() const;
    // XP2 declaration 0x2803230
    String::Basic GetPassiveNameText() const;
    // XP2 declaration 0x2803250
    String::Basic GetPassiveEffectText() const;
    // XP2 declaration 0x2803270
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    // XP2 declaration 0x28032d0
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
    // XP2 declaration 0x28032c0
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2803180
    static void Fill(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;  // offset 0x0
    GameCore::UnitGreatPerson::Reflection::Variants1 m_Variants;  // offset 0x8
};
}
#endif // XP2 scaffold
