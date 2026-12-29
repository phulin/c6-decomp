#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class CityTrainedUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitInitializedEventHandle;
public:
    // XP2 declaration 0x239b6f0
    // XP2 declaration 0x239b750
    virtual ~CityTrainedUnits();
    // XP2 declaration 0x239b770
    static const char * GetTypeName();
    // XP2 declaration 0x239b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239b790
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239b7a0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239b7b0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
