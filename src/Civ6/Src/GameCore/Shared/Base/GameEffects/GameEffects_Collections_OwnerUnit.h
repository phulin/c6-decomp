#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class OwnerUnit final : public GameEffects::Collections::SimpleCollection {
    GameEffects::ModifierObjectReference m_Object;
public:
    // XP2 declaration 0x2340e40
    static const char * GetTypeName();
    // XP2 declaration 0x2340e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340e70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340ed0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
