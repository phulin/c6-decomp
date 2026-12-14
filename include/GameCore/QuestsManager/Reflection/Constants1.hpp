#pragma once

namespace GameCore::QuestsManager::Reflection {

struct Constants1 {
    bool operator==(const Constants1&) const;
};

static_assert(sizeof(Constants1) == 1);

} // namespace GameCore::QuestsManager::Reflection
