#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::UnitGreatPerson::EventStream { class Entry; }
namespace GameCore::Unit { class GreatPerson; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Unit_PlotList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Cache::Unit {

class GreatPerson {
protected:
    GameCore::Cache::Unit::Instance * m_pkParent;
    GameCore::UnitGreatPerson::Reflection::Variants1 m_Variants;
public:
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
    ::String::Basic GetPassiveNameText() const;
    // XP2 declaration 0x2803250
    ::String::Basic GetPassiveEffectText() const;
    // XP2 declaration 0x2803270
    void GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const;
    // XP2 declaration 0x28032d0
    void GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const;
    // XP2 declaration 0x28032c0
    GameCore::Cache::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2803180
    static void Fill(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#ifndef _MSC_VER
namespace GameCore::Cache::Unit {
inline GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const {
    return m_Variants.m_eIndividual;
}
}
namespace GameCore::Cache::Unit {
inline GameCore::GreatPersonClassTypes GreatPerson::GetClass() const {
    return m_Variants.m_eClass;
}
}
#endif
