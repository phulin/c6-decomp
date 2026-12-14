#include "xp2/GameCore/Player/Stats.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b7f0e0
Stats::~Stats() {
    /* XP2 assembly
    0x2b7f0e0: push   r14
    0x2b7f0e2: push   rbx
    0x2b7f0e3: push   rax
    0x2b7f0e4: mov    rbx,rdi
    0x2b7f0e7: call   1e6dbd0 <GameCore::Player::Stats::Uninitialize()@plt>
    0x2b7f0ec: lea    rdi,[rbx+0xe38]
    0x2b7f0f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f0f8: lea    rdi,[rbx+0xe28]
    0x2b7f0ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f104: lea    rdi,[rbx+0xe08]
    0x2b7f10b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f110: lea    rdi,[rbx+0xdf0]
    0x2b7f117: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f11c: lea    rdi,[rbx+0xdd8]
    0x2b7f123: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f128: lea    rdi,[rbx+0xdc0]
    0x2b7f12f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f134: lea    rdi,[rbx+0xda8]
    0x2b7f13b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f140: lea    rdi,[rbx+0xd90]
    0x2b7f147: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f14c: lea    rdi,[rbx+0xd78]
    0x2b7f153: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f158: lea    rdi,[rbx+0xd60]
    0x2b7f15f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f164: lea    rdi,[rbx+0xd48]
    0x2b7f16b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f170: lea    rdi,[rbx+0xd30]
    0x2b7f177: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f17c: lea    rdi,[rbx+0xd18]
    0x2b7f183: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f188: lea    rdi,[rbx+0xd00]
    0x2b7f18f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f194: lea    rdi,[rbx+0xce8]
    0x2b7f19b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1a0: lea    rdi,[rbx+0xcd0]
    0x2b7f1a7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1ac: lea    rdi,[rbx+0xcb8]
    0x2b7f1b3: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1b8: lea    rdi,[rbx+0xca0]
    0x2b7f1bf: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1c4: lea    rdi,[rbx+0xb68]
    0x2b7f1cb: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1d0: lea    rdi,[rbx+0xa30]
    0x2b7f1d7: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1dc: lea    rdi,[rbx+0x8f8]
    0x2b7f1e3: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1e8: lea    rdi,[rbx+0x7c0]
    0x2b7f1ef: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1f4: lea    rdi,[rbx+0x688]
    0x2b7f1fb: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f200: lea    rdi,[rbx+0x550]
    0x2b7f207: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f20c: lea    rdi,[rbx+0x418]
    0x2b7f213: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f218: lea    rdi,[rbx+0x3f0]
    0x2b7f21f: call   1e4ac10 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f224: lea    rdi,[rbx+0x3c0]
    0x2b7f22b: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f230: lea    rdi,[rbx+0x390]
    0x2b7f237: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f23c: lea    rdi,[rbx+0x360]
    0x2b7f243: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f248: lea    rdi,[rbx+0x348]
    0x2b7f24f: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f254: lea    rdi,[rbx+0x330]
    0x2b7f25b: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f260: lea    rdi,[rbx+0x318]
    0x2b7f267: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f26c: lea    rdi,[rbx+0x300]
    0x2b7f273: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f278: lea    rdi,[rbx+0x2e8]
    0x2b7f27f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f284: lea    rdi,[rbx+0x2d0]
    0x2b7f28b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f290: lea    rdi,[rbx+0x2b8]
    0x2b7f297: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f29c: lea    rdi,[rbx+0x278]
    0x2b7f2a3: call   1e62cf0 <FAutoVariable<TrackedValue, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2a8: lea    rdi,[rbx+0x260]
    0x2b7f2af: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2b4: lea    rdi,[rbx+0x248]
    0x2b7f2bb: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2c0: lea    rdi,[rbx+0x230]
    0x2b7f2c7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2cc: lea    rdi,[rbx+0x218]
    0x2b7f2d3: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2d8: lea    rdi,[rbx+0x200]
    0x2b7f2df: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2e4: lea    rdi,[rbx+0x1e8]
    0x2b7f2eb: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2f0: lea    rdi,[rbx+0x1d0]
    0x2b7f2f7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2fc: lea    rdi,[rbx+0x1b8]
    0x2b7f303: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f308: lea    rdi,[rbx+0x1a0]
    0x2b7f30f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f314: lea    rdi,[rbx+0x188]
    0x2b7f31b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f320: lea    rdi,[rbx+0x170]
    0x2b7f327: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f32c: lea    rdi,[rbx+0x158]
    0x2b7f333: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f338: lea    rdi,[rbx+0x140]
    0x2b7f33f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f344: lea    rdi,[rbx+0x128]
    0x2b7f34b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f350: lea    rdi,[rbx+0x110]
    0x2b7f357: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f35c: lea    rdi,[rbx+0xf8]
    0x2b7f363: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f368: lea    rdi,[rbx+0xe0]
    0x2b7f36f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f374: lea    rdi,[rbx+0xc8]
    0x2b7f37b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f380: lea    rdi,[rbx+0xb0]
    0x2b7f387: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f38c: lea    rdi,[rbx+0x98]
    0x2b7f393: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f398: mov    rdi,rbx
    0x2b7f39b: add    rsp,0x8
    0x2b7f39f: pop    rbx
    0x2b7f3a0: pop    r14
    0x2b7f3a2: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b7f3a7: mov    r14,rax
    0x2b7f3aa: lea    rdi,[rbx+0xe38]
    0x2b7f3b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f3b6: lea    rdi,[rbx+0xe28]
    0x2b7f3bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f3c2: lea    rdi,[rbx+0xe08]
    0x2b7f3c9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3ce: lea    rdi,[rbx+0xdf0]
    0x2b7f3d5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3da: lea    rdi,[rbx+0xdd8]
    0x2b7f3e1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3e6: lea    rdi,[rbx+0xdc0]
    0x2b7f3ed: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3f2: lea    rdi,[rbx+0xda8]
    0x2b7f3f9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3fe: lea    rdi,[rbx+0xd90]
    0x2b7f405: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f40a: lea    rdi,[rbx+0xd78]
    0x2b7f411: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f416: lea    rdi,[rbx+0xd60]
    0x2b7f41d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f422: lea    rdi,[rbx+0xd48]
    0x2b7f429: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f42e: lea    rdi,[rbx+0xd30]
    0x2b7f435: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f43a: lea    rdi,[rbx+0xd18]
    0x2b7f441: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f446: lea    rdi,[rbx+0xd00]
    0x2b7f44d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f452: lea    rdi,[rbx+0xce8]
    0x2b7f459: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f45e: lea    rdi,[rbx+0xcd0]
    0x2b7f465: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f46a: lea    rdi,[rbx+0xcb8]
    0x2b7f471: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f476: lea    rdi,[rbx+0xca0]
    0x2b7f47d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f482: lea    rdi,[rbx+0xb68]
    0x2b7f489: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f48e: lea    rdi,[rbx+0xa30]
    0x2b7f495: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f49a: lea    rdi,[rbx+0x8f8]
    0x2b7f4a1: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4a6: lea    rdi,[rbx+0x7c0]
    0x2b7f4ad: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4b2: lea    rdi,[rbx+0x688]
    0x2b7f4b9: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4be: lea    rdi,[rbx+0x550]
    0x2b7f4c5: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4ca: lea    rdi,[rbx+0x418]
    0x2b7f4d1: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4d6: lea    rdi,[rbx+0x3f0]
    0x2b7f4dd: call   1e4ac10 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4e2: lea    rdi,[rbx+0x3c0]
    0x2b7f4e9: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4ee: lea    rdi,[rbx+0x390]
    0x2b7f4f5: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4fa: lea    rdi,[rbx+0x360]
    0x2b7f501: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f506: lea    rdi,[rbx+0x348]
    0x2b7f50d: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f512: lea    rdi,[rbx+0x330]
    0x2b7f519: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f51e: lea    rdi,[rbx+0x318]
    0x2b7f525: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f52a: lea    rdi,[rbx+0x300]
    0x2b7f531: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f536: lea    rdi,[rbx+0x2e8]
    0x2b7f53d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f542: lea    rdi,[rbx+0x2d0]
    0x2b7f549: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f54e: lea    rdi,[rbx+0x2b8]
    0x2b7f555: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f55a: lea    rdi,[rbx+0x278]
    0x2b7f561: call   1e62cf0 <FAutoVariable<TrackedValue, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f566: lea    rdi,[rbx+0x260]
    0x2b7f56d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f572: lea    rdi,[rbx+0x248]
    0x2b7f579: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f57e: lea    rdi,[rbx+0x230]
    0x2b7f585: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f58a: lea    rdi,[rbx+0x218]
    0x2b7f591: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f596: lea    rdi,[rbx+0x200]
    0x2b7f59d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5a2: lea    rdi,[rbx+0x1e8]
    0x2b7f5a9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ae: lea    rdi,[rbx+0x1d0]
    0x2b7f5b5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ba: lea    rdi,[rbx+0x1b8]
    0x2b7f5c1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5c6: lea    rdi,[rbx+0x1a0]
    0x2b7f5cd: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5d2: lea    rdi,[rbx+0x188]
    0x2b7f5d9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5de: lea    rdi,[rbx+0x170]
    0x2b7f5e5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ea: lea    rdi,[rbx+0x158]
    0x2b7f5f1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5f6: lea    rdi,[rbx+0x140]
    0x2b7f5fd: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f602: lea    rdi,[rbx+0x128]
    0x2b7f609: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f60e: lea    rdi,[rbx+0x110]
    0x2b7f615: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f61a: lea    rdi,[rbx+0xf8]
    0x2b7f621: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f626: lea    rdi,[rbx+0xe0]
    0x2b7f62d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f632: lea    rdi,[rbx+0xc8]
    0x2b7f639: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f63e: lea    rdi,[rbx+0xb0]
    0x2b7f645: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f64a: lea    rdi,[rbx+0x98]
    0x2b7f651: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f656: mov    rdi,rbx
    0x2b7f659: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b7f65e: mov    rdi,r14
    0x2b7f661: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2b7f0e0);
}

// XP2 pending 0x2b80640
int Stats::GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const {
    /* XP2 assembly
    0x2b80640: push   rbp
    0x2b80641: push   r15
    0x2b80643: push   r14
    0x2b80645: push   r13
    0x2b80647: push   r12
    0x2b80649: push   rbx
    0x2b8064a: sub    rsp,0x18
    0x2b8064e: mov    DWORD PTR [rsp+0xc],edx
    0x2b80652: mov    r15d,esi
    0x2b80655: mov    r12,rdi
    0x2b80658: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b8065d: mov    rdi,rax
    0x2b80660: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b80665: mov    rdi,rax
    0x2b80668: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2b8066d: mov    QWORD PTR [rsp+0x10],rax
    0x2b80672: mov    rdi,r12
    0x2b80675: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b8067a: mov    rdi,rax
    0x2b8067d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b80682: mov    rdi,rax
    0x2b80685: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2b8068a: mov    QWORD PTR [rsp],rax
    0x2b8068e: lea    rdi,[rsp+0x10]
    0x2b80693: mov    rsi,rsp
    0x2b80696: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2b8069b: xor    r13d,r13d
    0x2b8069e: test   al,al
    0x2b806a0: je     2b8074f
    0x2b806a6: xor    r13d,r13d
    0x2b806a9: lea    rbx,[rsp+0x10]
    0x2b806ae: mov    rbp,rsp
    0x2b806b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b806c0: mov    rdi,rbx
    0x2b806c3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2b806c8: mov    rdi,rax
    0x2b806cb: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2b806d0: mov    rdi,rbp
    0x2b806d3: mov    rsi,rax
    0x2b806d6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2b806db: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2b806e0: mov    rcx,QWORD PTR [rax]
    0x2b806e3: mov    rdi,rax
    0x2b806e6: mov    rsi,rbp
    0x2b806e9: call   QWORD PTR [rcx+0x78]
    0x2b806ec: mov    rdi,rax
    0x2b806ef: call   1f5cb80 <GameCore::Map::Plot::Instance::GetLandmass() const@plt>
    0x2b806f4: mov    r14,rax
    0x2b806f7: mov    rdi,r14
    0x2b806fa: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2b806ff: cmp    eax,r15d
    0x2b80702: jl     2b80718
    0x2b80704: mov    rdi,r14
    0x2b80707: call   1f5bc30 <GameCore::Map::Landmass::Instance::GetPlotCount() const@plt>
    0x2b8070c: xor    ecx,ecx
    0x2b8070e: cmp    eax,DWORD PTR [rsp+0xc]
    0x2b80712: setle  cl
    0x2b80715: add    r13d,ecx
    0x2b80718: mov    rdi,rbx
    0x2b8071b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2b80720: mov    rdi,r12
    0x2b80723: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b80728: mov    rdi,rax
    0x2b8072b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b80730: mov    rdi,rax
    0x2b80733: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2b80738: mov    QWORD PTR [rsp],rax
    0x2b8073c: mov    rdi,rbx
    0x2b8073f: mov    rsi,rbp
    0x2b80742: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2b80747: test   al,al
    0x2b80749: jne    2b806c0
    0x2b8074f: mov    eax,r13d
    0x2b80752: add    rsp,0x18
    0x2b80756: pop    rbx
    0x2b80757: pop    r12
    0x2b80759: pop    r13
    0x2b8075b: pop    r14
    0x2b8075d: pop    r15
    0x2b8075f: pop    rbp
    0x2b80760: ret
    */
    xp2::unimplemented(0x2b80640);
}

// XP2 pending 0x2b82050
int Stats::GetNumWMDsOfType(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x2b82050: push   rbp
    0x2b82051: push   rbx
    0x2b82052: sub    rsp,0x18
    0x2b82056: mov    ebp,esi
    0x2b82058: mov    rbx,rdi
    0x2b8205b: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2b82060: mov    rdi,rbx
    0x2b82063: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b82068: mov    rdi,rax
    0x2b8206b: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x2b82070: mov    rbx,rsp
    0x2b82073: mov    rdi,rbx
    0x2b82076: mov    rsi,rax
    0x2b82079: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x2b8207e: movsxd rsi,ebp
    0x2b82081: mov    rdi,rbx
    0x2b82084: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2b82089: mov    ebp,DWORD PTR [rax]
    0x2b8208b: mov    rdi,rbx
    0x2b8208e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2b82093: mov    eax,ebp
    0x2b82095: add    rsp,0x18
    0x2b82099: pop    rbx
    0x2b8209a: pop    rbp
    0x2b8209b: ret
    */
    xp2::unimplemented(0x2b82050);
}

// XP2 pending 0x2b828b0
int Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2b828b0: push   rbp
    0x2b828b1: push   r15
    0x2b828b3: push   r14
    0x2b828b5: push   r12
    0x2b828b7: push   rbx
    0x2b828b8: sub    rsp,0x10
    0x2b828bc: mov    r14d,esi
    0x2b828bf: mov    r15,rdi
    0x2b828c2: cmp    r14d,0xffffffff
    0x2b828c6: je     2b82987
    0x2b828cc: mov    rdi,r15
    0x2b828cf: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b828d4: mov    rdi,rax
    0x2b828d7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b828dc: mov    rdi,rax
    0x2b828df: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2b828e4: mov    QWORD PTR [rsp+0x8],rax
    0x2b828e9: mov    rdi,r15
    0x2b828ec: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b828f1: mov    rdi,rax
    0x2b828f4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b828f9: mov    rdi,rax
    0x2b828fc: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2b82901: mov    QWORD PTR [rsp],rax
    0x2b82905: lea    rdi,[rsp+0x8]
    0x2b8290a: mov    rsi,rsp
    0x2b8290d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2b82912: xor    ebp,ebp
    0x2b82914: test   al,al
    0x2b82916: je     2b82989
    0x2b82918: xor    ebp,ebp
    0x2b8291a: lea    rbx,[rsp+0x8]
    0x2b8291f: mov    r12,rsp
    0x2b82922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b82930: mov    rdi,rbx
    0x2b82933: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2b82938: mov    rdi,rax
    0x2b8293b: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2b82940: mov    rdi,rax
    0x2b82943: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x2b82948: xor    ecx,ecx
    0x2b8294a: cmp    eax,r14d
    0x2b8294d: sete   cl
    0x2b82950: add    ebp,ecx
    0x2b82952: mov    rdi,rbx
    0x2b82955: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2b8295a: mov    rdi,r15
    0x2b8295d: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b82962: mov    rdi,rax
    0x2b82965: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2b8296a: mov    rdi,rax
    0x2b8296d: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2b82972: mov    QWORD PTR [rsp],rax
    0x2b82976: mov    rdi,rbx
    0x2b82979: mov    rsi,r12
    0x2b8297c: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2b82981: test   al,al
    0x2b82983: jne    2b82930
    0x2b82985: jmp    2b82989
    0x2b82987: xor    ebp,ebp
    0x2b82989: mov    eax,ebp
    0x2b8298b: add    rsp,0x10
    0x2b8298f: pop    rbx
    0x2b82990: pop    r12
    0x2b82992: pop    r14
    0x2b82994: pop    r15
    0x2b82996: pop    rbp
    0x2b82997: ret
    */
    xp2::unimplemented(0x2b828b0);
}

// XP2 pending 0x2b839e0
void Stats::LogStats() {
    /* XP2 assembly
    0x2b839e0: push   rbp
    0x2b839e1: push   r15
    0x2b839e3: push   r14
    0x2b839e5: push   r13
    0x2b839e7: push   r12
    0x2b839e9: push   rbx
    0x2b839ea: sub    rsp,0x158
    0x2b839f1: mov    r14,rdi
    0x2b839f4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b839f9: mov    rbp,QWORD PTR [rax]
    0x2b839fc: lea    rdx,[rip+0x3e45b9]        # 2f67fbc <Serialization::CurrentVersion+0x6f0>
    0x2b83a03: lea    r8,[rip+0x3e43c7]        # 2f67dd1 <Serialization::CurrentVersion+0x505>
    0x2b83a0a: mov    esi,0x766d2969
    0x2b83a0f: xor    ecx,ecx
    0x2b83a11: mov    rdi,rax
    0x2b83a14: call   QWORD PTR [rbp+0x40]
    0x2b83a17: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a1c: mov    rcx,QWORD PTR [rax]
    0x2b83a1f: mov    esi,0x766d2969
    0x2b83a24: mov    edx,0x1
    0x2b83a29: mov    rdi,rax
    0x2b83a2c: call   QWORD PTR [rcx+0x28]
    0x2b83a2f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a34: mov    rbp,QWORD PTR [rax]
    0x2b83a37: lea    rdx,[rip+0x3e45c2]        # 2f68000 <Serialization::CurrentVersion+0x734>
    0x2b83a3e: lea    r8,[rip+0x3e4454]        # 2f67e99 <Serialization::CurrentVersion+0x5cd>
    0x2b83a45: mov    esi,0x3792ef4
    0x2b83a4a: xor    ecx,ecx
    0x2b83a4c: mov    rdi,rax
    0x2b83a4f: call   QWORD PTR [rbp+0x40]
    0x2b83a52: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a57: mov    rcx,QWORD PTR [rax]
    0x2b83a5a: mov    esi,0x3792ef4
    0x2b83a5f: mov    edx,0x1
    0x2b83a64: mov    rdi,rax
    0x2b83a67: call   QWORD PTR [rcx+0x28]
    0x2b83a6a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a6f: mov    rcx,QWORD PTR [rax]
    0x2b83a72: mov    esi,0x766d2969
    0x2b83a77: mov    rdi,rax
    0x2b83a7a: call   QWORD PTR [rcx+0x48]
    0x2b83a7d: mov    r12,rax
    0x2b83a80: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a85: mov    rcx,QWORD PTR [rax]
    0x2b83a88: mov    esi,0x3792ef4
    0x2b83a8d: mov    rdi,rax
    0x2b83a90: call   QWORD PTR [rcx+0x48]
    0x2b83a93: mov    r15,rax
    0x2b83a96: test   r12,r12
    0x2b83a99: je     2b83f40
    0x2b83a9f: test   r15,r15
    0x2b83aa2: je     2b83f40
    0x2b83aa8: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2b83aad: mov    rdi,rax
    0x2b83ab0: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2b83ab5: mov    rbp,rax
    0x2b83ab8: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2b83abd: mov    rbx,rax
    0x2b83ac0: mov    rdi,r14
    0x2b83ac3: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83ac8: mov    rdi,rax
    0x2b83acb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ad0: mov    rdi,rbp
    0x2b83ad3: mov    esi,eax
    0x2b83ad5: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b83ada: mov    rdi,rax
    0x2b83add: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2b83ae2: mov    rdi,rbx
    0x2b83ae5: mov    esi,eax
    0x2b83ae7: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2b83aec: mov    rbp,rax
    0x2b83aef: test   rbp,rbp
    0x2b83af2: je     2b83f40
    0x2b83af8: mov    rax,QWORD PTR [r12]
    0x2b83afc: mov    r13,QWORD PTR [rax+0x10]
    0x2b83b00: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b83b05: mov    rdi,rax
    0x2b83b08: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b83b0d: mov    DWORD PTR [rsp+0x38],eax
    0x2b83b11: mov    rdi,rbp
    0x2b83b14: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b83b19: lea    rbx,[rsp+0xd8]
    0x2b83b21: mov    rdi,rbx
    0x2b83b24: mov    rsi,rax
    0x2b83b27: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2b83b2c: mov    rdi,rbx
    0x2b83b2f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2b83b34: mov    QWORD PTR [rsp+0x30],rax
    0x2b83b39: mov    rdi,r14
    0x2b83b3c: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x2b83b41: mov    DWORD PTR [rsp+0x28],eax
    0x2b83b45: mov    rdi,r14
    0x2b83b48: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x2b83b4d: mov    DWORD PTR [rsp+0x1c],eax
    0x2b83b51: mov    rdi,r14
    0x2b83b54: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83b59: mov    rdi,rax
    0x2b83b5c: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2b83b61: xor    esi,esi
    0x2b83b63: mov    rdi,rax
    0x2b83b66: call   1e843a0 <GameCore::Player::Techs::GetNumTechsResearched(bool) const@plt>
    0x2b83b6b: mov    ebx,eax
    0x2b83b6d: mov    rdi,r14
    0x2b83b70: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83b75: mov    rdi,rax
    0x2b83b78: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2b83b7d: xor    esi,esi
    0x2b83b7f: mov    rdi,rax
    0x2b83b82: call   1f81e00 <GameCore::Player::Culture::GetNumCivicsCompleted(bool) const@plt>
    0x2b83b87: mov    QWORD PTR [rsp+0x20],rax
    0x2b83b8c: mov    rdi,r14
    0x2b83b8f: call   1e22aa0 <GameCore::Player::Stats::GetNumLandUnits() const@plt>
    0x2b83b94: mov    QWORD PTR [rsp+0xd0],rax
    0x2b83b9c: mov    rdi,r14
    0x2b83b9f: call   1f96450 <GameCore::Player::Stats::GetNumCorps() const@plt>
    0x2b83ba4: mov    QWORD PTR [rsp+0xc8],rax
    0x2b83bac: mov    rdi,r14
    0x2b83baf: call   1ec09c0 <GameCore::Player::Stats::GetNumArmy() const@plt>
    0x2b83bb4: mov    QWORD PTR [rsp+0xc0],rax
    0x2b83bbc: mov    rdi,r14
    0x2b83bbf: call   1ed2160 <GameCore::Player::Stats::GetNumNavalUnits() const@plt>
    0x2b83bc4: mov    QWORD PTR [rsp+0xb8],rax
    0x2b83bcc: mov    rdi,r14
    0x2b83bcf: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2b83bd4: mov    QWORD PTR [rsp+0xb0],rax
    0x2b83bdc: mov    rdi,r14
    0x2b83bdf: call   1e371f0 <GameCore::Player::Stats::GetNumImprovedTiles() const@plt>
    0x2b83be4: mov    QWORD PTR [rsp+0xa8],rax
    0x2b83bec: mov    rdi,r14
    0x2b83bef: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83bf4: mov    rdi,rax
    0x2b83bf7: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2b83bfc: lea    rdi,[rsp+0x18]
    0x2b83c01: mov    rsi,rax
    0x2b83c04: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2b83c09: lea    rdi,[rsp+0x18]
    0x2b83c0e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c13: mov    QWORD PTR [rsp+0xa0],rax
    0x2b83c1b: mov    rdi,r14
    0x2b83c1e: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c23: mov    rdi,rax
    0x2b83c26: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2b83c2b: lea    rdi,[rsp+0x10]
    0x2b83c30: mov    rsi,rax
    0x2b83c33: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2b83c38: lea    rdi,[rsp+0x10]
    0x2b83c3d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c42: mov    QWORD PTR [rsp+0x98],rax
    0x2b83c4a: mov    rdi,r14
    0x2b83c4d: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c52: mov    rdi,rax
    0x2b83c55: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2b83c5a: lea    rdi,[rsp+0x8]
    0x2b83c5f: mov    rsi,rax
    0x2b83c62: call   1fb9070 <GameCore::Player::Techs::GetScienceYield() const@plt>
    0x2b83c67: mov    QWORD PTR [rsp+0x88],rbx
    0x2b83c6f: lea    rdi,[rsp+0x8]
    0x2b83c74: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c79: mov    QWORD PTR [rsp+0x90],rax
    0x2b83c81: mov    rdi,r14
    0x2b83c84: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c89: mov    rdi,rax
    0x2b83c8c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2b83c91: lea    rdi,[rsp+0x60]
    0x2b83c96: mov    rsi,rax
    0x2b83c99: call   1fb9620 <GameCore::Player::Culture::GetCultureYield() const@plt>
    0x2b83c9e: mov    QWORD PTR [rsp+0x80],r13
    0x2b83ca6: lea    rdi,[rsp+0x60]
    0x2b83cab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83cb0: mov    r13d,eax
    0x2b83cb3: mov    rdi,r14
    0x2b83cb6: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83cbb: mov    rdi,rax
    0x2b83cbe: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2b83cc3: lea    rdi,[rsp+0x58]
    0x2b83cc8: mov    rsi,rax
    0x2b83ccb: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2b83cd0: mov    QWORD PTR [rsp+0x70],rbp
    0x2b83cd5: lea    rdi,[rsp+0x58]
    0x2b83cda: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83cdf: mov    QWORD PTR [rsp+0x78],rax
    0x2b83ce4: mov    rdi,r14
    0x2b83ce7: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83cec: mov    rdi,rax
    0x2b83cef: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2b83cf4: lea    rdi,[rsp+0x50]
    0x2b83cf9: mov    rsi,rax
    0x2b83cfc: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x2b83d01: mov    QWORD PTR [rsp+0x68],r15
    0x2b83d06: lea    rdi,[rsp+0x50]
    0x2b83d0b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d10: mov    ebp,eax
    0x2b83d12: mov    rax,QWORD PTR [rip+0xf88b3f]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x2b83d19: mov    edx,DWORD PTR [rax]
    0x2b83d1b: lea    rdi,[rsp+0x48]
    0x2b83d20: xor    ecx,ecx
    0x2b83d22: mov    rsi,r14
    0x2b83d25: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2b83d2a: lea    rdi,[rsp+0x48]
    0x2b83d2f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d34: mov    r15d,eax
    0x2b83d37: mov    rax,QWORD PTR [rip+0xf92a72]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x2b83d3e: mov    edx,DWORD PTR [rax]
    0x2b83d40: lea    rdi,[rsp+0x40]
    0x2b83d45: xor    ecx,ecx
    0x2b83d47: mov    rsi,r14
    0x2b83d4a: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2b83d4f: lea    rdi,[rsp+0x40]
    0x2b83d54: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d59: mov    ebx,eax
    0x2b83d5b: lea    rsi,[rip+0x3e41d9]        # 2f67f3b <Serialization::CurrentVersion+0x66f>
    0x2b83d62: mov    eax,0x0
    0x2b83d67: mov    rdi,r12
    0x2b83d6a: mov    edx,DWORD PTR [rsp+0x38]
    0x2b83d6e: mov    rcx,QWORD PTR [rsp+0x30]
    0x2b83d73: mov    r8d,DWORD PTR [rsp+0x28]
    0x2b83d78: mov    r9d,DWORD PTR [rsp+0x1c]
    0x2b83d7d: push   rbx
    0x2b83d7e: push   r15
    0x2b83d80: push   rbp
    0x2b83d81: push   QWORD PTR [rsp+0x90]
    0x2b83d88: push   r13
    0x2b83d8a: push   QWORD PTR [rsp+0xb8]
    0x2b83d91: push   QWORD PTR [rsp+0xc8]
    0x2b83d98: push   QWORD PTR [rsp+0xd8]
    0x2b83d9f: push   QWORD PTR [rsp+0xe8]
    0x2b83da6: push   QWORD PTR [rsp+0xf8]
    0x2b83dad: push   QWORD PTR [rsp+0x108]
    0x2b83db4: push   QWORD PTR [rsp+0x118]
    0x2b83dbb: push   QWORD PTR [rsp+0x128]
    0x2b83dc2: push   QWORD PTR [rsp+0x138]
    0x2b83dc9: push   QWORD PTR [rsp+0x90]
    0x2b83dd0: push   QWORD PTR [rsp+0x100]
    0x2b83dd7: call   QWORD PTR [rsp+0x100]
    0x2b83dde: add    rsp,0x80
    0x2b83de5: lea    rdi,[rsp+0xd8]
    0x2b83ded: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83df2: mov    rax,QWORD PTR [rsp+0x68]
    0x2b83df7: mov    rax,QWORD PTR [rax]
    0x2b83dfa: mov    r12,QWORD PTR [rax+0x10]
    0x2b83dfe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b83e03: mov    rdi,rax
    0x2b83e06: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b83e0b: mov    r15d,eax
    0x2b83e0e: mov    rdi,QWORD PTR [rsp+0x70]
    0x2b83e13: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b83e18: lea    rbx,[rsp+0xd8]
    0x2b83e20: mov    rdi,rbx
    0x2b83e23: mov    rsi,rax
    0x2b83e26: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2b83e2b: mov    rdi,rbx
    0x2b83e2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2b83e33: mov    r13,rax
    0x2b83e36: mov    rdi,r14
    0x2b83e39: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2b83e3e: mov    ebp,eax
    0x2b83e40: lea    rdi,[rsp+0x18]
    0x2b83e45: mov    rsi,r14
    0x2b83e48: call   1e94810 <GameCore::Player::Stats::GetBuildingYields() const@plt>
    0x2b83e4d: lea    rdi,[rsp+0x18]
    0x2b83e52: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83e57: mov    ebx,eax
    0x2b83e59: mov    esi,0x1
    0x2b83e5e: mov    edx,0x1
    0x2b83e63: mov    rdi,r14
    0x2b83e66: call   1e8f050 <GameCore::Player::Stats::GetNumDistrictsCompleted(bool, bool) const@plt>
    0x2b83e6b: mov    QWORD PTR [rsp+0x38],rax
    0x2b83e70: mov    DWORD PTR [rsp+0x20],ebx
    0x2b83e74: mov    DWORD PTR [rsp+0x1c],ebp
    0x2b83e78: mov    QWORD PTR [rsp+0x28],r13
    0x2b83e7d: mov    DWORD PTR [rsp+0x30],r15d
    0x2b83e82: lea    rdi,[rsp+0x10]
    0x2b83e87: mov    rsi,r14
    0x2b83e8a: call   1e35090 <GameCore::Player::Stats::GetPopulationYields() const@plt>
    0x2b83e8f: lea    rdi,[rsp+0x10]
    0x2b83e94: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83e99: mov    r15d,eax
    0x2b83e9c: lea    rdi,[rsp+0x8]
    0x2b83ea1: mov    rsi,r14
    0x2b83ea4: call   1ead810 <GameCore::Player::Stats::GetOutgoingTradeRouteYields() const@plt>
    0x2b83ea9: lea    rdi,[rsp+0x8]
    0x2b83eae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83eb3: mov    ebx,eax
    0x2b83eb5: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2b83eba: mov    rbp,rax
    0x2b83ebd: mov    rdi,r14
    0x2b83ec0: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83ec5: mov    rdi,rax
    0x2b83ec8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ecd: mov    rdi,rbp
    0x2b83ed0: mov    esi,eax
    0x2b83ed2: call   1e04100 <GameCore::Game::Climate::Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2b83ed7: mov    r13d,eax
    0x2b83eda: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2b83edf: mov    rbp,rax
    0x2b83ee2: mov    rdi,r14
    0x2b83ee5: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83eea: mov    rdi,rax
    0x2b83eed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ef2: mov    rdi,rbp
    0x2b83ef5: mov    esi,eax
    0x2b83ef7: call   1e5bdf0 <GameCore::Game::Climate::Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2b83efc: sub    r13d,eax
    0x2b83eff: lea    rsi,[rip+0x3e4084]        # 2f67f8a <Serialization::CurrentVersion+0x6be>
    0x2b83f06: mov    eax,0x0
    0x2b83f0b: mov    rdi,QWORD PTR [rsp+0x68]
    0x2b83f10: mov    edx,DWORD PTR [rsp+0x30]
    0x2b83f14: mov    rcx,QWORD PTR [rsp+0x28]
    0x2b83f19: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2b83f1e: mov    r9d,DWORD PTR [rsp+0x20]
    0x2b83f23: push   r13
    0x2b83f25: push   rbx
    0x2b83f26: push   r15
    0x2b83f28: push   QWORD PTR [rsp+0x50]
    0x2b83f2c: call   r12
    0x2b83f2f: add    rsp,0x20
    0x2b83f33: lea    rdi,[rsp+0xd8]
    0x2b83f3b: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83f40: add    rsp,0x158
    0x2b83f47: pop    rbx
    0x2b83f48: pop    r12
    0x2b83f4a: pop    r13
    0x2b83f4c: pop    r14
    0x2b83f4e: pop    r15
    0x2b83f50: pop    rbp
    0x2b83f51: ret
    0x2b83f52: jmp    2b83f68
    0x2b83f54: jmp    2b83f6d
    0x2b83f56: jmp    2b83f6d
    0x2b83f58: jmp    2b83f6d
    0x2b83f5a: jmp    2b83f6d
    0x2b83f5c: jmp    2b83f6d
    0x2b83f5e: jmp    2b83f6d
    0x2b83f60: jmp    2b83f6d
    0x2b83f62: jmp    2b83f68
    0x2b83f64: jmp    2b83f68
    0x2b83f66: jmp    2b83f6d
    0x2b83f68: mov    rbx,rax
    0x2b83f6b: jmp    2b83f70
    0x2b83f6d: mov    rbx,rax
    0x2b83f70: lea    rdi,[rsp+0xd8]
    0x2b83f78: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83f7d: mov    rdi,rbx
    0x2b83f80: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b839e0);
}

} // namespace xp2::GameCore::Player
