#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/Espionage/Shared/Instance.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules::Espionage {

class Instance : public GameCore::Rules::Espionage::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be6280
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be62a0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be62b0
    Instance();
    // XP2 declaration 0x2be62e0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be62f0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be6320
    virtual void Uninitialize();
    // XP2 declaration 0x2be6a80
    // DWARF: Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    xp2::Type<"Localization::String"> BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, xp2::Type<"Localization::String"> szRewardText);
    // XP2 declaration 0x2bea4f0
    virtual ~Instance();
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Espionage
