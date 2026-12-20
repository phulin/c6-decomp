#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Rules::Espionage {

class Instance final : public Shared::Instance, public IInstance {
public:
    static Instance* Get(const GameCore::Rules::Manager&);
    unsigned int last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    unsigned int GetID() const override;

    // XP2 declaration 0x2be6280
    bool IsKindOf(unsigned int uiType) const override;
    // XP2 declaration 0x2be62a0
    bool IsFinalKindOf(unsigned int uiType) const override;
    // XP2 declaration 0x2be62b0
    Instance();
    // XP2 declaration 0x2be62e0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be62f0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2be6a80
    // DWARF: Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
    // XP2 declaration 0x2bea4f0
    ~Instance() override;
};

} // namespace GameCore::Rules::Espionage
