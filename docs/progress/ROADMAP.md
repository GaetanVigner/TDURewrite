# Test Drive Unlimited: roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

0 of 327 imports run on `any360::sys`; 327 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| stateless | 33 | 33 | 0 | 0 | 0 |
| files | 15 | 15 | 0 | 0 | 0 |
| objects | 27 | 27 | 0 | 0 | 0 |
| threads | 35 | 35 | 0 | 0 | 0 |
| memory | 18 | 18 | 0 | 0 | 0 |
| xam | 164 | 136 | 0 | 0 | 28 |
| input | 4 | 4 | 0 | 0 | 0 |
| audio | 8 | 8 | 0 | 0 | 0 |
| video | 23 | 10 | 0 | 13 | 0 |

<details><summary>stateless: 33 calls</summary>

`DbgBreakPoint` (opt-in) `DbgPrint` (opt-in) `ExGetXConfigSetting` (opt-in) `KeBugCheck` (opt-in) `KeBugCheckEx` (opt-in) `KeEnableFpuExceptions` (opt-in) `RtlCaptureContext` (opt-in) `RtlCompareMemory` (opt-in) `RtlCompareMemoryUlong` (opt-in) `RtlFillMemoryUlong` (opt-in) `RtlImageXexHeaderField` (opt-in) `RtlInitAnsiString` (opt-in) `RtlInitUnicodeString` (opt-in) `RtlMultiByteToUnicodeN` (opt-in) `RtlNtStatusToDosError` (opt-in) `RtlRaiseException` (opt-in) `RtlTimeFieldsToTime` (opt-in) `RtlTimeToTimeFields` (opt-in) `RtlUnicodeToMultiByteN` (opt-in) `RtlUnwind` (opt-in) `XGetAVPack` (opt-in) `XGetGameRegion` (opt-in) `XGetLanguage` (opt-in) `XamGetExecutionId` (opt-in) `XamGetSystemVersion` (opt-in) `XamVoiceClose` (opt-in) `XamVoiceCreate` (opt-in) `XamVoiceHeadsetPresent` (opt-in) `XamVoiceSubmitPacket` (opt-in) `__C_specific_handler` (opt-in) `_vsnprintf` (opt-in) `sprintf` (opt-in) `vsprintf` (opt-in)

</details>

<details><summary>files: 15 calls</summary>

`NtCreateFile` (opt-in) `NtCreateIoCompletion` (opt-in) `NtDeviceIoControlFile` (opt-in) `NtFlushBuffersFile` (opt-in) `NtOpenFile` (opt-in) `NtQueryDirectoryFile` (opt-in) `NtQueryInformationFile` (opt-in) `NtQueryVolumeInformationFile` (opt-in) `NtReadFile` (opt-in) `NtReadFileScatter` (opt-in) `NtRemoveIoCompletion` (opt-in) `NtSetInformationFile` (opt-in) `NtSetIoCompletion` (opt-in) `NtWriteFile` (opt-in) `NtWriteFileGather` (opt-in)

</details>

<details><summary>objects: 27 calls</summary>

`KeInitializeSemaphore` (opt-in) `KeReleaseSemaphore` (opt-in) `KeResetEvent` (opt-in) `KeSetEvent` (opt-in) `KeWaitForMultipleObjects` (opt-in) `KeWaitForSingleObject` (opt-in) `NtCancelTimer` (opt-in) `NtClearEvent` (opt-in) `NtClose` (opt-in) `NtCreateEvent` (opt-in) `NtCreateMutant` (opt-in) `NtCreateSemaphore` (opt-in) `NtCreateTimer` (opt-in) `NtDuplicateObject` (opt-in) `NtPulseEvent` (opt-in) `NtReleaseMutant` (opt-in) `NtReleaseSemaphore` (opt-in) `NtSetEvent` (opt-in) `NtSetTimerEx` (opt-in) `NtSignalAndWaitForSingleObjectEx` (opt-in) `NtWaitForMultipleObjectsEx` (opt-in) `NtWaitForSingleObjectEx` (opt-in) `ObDereferenceObject` (opt-in) `ObLookupThreadByThreadId` (opt-in) `ObOpenObjectByName` (opt-in) `ObOpenObjectByPointer` (opt-in) `ObReferenceObjectByHandle` (opt-in)

</details>

<details><summary>threads: 35 calls</summary>

`ExCreateThread` (opt-in) `ExTerminateThread` (opt-in) `HalReturnToFirmware` (opt-in) `KeAcquireSpinLockAtRaisedIrql` (opt-in) `KeDelayExecutionThread` (opt-in) `KeEnterCriticalRegion` (opt-in) `KeGetCurrentProcessType` (opt-in) `KeLeaveCriticalRegion` (opt-in) `KeQueryBasePriorityThread` (opt-in) `KeQueryPerformanceFrequency` (opt-in) `KeQuerySystemTime` (opt-in) `KeRaiseIrqlToDpcLevel` (opt-in) `KeReleaseSpinLockFromRaisedIrql` (opt-in) `KeResumeThread` (opt-in) `KeSetAffinityThread` (opt-in) `KeSetBasePriorityThread` (opt-in) `KeSetDisableBoostThread` (opt-in) `KeTlsAlloc` (opt-in) `KeTlsFree` (opt-in) `KeTlsGetValue` (opt-in) `KeTlsSetValue` (opt-in) `KeTryToAcquireSpinLockAtRaisedIrql` (opt-in) `KfAcquireSpinLock` (opt-in) `KfLowerIrql` (opt-in) `KfReleaseSpinLock` (opt-in) `KiApcNormalRoutineNop` (opt-in) `NtQueueApcThread` (opt-in) `NtResumeThread` (opt-in) `NtSuspendThread` (opt-in) `RtlEnterCriticalSection` (opt-in) `RtlInitializeCriticalSection` (opt-in) `RtlInitializeCriticalSectionAndSpinCount` (opt-in) `RtlLeaveCriticalSection` (opt-in) `RtlTryEnterCriticalSection` (opt-in) `XexUnloadImageAndExitThread` (opt-in)

</details>

<details><summary>memory: 18 calls</summary>

`ExAllocatePoolWithTag` (opt-in) `ExFreePool` (opt-in) `KeLockL2` (opt-in) `KeUnlockL2` (opt-in) `MmAllocatePhysicalMemory` (opt-in) `MmAllocatePhysicalMemoryEx` (opt-in) `MmFreePhysicalMemory` (opt-in) `MmGetPhysicalAddress` (opt-in) `MmQueryAddressProtect` (opt-in) `MmQueryAllocationSize` (opt-in) `MmSetAddressProtect` (opt-in) `NtAllocateVirtualMemory` (opt-in) `NtFreeVirtualMemory` (opt-in) `NtQueryVirtualMemory` (opt-in) `RtlFreeAnsiString` (opt-in) `RtlUnicodeStringToAnsiString` (opt-in) `XamAlloc` (opt-in) `XamFree` (opt-in)

</details>

<details><summary>xam: 164 calls</summary>

`ExRegisterTitleTerminateNotification` (opt-in) `NetDll_WSACancelOverlappedIO` (opt-in) `NetDll_WSACleanup` (opt-in) `NetDll_WSACloseEvent` (opt-in) `NetDll_WSACreateEvent` (opt-in) `NetDll_WSAEventSelect` (opt-in) `NetDll_WSAGetLastError` (opt-in) `NetDll_WSAGetOverlappedResult` (opt-in) `NetDll_WSARecv` (opt-in) `NetDll_WSARecvFrom` (opt-in) `NetDll_WSAResetEvent` (opt-in) `NetDll_WSASend` (opt-in) `NetDll_WSASendTo` (opt-in) `NetDll_WSASetEvent` (opt-in) `NetDll_WSASetLastError` (opt-in) `NetDll_WSAStartup` (opt-in) `NetDll_WSAWaitForMultipleEvents` (opt-in) `NetDll_XNetCleanup` (opt-in) `NetDll_XNetConnect` (opt-in) `NetDll_XNetCreateKey` (opt-in) `NetDll_XNetDnsLookup` (opt-in) `NetDll_XNetDnsRelease` (opt-in) `NetDll_XNetGetBroadcastVersionStatus` (opt-in) `NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetGetDebugXnAddr` (opt-in) `NetDll_XNetGetEthernetLinkStatus` (opt-in) `NetDll_XNetGetOpt` (opt-in) `NetDll_XNetGetTitleXnAddr` (opt-in) `NetDll_XNetInAddrToServer` (opt-in) `NetDll_XNetInAddrToString` (opt-in) `NetDll_XNetInAddrToXnAddr` (opt-in) `NetDll_XNetQosGetListenStats` (opt-in) `NetDll_XNetQosListen` (opt-in) `NetDll_XNetQosLookup` (opt-in) `NetDll_XNetQosRelease` (opt-in) `NetDll_XNetQosServiceLookup` (opt-in) `NetDll_XNetRandom` (opt-in) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetServerToInAddr` (opt-in) `NetDll_XNetSetOpt` (stub) `NetDll_XNetStartup` (opt-in) `NetDll_XNetTsAddrToInAddr` (opt-in) `NetDll_XNetUnregisterInAddr` (opt-in) `NetDll_XNetUnregisterKey` (stub) `NetDll_XNetXnAddrToInAddr` (opt-in) `NetDll_XNetXnAddrToMachineId` (opt-in) `NetDll_XnpCapture` (stub) `NetDll_XnpConfig` (stub) `NetDll_XnpConfigUPnP` (stub) `NetDll_XnpEthernetInterceptRecv` (stub) `NetDll_XnpEthernetInterceptSetCallbacks` (stub) `NetDll_XnpEthernetInterceptXmit` (stub) `NetDll_XnpGetActiveSocketList` (stub) `NetDll_XnpGetConfigStatus` (stub) `NetDll_XnpGetVlanXboxName` (stub) `NetDll_XnpLoadConfigParams` (stub) `NetDll_XnpLoadMachineAccount` (stub) `NetDll_XnpLogonClearQEvent` (stub) `NetDll_XnpLogonGetQFlags` (stub) `NetDll_XnpLogonGetQVals` (stub) `NetDll_XnpLogonGetStatus` (opt-in) `NetDll_XnpLogonSetPState` (stub) `NetDll_XnpLogonSetQEvent` (stub) `NetDll_XnpLogonSetQFlags` (stub) `NetDll_XnpLogonSetQVals` (stub) `NetDll_XnpNoteSystemTime` (stub) `NetDll_XnpRegisterKeyForCallerType` (stub) `NetDll_XnpSaveConfigParams` (stub) `NetDll_XnpSaveMachineAccount` (stub) `NetDll_XnpSetVlanXboxName` (stub) `NetDll_XnpUnregisterKeyForCallerType` (stub) `NetDll___WSAFDIsSet` (opt-in) `NetDll_accept` (opt-in) `NetDll_bind` (opt-in) `NetDll_closesocket` (opt-in) `NetDll_connect` (opt-in) `NetDll_getpeername` (opt-in) `NetDll_getsockname` (opt-in) `NetDll_getsockopt` (opt-in) `NetDll_inet_addr` (opt-in) `NetDll_ioctlsocket` (opt-in) `NetDll_listen` (opt-in) `NetDll_recv` (opt-in) `NetDll_recvfrom` (opt-in) `NetDll_select` (opt-in) `NetDll_send` (opt-in) `NetDll_sendto` (opt-in) `NetDll_setsockopt` (opt-in) `NetDll_shutdown` (opt-in) `NetDll_socket` (opt-in) `Refresh` (opt-in) `XMsgCancelIORequest` (opt-in) `XMsgInProcessCall` (opt-in) `XMsgStartIORequest` (opt-in) `XMsgStartIORequestEx` (opt-in) `XMsgSystemProcessCall` (opt-in) `XNetLogonGetMachineID` (opt-in) `XNetLogonGetTitleID` (opt-in) `XNotifyGetNext` (opt-in) `XNotifyPositionUI` (opt-in) `XamContentClose` (opt-in) `XamContentCreate` (opt-in) `XamContentCreateDeviceEnumerator` (opt-in) `XamContentCreateEnumerator` (opt-in) `XamContentCreateEx` (opt-in) `XamContentDelete` (opt-in) `XamContentFlush` (opt-in) `XamContentGetCreator` (opt-in) `XamContentGetDeviceData` (opt-in) `XamContentGetDeviceName` (opt-in) `XamContentGetDeviceState` (opt-in) `XamContentGetLicenseMask` (opt-in) `XamContentGetThumbnail` (opt-in) `XamContentInstall` (opt-in) `XamContentLaunchImage` (opt-in) `XamContentResolve` (opt-in) `XamContentSetThumbnail` (opt-in) `XamCreateEnumeratorHandle` (opt-in) `XamEnumerate` (opt-in) `XamGetPrivateEnumStructureFromHandle` (opt-in) `XamLoaderLaunchTitle` (opt-in) `XamLoaderTerminateTitle` (opt-in) `XamNotifyCreateListener` (opt-in) `XamParseGamerTileKey` (opt-in) `XamReadTileToTexture` (opt-in) `XamSessionCreateHandle` (opt-in) `XamSessionRefObjByHandle` (opt-in) `XamShowAchievementsUI` (opt-in) `XamShowDeviceSelectorUI` (opt-in) `XamShowDirtyDiscErrorUI` (opt-in) `XamShowFriendRequestUI` (opt-in) `XamShowFriendsUI` (opt-in) `XamShowGameInviteUI` (opt-in) `XamShowGamerCardUIForXUID` (opt-in) `XamShowKeyboardUI` (opt-in) `XamShowMarketplaceUI` (opt-in) `XamShowMessageBoxUI` (opt-in) `XamShowMessageBoxUIEx` (opt-in) `XamShowMessageComposeUI` (opt-in) `XamShowMessagesUI` (opt-in) `XamShowPlayerReviewUI` (opt-in) `XamShowPlayersUI` (opt-in) `XamShowQuickChatUI` (opt-in) `XamShowSigninUI` (opt-in) `XamShowSigninUIp` (opt-in) `XamShowVoiceMailUI` (opt-in) `XamUserAreUsersFriends` (opt-in) `XamUserCheckPrivilege` (opt-in) `XamUserCreateAchievementEnumerator` (opt-in) `XamUserCreateStatsEnumerator` (opt-in) `XamUserGetMembershipTierFromXUID` (opt-in) `XamUserGetName` (opt-in) `XamUserGetOnlineCountryFromXUID` (opt-in) `XamUserGetSigninState` (opt-in) `XamUserGetXUID` (opt-in) `XamUserReadProfileSettings` (opt-in) `XamUserWriteProfileSettings` (opt-in) `XamWriteGamerTile` (opt-in) `XexCheckExecutablePrivilege` (opt-in) `XexGetModuleHandle` (opt-in) `XexGetModuleSection` (opt-in) `XexGetProcedureAddress` (opt-in) `XexLoadImage` (opt-in) `XexUnloadImage` (opt-in)

</details>

<details><summary>input: 4 calls</summary>

`XamInputGetCapabilities` (opt-in) `XamInputGetKeystrokeEx` (opt-in) `XamInputGetState` (opt-in) `XamInputSetState` (opt-in)

</details>

<details><summary>audio: 8 calls</summary>

`XAudioGetVoiceCategoryVolume` (opt-in) `XAudioGetVoiceCategoryVolumeChangeMask` (opt-in) `XAudioQueryDriverPerformance` (opt-in) `XAudioRegisterRenderDriverClient` (opt-in) `XAudioSubmitRenderDriverFrame` (opt-in) `XAudioUnregisterRenderDriverClient` (opt-in) `XMACreateContext` (opt-in) `XMAReleaseContext` (opt-in)

</details>

<details><summary>video: 23 calls</summary>

`VdCallGraphicsNotificationRoutines` (opt-in) `VdEnableDisableClockGating` (unbound) `VdEnableRingBufferRPtrWriteBack` (opt-in) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdGetSystemCommandBuffer` (opt-in) `VdInitializeEngines` (opt-in) `VdInitializeRingBuffer` (opt-in) `VdInitializeScalerCommandBuffer` (opt-in) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQuerySystemCommandBuffer` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetGraphicsInterruptCallback` (opt-in) `VdSetSystemCommandBuffer` (unbound) `VdSetSystemCommandBufferGpuIdentifierAddress` (opt-in) `VdShutdownEngines` (opt-in) `VdSwap` (opt-in) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: opt-in on `master`: `--any360_gpu=true` (`--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each).

Still to do: make it the default renderer (today ReXGlue's Xenos emulation is), then drop the emulated GPU from the build.

- A rare resolve into a format the renderer refuses (host format 37 to guest format 4).
- `any360_gpu_fences_after_draws=false` is faster but breaks this title's display: find what it waits on.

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
| XDK audio (XAudio, XMA) | 1,388 | 53,897 | 12 | 0 | 1,376 |
| XDK Xbox Live and voice (XOnline, XHV) | 956 | 49,754 | 0 | 0 | 956 |
| XDK D3D runtime | 1,436 | 46,565 | 66 | 0 | 1,370 |
| C runtime (CRT) | 762 | 45,359 | 25 | 0 | 737 |
| XAPI (Win32 layer over the kernel and XAM) | 324 | 11,057 | 5 | 0 | 319 |
| zlib 1.2.3 | 67 | 7,149 | 0 | 0 | 67 |
| XDK D3DX and XGraphics (shader compiler) | 45 | 2,435 | 0 | 0 | 45 |
| library functions among the game code | 5 | 154 | 0 | 0 | 5 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics | 8,156 | 284,969 |
| Bink video | 205 | 19,653 |

## 5. Game code as portable C++

31,758 of 31,758 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 824xxxxx | 9,336 | 258,686 | 0 | 0 |
| code 829xxxxx | 3,669 | 259,575 | 0 | 0 |
| code 82Axxxxx | 3,557 | 259,803 | 0 | 0 |
| code 828xxxxx | 3,084 | 259,750 | 0 | 0 |
| code 82Bxxxxx | 2,983 | 127,646 | 0 | 0 |
| code 823xxxxx | 2,893 | 31,583 | 0 | 0 |
| code 826xxxxx | 2,206 | 93,783 | 0 | 0 |
| code 827xxxxx | 2,188 | 125,352 | 0 | 0 |
| code 825xxxxx | 1,842 | 62,650 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Give `XamUserCreateStatsEnumerator` a real enumerator (or the title's error path) so `XamEnumerate` and `NtClose` stop reaching the runtime with a null handle; then check sound, the gamepad's rumble and a long session in game.
- Name what is left of the executable's library code: the ranges listed as not named in Any360's titles/tdu/modules.json (code shared with the other titles of unknown purpose, an XML parser, zlib, a JPEG path), then the game's own modules (Eden's ed* libraries carry their names in their strings).
- More native replacements of library functions (the CRT's string routines next), each under the rule of Any360's docs/NATIVE_FUNCTIONS.md: a reference model, unit tests, a benchmark, then `--any360_xdk_verify=true` and `--any360_xdk_bench=true` in game.
- A golden test target (guest sandbox) so rewritten game functions can be verified.

## Known problems

- A game thread spins at 90% of a core (`sub_826737B8`).
- Frame captures only trigger with `--any360_gpu_vblank_hz=1000` (the command processor is never idle at a kick otherwise).
- The intro videos once ran too fast above 60 Hz; not seen again since the video pacing fix.
- With `--any360_gpu_vblank_hz=1000` the vertical blanks arrive about every 2 ms: the menus stop at 240 FPS (the runtime's GPU, `--vsync=false`, reaches 500); driving runs far below it.
- The runtime's GPU (`--any360_gpu=false`) uncapped grows by ~4 GB of private memory a minute (18 GB after 4 minutes); Any360's GPU stays flat.
