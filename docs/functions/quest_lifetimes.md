# Quest logic lifetimes

[Function records](quests.tsv) cover the eight registrations, nine constructors,
nine subscription paths and eighteen destructor entries. Run
`python3 -B tools/quest_lifetimes.py` with Clang 18 and a configured
`C6_BUILD`. This is an assembly and compiled caller comparison. It does not
execute XP2.

* The pinned DWARF marks each concrete default constructor artificial.
  The eight specializations at 0x26a8510 through 0x26a8ac0 allocate 56, 72
  or 88 bytes, call C2, store the replacement, invoke the former object's
  virtual slot +8 if present and tail-call BaseQuest::SubscribeToSignals.
  The allocation failure path after a throwing constructor frees the block.
  The simulator uses host new and delete without XP2 allocation metadata.
* BaseQuest C2 at 0x2c94c30 constructs the war and destruction handles
  at +8 and +24. Concrete C2 installs its own vptr after the base and
  constructs one to three handles from +40 at 16-byte intervals. The
  GNU listing probe follows every landing pad through destruction of the
  completed prefix in reverse order and resume. It also checks the ELF
  vtable references, destructor slots, and the sizes and offsets in a
  compiled C++ caller.
* 0x2c94f80 binds both base events and calls slot +0x40. Each concrete
  override binds the callbacks in field order. The probe checks each
  target, handle move destination and temporary destruction. The simulator
  passes the manager explicitly instead of consulting a global game.
  Callbacks use existing manager operations and synchronous game signals,
  with local signals for isolated fixtures. Signal owners must outlive the
  quest objects. The check covers delivery, not every event producer.
* Each D1/D2 unsubscribes its own fields in declaration order, drops
  handles in reverse order and then destroys any base. The XP2 exception
  pads perform member cleanup before termination. The Clang 18 probe
  checks normal release and the terminate call. Its noexcept destructor
  can terminate directly on an escaping exception. Simulator unsubscribe
  callbacks do not throw. Each concrete D0 calls its complete destructor
  then unsized delete. BaseQuest is abstract, and its unreachable D0 at
  0x2c94cf0 emits ud2 in XP2 and the Clang probe. Other compilers may
  lower unreachable entries and deallocation differently.

The C++ `check_quests` target exercises the real classes. TestConstructors
uses an ISignal that leaves subscriptions intact to expose both the explicit
and automatic cleanup passes. TestRegistration checks reversed definition
indices, replacement order and reset. TestQuestListeners, TestRegisteredGame,
TestLiveTargets and TestLiveGreatPerson exercise fixture and bound game
delivery, rewards, cancellations, RNG counts and disconnection. These are
synthetic inputs. The pending presentation and quest parameter methods are
outside this work.
