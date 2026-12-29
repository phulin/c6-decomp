#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore { struct PlotCoord; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit { class GreatPerson; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::GreatPerson &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::GreatPerson &);
}

namespace GameCore::Unit {

class GreatPerson {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::GreatPerson &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::GreatPerson &);
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    GameCore::GreatPersonIndividualTypes m_eIndividual;
    GameCore::GreatPersonClassTypes m_eClass;
    int m_iActionCharges;
public:
    // XP2 declaration 0x2c19550
    GreatPerson();
    // XP2 declaration 0x2c19580
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c19570
    void Reset();
    // XP2 declaration 0x203b890
    bool IsGreatPerson() const;
    // XP2 declaration 0x242a2f0
    GameCore::GreatPersonIndividualTypes GetIndividual() const;
    // XP2 declaration 0x2429d50
    GameCore::GreatPersonClassTypes GetClass() const;
    // XP2 declaration 0x2803530
    int GetActionCharges() const;
    // XP2 declaration 0x2c195c0
    void ChangeActionCharges(int iChange);
    // XP2 declaration 0x2c19610
    bool HasUsedActionCharges() const;
    // XP2 declaration 0x2c19650
    GameCore::Definition::GreatPersonIndividualReference GetIndividualDefinition() const;
    // XP2 declaration 0x2c19680
    GameCore::Definition::GreatPersonClassReference GetClassDefinition() const;
    // XP2 declaration 0x2c196b0
    bool HasPassiveEffect() const;
    // XP2 declaration 0x2c196f0
    void GetPassiveNameText(::String::Basic & sText) const;
    // XP2 declaration 0x2c19740
    void GetPassiveEffectText(::String::Basic & sText) const;
    // XP2 declaration 0x2c19790
    void Set(GameCore::GreatPersonIndividualTypes eIndividual, GameCore::GreatPersonClassTypes eClass, int iActionCharges);
    // XP2 declaration 0x2c197e0
    GameCore::EraTypes GetGreatPersonEra() const;
    // XP2 declaration 0x2c198a0
    int GetGreatPersonEraChronologyIndex() const;
    // XP2 declaration 0x2c19960
    bool CanActivate(GameCore::PlotCoord loc, GameCore::Requirements::Results & res) const;
    // XP2 declaration 0x2c1abf0
    void GetActivationPlots(::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices, int range) const;
    // XP2 declaration 0x2c1acb0
    void GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const;
    // XP2 declaration 0x2c1ae90
    static void GetActivationPlots(GameCore::GreatPersonIndividualTypes eIndividual, GameCore::PlayerTypes ePlayer, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices);
    // XP2 declaration 0x2c19aa0
    static bool CanActivate(const GameCore::Definition::GreatPersonIndividualReference & pIndividualDef, GameCore::PlayerTypes ePlayer, bool isFoundReligion, GameCore::PlotCoord loc, GameCore::Requirements::Results & res);
    // XP2 declaration 0x2c1b150
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
