#include "GameCore/Reporting/Status/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Reporting/Message.hpp"
#include "Data/TypedVariant.hpp"
#include <utility>

namespace GameCore::Reporting::Status {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d4c300
bool Enable(bool enabled) {
    return std::exchange(ms_bEnabled, enabled);
}

// Linux XP2 RVA 0x2d4c310
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

// Linux XP2 RVA 0x2d4c330
void Send(unsigned event, PlayerTypes player, Localization::String& message) {
    /* XP2 assembly
    0x2d4c330: push   rbp
    0x2d4c331: push   r15
    0x2d4c333: push   r14
    0x2d4c335: push   rbx
    0x2d4c336: sub    rsp,0x58
    0x2d4c33a: mov    rbp,rdx
    0x2d4c33d: mov    ebx,esi
    0x2d4c33f: mov    r14d,edi
    0x2d4c342: call   1fb6960 <GameCore::Reporting::Status::IsEnabled()@plt>
    0x2d4c347: test   al,al
    0x2d4c349: je     2d4c3b9
    0x2d4c34b: call   1e99440 <GameCore::Reporting::Status::IsSuspended()@plt>
    0x2d4c350: test   al,al
    0x2d4c352: jne    2d4c3b9
    0x2d4c354: mov    r15,rsp
    0x2d4c357: mov    rdi,r15
    0x2d4c35a: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2d4c35f: mov    esi,0xf06a2af2
    0x2d4c364: mov    rdi,r15
    0x2d4c367: mov    edx,ebx
    0x2d4c369: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2d4c36e: mov    rdi,rbp
    0x2d4c371: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d4c376: mov    rdi,rsp
    0x2d4c379: mov    esi,0xc4d568d1
    0x2d4c37e: mov    rdx,rax
    0x2d4c381: call   1e93eb0 <Data::TypedVariantMap::SetVariant(unsigned int, char const*)@plt>
    0x2d4c386: mov    rdi,rsp
    0x2d4c389: mov    esi,0xb7da8da
    0x2d4c38e: mov    edx,0x62f90ce
    0x2d4c393: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2d4c398: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2d4c39d: mov    rbp,QWORD PTR [rax]
    0x2d4c3a0: mov    rcx,rsp
    0x2d4c3a3: mov    rdi,rax
    0x2d4c3a6: mov    esi,r14d
    0x2d4c3a9: mov    edx,ebx
    0x2d4c3ab: call   QWORD PTR [rbp+0xc0]
    0x2d4c3b1: mov    rdi,rsp
    0x2d4c3b4: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4c3b9: add    rsp,0x58
    0x2d4c3bd: pop    rbx
    0x2d4c3be: pop    r14
    0x2d4c3c0: pop    r15
    0x2d4c3c2: pop    rbp
    0x2d4c3c3: ret
    0x2d4c3c4: mov    rbx,rax
    0x2d4c3c7: mov    rdi,rsp
    0x2d4c3ca: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2d4c3cf: mov    rdi,rbx
    0x2d4c3d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!IsEnabled() || IsSuspended()) return;
    Data::TypedVariantMap parameters;
    parameters.SetVariant(0xf06a2af2, static_cast<unsigned>(player));
    AddMessage(parameters, message);
    parameters.SetVariant(0x0b7da8da, 0x062f90ceu);
    if (auto* engine = Context::Globals::GetEngineUtility())
        engine->SendStatus(event, player, parameters);
}

} // namespace GameCore::Reporting::Status
