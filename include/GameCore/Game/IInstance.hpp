#pragma once

#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include "CoreComponentContainer.hpp"

namespace GameCore::Game {

class IInstance : public GameCore::Interfaces::ICore, public CoreComponentContainer<Component::IInstance> {
public:
    IInstance();
    ~IInstance() override = 0;
};

} // namespace GameCore::Game
