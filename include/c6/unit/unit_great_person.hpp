#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::GreatPerson
namespace GameCore::Unit {
class GreatPerson {
public:
    // XP2 declaration 0x242a2c0
    GreatPerson(const GameCore::Unit::GreatPerson &);
    // XP2 declaration 0x242a300
    ~GreatPerson();
    // XP2 declaration 0x2c3bf40
    GameCore::Unit::GreatPerson & operator=(GameCore::Unit::GreatPerson &&);
    // XP2 declaration 0x2c19550
    GreatPerson();
    // XP2 declaration 0x2c196f0
    void GetPassiveNameText(String::Basic & sText) const;
    // XP2 declaration 0x2c19740
    void GetPassiveEffectText(String::Basic & sText) const;
    // XP2 declaration 0x2c1abf0
    void GetActivationPlots(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & plotIndices, int range) const;
    // XP2 declaration 0x2c1acb0
    void GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const;
    // XP2 declaration 0x2c1b150
    AutoVariableString toString() const;
private:
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;  // offset 0x0
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // offset 0x8
    GameCore::GreatPersonClassTypes m_eClass;  // offset 0xc
    int m_iActionCharges;  // offset 0x10
};
}
#endif // XP2 scaffold
