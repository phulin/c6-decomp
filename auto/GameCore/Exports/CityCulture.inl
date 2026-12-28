#pragma once
#include "GameCore/Exports/CityCulture.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"
namespace GameCore::Exports {
inline unsigned int CityCulture::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityCulture::FillCache(GameCore::CityCulture::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityCulture::FillCache(GameCore::CityCulture::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityCulture::~CityCulture() = default;
}
