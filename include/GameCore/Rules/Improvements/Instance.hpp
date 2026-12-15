#pragma once

#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Improvements/Shared/Instance.hpp"

namespace GameCore::Rules::Improvements {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Components::Hash last_read_version = 0;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bea920
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bea930
    void Write(Serialization::OStream & stream);
    unsigned int GetID() const override;
};

} // namespace GameCore::Rules::Improvements
