# The Simpsons Game: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1391 (20f18942). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 0 | 317 | 0% | all eight groups, opt-in on `main` (built with `SIMPSONS_ANY360_DIR`): `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio`; levels, saves, sound and gamepad checked in game |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | opt-in on `main` (built with `SIMPSONS_ANY360_DIR`): `--any360_gpu=true`; 60 FPS in gameplay and 30 on menus and loading screens (the game's own pacing), as with the runtime's GPU |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 20 | 57,959 | 0.03% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 121 | 16,243 | 0.7% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 7,672 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 6,764 | 2,938,307 | 0.2% | PowerPC instructions of the original |

## System calls

The 317 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 0 | 31 | 0 | 0 | 0 | 0 | 0 | 31 |
| files | 0 | 15 | 0 | 0 | 0 | 0 | 0 | 15 |
| objects | 0 | 28 | 0 | 0 | 0 | 0 | 0 | 28 |
| threads | 0 | 36 | 0 | 0 | 0 | 0 | 0 | 36 |
| memory | 0 | 19 | 0 | 0 | 0 | 0 | 0 | 19 |
| xam | 0 | 134 | 0 | 0 | 0 | 4 | 0 | 138 |
| input | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 4 |
| audio | 0 | 23 | 0 | 0 | 0 | 0 | 0 | 23 |
| video | 0 | 10 | 0 | 13 | 0 | 0 | 0 | 23 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | opt-in |
| stateless | xboxkrnl | `DbgPrint` | opt-in |
| stateless | xboxkrnl | `ExGetXConfigSetting` | opt-in |
| stateless | xboxkrnl | `KeBugCheck` | opt-in |
| stateless | xboxkrnl | `KeBugCheckEx` | opt-in |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | opt-in |
| stateless | xboxkrnl | `RtlCaptureContext` | opt-in |
| stateless | xboxkrnl | `RtlCompareMemory` | opt-in |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | opt-in |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | opt-in |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | opt-in |
| stateless | xboxkrnl | `RtlInitAnsiString` | opt-in |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | opt-in |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | opt-in |
| stateless | xboxkrnl | `RtlRaiseException` | opt-in |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | opt-in |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | opt-in |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | opt-in |
| stateless | xboxkrnl | `RtlUnwind` | opt-in |
| stateless | xam | `XGetAVPack` | opt-in |
| stateless | xam | `XGetGameRegion` | opt-in |
| stateless | xam | `XGetLanguage` | opt-in |
| stateless | xam | `XamGetExecutionId` | opt-in |
| stateless | xam | `XamGetSystemVersion` | opt-in |
| stateless | xam | `XamVoiceClose` | opt-in |
| stateless | xam | `XamVoiceCreate` | opt-in |
| stateless | xam | `XamVoiceHeadsetPresent` | opt-in |
| stateless | xam | `XamVoiceSubmitPacket` | opt-in |
| stateless | xboxkrnl | `__C_specific_handler` | opt-in |
| stateless | xboxkrnl | `_vsnprintf` | opt-in |
| stateless | xboxkrnl | `sprintf` | opt-in |
| files | xboxkrnl | `FscGetCacheElementCount` | opt-in |
| files | xboxkrnl | `FscSetCacheElementCount` | opt-in |
| files | xboxkrnl | `NtCreateFile` | opt-in |
| files | xboxkrnl | `NtFlushBuffersFile` | opt-in |
| files | xboxkrnl | `NtOpenFile` | opt-in |
| files | xboxkrnl | `NtQueryDirectoryFile` | opt-in |
| files | xboxkrnl | `NtQueryFullAttributesFile` | opt-in |
| files | xboxkrnl | `NtQueryInformationFile` | opt-in |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | opt-in |
| files | xboxkrnl | `NtReadFile` | opt-in |
| files | xboxkrnl | `NtReadFileScatter` | opt-in |
| files | xboxkrnl | `NtSetInformationFile` | opt-in |
| files | xboxkrnl | `NtWriteFile` | opt-in |
| files | xboxkrnl | `ObCreateSymbolicLink` | opt-in |
| files | xboxkrnl | `ObDeleteSymbolicLink` | opt-in |
| objects | xboxkrnl | `KeInitializeSemaphore` | opt-in |
| objects | xboxkrnl | `KePulseEvent` | opt-in |
| objects | xboxkrnl | `KeReleaseSemaphore` | opt-in |
| objects | xboxkrnl | `KeResetEvent` | opt-in |
| objects | xboxkrnl | `KeSetEvent` | opt-in |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | opt-in |
| objects | xboxkrnl | `KeWaitForSingleObject` | opt-in |
| objects | xboxkrnl | `NtCancelTimer` | opt-in |
| objects | xboxkrnl | `NtClearEvent` | opt-in |
| objects | xboxkrnl | `NtClose` | opt-in |
| objects | xboxkrnl | `NtCreateEvent` | opt-in |
| objects | xboxkrnl | `NtCreateMutant` | opt-in |
| objects | xboxkrnl | `NtCreateSemaphore` | opt-in |
| objects | xboxkrnl | `NtCreateTimer` | opt-in |
| objects | xboxkrnl | `NtDuplicateObject` | opt-in |
| objects | xboxkrnl | `NtPulseEvent` | opt-in |
| objects | xboxkrnl | `NtReleaseMutant` | opt-in |
| objects | xboxkrnl | `NtReleaseSemaphore` | opt-in |
| objects | xboxkrnl | `NtSetEvent` | opt-in |
| objects | xboxkrnl | `NtSetTimerEx` | opt-in |
| objects | xboxkrnl | `NtSignalAndWaitForSingleObjectEx` | opt-in |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | opt-in |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | opt-in |
| objects | xboxkrnl | `ObDereferenceObject` | opt-in |
| objects | xboxkrnl | `ObLookupThreadByThreadId` | opt-in |
| objects | xboxkrnl | `ObOpenObjectByName` | opt-in |
| objects | xboxkrnl | `ObOpenObjectByPointer` | opt-in |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | opt-in |
| threads | xboxkrnl | `ExCreateThread` | opt-in |
| threads | xboxkrnl | `ExTerminateThread` | opt-in |
| threads | xboxkrnl | `HalReturnToFirmware` | opt-in |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | opt-in |
| threads | xboxkrnl | `KeDelayExecutionThread` | opt-in |
| threads | xboxkrnl | `KeEnterCriticalRegion` | opt-in |
| threads | xboxkrnl | `KeGetCurrentProcessType` | opt-in |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | opt-in |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | opt-in |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | opt-in |
| threads | xboxkrnl | `KeQuerySystemTime` | opt-in |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | opt-in |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | opt-in |
| threads | xboxkrnl | `KeResumeThread` | opt-in |
| threads | xboxkrnl | `KeSetAffinityThread` | opt-in |
| threads | xboxkrnl | `KeSetBasePriorityThread` | opt-in |
| threads | xboxkrnl | `KeSetDisableBoostThread` | opt-in |
| threads | xboxkrnl | `KeTlsAlloc` | opt-in |
| threads | xboxkrnl | `KeTlsFree` | opt-in |
| threads | xboxkrnl | `KeTlsGetValue` | opt-in |
| threads | xboxkrnl | `KeTlsSetValue` | opt-in |
| threads | xboxkrnl | `KeTryToAcquireSpinLockAtRaisedIrql` | opt-in |
| threads | xboxkrnl | `KfAcquireSpinLock` | opt-in |
| threads | xboxkrnl | `KfLowerIrql` | opt-in |
| threads | xboxkrnl | `KfReleaseSpinLock` | opt-in |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | opt-in |
| threads | xboxkrnl | `NtQueueApcThread` | opt-in |
| threads | xboxkrnl | `NtResumeThread` | opt-in |
| threads | xboxkrnl | `NtSuspendThread` | opt-in |
| threads | xboxkrnl | `NtYieldExecution` | opt-in |
| threads | xboxkrnl | `RtlEnterCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | opt-in |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | opt-in |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | opt-in |
| threads | xboxkrnl | `XexUnloadImageAndExitThread` | opt-in |
| memory | xboxkrnl | `ExAllocatePool` | opt-in |
| memory | xboxkrnl | `ExAllocatePoolWithTag` | opt-in |
| memory | xboxkrnl | `ExFreePool` | opt-in |
| memory | xboxkrnl | `KeLockL2` | opt-in |
| memory | xboxkrnl | `KeUnlockL2` | opt-in |
| memory | xboxkrnl | `MmAllocatePhysicalMemory` | opt-in |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | opt-in |
| memory | xboxkrnl | `MmFreePhysicalMemory` | opt-in |
| memory | xboxkrnl | `MmGetPhysicalAddress` | opt-in |
| memory | xboxkrnl | `MmQueryAddressProtect` | opt-in |
| memory | xboxkrnl | `MmQueryAllocationSize` | opt-in |
| memory | xboxkrnl | `MmQueryStatistics` | opt-in |
| memory | xboxkrnl | `MmSetAddressProtect` | opt-in |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | opt-in |
| memory | xboxkrnl | `NtFreeVirtualMemory` | opt-in |
| memory | xboxkrnl | `NtProtectVirtualMemory` | opt-in |
| memory | xboxkrnl | `NtQueryVirtualMemory` | opt-in |
| memory | xam | `XamAlloc` | opt-in |
| memory | xam | `XamFree` | opt-in |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | opt-in |
| xam | xam | `NetDll_WSACancelOverlappedIO` | opt-in |
| xam | xam | `NetDll_WSACleanup` | opt-in |
| xam | xam | `NetDll_WSACloseEvent` | opt-in |
| xam | xam | `NetDll_WSACreateEvent` | opt-in |
| xam | xam | `NetDll_WSAEventSelect` | opt-in |
| xam | xam | `NetDll_WSAGetLastError` | opt-in |
| xam | xam | `NetDll_WSAGetOverlappedResult` | opt-in |
| xam | xam | `NetDll_WSARecv` | opt-in |
| xam | xam | `NetDll_WSARecvFrom` | opt-in |
| xam | xam | `NetDll_WSAResetEvent` | opt-in |
| xam | xam | `NetDll_WSASend` | opt-in |
| xam | xam | `NetDll_WSASendTo` | opt-in |
| xam | xam | `NetDll_WSASetEvent` | opt-in |
| xam | xam | `NetDll_WSASetLastError` | opt-in |
| xam | xam | `NetDll_WSAStartup` | opt-in |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | opt-in |
| xam | xam | `NetDll_XNetCleanup` | opt-in |
| xam | xam | `NetDll_XNetConnect` | opt-in |
| xam | xam | `NetDll_XNetCreateKey` | opt-in |
| xam | xam | `NetDll_XNetDnsLookup` | opt-in |
| xam | xam | `NetDll_XNetDnsRelease` | opt-in |
| xam | xam | `NetDll_XNetGetBroadcastVersionStatus` | opt-in |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetDebugXnAddr` | opt-in |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | opt-in |
| xam | xam | `NetDll_XNetGetOpt` | opt-in |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | opt-in |
| xam | xam | `NetDll_XNetInAddrToServer` | opt-in |
| xam | xam | `NetDll_XNetInAddrToString` | opt-in |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | opt-in |
| xam | xam | `NetDll_XNetQosGetListenStats` | opt-in |
| xam | xam | `NetDll_XNetQosListen` | opt-in |
| xam | xam | `NetDll_XNetQosLookup` | opt-in |
| xam | xam | `NetDll_XNetQosRelease` | opt-in |
| xam | xam | `NetDll_XNetQosServiceLookup` | opt-in |
| xam | xam | `NetDll_XNetRandom` | opt-in |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | opt-in |
| xam | xam | `NetDll_XNetSetOpt` | stub |
| xam | xam | `NetDll_XNetStartup` | opt-in |
| xam | xam | `NetDll_XNetTsAddrToInAddr` | opt-in |
| xam | xam | `NetDll_XNetUnregisterInAddr` | opt-in |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | opt-in |
| xam | xam | `NetDll_XNetXnAddrToMachineId` | opt-in |
| xam | xam | `NetDll___WSAFDIsSet` | opt-in |
| xam | xam | `NetDll_accept` | opt-in |
| xam | xam | `NetDll_bind` | opt-in |
| xam | xam | `NetDll_closesocket` | opt-in |
| xam | xam | `NetDll_connect` | opt-in |
| xam | xam | `NetDll_getpeername` | opt-in |
| xam | xam | `NetDll_getsockname` | opt-in |
| xam | xam | `NetDll_getsockopt` | opt-in |
| xam | xam | `NetDll_inet_addr` | opt-in |
| xam | xam | `NetDll_ioctlsocket` | opt-in |
| xam | xam | `NetDll_listen` | opt-in |
| xam | xam | `NetDll_recv` | opt-in |
| xam | xam | `NetDll_recvfrom` | opt-in |
| xam | xam | `NetDll_select` | opt-in |
| xam | xam | `NetDll_send` | opt-in |
| xam | xam | `NetDll_sendto` | opt-in |
| xam | xam | `NetDll_setsockopt` | opt-in |
| xam | xam | `NetDll_shutdown` | opt-in |
| xam | xam | `NetDll_socket` | opt-in |
| xam | xam | `Refresh` | opt-in |
| xam | xam | `XMsgCancelIORequest` | opt-in |
| xam | xam | `XMsgInProcessCall` | opt-in |
| xam | xam | `XMsgStartIORequest` | opt-in |
| xam | xam | `XMsgStartIORequestEx` | opt-in |
| xam | xam | `XMsgSystemProcessCall` | opt-in |
| xam | xam | `XNetLogonGetMachineID` | opt-in |
| xam | xam | `XNetLogonGetTitleID` | opt-in |
| xam | xam | `XNotifyGetNext` | opt-in |
| xam | xam | `XamContentClose` | opt-in |
| xam | xam | `XamContentCreateDeviceEnumerator` | opt-in |
| xam | xam | `XamContentCreateEnumerator` | opt-in |
| xam | xam | `XamContentCreateEx` | opt-in |
| xam | xam | `XamContentDelete` | opt-in |
| xam | xam | `XamContentFlush` | opt-in |
| xam | xam | `XamContentGetCreator` | opt-in |
| xam | xam | `XamContentGetDeviceData` | opt-in |
| xam | xam | `XamContentGetDeviceName` | opt-in |
| xam | xam | `XamContentGetDeviceState` | opt-in |
| xam | xam | `XamContentGetLicenseMask` | opt-in |
| xam | xam | `XamContentGetThumbnail` | opt-in |
| xam | xam | `XamContentInstall` | opt-in |
| xam | xam | `XamContentLaunchImage` | opt-in |
| xam | xam | `XamContentResolve` | opt-in |
| xam | xam | `XamContentSetThumbnail` | opt-in |
| xam | xam | `XamCreateEnumeratorHandle` | opt-in |
| xam | xam | `XamEnumerate` | opt-in |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | opt-in |
| xam | xam | `XamLoaderLaunchTitle` | opt-in |
| xam | xam | `XamLoaderTerminateTitle` | opt-in |
| xam | xam | `XamNotifyCreateListener` | opt-in |
| xam | xam | `XamParseGamerTileKey` | opt-in |
| xam | xam | `XamReadTileToTexture` | opt-in |
| xam | xam | `XamSessionCreateHandle` | opt-in |
| xam | xam | `XamSessionRefObjByHandle` | opt-in |
| xam | xam | `XamShowAchievementsUI` | opt-in |
| xam | xam | `XamShowDeviceSelectorUI` | opt-in |
| xam | xam | `XamShowDirtyDiscErrorUI` | opt-in |
| xam | xam | `XamShowFriendRequestUI` | opt-in |
| xam | xam | `XamShowFriendsUI` | opt-in |
| xam | xam | `XamShowGameInviteUI` | opt-in |
| xam | xam | `XamShowGamerCardUIForXUID` | opt-in |
| xam | xam | `XamShowKeyboardUI` | opt-in |
| xam | xam | `XamShowMarketplaceUI` | opt-in |
| xam | xam | `XamShowMessageBoxUI` | opt-in |
| xam | xam | `XamShowMessageBoxUIEx` | opt-in |
| xam | xam | `XamShowMessageComposeUI` | opt-in |
| xam | xam | `XamShowMessagesUI` | opt-in |
| xam | xam | `XamShowPlayerReviewUI` | opt-in |
| xam | xam | `XamShowPlayersUI` | opt-in |
| xam | xam | `XamShowQuickChatUI` | opt-in |
| xam | xam | `XamShowSigninUI` | opt-in |
| xam | xam | `XamShowSigninUIp` | opt-in |
| xam | xam | `XamShowVoiceMailUI` | opt-in |
| xam | xam | `XamUserAreUsersFriends` | opt-in |
| xam | xam | `XamUserCheckPrivilege` | opt-in |
| xam | xam | `XamUserCreateAchievementEnumerator` | opt-in |
| xam | xam | `XamUserCreateStatsEnumerator` | opt-in |
| xam | xam | `XamUserGetMembershipTierFromXUID` | opt-in |
| xam | xam | `XamUserGetName` | opt-in |
| xam | xam | `XamUserGetOnlineCountryFromXUID` | opt-in |
| xam | xam | `XamUserGetSigninInfo` | opt-in |
| xam | xam | `XamUserGetSigninState` | opt-in |
| xam | xam | `XamUserGetXUID` | opt-in |
| xam | xam | `XamUserReadProfileSettings` | opt-in |
| xam | xam | `XamUserWriteProfileSettings` | opt-in |
| xam | xam | `XamWriteGamerTile` | opt-in |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | opt-in |
| xam | xboxkrnl | `XexGetModuleHandle` | opt-in |
| xam | xboxkrnl | `XexGetModuleSection` | opt-in |
| xam | xboxkrnl | `XexGetProcedureAddress` | opt-in |
| xam | xboxkrnl | `XexLoadImage` | opt-in |
| xam | xboxkrnl | `XexUnloadImage` | opt-in |
| input | xam | `XamInputGetCapabilities` | opt-in |
| input | xam | `XamInputGetKeystrokeEx` | opt-in |
| input | xam | `XamInputGetState` | opt-in |
| input | xam | `XamInputSetState` | opt-in |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | opt-in |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | opt-in |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | opt-in |
| audio | xboxkrnl | `XAudioQueryDriverPerformance` | opt-in |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | opt-in |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | opt-in |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | opt-in |
| audio | xboxkrnl | `XMACreateContext` | opt-in |
| audio | xboxkrnl | `XMADisableContext` | opt-in |
| audio | xboxkrnl | `XMAEnableContext` | opt-in |
| audio | xboxkrnl | `XMAGetOutputBufferReadOffset` | opt-in |
| audio | xboxkrnl | `XMAGetOutputBufferWriteOffset` | opt-in |
| audio | xboxkrnl | `XMAInitializeContext` | opt-in |
| audio | xboxkrnl | `XMAIsInputBuffer0Valid` | opt-in |
| audio | xboxkrnl | `XMAIsInputBuffer1Valid` | opt-in |
| audio | xboxkrnl | `XMAIsOutputBufferValid` | opt-in |
| audio | xboxkrnl | `XMAReleaseContext` | opt-in |
| audio | xboxkrnl | `XMASetInputBuffer0` | opt-in |
| audio | xboxkrnl | `XMASetInputBuffer0Valid` | opt-in |
| audio | xboxkrnl | `XMASetInputBuffer1` | opt-in |
| audio | xboxkrnl | `XMASetInputBuffer1Valid` | opt-in |
| audio | xboxkrnl | `XMASetOutputBufferReadOffset` | opt-in |
| audio | xboxkrnl | `XMASetOutputBufferValid` | opt-in |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | opt-in |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | opt-in |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | opt-in |
| video | xboxkrnl | `VdInitializeEngines` | opt-in |
| video | xboxkrnl | `VdInitializeRingBuffer` | opt-in |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | opt-in |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQuerySystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | opt-in |
| video | xboxkrnl | `VdSetSystemCommandBuffer` | unbound |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | opt-in |
| video | xboxkrnl | `VdShutdownEngines` | opt-in |
| video | xboxkrnl | `VdSwap` | opt-in |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: opt-in on `main` (built with `SIMPSONS_ANY360_DIR`): `--any360_gpu=true`; 60 FPS in gameplay and 30 on menus and loading screens (the game's own pacing), as with the runtime's GPU.

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | library | 10,871 | 676,089 | 2 | 0 | 10,869 | 0.02% |
| code 829xxxxx | game | 9,610 | 320,385 | 4 | 0 | 9,606 | 0.04% |
| Havok Physics | middleware | 6,789 | 281,117 | 1 | 0 | 6,788 | 0.01% |
| code 827xxxxx | game | 9,002 | 270,109 | 5 | 0 | 8,997 | 0.06% |
| code 823xxxxx | game | 8,301 | 263,262 | 2 | 0 | 8,299 | 0.02% |
| code 828xxxxx | game | 8,143 | 256,060 | 1 | 0 | 8,142 | 0.01% |
| code 822xxxxx | game | 10,169 | 208,097 | 0 | 0 | 10,169 | 0% |
| code 826xxxxx | game | 4,752 | 121,323 | 8 | 0 | 4,744 | 0.2% |
| code 82Axxxxx | game | 2,705 | 106,094 | 0 | 0 | 2,705 | 0% |
| code 82Cxxxxx | game | 3,592 | 89,880 | 0 | 0 | 3,592 | 0% |
| C runtime (CRT) | library | 1,091 | 54,874 | 24 | 0 | 1,067 | 2.2% |
| XDK audio (XAudio, XMA) | library | 1,430 | 54,273 | 7 | 0 | 1,423 | 0.5% |
| XDK D3D runtime | library | 1,636 | 53,387 | 83 | 0 | 1,553 | 5.1% |
| code 82Bxxxxx | game | 740 | 51,076 | 0 | 0 | 740 | 0% |
| code 824xxxxx | game | 945 | 51,037 | 0 | 0 | 945 | 0% |
| Lua | middleware | 883 | 34,174 | 0 | 0 | 883 | 0% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 756 | 30,487 | 0 | 0 | 756 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 357 | 16,293 | 3 | 0 | 354 | 0.8% |
| kernel import thunks | library | 96 | 220 | 0 | 0 | 96 | 0% |
| library functions among the game code | library | 6 | 70 | 2 | 0 | 4 | 33% |

<details><summary>The 142 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `823462F8` | code 823xxxxx | 9 | `-` | audio.cpp |
| `823A0C08` | code 823xxxxx | 12 | `-` | subtitles.cpp |
| `824324A8` | XAPI (Win32 layer over the kernel and XAM) | 4 | `-` | tick_count.cpp |
| `82439F00` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `82439F30` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `82439F60` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A010` | XDK D3D runtime | 32 | `D3dState` | xdk_ready_natives.cpp |
| `8243A0A0` | XDK D3D runtime | 31 | `D3dState` | xdk_ready_natives.cpp |
| `8243A130` | XDK D3D runtime | 31 | `D3dState` | xdk_ready_natives.cpp |
| `8243A1C0` | XDK D3D runtime | 31 | `D3dState` | xdk_ready_natives.cpp |
| `8243A250` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `8243A2C0` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `8243A330` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `8243A3A0` | XDK D3D runtime | 33 | `D3dState` | xdk_ready_natives.cpp |
| `8243A4A0` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243A4D0` | XDK D3D runtime | 39 | `D3dState` | xdk_ready_natives.cpp |
| `8243A708` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243A738` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A7B0` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A7E8` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243A818` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A850` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A888` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243A8B8` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243A8E8` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A920` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243A958` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243AA48` | XDK D3D runtime | 16 | `D3dState` | xdk_ready_natives.cpp |
| `8243AAA0` | XDK D3D runtime | 41 | `D3dState` | xdk_ready_natives.cpp |
| `8243AB68` | XDK D3D runtime | 38 | `D3dState` | xdk_ready_natives.cpp |
| `8243AC10` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243AF00` | XDK D3D runtime | 8 | `D3dState` | xdk_ready_natives.cpp |
| `8243AF20` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243AF48` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243AF70` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243AF98` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243AFC0` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243AFE8` | XDK D3D runtime | 9 | `D3dState` | xdk_ready_natives.cpp |
| `8243B010` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B260` | XDK D3D runtime | 16 | `D3dState` | xdk_ready_natives.cpp |
| `8243B750` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B780` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B7A8` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B7D8` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B960` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B990` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B9C0` | XDK D3D runtime | 7 | `D3dState` | xdk_ready_natives.cpp |
| `8243B9F0` | XDK D3D runtime | 5 | `D3dState` | xdk_ready_natives.cpp |
| `8243BB38` | XDK D3D runtime | 34 | `D3dState` | xdk_ready_natives.cpp |
| `8243BCC8` | XDK D3D runtime | 33 | `D3dState` | xdk_ready_natives.cpp |
| `8243BD60` | XDK D3D runtime | 15 | `D3dState` | xdk_ready_natives.cpp |
| `8243C180` | XDK D3D runtime | 14 | `D3dState` | xdk_ready_natives.cpp |
| `8243C1D0` | XDK D3D runtime | 14 | `D3dState` | xdk_ready_natives.cpp |
| `8243C220` | XDK D3D runtime | 14 | `D3dState` | xdk_ready_natives.cpp |
| `8243C270` | XDK D3D runtime | 15 | `D3dState` | xdk_ready_natives.cpp |
| `8243C2C8` | XDK D3D runtime | 15 | `D3dState` | xdk_ready_natives.cpp |
| `8243C320` | XDK D3D runtime | 15 | `D3dState` | xdk_ready_natives.cpp |
| `8243C378` | XDK D3D runtime | 15 | `D3dState` | xdk_ready_natives.cpp |
| `8243C430` | XDK D3D runtime | 63 | `D3dState` | xdk_ready_natives.cpp |
| `8243C768` | XDK D3D runtime | 36 | `D3dState` | xdk_ready_natives.cpp |
| `8243CE80` | XDK D3D runtime | 153 | `D3dState` | xdk_ready_natives.cpp |
| `8243D0F8` | XDK D3D runtime | 31 | `D3dState` | xdk_ready_natives.cpp |
| `8243DED8` | XDK D3D runtime | 38 | `D3dState` | xdk_ready_natives.cpp |
| `8243E2A8` | XDK D3D runtime | 38 | `D3dState` | xdk_ready_natives.cpp |
| `8243E520` | XDK D3D runtime | 72 | `D3dState` | xdk_ready_natives.cpp |
| `82440AF0` | XDK D3D runtime | 35 | `D3dState` | xdk_ready_natives.cpp |
| `82441690` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_ready_natives.cpp |
| `82441708` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_ready_natives.cpp |
| `824429B8` | XDK D3D runtime | 33 | `D3dBufferAppend` | xdk_ready_natives.cpp |
| `82444BD8` | XDK D3D runtime | 75 | `D3dState` | xdk_ready_natives.cpp |
| `82444F20` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `82444F80` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `82445070` | XDK D3D runtime | 21 | `D3dState` | xdk_ready_natives.cpp |
| `824450C8` | XDK D3D runtime | 21 | `D3dState` | xdk_ready_natives.cpp |
| `82445278` | XDK D3D runtime | 111 | `D3dState` | xdk_ready_natives.cpp |
| `82445578` | XDK D3D runtime | 115 | `D3dState` | xdk_ready_natives.cpp |
| `82445798` | XDK D3D runtime | 5 | `D3dState` | xdk_ready_natives.cpp |
| `8244C8F0` | XDK D3D runtime | 6 | `D3dEndVertices` | xdk_ready_natives.cpp |
| `8244C910` | XDK D3D runtime | 23 | `D3dState` | xdk_ready_natives.cpp |
| `8244EEA8` | XDK D3D runtime | 51 | `D3dState` | xdk_ready_natives.cpp |
| `8244EF78` | XDK D3D runtime | 48 | `D3dState` | xdk_ready_natives.cpp |
| `82452018` | XDK D3D runtime | 45 | `-` | ring_wait.cpp |
| `82453EB0` | XDK D3D runtime | 99 | `-` | frame_pacing.cpp |
| `82457F50` | XDK D3D runtime | 26 | `D3dState` | xdk_ready_natives.cpp |
| `8245E8C8` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_ready_natives.cpp |
| `82466608` | XDK D3D runtime | 18 | `D3dState` | xdk_ready_natives.cpp |
| `8268FAA8` | code 826xxxxx | 16 | `-` | physics_step.cpp |
| `82690D60` | code 826xxxxx | 142 | `-` | game_clock.cpp |
| `82691530` | code 826xxxxx | 3 | `-` | freecam.cpp |
| `82691540` | code 826xxxxx | 56 | `-` | freecam.cpp |
| `8269D8F8` | code 826xxxxx | 179 | `-` | freecam.cpp |
| `826B7B70` | code 826xxxxx | 92 | `-` | frame_pacing.cpp |
| `826B8068` | code 826xxxxx | 224 | `-` | frame_pacing.cpp |
| `826D5CB0` | code 826xxxxx | 20 | `-` | freecam.cpp |
| `8270A590` | code 827xxxxx | 42 | `-` | crt_native.cpp |
| `82718710` | code 827xxxxx | 30 | `-` | frame_pacing.cpp |
| `82718788` | code 827xxxxx | 3 | `-` | frame_pacing.cpp |
| `827A55C0` | code 827xxxxx | 70 | `-` | frame_pacing.cpp |
| `827C0F78` | code 827xxxxx | 1 | `-` | frame_pacing.cpp |
| `82867D60` | code 828xxxxx | 43 | `-` | frame_pacing.cpp |
| `8295C9C0` | code 829xxxxx | 121 | `-` | camera_stick.cpp |
| `82960870` | code 829xxxxx | 90 | `-` | camera_stick.cpp |
| `8299EAB8` | code 829xxxxx | 105 | `-` | physics_step.cpp |
| `829ED8D8` | code 829xxxxx | 72 | `-` | physics_step.cpp |
| `82A3C440` | C runtime (CRT) | 40 | `CrtMemset` | crt_native.cpp |
| `82A3CD80` | C runtime (CRT) | 265 | `CrtMemcpy` | crt_native.cpp |
| `82A3D1D8` | C runtime (CRT) | 42 | `CrtCopyForward` | crt_native.cpp |
| `82A3D280` | C runtime (CRT) | 23 | `CrtStrncpy` | crt_native.cpp |
| `82A3E2B0` | C runtime (CRT) | 47 | `CrtMemmove` | crt_native.cpp |
| `82A3E528` | C runtime (CRT) | 76 | `CrtAtan2` | xdk_ready_natives.cpp |
| `82A3EF20` | C runtime (CRT) | 19 | `CrtStrncmp` | crt_native.cpp |
| `82A3EFB0` | C runtime (CRT) | 31 | `CrtStrstr` | crt_native.cpp |
| `82A3F030` | C runtime (CRT) | 19 | `CrtStrncat` | crt_native.cpp |
| `82A3FE90` | C runtime (CRT) | 15 | `CrtStrchr` | crt_native.cpp |
| `82A3FED0` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_ready_natives.cpp |
| `82A41268` | C runtime (CRT) | 8 | `CrtWcscpy` | xdk_ready_natives.cpp |
| `82A419A0` | C runtime (CRT) | 21 | `CrtStricmp` | crt_native.cpp |
| `82A42810` | C runtime (CRT) | 50 | `CrtAsin` | xdk_ready_natives.cpp |
| `82A428E0` | C runtime (CRT) | 22 | `CrtStrrchr` | crt_native.cpp |
| `82A42E88` | C runtime (CRT) | 8 | `CrtFinite` | crt_native.cpp |
| `82A42EA8` | C runtime (CRT) | 17 | `CrtIsnan` | xdk_ready_natives.cpp |
| `82A43B38` | C runtime (CRT) | 6 | `CrtGetExp` | crt_native.cpp |
| `82A43B50` | C runtime (CRT) | 10 | `CrtSetExp` | crt_native.cpp |
| `82A48B08` | C runtime (CRT) | 10 | `CrtSetExp` | crt_native.cpp |
| `82A48B30` | C runtime (CRT) | 6 | `CrtGetExp` | crt_native.cpp |
| `82A48B48` | C runtime (CRT) | 13 | `CrtAddExp` | xdk_ready_natives.cpp |
| `82A48BA8` | C runtime (CRT) | 33 | `CrtSptype` | xdk_ready_natives.cpp |
| `82A5A5F0` | C runtime (CRT) | 18 | `CrtMbtowc` | xdk_ready_natives.cpp |
| `82AA2070` | Havok Physics | 60 | `-` | physics_step.cpp |
| `82B74110` | XAPI (Win32 layer over the kernel and XAM) | 197 | `XMemCpy` | crt_native.cpp |
| `82B766A8` | XAPI (Win32 layer over the kernel and XAM) | 3 | `-` | freecam.cpp |
| `82BFA728` | XDK D3DX and XGraphics (shader compiler) | 137 | `PngReadFilterRow` | xdk_ready_natives.cpp |
| `82C16628` | XDK D3DX and XGraphics (shader compiler) | 245 | `ZlibInflateFast` | xdk_ready_natives.cpp |
| `82C3DC08` | XDK audio (XAudio, XMA) | 247 | `XAudioMix` | xdk_ready_natives.cpp |
| `82C50660` | XDK audio (XAudio, XMA) | 1440 | `XAudioI3dl2Reverb` | xdk_ready_natives.cpp |
| `82C6E870` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_ready_natives.cpp |
| `82C6E940` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_ready_natives.cpp |
| `82C6E9A8` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_ready_natives.cpp |
| `82C6EA10` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_ready_natives.cpp |
| `82C6EA78` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_ready_natives.cpp |
| `82CADF80` | library functions among the game code | 17 | `CrtWcscmp` | crt_native.cpp |
| `82CADFC8` | library functions among the game code | 23 | `CrtWcsncpy` | xdk_ready_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
