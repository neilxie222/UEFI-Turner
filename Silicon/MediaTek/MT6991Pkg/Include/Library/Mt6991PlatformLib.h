// SPDX-License-Identifier: BSD-2-Clause-Patent
#pragma once
#include <Uefi.h>
#include <Library/MemoryMapLib.h>

// Turner diagnostic layout; host preflight checks FD/stack before boot. SEC checks
// the incoming FDT again before copying it or allocating the DXE heap.
// Keep in sync with Resources/Configs/turner.toml and BootShim/TurnerShim.S.
#define TURNER_FD_BASE        0xC1000000ULL
#define TURNER_FD_SIZE        0x04000000ULL
#define TURNER_STACK_BASE     0xC5000000ULL
#define TURNER_STACK_SIZE     0x00040000ULL
#define TURNER_FDT_BASE       0xC5080000ULL
#define TURNER_FDT_SIZE       0x00100000ULL
#define TURNER_HEAP_BASE      0xC5200000ULL
#define TURNER_HEAP_SIZE      0x08000000ULL
#define TURNER_PSTORE_BASE    0xAEC00000ULL
#define TURNER_PSTORE_SIZE    0x00410000ULL
// Verified ramoops layout: 0x410000 - console(2M) - pmsg(2M) - ftrace(4K).
#define TURNER_CONSOLE_BASE   (TURNER_PSTORE_BASE + 0xF000)
#define TURNER_CONSOLE_SIZE   0x00200000U
#define TURNER_FB_BASE        0xFC990000ULL
#define TURNER_FB_SIZE        0x03660000ULL
#define TURNER_GPIO_BASE      0x1002D000ULL
#define TURNER_WDT_BASE       0x1C010000ULL
#define TURNER_PMIF_BASE      0x1C01A000ULL

EFI_STATUS Mt6991PlatformInitialize (IN UINTN BootFdt);
VOID Mt6991GetMemoryMap (OUT EFI_MEMORY_REGION_DESCRIPTOR **Map, OUT UINT8 *Count);
VOID Mt6991LogRegisters (VOID);
VOID Mt6991Reset (VOID);
VOID Mt6991WarmReset (VOID);
EFI_STATUS Mt6991PrepareFastbootRecovery (
  IN CONST VOID *Fdt,
  IN UINT32 TimeoutSeconds,
  IN CONST CHAR8 *RunToken
  );
