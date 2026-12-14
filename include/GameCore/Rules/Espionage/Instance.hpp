#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Espionage {

class Instance : public GameCore::Rules::Espionage::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be6280
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be62a0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be62b0
    static void Construct();
    // XP2 declaration 0x2be62e0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be62f0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be6320
    virtual void Uninitialize();
    // XP2 declaration 0x2be6a80
    // DWARF: Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    // XP2 declaration 0x2bea4f0
    virtual ~Instance();
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace GameCore::Rules::Espionage
