# The Simpsons Game: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

0 of 317 imports run on `any360::sys`; 317 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| stateless | 31 | 31 | 0 | 0 | 0 |
| files | 15 | 15 | 0 | 0 | 0 |
| objects | 28 | 28 | 0 | 0 | 0 |
| threads | 36 | 36 | 0 | 0 | 0 |
| memory | 19 | 19 | 0 | 0 | 0 |
| xam | 138 | 134 | 0 | 0 | 4 |
| input | 4 | 4 | 0 | 0 | 0 |
| audio | 23 | 23 | 0 | 0 | 0 |
| video | 23 | 10 | 0 | 13 | 0 |

<details><summary>stateless: 31 calls</summary>

`DbgBreakPoint` (opt-in) `DbgPrint` (opt-in) `ExGetXConfigSetting` (opt-in) `KeBugCheck` (opt-in) `KeBugCheckEx` (opt-in) `KeEnableFpuExceptions` (opt-in) `RtlCaptureContext` (opt-in) `RtlCompareMemory` (opt-in) `RtlCompareMemoryUlong` (opt-in) `RtlFillMemoryUlong` (opt-in) `RtlImageXexHeaderField` (opt-in) `RtlInitAnsiString` (opt-in) `RtlMultiByteToUnicodeN` (opt-in) `RtlNtStatusToDosError` (opt-in) `RtlRaiseException` (opt-in) `RtlTimeFieldsToTime` (opt-in) `RtlTimeToTimeFields` (opt-in) `RtlUnicodeToMultiByteN` (opt-in) `RtlUnwind` (opt-in) `XGetAVPack` (opt-in) `XGetGameRegion` (opt-in) `XGetLanguage` (opt-in) `XamGetExecutionId` (opt-in) `XamGetSystemVersion` (opt-in) `XamVoiceClose` (opt-in) `XamVoiceCreate` (opt-in) `XamVoiceHeadsetPresent` (opt-in) `XamVoiceSubmitPacket` (opt-in) `__C_specific_handler` (opt-in) `_vsnprintf` (opt-in) `sprintf` (opt-in)

</details>

<details><summary>files: 15 calls</summary>

`FscGetCacheElementCount` (opt-in) `FscSetCacheElementCount` (opt-in) `NtCreateFile` (opt-in) `NtFlushBuffersFile` (opt-in) `NtOpenFile` (opt-in) `NtQueryDirectoryFile` (opt-in) `NtQueryFullAttributesFile` (opt-in) `NtQueryInformationFile` (opt-in) `NtQueryVolumeInformationFile` (opt-in) `NtReadFile` (opt-in) `NtReadFileScatter` (opt-in) `NtSetInformationFile` (opt-in) `NtWriteFile` (opt-in) `ObCreateSymbolicLink` (opt-in) `ObDeleteSymbolicLink` (opt-in)

</details>

<details><summary>objects: 28 calls</summary>

`KeInitializeSemaphore` (opt-in) `KePulseEvent` (opt-in) `KeReleaseSemaphore` (opt-in) `KeResetEvent` (opt-in) `KeSetEvent` (opt-in) `KeWaitForMultipleObjects` (opt-in) `KeWaitForSingleObject` (opt-in) `NtCancelTimer` (opt-in) `NtClearEvent` (opt-in) `NtClose` (opt-in) `NtCreateEvent` (opt-in) `NtCreateMutant` (opt-in) `NtCreateSemaphore` (opt-in) `NtCreateTimer` (opt-in) `NtDuplicateObject` (opt-in) `NtPulseEvent` (opt-in) `NtReleaseMutant` (opt-in) `NtReleaseSemaphore` (opt-in) `NtSetEvent` (opt-in) `NtSetTimerEx` (opt-in) `NtSignalAndWaitForSingleObjectEx` (opt-in) `NtWaitForMultipleObjectsEx` (opt-in) `NtWaitForSingleObjectEx` (opt-in) `ObDereferenceObject` (opt-in) `ObLookupThreadByThreadId` (opt-in) `ObOpenObjectByName` (opt-in) `ObOpenObjectByPointer` (opt-in) `ObReferenceObjectByHandle` (opt-in)

</details>

<details><summary>threads: 36 calls</summary>

`ExCreateThread` (opt-in) `ExTerminateThread` (opt-in) `HalReturnToFirmware` (opt-in) `KeAcquireSpinLockAtRaisedIrql` (opt-in) `KeDelayExecutionThread` (opt-in) `KeEnterCriticalRegion` (opt-in) `KeGetCurrentProcessType` (opt-in) `KeLeaveCriticalRegion` (opt-in) `KeQueryBasePriorityThread` (opt-in) `KeQueryPerformanceFrequency` (opt-in) `KeQuerySystemTime` (opt-in) `KeRaiseIrqlToDpcLevel` (opt-in) `KeReleaseSpinLockFromRaisedIrql` (opt-in) `KeResumeThread` (opt-in) `KeSetAffinityThread` (opt-in) `KeSetBasePriorityThread` (opt-in) `KeSetDisableBoostThread` (opt-in) `KeTlsAlloc` (opt-in) `KeTlsFree` (opt-in) `KeTlsGetValue` (opt-in) `KeTlsSetValue` (opt-in) `KeTryToAcquireSpinLockAtRaisedIrql` (opt-in) `KfAcquireSpinLock` (opt-in) `KfLowerIrql` (opt-in) `KfReleaseSpinLock` (opt-in) `KiApcNormalRoutineNop` (opt-in) `NtQueueApcThread` (opt-in) `NtResumeThread` (opt-in) `NtSuspendThread` (opt-in) `NtYieldExecution` (opt-in) `RtlEnterCriticalSection` (opt-in) `RtlInitializeCriticalSection` (opt-in) `RtlInitializeCriticalSectionAndSpinCount` (opt-in) `RtlLeaveCriticalSection` (opt-in) `RtlTryEnterCriticalSection` (opt-in) `XexUnloadImageAndExitThread` (opt-in)

</details>

<details><summary>memory: 19 calls</summary>

`ExAllocatePool` (opt-in) `ExAllocatePoolWithTag` (opt-in) `ExFreePool` (opt-in) `KeLockL2` (opt-in) `KeUnlockL2` (opt-in) `MmAllocatePhysicalMemory` (opt-in) `MmAllocatePhysicalMemoryEx` (opt-in) `MmFreePhysicalMemory` (opt-in) `MmGetPhysicalAddress` (opt-in) `MmQueryAddressProtect` (opt-in) `MmQueryAllocationSize` (opt-in) `MmQueryStatistics` (opt-in) `MmSetAddressProtect` (opt-in) `NtAllocateVirtualMemory` (opt-in) `NtFreeVirtualMemory` (opt-in) `NtProtectVirtualMemory` (opt-in) `NtQueryVirtualMemory` (opt-in) `XamAlloc` (opt-in) `XamFree` (opt-in)

</details>

<details><summary>xam: 138 calls</summary>

`ExRegisterTitleTerminateNotification` (opt-in) `NetDll_WSACancelOverlappedIO` (opt-in) `NetDll_WSACleanup` (opt-in) `NetDll_WSACloseEvent` (opt-in) `NetDll_WSACreateEvent` (opt-in) `NetDll_WSAEventSelect` (opt-in) `NetDll_WSAGetLastError` (opt-in) `NetDll_WSAGetOverlappedResult` (opt-in) `NetDll_WSARecv` (opt-in) `NetDll_WSARecvFrom` (opt-in) `NetDll_WSAResetEvent` (opt-in) `NetDll_WSASend` (opt-in) `NetDll_WSASendTo` (opt-in) `NetDll_WSASetEvent` (opt-in) `NetDll_WSASetLastError` (opt-in) `NetDll_WSAStartup` (opt-in) `NetDll_WSAWaitForMultipleEvents` (opt-in) `NetDll_XNetCleanup` (opt-in) `NetDll_XNetConnect` (opt-in) `NetDll_XNetCreateKey` (opt-in) `NetDll_XNetDnsLookup` (opt-in) `NetDll_XNetDnsRelease` (opt-in) `NetDll_XNetGetBroadcastVersionStatus` (opt-in) `NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetGetDebugXnAddr` (opt-in) `NetDll_XNetGetEthernetLinkStatus` (opt-in) `NetDll_XNetGetOpt` (opt-in) `NetDll_XNetGetTitleXnAddr` (opt-in) `NetDll_XNetInAddrToServer` (opt-in) `NetDll_XNetInAddrToString` (opt-in) `NetDll_XNetInAddrToXnAddr` (opt-in) `NetDll_XNetQosGetListenStats` (opt-in) `NetDll_XNetQosListen` (opt-in) `NetDll_XNetQosLookup` (opt-in) `NetDll_XNetQosRelease` (opt-in) `NetDll_XNetQosServiceLookup` (opt-in) `NetDll_XNetRandom` (opt-in) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetServerToInAddr` (opt-in) `NetDll_XNetSetOpt` (stub) `NetDll_XNetStartup` (opt-in) `NetDll_XNetTsAddrToInAddr` (opt-in) `NetDll_XNetUnregisterInAddr` (opt-in) `NetDll_XNetUnregisterKey` (stub) `NetDll_XNetXnAddrToInAddr` (opt-in) `NetDll_XNetXnAddrToMachineId` (opt-in) `NetDll___WSAFDIsSet` (opt-in) `NetDll_accept` (opt-in) `NetDll_bind` (opt-in) `NetDll_closesocket` (opt-in) `NetDll_connect` (opt-in) `NetDll_getpeername` (opt-in) `NetDll_getsockname` (opt-in) `NetDll_getsockopt` (opt-in) `NetDll_inet_addr` (opt-in) `NetDll_ioctlsocket` (opt-in) `NetDll_listen` (opt-in) `NetDll_recv` (opt-in) `NetDll_recvfrom` (opt-in) `NetDll_select` (opt-in) `NetDll_send` (opt-in) `NetDll_sendto` (opt-in) `NetDll_setsockopt` (opt-in) `NetDll_shutdown` (opt-in) `NetDll_socket` (opt-in) `Refresh` (opt-in) `XMsgCancelIORequest` (opt-in) `XMsgInProcessCall` (opt-in) `XMsgStartIORequest` (opt-in) `XMsgStartIORequestEx` (opt-in) `XMsgSystemProcessCall` (opt-in) `XNetLogonGetMachineID` (opt-in) `XNetLogonGetTitleID` (opt-in) `XNotifyGetNext` (opt-in) `XamContentClose` (opt-in) `XamContentCreateDeviceEnumerator` (opt-in) `XamContentCreateEnumerator` (opt-in) `XamContentCreateEx` (opt-in) `XamContentDelete` (opt-in) `XamContentFlush` (opt-in) `XamContentGetCreator` (opt-in) `XamContentGetDeviceData` (opt-in) `XamContentGetDeviceName` (opt-in) `XamContentGetDeviceState` (opt-in) `XamContentGetLicenseMask` (opt-in) `XamContentGetThumbnail` (opt-in) `XamContentInstall` (opt-in) `XamContentLaunchImage` (opt-in) `XamContentResolve` (opt-in) `XamContentSetThumbnail` (opt-in) `XamCreateEnumeratorHandle` (opt-in) `XamEnumerate` (opt-in) `XamGetPrivateEnumStructureFromHandle` (opt-in) `XamLoaderLaunchTitle` (opt-in) `XamLoaderTerminateTitle` (opt-in) `XamNotifyCreateListener` (opt-in) `XamParseGamerTileKey` (opt-in) `XamReadTileToTexture` (opt-in) `XamSessionCreateHandle` (opt-in) `XamSessionRefObjByHandle` (opt-in) `XamShowAchievementsUI` (opt-in) `XamShowDeviceSelectorUI` (opt-in) `XamShowDirtyDiscErrorUI` (opt-in) `XamShowFriendRequestUI` (opt-in) `XamShowFriendsUI` (opt-in) `XamShowGameInviteUI` (opt-in) `XamShowGamerCardUIForXUID` (opt-in) `XamShowKeyboardUI` (opt-in) `XamShowMarketplaceUI` (opt-in) `XamShowMessageBoxUI` (opt-in) `XamShowMessageBoxUIEx` (opt-in) `XamShowMessageComposeUI` (opt-in) `XamShowMessagesUI` (opt-in) `XamShowPlayerReviewUI` (opt-in) `XamShowPlayersUI` (opt-in) `XamShowQuickChatUI` (opt-in) `XamShowSigninUI` (opt-in) `XamShowSigninUIp` (opt-in) `XamShowVoiceMailUI` (opt-in) `XamUserAreUsersFriends` (opt-in) `XamUserCheckPrivilege` (opt-in) `XamUserCreateAchievementEnumerator` (opt-in) `XamUserCreateStatsEnumerator` (opt-in) `XamUserGetMembershipTierFromXUID` (opt-in) `XamUserGetName` (opt-in) `XamUserGetOnlineCountryFromXUID` (opt-in) `XamUserGetSigninInfo` (opt-in) `XamUserGetSigninState` (opt-in) `XamUserGetXUID` (opt-in) `XamUserReadProfileSettings` (opt-in) `XamUserWriteProfileSettings` (opt-in) `XamWriteGamerTile` (opt-in) `XexCheckExecutablePrivilege` (opt-in) `XexGetModuleHandle` (opt-in) `XexGetModuleSection` (opt-in) `XexGetProcedureAddress` (opt-in) `XexLoadImage` (opt-in) `XexUnloadImage` (opt-in)

</details>

<details><summary>input: 4 calls</summary>

`XamInputGetCapabilities` (opt-in) `XamInputGetKeystrokeEx` (opt-in) `XamInputGetState` (opt-in) `XamInputSetState` (opt-in)

</details>

<details><summary>audio: 23 calls</summary>

`XAudioGetSpeakerConfig` (opt-in) `XAudioGetVoiceCategoryVolume` (opt-in) `XAudioGetVoiceCategoryVolumeChangeMask` (opt-in) `XAudioQueryDriverPerformance` (opt-in) `XAudioRegisterRenderDriverClient` (opt-in) `XAudioSubmitRenderDriverFrame` (opt-in) `XAudioUnregisterRenderDriverClient` (opt-in) `XMACreateContext` (opt-in) `XMADisableContext` (opt-in) `XMAEnableContext` (opt-in) `XMAGetOutputBufferReadOffset` (opt-in) `XMAGetOutputBufferWriteOffset` (opt-in) `XMAInitializeContext` (opt-in) `XMAIsInputBuffer0Valid` (opt-in) `XMAIsInputBuffer1Valid` (opt-in) `XMAIsOutputBufferValid` (opt-in) `XMAReleaseContext` (opt-in) `XMASetInputBuffer0` (opt-in) `XMASetInputBuffer0Valid` (opt-in) `XMASetInputBuffer1` (opt-in) `XMASetInputBuffer1Valid` (opt-in) `XMASetOutputBufferReadOffset` (opt-in) `XMASetOutputBufferValid` (opt-in)

</details>

<details><summary>video: 23 calls</summary>

`VdCallGraphicsNotificationRoutines` (opt-in) `VdEnableDisableClockGating` (unbound) `VdEnableRingBufferRPtrWriteBack` (opt-in) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdGetSystemCommandBuffer` (opt-in) `VdInitializeEngines` (opt-in) `VdInitializeRingBuffer` (opt-in) `VdInitializeScalerCommandBuffer` (opt-in) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQuerySystemCommandBuffer` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetGraphicsInterruptCallback` (opt-in) `VdSetSystemCommandBuffer` (unbound) `VdSetSystemCommandBufferGpuIdentifierAddress` (opt-in) `VdShutdownEngines` (opt-in) `VdSwap` (opt-in) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: opt-in on `main` (built with `SIMPSONS_ANY360_DIR`): `--any360_gpu=true`; 60 FPS in gameplay and 30 on menus and loading screens (the game's own pacing), as with the runtime's GPU.

Still to do: make it the default renderer (today ReXGlue's Xenos emulation is), then drop the emulated GPU from the build.

- Anti-aliasing: host MSAA smooths the game's data buffers along with its colours (false outlines), so the title runs without it (`--any360_gpu_msaa=1`); it needs MSAA that tells data from colour, or supersampling.
- src/ring_wait.cpp keeps its own GPU wait step (sub_82452018) for ReXGlue's GPU: it sleeps on the Xenos ring's progress when the graphics aren't on any360::gfx; deleted with --any360_gpu=false, after which Any360's D3dGpuWaitStep binds.

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 10,871 | 676,089 | 2 | 0 | 10,869 |
| C runtime (CRT) | 1,091 | 54,874 | 24 | 0 | 1,067 |
| XDK audio (XAudio, XMA) | 1,430 | 54,273 | 7 | 0 | 1,423 |
| XDK D3D runtime | 1,636 | 53,387 | 83 | 0 | 1,553 |
| XDK Xbox Live and voice (XOnline, XHV) | 756 | 30,487 | 0 | 0 | 756 |
| XAPI (Win32 layer over the kernel and XAM) | 357 | 16,293 | 3 | 0 | 354 |
| kernel import thunks | 96 | 220 | 0 | 0 | 96 |
| library functions among the game code | 6 | 70 | 2 | 0 | 4 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics | 6,789 | 281,117 |
| Lua | 883 | 34,174 |

## 5. Game code as portable C++

57,939 of 57,959 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 822xxxxx | 10,169 | 208,097 | 0 | 0 |
| code 829xxxxx | 9,606 | 319,997 | 4 | 0 |
| code 827xxxxx | 8,997 | 269,963 | 5 | 0 |
| code 823xxxxx | 8,299 | 263,241 | 2 | 0 |
| code 828xxxxx | 8,142 | 256,017 | 1 | 0 |
| code 826xxxxx | 4,744 | 120,591 | 8 | 0 |
| code 82Cxxxxx | 3,592 | 89,880 | 0 | 0 |
| code 82Axxxxx | 2,705 | 106,094 | 0 | 0 |
| code 824xxxxx | 945 | 51,037 | 0 | 0 |
| code 82Bxxxxx | 740 | 51,076 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Frame rates above 60: the game clock, physics and menus keep their speed; the camera does not yet (see known problems).
- Upstream's own roadmap stays valid on top: widescreen, controller prompts, restored content, mod support, Android.

## Known problems

- Above 60 FPS the camera (right stick) barely turns: the title's camera logic, not the input path (every other input is right).
- Loading screens and the heaviest scenes drop to 21-25 FPS: bound by the game's own CPU thread, not by the renderer (1-3 ms a frame).
- On some launches the menus and loading screens run at 22 FPS instead of 30 with the window shown (7 launches of 11; never minimized; levels keep 60): the renderer's thread waits in the presentation of each frame. Not looked into yet.
