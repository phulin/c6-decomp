#if AU < 2
#include "CoreComponent.inl"
#include "CoreComponentContainer.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Interfaces/ICore.inl"
#endif
#if AU < 3
#include "auto/GameCore/Game/Component/IInstance.inl"
#endif
