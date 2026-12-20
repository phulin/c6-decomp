#include "GameCore/LocalOptions/Functions.hpp"
#include "GameCore/Interfaces/Functions.hpp"

namespace GameCore::Interfaces {

// XP2 pending 0x290bbc0
::Types::GUID IEngineUtility1::GetInterfaceId() {
    /* XP2 assembly
    0x290bbc0: movabs rax,0x41d578a827ce99c2
    0x290bbca: movabs rdx,0xaf473e087c56a291
    0x290bbd4: ret
    */
    xp2::unimplemented(0x290bbc0);
}

FGameSyncInterface* IEngineUtility1::GetGameSyncManager() { return nullptr; }

const LocalOptions::MapType& IEngineUtility1::GetLocalOptions() {
    throw std::logic_error("engine has no local options");
}

const LocalOptions::MapType& IEngineUtility1::GetLocalOptions(unsigned int) {
    throw std::logic_error("engine has no keyed local options");
}

int IEngineUtility1::SendEvent(unsigned int, const ::Data::TypedVariantMap&) { return -1; }

int IEngineUtility1::SendStatus(unsigned int, PlayerTypes, const ::Data::TypedVariantMap&) { return -1; }

int IEngineUtility1::SendConfigurationEvent(unsigned int, const ::Data::TypedVariantVectorMap&,
                                            ::Data::TypedVariantMap*) { return -1; }

} // namespace GameCore::Interfaces
