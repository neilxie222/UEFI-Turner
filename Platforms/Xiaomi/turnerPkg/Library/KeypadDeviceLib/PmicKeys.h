// SPDX-License-Identifier: BSD-2-Clause-Patent
#pragma once
VOID TurnerPmicKeysInitialize (CONST VOID *Fdt);
EFI_STATUS TurnerPmicKeysPoll (UINT64 Now, UINT8 *Raw);
