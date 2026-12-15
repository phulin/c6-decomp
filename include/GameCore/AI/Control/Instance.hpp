#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::Control {

struct Instance {
    GameCore::IDType id = UINT32_MAX;
    ControlPriority run_priority{1}, recruit_priority{1};
    bool destroy = false;
    Callbacks* callbacks = nullptr;
    Instance();
    ~Instance();
    [[nodiscard]] std::uint32_t GetID() const noexcept;
    [[nodiscard]] bool IsValid() const noexcept;
    [[nodiscard]] bool ShouldDestroy() const noexcept;
    void MarkForDestroy() noexcept;

public:
    GameCore::AI::Control::Callbacks & GetCallbacks() const;
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    bool Initialize(unsigned id, GameCore::AI::Control::Callbacks * functionoid);
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    void SetRunPriority(GameCore::AI::Control::ControlPriority priority);
};

} // namespace GameCore::AI::Control
