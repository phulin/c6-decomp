#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::IndexSerializer {

// XP2 declaration 0x2d342b0
int GetVersion();
// XP2 declaration 0x2d341d0
void Initialize();
// XP2 declaration 0x2d34270
void InitializePostLoad();
// XP2 declaration 0x2d34290
void LoadVersion(::Serialization::IStream & loadFrom);
// XP2 declaration 0x2d34280
void SaveVersion(::Serialization::OStream & writeTo);
// XP2 declaration 0x2d342a0
void SetNoVersion();

} // namespace GameCore::IndexSerializer
